#include "PortableExecutable.h"

BOOL PortableExecutable::LocalBaseRelocation2(DWORD startVA, DWORD endVA, POINTER allocatedAddress, POINTER newImageBase, BOOL useRange)
{
	std::unordered_set<POINTER> pointers;
	PIMAGE_DATA_DIRECTORY baseRelocationTableDir = get_directory(DATA_DIRECTORIES::baseRelocationTable);
	if (!baseRelocationTableDir->VirtualAddress || !baseRelocationTableDir->Size)
		return false;
	PIMAGE_BASE_RELOCATION currentBlock = PIMAGE_BASE_RELOCATION(VirtualToAllocated(baseRelocationTableDir->VirtualAddress));
	PIMAGE_BASE_RELOCATION endOfBaseRelocationTable = PIMAGE_BASE_RELOCATION((POINTER)currentBlock + baseRelocationTableDir->Size);
	DWORD oldImageBase = optional_header32->ImageBase;
	typedef WORD ELEMENT_OF_BLOCK;
	typedef DWORD POSITION_OF_RELOCATION;
	while (currentBlock != endOfBaseRelocationTable)
	{
		ELEMENT_OF_BLOCK* arrayOfElements = (ELEMENT_OF_BLOCK*)((POINTER)currentBlock + sizeof(IMAGE_BASE_RELOCATION));
		DWORD numberOfElements = (currentBlock->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(ELEMENT_OF_BLOCK);

		DWORD virtualAddress = currentBlock->VirtualAddress;
		DWORD rawAddress = VirtualToRaw(currentBlock->VirtualAddress);
		for (DWORD i = 0; i < numberOfElements; i++)
		{
			ELEMENT_OF_BLOCK elementOfBlock = arrayOfElements[i] & (WORD)0x0FFF;
			BYTE mask = (0xF000 & arrayOfElements[i]) >> 0xC;

			if (mask == 0)
				break;

			if (mask != IMAGE_REL_BASED_HIGHLOW)
				return false;

			POINTER pointer;
#define InRange ((virtualAddress + elementOfBlock >= startVA) && (virtualAddress + elementOfBlock <= endVA - sizeof(endVA)))
			if (useRange && (!InRange))
				continue;
			if (useRange)
				pointer = allocatedAddress + virtualAddress + elementOfBlock;
			else
				pointer = allocatedAddress + rawAddress + elementOfBlock;

			if (pointers.find(pointer) != pointers.end())
				return false;
			pointers.insert(pointer);
			*(POSITION_OF_RELOCATION*)pointer -= oldImageBase;
			*(POSITION_OF_RELOCATION*)pointer += (POSITION_OF_RELOCATION)newImageBase;
		}

		currentBlock = (IMAGE_BASE_RELOCATION*)((POINTER)currentBlock + currentBlock->SizeOfBlock);
	}
	return true;
}

bool PortableExecutable::LocalBaseRelocationNew(DWORD startVA, DWORD endVA, void* allocatedAddress, void* newImageBase, bool useRange)
{
	const bool x64 = sizeof(allocatedAddress) == 8 ? true : false;
	typedef WORD ELEMENT_OF_BLOCK;
	typedef size_t _pointer;
	_pointer oldImageBase = 0;

	if (x64)
	{
		if (optional_header_magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
			return false;
		if (sizeof(_pointer) < sizeof(decltype(optional_header64->ImageBase)))
			return false;
		oldImageBase = _pointer(optional_header64->ImageBase);
	}
	else
	{
		if (optional_header_magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC)
			return false;
		if (sizeof(_pointer) < sizeof(decltype(optional_header32->ImageBase)))
			return false;
		oldImageBase = _pointer(optional_header32->ImageBase);
	}

	std::unordered_set<_pointer> pointers;
	PIMAGE_DATA_DIRECTORY baseRelocationTableDir = get_directory(DATA_DIRECTORIES::baseRelocationTable);
	if (!baseRelocationTableDir->VirtualAddress || !baseRelocationTableDir->Size)
		return false;
	PIMAGE_BASE_RELOCATION currentBlock = PIMAGE_BASE_RELOCATION(VirtualToAllocated(baseRelocationTableDir->VirtualAddress));
	PIMAGE_BASE_RELOCATION endOfBaseRelocationTable = PIMAGE_BASE_RELOCATION(PBYTE(currentBlock) + baseRelocationTableDir->Size);

	while (currentBlock != endOfBaseRelocationTable)
	{
		ELEMENT_OF_BLOCK* arrayOfElements = (ELEMENT_OF_BLOCK*)(PBYTE(currentBlock) + sizeof(IMAGE_BASE_RELOCATION));
		DWORD numberOfElements = (currentBlock->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(ELEMENT_OF_BLOCK);

		DWORD virtualAddress = currentBlock->VirtualAddress;
		DWORD rawAddress = VirtualToRaw(currentBlock->VirtualAddress);
		for (DWORD i = 0; i < numberOfElements; i++)
		{
			ELEMENT_OF_BLOCK elementOfBlock = arrayOfElements[i] & (WORD)0x0FFF;
			BYTE mask = (0xF000 & arrayOfElements[i]) >> 0xC;

			if (mask == 0)
				break;
			
			if (x64)
			{
				if (mask != IMAGE_REL_BASED_DIR64)
					return false;
			}
			else
			{
				if (mask != IMAGE_REL_BASED_HIGHLOW)
					return false;
			}

			_pointer pointer;
#define InRange ((virtualAddress + elementOfBlock >= startVA) && (virtualAddress + elementOfBlock <= endVA - sizeof(_pointer)))
			if (useRange && (!InRange))
				continue;
			if (useRange)
				pointer = _pointer(allocatedAddress) + virtualAddress - startVA + elementOfBlock;
			else
				pointer = _pointer(allocatedAddress) + rawAddress + elementOfBlock;

			if (pointers.find(pointer) != pointers.end())
				return false;
			pointers.insert(pointer);
			*(_pointer*)pointer -= _pointer(oldImageBase);
			*(_pointer*)pointer += _pointer(newImageBase);
		}

		currentBlock = (IMAGE_BASE_RELOCATION*)((POINTER)currentBlock + currentBlock->SizeOfBlock);
	}
	return true;
}

//tricky relocation for raw file data (32 bit)
BOOL PortableExecutable::BaseRelocation(POINTER allocatedAddress, POINTER newImageBase)
{
	return LocalBaseRelocation2(0, 0, allocatedAddress, newImageBase, false);
}

BOOL PortableExecutable::LocalBaseRelocation(DWORD startVA, DWORD endVA, POINTER allocatedAddress, POINTER newImageBase)
{
	return LocalBaseRelocation2(startVA, endVA, allocatedAddress, newImageBase, true);
}

PIMAGE_DATA_DIRECTORY PortableExecutable::get_directory(DATA_DIRECTORIES number)
{
	switch (optional_header_magic)
	{
	case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
	{
		return &(optional_header32->DataDirectory[(DWORD)number]);
	}
	case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
	{
		return &(optional_header64->DataDirectory[(DWORD)number]);
	}
	case IMAGE_ROM_OPTIONAL_HDR_MAGIC:
	{
		break;
	}
	default:
		break;
	}
	return nullptr;
}

#define CastVoidToUintPtr(v) reinterpret_cast<uintptr_t>(v)
#define CastUintPtrToVoid(v) reinterpret_cast<void*>(v)

void* PortableExecutable::VAToAlloc(DWORD va)
{
	switch (mode)
	{
	case PEAllocationMode::loadedModule:
		return CastUintPtrToVoid(CastVoidToUintPtr(file_allocation) + va);
	case PEAllocationMode::mappedFile:
	case PEAllocationMode::allocatedMemory:
		return CastUintPtrToVoid(CastVoidToUintPtr(file_allocation) + VirtualToRaw(va));
	default:
		return nullptr;
	}
}

POINTER PortableExecutable::VirtualToAllocated(OFFSET virtualAddress)
{
	switch (mode)
	{
	case PEAllocationMode::loadedModule:
		return file_allocation + virtualAddress;
	case PEAllocationMode::mappedFile:
	case PEAllocationMode::allocatedMemory:
		return file_allocation + VirtualToRaw(virtualAddress);
	default:
		return nullptr;
	}
}

BOOL PortableExecutable::Parse()
{
	if (*(WORD*)(file_allocation) != 0x5a4d) //MZ
		return false;
	DWORD peOffset = *(DWORD*)(file_allocation + 0x3c);
	if (*(WORD*)(file_allocation + peOffset) != 0x4550) //PE
		return false;
	file_header = (IMAGE_FILE_HEADER*)(file_allocation + peOffset + 4);
	optional_header_magic = *(WORD*)(file_header + 1);

	OptionalHeader = file_header + 1;
	sections = PIMAGE_SECTION_HEADER(PBYTE(OptionalHeader) + file_header->SizeOfOptionalHeader);

	switch (optional_header_magic)
	{
	case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
	{
		optional_header32 = (IMAGE_OPTIONAL_HEADER32*)(file_header + 1);
		sections = (IMAGE_SECTION_HEADER*)((POINTER)optional_header32 + file_header->SizeOfOptionalHeader);
		break;
	}
	case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
	{
		optional_header64 = (IMAGE_OPTIONAL_HEADER64*)(file_header + 1);
		sections = (IMAGE_SECTION_HEADER*)((POINTER)optional_header64 + file_header->SizeOfOptionalHeader);
		break;
	}
	case IMAGE_ROM_OPTIONAL_HDR_MAGIC:
	{
		break;
	}
	default:
		break;
	}

	return true;
}

std::vector<PE_QWORD> PortableExecutable::GetTLSCallbacks()
{
	std::vector<PE_QWORD> result;
	switch (optional_header_magic)
	{
	case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
	{
		_GetTLSCallbacks<IMAGE_OPTIONAL_HEADER32, IMAGE_TLS_DIRECTORY32>(&result);
		break;
	}
	case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
	{
		
		_GetTLSCallbacks<IMAGE_OPTIONAL_HEADER64, IMAGE_TLS_DIRECTORY64>(&result);
		break;
	}
	case IMAGE_ROM_OPTIONAL_HDR_MAGIC:
	{
		break;
	}
	default:
		break;
	}
	return result;
}

template<typename OPTIONAL_HEADER, typename TLS_DIRECTORY>
void PortableExecutable::_GetTLSCallbacks(std::vector<PE_QWORD>* result)
{
	auto TLSDirectory = GetDirectory<OPTIONAL_HEADER>(DATA_DIRECTORIES::TLSTable);
	if (!TLSDirectory->VirtualAddress || !TLSDirectory->Size)
		return;

	TLS_DIRECTORY* TLSTable = (TLS_DIRECTORY*)VirtualToAllocated(TLSDirectory->VirtualAddress);

	PBYTE AddressOfCallBacks = PBYTE(TLSTable->AddressOfCallBacks);
	AddressOfCallBacks -= ((OPTIONAL_HEADER*)OptionalHeader)->ImageBase;
	AddressOfCallBacks = PBYTE(VirtualToAllocated(OFFSET(AddressOfCallBacks)));
	
	for (DWORD i = 0; ((decltype(TLSTable->AddressOfCallBacks)*)AddressOfCallBacks)[i]; i++)
	{
		PE_QWORD VirtualOffsetToTLS = ((decltype(TLSTable->AddressOfCallBacks)*)AddressOfCallBacks)[i]; //правая часть либо DWORD либо QWORD
		VirtualOffsetToTLS -= ((OPTIONAL_HEADER*)OptionalHeader)->ImageBase; //правая часть либо DWORD либо QWORD
		DWORD RawOffsetToTLS = VirtualToRaw(VirtualOffsetToTLS); //неверно, надо переделать VirtualToRaw
		printf("%d virtual: %08X%08X raw: %08X\n", i, DWORD(VirtualOffsetToTLS >> 32), DWORD(VirtualOffsetToTLS), RawOffsetToTLS);
		result->push_back(VirtualOffsetToTLS);
	}
}

bool PortableExecutable::LoadFileToMemory(bool onlyRead)
{
	if (onlyRead)
	{
		//PVOID oldValue;
		//BOOL disableRedirection = Wow64DisableWow64FsRedirection(&oldValue);
		HANDLE hFile = CreateFileW(file_name.c_str(), GENERIC_READ,
			FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			lastError = GetLastError();
			return false;
		}
		//disableRedirection = Wow64RevertWow64FsRedirection(oldValue);

		HANDLE hMap = CreateFileMappingA(hFile, 0, PAGE_READONLY, 0, 0, 0);
		if (hMap == NULL)
		{
			lastError = GetLastError();
			CloseHandle(hFile);
			return false;
		}

		file_allocation = (BYTE*)MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
		if (file_allocation == NULL)
		{
			lastError = GetLastError();
			CloseHandle(hFile);
			CloseHandle(hMap);
			return false;
		}

		this->file_size = GetFileSize(hFile, 0);

		CloseHandle(hMap);
		CloseHandle(hFile);
		return true;
	}
	else
	{
		HANDLE hFile = CreateFileW(file_name.c_str(), GENERIC_READ,
			FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			lastError = GetLastError();
			return false;
		}

		this->file_size = GetFileSize(hFile, 0);
		file_allocation = (BYTE*)VirtualAlloc(0, file_size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		DWORD readed = 0;
		BOOL readResult = ReadFile(hFile, file_allocation, file_size, &readed, 0);
		CloseHandle(hFile);
		if (!readResult)
			return false;

		return true;
	}
}

PIMAGE_DATA_DIRECTORY PortableExecutable::GetDirectoryByEnum(DATA_DIRECTORIES n)
{
	PIMAGE_DATA_DIRECTORY res = nullptr;
	GetOptionalHeaderField(this, DataDirectory[uint32_t(n)], res);
	return res;
}

void PortableExecutable::GetBlocksForHash(std::vector<std::pair<void*, size_t>>& result)
{
	PIMAGE_DATA_DIRECTORY CertDirectory = GetDirectoryByEnum(DATA_DIRECTORIES::certificateTable);
	DWORD* Checksum = nullptr;
	GetOptionalHeaderField(this, CheckSum, Checksum);

	result.push_back({ Checksum, sizeof(*Checksum) });
	result.push_back({ CertDirectory, sizeof(*CertDirectory) });
	result.push_back({ PVOID(file_allocation + CertDirectory->VirtualAddress), CertDirectory->Size });

	PBYTE p = file_allocation;
	for (auto& v : result)
	{
		size_t oldSize = v.second;
		PBYTE oldPtr = PBYTE(v.first);
		size_t newSize = size_t(PBYTE(v.first) - p);
		v.first = p;
		v.second = newSize;
		p += (oldSize + newSize);
	}
}

PortableExecutable::PortableExecutable(const std::wstring& path, bool onlyRead)
{
	file_name = path;
	if (!LoadFileToMemory(onlyRead))
		return;

	if (!Parse())
		return;

	if (onlyRead)
		mode = PEAllocationMode::mappedFile;
	else
		mode = PEAllocationMode::allocatedMemory;
}

PortableExecutable::PortableExecutable(HMODULE hModule)
{
	file_allocation = (BYTE*)hModule;
	if (Parse())
		mode = PEAllocationMode::loadedModule;
}

#include <winternl.h>

typedef struct _UNICODE_STR_MIN { USHORT Length; USHORT MaximumLength; PWSTR Buffer; } UNICODE_STR_MIN;
typedef struct _LDR_DATA_TABLE_ENTRY_MIN {
	LIST_ENTRY InLoadOrderLinks;
	LIST_ENTRY InMemoryOrderLinks;
	LIST_ENTRY InInitializationOrderLinks;
	PVOID DllBase;
	PVOID EntryPoint;
	ULONG SizeOfImage;
	UNICODE_STR_MIN FullDllName;
	UNICODE_STR_MIN BaseDllName;
} LDR_DATA_TABLE_ENTRY_MIN;

typedef struct _PEB_LDR_DATA_MIN {
	ULONG Length;
	BOOLEAN Initialized;
	PVOID SsHandle;
	LIST_ENTRY InLoadOrderModuleList;
	LIST_ENTRY InMemoryOrderModuleList;
	LIST_ENTRY InInitializationOrderModuleList;
} PEB_LDR_DATA_MIN;

typedef struct _PEB_MIN {
	BYTE Reserved1[2];
	BYTE BeingDebugged;
	BYTE Reserved2[1];
	PVOID Reserved3[2];
	PEB_LDR_DATA_MIN* Ldr;
} PEB_MIN;

#ifdef _M_X64
static PEB_MIN* GetPEB() { return (PEB_MIN*)__readgsqword(0x60); }
#else
static PEB_MIN* GetPEB() { return (PEB_MIN*)__readfsdword(0x30); }
#endif

static bool CompareBaseName(PWSTR buf, USHORT lenBytes, const char* dllName)
{
	if (!buf || lenBytes == 0 || !dllName)
		return false;

	size_t wlen = lenBytes / sizeof(wchar_t);
	size_t bufLen = 0;
	while (bufLen < wlen && buf[bufLen] != L'\0') ++bufLen;

	const char* name = dllName;
	const char* pSlash = strrchr(dllName, '\\');
	const char* pFSlash = strrchr(dllName, '/');
	if (pSlash || pFSlash) {
		const char* p = pSlash ? pSlash : pFSlash;
		if (*(p + 1)) name = p + 1;
	}

	size_t nlen = 0;
	while (name[nlen]) ++nlen;

	bool nameHasDot = false;
	for (size_t i = 0; i < nlen; ++i) if (name[i] == '.') { nameHasDot = true; break; }

	size_t bufDotPos = bufLen;
	for (size_t i = 0; i < bufLen; ++i) {
		if (buf[i] == L'.') { bufDotPos = i; break; }
	}

	if (nameHasDot)
	{
		if (bufLen != nlen) return false;
		for (size_t i = 0; i < bufLen; ++i) {
			wchar_t wa = towlower(buf[i]);
			wchar_t wb = towlower((wchar_t)(unsigned char)name[i]);
			if (wa != wb) return false;
		}
		return true;
	}

	if (bufDotPos != nlen) return false;
	for (size_t i = 0; i < nlen; ++i) {
		wchar_t wa = towlower(buf[i]);
		wchar_t wb = towlower((wchar_t)(unsigned char)name[i]);
		if (wa != wb) return false;
	}
	return true;
}

static HMODULE FindModuleInPEB(const char* dllName)
{
	PEB_MIN* peb = GetPEB();
	if (!peb || !peb->Ldr) return nullptr;

	LIST_ENTRY* head = &peb->Ldr->InLoadOrderModuleList;
	for (LIST_ENTRY* cur = head->Flink; cur != head; cur = cur->Flink)
	{
		LDR_DATA_TABLE_ENTRY_MIN* ent = CONTAINING_RECORD(cur, LDR_DATA_TABLE_ENTRY_MIN, InLoadOrderLinks);
		if (CompareBaseName(ent->BaseDllName.Buffer, ent->BaseDllName.Length, dllName))
			return (HMODULE)ent->DllBase;
	}
	return nullptr;
}

void PortableExecutable::RestoreImportTable(PIMAGE_DATA_DIRECTORY importDir, void* targetBase, void* newBase, const char* name)
{
	DWORD countOfImportDescriptors = importDir->Size / sizeof(_IMAGE_IMPORT_DESCRIPTOR);
	if (importDir->VirtualAddress == 0)
		return;
	if (importDir->Size == 0)
		return;

	_IMAGE_IMPORT_DESCRIPTOR* imageImportDescriptor = (_IMAGE_IMPORT_DESCRIPTOR*)(uintptr_t(targetBase) + importDir->VirtualAddress);

	for (DWORD i = 0; i < countOfImportDescriptors; i++)
	{
		if (!imageImportDescriptor[i].FirstThunk)
			break;

		const char* dllName = (const char*)targetBase + imageImportDescriptor[i].Name;
		if (strcmp(dllName, name))
			continue;

		PortableExecutable dllParsed = PortableExecutable((HMODULE)newBase);

		IMAGE_IMPORT_BY_NAME** characteristics = (IMAGE_IMPORT_BY_NAME**)(imageImportDescriptor[i].FirstThunk + uintptr_t(targetBase));

		int j = 0;
		while (characteristics[j])
		{
			OFFSET* it = (OFFSET*)(uintptr_t(targetBase) + imageImportDescriptor[i].FirstThunk);

			if (((DWORD)(characteristics[j]) & 0x80000000))
			{
				//int* addressOfFunction = (int*)(uintptr_t(newBase) + imageExportDirectory->AddressOfFunctions);
				//WORD ordinal = (WORD)(characteristics[j]) - imageExportDirectory->Base;
				//it[j] = addressOfFunction[ordinal] + uintptr_t(newBase);
			}
			else
			{
				IMAGE_IMPORT_BY_NAME* import_by_name = (IMAGE_IMPORT_BY_NAME*)(characteristics[j]);
				const char* functionName = (const char*)targetBase + (OFFSET)(&import_by_name->Name);
				POINTER function = (POINTER)dllParsed.GetProcessAddress(functionName);
				it[j] = (OFFSET)function;
			}
			j++;
		}
	}
}

void PortableExecutable::EnumExportFuncs(ExportFunc_t h, void* userdata)
{
	PIMAGE_DATA_DIRECTORY dir = GetDirectoryByEnum(DATA_DIRECTORIES::exportTable);
	if (dir->VirtualAddress == 0)
		return;
	if (dir->Size == 0)
		return;

	PIMAGE_EXPORT_DIRECTORY export_dir = static_cast<PIMAGE_EXPORT_DIRECTORY>(VAToAlloc(dir->VirtualAddress));
	PDWORD functions = PDWORD(VAToAlloc(export_dir->AddressOfFunctions));
	PDWORD names = PDWORD(VAToAlloc(export_dir->AddressOfNames));
	PWORD name_ordinals = PWORD(VAToAlloc(export_dir->AddressOfNameOrdinals));
	for (DWORD i = 0; i < export_dir->NumberOfNames; i++)
	{
		DWORD function_offset = functions[name_ordinals[i]];
		PCHAR function_name = PCHAR(VAToAlloc(names[i]));
		bool isForwarder = function_offset >= dir->VirtualAddress && function_offset < dir->VirtualAddress + dir->Size;
		if (!h(function_name, function_offset, isForwarder, userdata))
			return;
	}
}

struct FindData
{
	const char* searchName = nullptr;
	DWORD result = 0;
	bool isForwarder = false;
	FindData(const char* s)
	{
		searchName = s;
	}
};

static bool FindExportFunc(const char* name, DWORD offset, bool isForwarder, void* userdata)
{
	if (strcmp(static_cast<FindData*>(userdata)->searchName, name))
		return true;
	static_cast<FindData*>(userdata)->result = offset;
	static_cast<FindData*>(userdata)->isForwarder = isForwarder;
	return false;
}

static bool InsertExportFunc(const char* name, DWORD offset, bool isForwarder, void* userdata)
{
	static_cast<std::map<std::string, DWORD>*>(userdata)->insert(std::make_pair(std::string(name), offset));
	return true;
}

static void ParseForwarder(const char* fwd, char* outDll /*buf*/, size_t dllBuf, const char** outSym)
{
	// fwd like "NTDLL.RtlInitCriticalSection" or "NTDLL.#123"
	const char* dot = strchr(fwd, '.');
	if (!dot)
	{
		outDll[0] = 0;
		outSym = nullptr;
		return;
	}
	size_t dlen = (size_t)(dot - fwd);
	if (dlen >= dllBuf) dlen = dllBuf - 1;
	// copy dll name, make lowercase, append .dll if no dot
	size_t i;
	for (i = 0; i < dlen; i++)
		outDll[i] = (char)tolower((unsigned char)fwd[i]);
	outDll[i] = 0;
	// add extension if absent
	bool hasdot = false;
	for (i = 0; outDll[i]; ++i)
	{
		if (outDll[i] == '.')
		{
			hasdot = true;
			break;
		}
	}
	if (!hasdot)
	{
		size_t cur = strlen(outDll);
		if (cur + 4 < dllBuf)
		{ // append ".dll"
			outDll[cur] = '.';
			outDll[cur + 1] = 'd';
			outDll[cur + 2] = 'l';
			outDll[cur + 3] = 'l';
			outDll[cur + 4] = 0;
		}
	}
	*outSym = dot + 1;
}

const void* PortableExecutable::GetProcessAddress(const char* name)
{
	FindData fd = FindData(name);
	EnumExportFuncs(FindExportFunc, &fd);
	if (fd.result == 0)
		return nullptr;

	if (fd.isForwarder)
	{
		char dllName[260];
		const char* symName = nullptr;
		size_t sizeOfSymName = 0;
		ParseForwarder((const char*)file_allocation + fd.result, dllName, sizeof(dllName), &symName);
		HMODULE hModule = FindModuleInPEB(dllName);
		PortableExecutable pe = PortableExecutable(hModule);
		return pe.GetProcessAddress(symName);
	}
	return (const void*)(file_allocation + fd.result);
}

void PortableExecutable::GetExportFuncsMap(std::map<std::string, DWORD>& result)
{
	EnumExportFuncs(InsertExportFunc, &result);
}

const void* PortableExecutable::GetProcAddress(const char* name)
{
	FindData fd = FindData(name);
	EnumExportFuncs(FindExportFunc, &fd);
	if (fd.result == 0)
		return nullptr;
	return (const void*)(file_allocation + fd.result);
}

PortableExecutable::~PortableExecutable()
{
	switch (mode)
	{
	case PEAllocationMode::mappedFile:
	{
		UnmapViewOfFile(file_allocation);
		break;
	}
	case PEAllocationMode::allocatedMemory:
	{
		VirtualFree(LPVOID(file_allocation), 0, MEM_FREE);
		break;
	}
	default:
		break;
	}
}

PIMAGE_SECTION_HEADER PortableExecutable::FindSectionByName(const char* name)
{
	if (!name || !file_header || !sections)
		return nullptr;
	char wanted[IMAGE_SIZEOF_SHORT_NAME] = {};
	for (size_t i = 0; i < IMAGE_SIZEOF_SHORT_NAME && name[i]; i++)
		wanted[i] = name[i];
	for (WORD i = 0; i < file_header->NumberOfSections; i++)
	{
		if (memcmp(sections[i].Name, wanted, IMAGE_SIZEOF_SHORT_NAME) == 0)
			return &sections[i];
	}
	return nullptr;
}

PIMAGE_SECTION_HEADER PortableExecutable::AddSection(const char* name, DWORD characteristics, DWORD rawSize)
{
	if (!name || !file_header || !sections)
		return nullptr;

	if (PIMAGE_SECTION_HEADER existing = FindSectionByName(name))
		return existing;

	if (mode != PEAllocationMode::allocatedMemory)
		return nullptr;

	DWORD fileAlignment = 0;
	DWORD sectionAlignment = 0;
	switch (optional_header_magic)
	{
	case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
		fileAlignment = optional_header32->FileAlignment;
		sectionAlignment = optional_header32->SectionAlignment;
		break;
	case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
		fileAlignment = optional_header64->FileAlignment;
		sectionAlignment = optional_header64->SectionAlignment;
		break;
	default:
		return nullptr;
	}
	if (!fileAlignment || !sectionAlignment)
		return nullptr;

	auto alignUp = [](DWORD v, DWORD a) -> DWORD { return (v + a - 1) & ~(a - 1); };

	PBYTE headerSlotEnd = PBYTE(&sections[file_header->NumberOfSections + 1]);
	DWORD lowestRaw = 0xFFFFFFFF;
	for (WORD i = 0; i < file_header->NumberOfSections; i++)
	{
		if (sections[i].PointerToRawData && sections[i].PointerToRawData < lowestRaw)
			lowestRaw = sections[i].PointerToRawData;
	}
	if (lowestRaw == 0xFFFFFFFF)
		return nullptr;
	if (DWORD(headerSlotEnd - file_allocation) > lowestRaw)
		return nullptr;

	DWORD maxVAEnd = 0;
	for (WORD i = 0; i < file_header->NumberOfSections; i++)
	{
		DWORD end = sections[i].VirtualAddress + sections[i].Misc.VirtualSize;
		if (end > maxVAEnd)
			maxVAEnd = end;
	}
	DWORD newVA = alignUp(maxVAEnd, sectionAlignment);
	DWORD alignedRawSize = alignUp(rawSize, fileAlignment);
	DWORD newRawPtr = alignUp(file_size, fileAlignment);
	DWORD padding = newRawPtr - file_size;

	if (!Reallocation(padding + alignedRawSize))
		return nullptr;

	PIMAGE_SECTION_HEADER ns = &sections[file_header->NumberOfSections];
	memset(ns, 0, sizeof(IMAGE_SECTION_HEADER));
	for (size_t i = 0; i < IMAGE_SIZEOF_SHORT_NAME && name[i]; i++)
		ns->Name[i] = name[i];
	ns->Misc.VirtualSize = rawSize;
	ns->VirtualAddress = newVA;
	ns->SizeOfRawData = alignedRawSize;
	ns->PointerToRawData = newRawPtr;
	ns->Characteristics = characteristics;

	file_header->NumberOfSections++;

	DWORD newSizeOfImage = alignUp(newVA + rawSize, sectionAlignment);
	switch (optional_header_magic)
	{
	case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
		if (newSizeOfImage > optional_header32->SizeOfImage)
			optional_header32->SizeOfImage = newSizeOfImage;
		break;
	case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
		if (newSizeOfImage > optional_header64->SizeOfImage)
			optional_header64->SizeOfImage = newSizeOfImage;
		break;
	}

	return ns;
}

bool PortableExecutable::Reallocation(DWORD new_size)
{
	BYTE* result = (BYTE*)VirtualAlloc(0, (OFFSET)file_size + new_size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
	if (!result)
	{
		printf("VirtualAlloc error %08X\n", GetLastError());
		return 0;
	}
	memcpy(result, file_allocation, file_size);
	VirtualFree(file_allocation, 0, MEM_RELEASE);
	file_allocation = result;
	Parse();
	file_size += new_size;
	return true;
}

OFFSET PortableExecutable::VirtualToRaw(OFFSET virtual_address)
{
	for (DWORD i = 0; i < file_header->NumberOfSections; i++)
	{
		if (virtual_address >= sections[i].VirtualAddress && virtual_address < ((OFFSET)sections[i].VirtualAddress + sections[i].Misc.VirtualSize))
			return (virtual_address - sections[i].VirtualAddress) + sections[i].PointerToRawData;
	}
	return 0;
}

POINTER PortableExecutable::RawToVirtual(OFFSET rawAddress)
{
	for (WORD i = 0; i < file_header->NumberOfSections; i++)
	{
		if (rawAddress >= sections[i].PointerToRawData && rawAddress < ((OFFSET)sections[i].VirtualAddress + sections[i].SizeOfRawData))
			return (POINTER)rawAddress - sections[i].PointerToRawData + sections[i].VirtualAddress;
	}
	return 0;
}

DWORD PortableExecutable::GetRVAOffsetToIATEntry(const char* moduleName, const char* funcName)
{
	PIMAGE_DATA_DIRECTORY importTable = get_directory(DATA_DIRECTORIES::importTable);
	PIMAGE_IMPORT_DESCRIPTOR imageImportDescriptor = PIMAGE_IMPORT_DESCRIPTOR(VirtualToAllocated(importTable->VirtualAddress));

	if ((importTable->Size % sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0)
	{
		printf("(importTable.Size mod sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0\n");
		MessageBoxA(0, "error", 0, 0);
	}

	printf("import table started at: %p size: %08X count: %08X\n", VirtualToAllocated(importTable->VirtualAddress), importTable->Size, importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR));

	for (DWORD i = 0; i < importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR); i++)
	{
		if (imageImportDescriptor->FirstThunk == 0)
		{
			printf("imageImportDescriptor->FirstThunk == 0\n");
			continue;
		}

		const CHAR* CurrentModuleName = PCHAR(VirtualToAllocated(imageImportDescriptor->Name));
		//dump IMAGE_IMPORT_DESCRIPTOR
		printf("Number: %08X NameOfModule %s\n", i, CurrentModuleName);
		if (strcmp(CurrentModuleName, moduleName))
		{
			imageImportDescriptor++;
			continue;
		}
		printf("FirstThunk		Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk, VirtualToRaw(imageImportDescriptor->FirstThunk));
		//printf("Characteristics		Virtual: %08X Raw: %08X\n", imageImportDescriptor->Characteristics, VirtualToRaw(imageImportDescriptor->Characteristics));
		printf("Name			Virtual: %08X Raw: %08X\n", imageImportDescriptor->Name, VirtualToRaw(imageImportDescriptor->Name));
		printf("OriginalFirstThunk	Virtual: %08X Raw: %08X\n", imageImportDescriptor->OriginalFirstThunk, VirtualToRaw(imageImportDescriptor->OriginalFirstThunk));
		printf("ForwarderChain: %08X\n", imageImportDescriptor->ForwarderChain);
		printf("TimeDateStamp: %08X\n", imageImportDescriptor->TimeDateStamp);

		PUINT64 CurrentFirstThunk = PUINT64(VirtualToAllocated(imageImportDescriptor->FirstThunk)); //сюда загрузчик будет писать текущие адреса функций
		PUINT64 CurrentOriginalFirstThunk = PUINT64(VirtualToAllocated(imageImportDescriptor->OriginalFirstThunk)); //Первое указывает на lookup-таблицу, содержащую имена импортируемых функций
		DWORD z = 0;
		while (*CurrentOriginalFirstThunk)
		{
			//printf("	Virtual: %08X Raw: %08X\n", *CurrentFirstThunk, VirtualToRaw(*CurrentFirstThunk));
			printf("	IAT: %08X Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk + z * sizeof(void*), *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk));

			PIMAGE_IMPORT_BY_NAME ptrToImportFunc = PIMAGE_IMPORT_BY_NAME(VirtualToAllocated(*CurrentOriginalFirstThunk));
			printf("	Virtual: %08X Raw: %08X %s\n", *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk), ptrToImportFunc->Name);

			if (!strcmp(ptrToImportFunc->Name, funcName))
				return imageImportDescriptor->FirstThunk + z * sizeof(void*);

			CurrentFirstThunk++;
			CurrentOriginalFirstThunk++;
			z++;
		};
		//dump IMAGE_IMPORT_DESCRIPTOR
		imageImportDescriptor++;
	}
	return 0;
}

std::map<DWORD, std::string> PortableExecutable::GetImportTable()
{
	std::map<DWORD, std::string> result;

	PIMAGE_DATA_DIRECTORY importTable = get_directory(DATA_DIRECTORIES::importTable);
	PIMAGE_IMPORT_DESCRIPTOR imageImportDescriptor = PIMAGE_IMPORT_DESCRIPTOR(VirtualToAllocated(importTable->VirtualAddress));

	if ((importTable->Size % sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0)
	{
		printf("(importTable.Size \% sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0\n");
		MessageBoxA(0, "error", 0, 0);
	}

	printf("import table started at: %p size: %08X count: %08X\n", VirtualToAllocated(importTable->VirtualAddress), importTable->Size, importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR));

	for (DWORD i = 0; i < importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR); i++)
	{
		if (imageImportDescriptor->FirstThunk == 0)
		{
			printf("imageImportDescriptor->FirstThunk == 0\n");
			//MessageBoxA(0, "error", 0, 0);
			continue;
		}

		//dump IMAGE_IMPORT_DESCRIPTOR
		printf("Number: %08X NameOfModule %s\n", i, PCHAR(VirtualToAllocated(imageImportDescriptor->Name)));
		printf("FirstThunk		Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk, VirtualToRaw(imageImportDescriptor->FirstThunk));
		//printf("Characteristics		Virtual: %08X Raw: %08X\n", imageImportDescriptor->Characteristics, VirtualToRaw(imageImportDescriptor->Characteristics));
		printf("Name			Virtual: %08X Raw: %08X\n", imageImportDescriptor->Name, VirtualToRaw(imageImportDescriptor->Name));
		printf("OriginalFirstThunk	Virtual: %08X Raw: %08X\n", imageImportDescriptor->OriginalFirstThunk, VirtualToRaw(imageImportDescriptor->OriginalFirstThunk));
		printf("ForwarderChain: %08X\n", imageImportDescriptor->ForwarderChain);
		printf("TimeDateStamp: %08X\n", imageImportDescriptor->TimeDateStamp);

		PUINT32 CurrentFirstThunk = PUINT32(VirtualToAllocated(imageImportDescriptor->FirstThunk)); //сюда загрузчик будет писать текущие адреса функций
		PUINT32 CurrentOriginalFirstThunk = PUINT32(VirtualToAllocated(imageImportDescriptor->OriginalFirstThunk)); //Первое указывает на lookup-таблицу, содержащую имена импортируемых функций
		DWORD z = 0;
		while (*CurrentOriginalFirstThunk)
		{
			//printf("	Virtual: %08X Raw: %08X\n", *CurrentFirstThunk, VirtualToRaw(*CurrentFirstThunk));
			printf("	IAT: %08X Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk + z * sizeof(void*), *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk));

			PIMAGE_IMPORT_BY_NAME ptrToImportFunc = PIMAGE_IMPORT_BY_NAME(VirtualToAllocated(*CurrentOriginalFirstThunk));
			printf("	Virtual: %08X Raw: %08X %s\n", *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk), ptrToImportFunc->Name);

			result.insert(std::make_pair(imageImportDescriptor->FirstThunk + z * 4, std::string(ptrToImportFunc->Name)));

			CurrentFirstThunk++;
			CurrentOriginalFirstThunk++;
			z++;
		};
		//dump IMAGE_IMPORT_DESCRIPTOR
		imageImportDescriptor++;
	}
	return result;
}

template<typename T>
void PortableExecutable::DumpImportTable()
{
	PIMAGE_DATA_DIRECTORY importTable = get_directory(DATA_DIRECTORIES::importTable);
	PIMAGE_IMPORT_DESCRIPTOR imageImportDescriptor = PIMAGE_IMPORT_DESCRIPTOR(VirtualToAllocated(importTable->VirtualAddress));

	if ((importTable->Size % sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0)
	{
		printf("(importTable.Size %% sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0\n");
		MessageBoxA(0, "error", 0, 0);
	}

	printf(
		"import table started at: %p size: %08X count: %08X\n",
		(void*)VirtualToAllocated(importTable->VirtualAddress),
		importTable->Size,
		(DWORD)(importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR))
	);

	for (DWORD i = 0; i < importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR); i++)
	{
		if (imageImportDescriptor->FirstThunk == 0)
		{
			printf("imageImportDescriptor->FirstThunk == 0\n");
			//MessageBoxA(0, "error", 0, 0);
			continue;
		}

		//dump IMAGE_IMPORT_DESCRIPTOR
		printf("Number: %08X NameOfModule %s\n", i, PCHAR(VirtualToAllocated(imageImportDescriptor->Name)));
		printf("FirstThunk		Virtual: %08X Raw: %p\n", imageImportDescriptor->FirstThunk, (void*)VirtualToRaw(imageImportDescriptor->FirstThunk));
		//printf("Characteristics		Virtual: %08X Raw: %08X\n", imageImportDescriptor->Characteristics, VirtualToRaw(imageImportDescriptor->Characteristics));
		printf("Name			Virtual: %08X Raw: %p\n", imageImportDescriptor->Name, (void*)VirtualToRaw(imageImportDescriptor->Name));
		printf("OriginalFirstThunk	Virtual: %08X Raw: %p\n", imageImportDescriptor->OriginalFirstThunk, (void*)VirtualToRaw(imageImportDescriptor->OriginalFirstThunk));
		printf("ForwarderChain: %08X\n", imageImportDescriptor->ForwarderChain);
		printf("TimeDateStamp: %08X\n", imageImportDescriptor->TimeDateStamp);

		T* CurrentFirstThunk = (T*)(VirtualToAllocated(imageImportDescriptor->FirstThunk)); //сюда загрузчик будет писать текущие адреса функций
		T* CurrentOriginalFirstThunk = (T*)(VirtualToAllocated(imageImportDescriptor->OriginalFirstThunk)); //Первое указывает на lookup-таблицу, содержащую имена импортируемых функций
		DWORD z = 0;
		while (*CurrentOriginalFirstThunk)
		{
			//printf("	Virtual: %08X Raw: %08X\n", *CurrentFirstThunk, VirtualToRaw(*CurrentFirstThunk));
			printf("	IAT: %08X Virtual: %08X Raw: %08X\n", DWORD(imageImportDescriptor->FirstThunk + z * sizeof(T)), *CurrentOriginalFirstThunk, (void*)VirtualToRaw(*CurrentOriginalFirstThunk));

			PIMAGE_IMPORT_BY_NAME ptrToImportFunc = PIMAGE_IMPORT_BY_NAME(VirtualToAllocated(*CurrentOriginalFirstThunk));
			printf("	Virtual: %08X Raw: %p %s\n", *CurrentOriginalFirstThunk, (void*)VirtualToRaw(*CurrentOriginalFirstThunk), ptrToImportFunc->Name);

			CurrentFirstThunk++;
			CurrentOriginalFirstThunk++;
			z++;
		};
		//dump IMAGE_IMPORT_DESCRIPTOR
		imageImportDescriptor++;
	}
}

template void PortableExecutable::DumpImportTable<DWORD>();
template void PortableExecutable::DumpImportTable<DWORD64>();

void PortableExecutable::ReadImportTable2()
{
	PIMAGE_DATA_DIRECTORY importTable = get_directory(DATA_DIRECTORIES::importTable);
	PIMAGE_IMPORT_DESCRIPTOR imageImportDescriptor = PIMAGE_IMPORT_DESCRIPTOR(VirtualToAllocated(importTable->VirtualAddress));

	if ((importTable->Size % sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0)
	{
		printf("(importTable.Size \% sizeof(IMAGE_IMPORT_DESCRIPTOR)) != 0\n");
		MessageBoxA(0,"error", 0, 0);
	}

	printf("import table started at: %p size: %08X count: %08X\n", VirtualToAllocated(importTable->VirtualAddress), importTable->Size, importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR));

	for (DWORD i = 0; i < importTable->Size / sizeof(IMAGE_IMPORT_DESCRIPTOR); i++)
	{
		if (imageImportDescriptor->FirstThunk == 0)
		{
			printf("imageImportDescriptor->FirstThunk == 0\n");
			//MessageBoxA(0, "error", 0, 0);
			continue;
		}

		//dump IMAGE_IMPORT_DESCRIPTOR
		printf("Number: %08X NameOfModule %s\n", i, PCHAR(VirtualToAllocated(imageImportDescriptor->Name)));
		printf("FirstThunk		Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk, VirtualToRaw(imageImportDescriptor->FirstThunk));
		//printf("Characteristics		Virtual: %08X Raw: %08X\n", imageImportDescriptor->Characteristics, VirtualToRaw(imageImportDescriptor->Characteristics));
		printf("Name			Virtual: %08X Raw: %08X\n", imageImportDescriptor->Name, VirtualToRaw(imageImportDescriptor->Name));
		printf("OriginalFirstThunk	Virtual: %08X Raw: %08X\n", imageImportDescriptor->OriginalFirstThunk, VirtualToRaw(imageImportDescriptor->OriginalFirstThunk));
		printf("ForwarderChain: %08X\n", imageImportDescriptor->ForwarderChain);
		printf("TimeDateStamp: %08X\n", imageImportDescriptor->TimeDateStamp);

		PUINT64 CurrentFirstThunk = PUINT64(VirtualToAllocated(imageImportDescriptor->FirstThunk)); //сюда загрузчик будет писать текущие адреса функций
		PUINT64 CurrentOriginalFirstThunk = PUINT64(VirtualToAllocated(imageImportDescriptor->OriginalFirstThunk)); //Первое указывает на lookup-таблицу, содержащую имена импортируемых функций
		DWORD z = 0;
		while (*CurrentOriginalFirstThunk)
		{
			//printf("	Virtual: %08X Raw: %08X\n", *CurrentFirstThunk, VirtualToRaw(*CurrentFirstThunk));
			printf("	IAT: %08X Virtual: %08X Raw: %08X\n", imageImportDescriptor->FirstThunk + z * sizeof(void*), *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk));

			PIMAGE_IMPORT_BY_NAME ptrToImportFunc = PIMAGE_IMPORT_BY_NAME(VirtualToAllocated(*CurrentOriginalFirstThunk));
			printf("	Virtual: %08X Raw: %08X %s\n", *CurrentOriginalFirstThunk, VirtualToRaw(*CurrentOriginalFirstThunk), ptrToImportFunc->Name);

			CurrentFirstThunk++;
			CurrentOriginalFirstThunk++;
			z++;
		};
		//dump IMAGE_IMPORT_DESCRIPTOR
		imageImportDescriptor++;
	}
}

bool PortableExecutable::SaveToFile(const std::wstring& file_name)
{
	if (!file_allocation || !file_size)
	{
		lastError = ERROR_INVALID_DATA;
		return false;
	}

	HANDLE hFile = CreateFileW(file_name.c_str(), GENERIC_WRITE,
		0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		lastError = GetLastError();
		return false;
	}

	DWORD written = 0;
	BOOL ok = WriteFile(hFile, file_allocation, file_size, &written, NULL);
	if (!ok || written != file_size)
		lastError = GetLastError();

	CloseHandle(hFile);
	return ok && written == file_size;
}

std::string PortableExecutable::Get_UTF8_PDB_FileName()
{
	if (mode == PEAllocationMode::none)
		return "";
	auto DebugDirectory = GetDirectory<IMAGE_OPTIONAL_HEADER32>(DATA_DIRECTORIES::debug);
	DWORD virtualDebug = DebugDirectory->VirtualAddress;
	DWORD sizeOfDebug = DebugDirectory->Size;
	if (!virtualDebug)
		//debug is not exists
		return "";

	if (!sizeOfDebug)
		//size of debug is zero
		return "";

	if (sizeOfDebug % sizeof(IMAGE_DEBUG_DIRECTORY))
		//size of debug structure is incorrect
		return "";

	DWORD structure_count = sizeOfDebug / sizeof(IMAGE_DEBUG_DIRECTORY);

	PIMAGE_DEBUG_DIRECTORY current_structure;

	if (mode == PEAllocationMode::loadedModule)
		current_structure = PIMAGE_DEBUG_DIRECTORY(file_allocation + virtualDebug);
	else
		current_structure = PIMAGE_DEBUG_DIRECTORY(VirtualToAllocated(virtualDebug));

	for (DWORD i = 0; i < structure_count; i++)
	{
		if (current_structure->Type == 0)
			return "";
		if (current_structure->Type == 2)
		{
			PDB_STRUCTURE* pdb;

			if (mode == PEAllocationMode::loadedModule)
				pdb = (PDB_STRUCTURE*)(file_allocation + current_structure->AddressOfRawData);
			else
				pdb = (PDB_STRUCTURE*)(file_allocation + current_structure->PointerToRawData);

			return std::string(pdb->path_utf8);
		}

		current_structure++;
	}

	return "";
}

std::string PortableExecutable::Get_Short_UTF8_PDB_FileName()
{
	std::string full_name = Get_UTF8_PDB_FileName();
	if (full_name.empty())
		return "";
	const char* pSlash = strrchr(full_name.c_str(), '\\');
	if (!pSlash)
		return "";
	pSlash++;
	return std::string(pSlash);
}
