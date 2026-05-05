#pragma once
#include <Windows.h>
#include <iostream>
#include <map>
#include <vector>
#include <unordered_set>

typedef BYTE* POINTER;
#if _WIN32 || _WIN64
#if _WIN64
typedef UINT64 OFFSET;
#else
typedef UINT32 OFFSET;
#endif
#endif

enum class DATA_DIRECTORIES : DWORD
{
	exportTable,
	importTable,
	resourceTable,
	exceptionTable,
	certificateTable,
	baseRelocationTable,
	debug,
	architecture,
	globalPtr,
	TLSTable,
	loadConfigTable,
	boundImport,
	importAddressTable,
	delayImportDescriptor,
	CLRRuntimeHeader,
	null1,
};

#pragma pack(push, 1)
struct DATA_DIRECTORIES_STRUCTURE
{
	DWORD exportTable;
	DWORD sizeOfExportTable;
	DWORD importTable;
	DWORD sizeOfImportTable;
	DWORD resourceTable;
	DWORD sizeOfResourceTable;
	DWORD exceptionTable;
	DWORD sizeOfExceptionTable;
	DWORD certificateTable;
	DWORD sizeOfCertificateTable;
	DWORD baseRelocationTable;
	DWORD sizeOfBaseRelocationTable;
	DWORD debug;
	DWORD sizeOfDebug;
	DWORD architecture;
	DWORD sizeOfArchitecture;
	DWORD globalPtr;
	DWORD sizeOfGlobalPtr;
	DWORD TLSTable;
	DWORD sizeOfTSLTable;
	DWORD loadConfigTable;
	DWORD sizeOfLoadConfigTable;
	DWORD boundImport;
	DWORD sizeOfBoundImport;
	DWORD importAddressTable;
	DWORD sizeOfImportAddressTable;
	DWORD delayImportDescriptor;
	DWORD sizeOfDelayImportDescriptor;
	DWORD CLRRuntimeHeader;
	DWORD sizeOfCLRRuntimeHeader;
	DWORD null2;
	DWORD null3;
};
struct PDB_STRUCTURE
{
	DWORD	magic;
	UINT64	guid1;
	UINT64	guid2;
	DWORD	age;
	char	path_utf8[1];
};
#pragma pack(pop)

class LightPE
{
public:
	BOOL is_valid_instance = false;
	IMAGE_SECTION_HEADER* sections = nullptr;
	WORD optional_header_magic = 0;
	IMAGE_FILE_HEADER file_header{};
	PBYTE optional_header = nullptr;
	std::wstring file_name;
	std::wstring lastError;
	UINT64 fileSize = 0;
	LightPE(const WCHAR* fileName)
	{
		file_name = std::wstring(fileName);
		if (Parse())
			is_valid_instance = true;
	}
	~LightPE()
	{
		if (optional_header)
			delete[] optional_header;
		if (sections)
			delete[] sections;
		if (codeSection)
			delete[] codeSection;
	}
	std::wstring GetLastErrorAsString()
	{
		//Get the error message ID, if any.
		DWORD errorMessageID = ::GetLastError();
		if (errorMessageID == 0) {
			return std::wstring(); //No error message has been recorded
		}

		LPWSTR messageBuffer = nullptr;

		//Ask Win32 to give us the string version of that message ID.
		//The parameters we pass in, tell Win32 to create the buffer that holds the message for us (because we don't yet know how long the message string will be).
		size_t size = FormatMessageW(
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			errorMessageID,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPWSTR)&messageBuffer,
			0,
			NULL
		);

		//Copy the error message into a std::string.
		std::wstring message(messageBuffer, size);

		//Free the Win32's string's buffer.
		LocalFree(messageBuffer);
		return message;
	}
	BOOL ReadFile3(PVOID buffer, DWORD size, UINT64 pointer)
	{
		HANDLE hFile = CreateFileW(
			file_name.c_str(),
			GENERIC_READ,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			0,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL,
			0
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			lastError = GetLastErrorAsString();
			return false;
		}

		BOOL res = ReadFile2(hFile, buffer, size, pointer);
		CloseHandle(hFile);
		return res;
	}

	BOOL ReadFile2(HANDLE hFile, PVOID buffer, DWORD size, UINT64 pointer)
	{
		//can read?
		UINT64 cBytesCanRead = fileSize - pointer;
		if (size > cBytesCanRead)
		{
			lastError = L"cant read pointer";
			return false;
		}

		LARGE_INTEGER liDistanceToMove;
		liDistanceToMove.QuadPart = pointer;
		LARGE_INTEGER liNewFilePointer;
		liNewFilePointer.QuadPart = 0;

		if (!SetFilePointerEx(hFile, liDistanceToMove, &liNewFilePointer, FILE_BEGIN))
		{
			lastError = GetLastErrorAsString();
			return false;
		}

		DWORD dwNumberOfBytesRead = 0;
		if (!ReadFile(hFile, buffer, size, &dwNumberOfBytesRead, 0))
		{
			lastError = GetLastErrorAsString();
			return false;
		}
		return true;
	}

	PBYTE codeSection = nullptr;
	DWORD sizeOfCodeSection = 0;
	PIMAGE_SECTION_HEADER FindCodeSection()
	{
		IMAGE_OPTIONAL_HEADER32* optional_header32 = (IMAGE_OPTIONAL_HEADER32*)optional_header;
		DWORD addressOfEntryPoint = optional_header32->AddressOfEntryPoint;
		for (DWORD i = 0; i < file_header.NumberOfSections; i++)
		{
			DWORD low = sections[i].VirtualAddress;
			DWORD high = sections[i].VirtualAddress + sections[i].Misc.VirtualSize;
			if (addressOfEntryPoint >= low && addressOfEntryPoint < high)
				return &sections[i];
		}
		return nullptr;
	}

	BOOL AllocateCodeSection()
	{
		PIMAGE_SECTION_HEADER cs = FindCodeSection();
		if (!cs)
		{
			lastError = L"cant find code section";
			return false;
		}
		sizeOfCodeSection = cs->SizeOfRawData;
		codeSection = new BYTE[sizeOfCodeSection];
		memset(codeSection, 0, sizeOfCodeSection);
		return ReadFile3(codeSection, sizeOfCodeSection, cs->PointerToRawData);
	}

private:

	BOOL Parse()
	{
		HANDLE hFile = CreateFileW(
			file_name.c_str(),
			GENERIC_READ,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			0,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL,
			0
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			lastError = GetLastErrorAsString();
			return false;
		}

		class Handle
		{
		public:
			HANDLE handle;
			Handle(HANDLE handle) { this->handle = handle; };
			~Handle() { CloseHandle(handle); };
		};

		Handle d = hFile;

		PULARGE_INTEGER(&fileSize)->LowPart = GetFileSize(hFile, &(PULARGE_INTEGER(&fileSize)->HighPart));
		if (fileSize == 0)
		{
			lastError = L"bad file size";
			return false;
		}

		UINT64 ptr = 0;
		BYTE buffer[0x3E];
		memset(buffer, 0, sizeof(buffer));
		if (!ReadFile2(hFile, buffer, sizeof(buffer), ptr))
		{
			return false;
		}
		WORD MZsign = *(WORD*)buffer;
		if (MZsign != 0x5a4d)
		{
			lastError = L"is not MZ";
			return false;
		}
		ptr += *(WORD*)(buffer + 0x3C);
		memset(buffer, 0, sizeof(buffer));

		if (!ReadFile2(hFile, buffer, sizeof(IMAGE_FILE_HEADER) + 4, ptr))
		{
			return false;
		}
		ptr += sizeof(IMAGE_FILE_HEADER) + 4;

		WORD PEsign = *(WORD*)buffer;
		if (PEsign != 0x4550)
		{
			lastError = L"is not PE";
			return false;
		}
		memcpy(&file_header, buffer + 4, sizeof(file_header));
		optional_header = new BYTE[file_header.SizeOfOptionalHeader];
		memset(optional_header, 0, file_header.SizeOfOptionalHeader);
		if (!ReadFile2(hFile, optional_header, file_header.SizeOfOptionalHeader, ptr))
		{
			return false;
		}
		ptr += file_header.SizeOfOptionalHeader;
		optional_header_magic = *(WORD*)(optional_header);
		sections = new IMAGE_SECTION_HEADER[file_header.NumberOfSections];
		memset(sections, 0, file_header.NumberOfSections * sizeof(IMAGE_SECTION_HEADER));
		if (!ReadFile2(hFile, sections, file_header.NumberOfSections * sizeof(IMAGE_SECTION_HEADER), ptr))
		{
			return false;
		}
		return true;
	}
};

typedef UINT64 PE_QWORD;

enum class PEAllocationMode
{
	loadedModule,
	mappedFile,
	allocatedMemory,
	none,
};

#define GetOptionalHeaderField(p, fieldName, result)\
switch (p->optional_header_magic)\
{\
case IMAGE_NT_OPTIONAL_HDR32_MAGIC:\
{\
	result = &(p->optional_header32->##fieldName);\
	break;\
}\
case IMAGE_NT_OPTIONAL_HDR64_MAGIC:\
{\
	result = &(p->optional_header64->##fieldName);\
	break;\
}\
default:\
	break;\
}

//#include <optional>
//template<typename T32, typename T64>
//std::optional<std::common_type_t<T32, T64>>
//GetOptionalHeaderFieldValue(const PortableExecutable* p,
//	T32 IMAGE_OPTIONAL_HEADER32::* member32,
//	T64 IMAGE_OPTIONAL_HEADER64::* member64)
//{
//	using ResultT = std::common_type_t<T32, T64>;
//	if (!p) return std::nullopt;
//
//	if (p->optional_header_magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC && p->optional_header32) {
//		return static_cast<ResultT>(p->optional_header32->*member32);
//	}
//	if (p->optional_header_magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC && p->optional_header64) {
//		return static_cast<ResultT>(p->optional_header64->*member64);
//	}
//	return std::nullopt;
//}

class PortableExecutable
{
private:
	template<typename T1, typename T2>
	void _GetTLSCallbacks(std::vector<PE_QWORD>* result);
public:
	typedef bool (*ExportFunc_t)(const char* name, DWORD offset, bool isForwarder, void* userdata);
	template<typename T>
	void DumpImportTable();
	void EnumExportFuncs(ExportFunc_t h, void* userdata);
	static void RestoreImportTable(PIMAGE_DATA_DIRECTORY importDir, void* targetBase, void* newBase, const char* name);
	const void* GetProcAddress(const char* name);
	PIMAGE_DATA_DIRECTORY GetDirectoryByEnum(DATA_DIRECTORIES n);
	void* VAToAlloc(DWORD virtualAddress);
	void GetBlocksForHash(std::vector<std::pair<void*, size_t>>& result);
	void GetExportFuncsMap(std::map<std::string, DWORD>& result);
	const void* GetProcessAddress(const char* name);
	PEAllocationMode mode = PEAllocationMode::none;
	bool LoadFileToMemoryRW();
	bool DynamicBaseRelocation(void* allocatedAddress, void* newImageBase);
	void* OptionalHeader = nullptr;
	std::vector<PE_QWORD> GetTLSCallbacks();
	template<typename OPTIONAL_HEADER>
	PIMAGE_DATA_DIRECTORY GetDirectory(DATA_DIRECTORIES n)
	{
		return &(((OPTIONAL_HEADER*)OptionalHeader)->DataDirectory[(DWORD)n]);
	}
	std::map<DWORD, std::string> GetImportTable();
	BOOL LocalBaseRelocation2(DWORD startVA, DWORD endVA, POINTER allocatedAddress, POINTER newImageBase, BOOL n);
	bool LocalBaseRelocationNew(DWORD startVA, DWORD endVA, void* allocatedAddress, void* newImageBase, bool useRange);
	DWORD lastError = 0;
	POINTER file_allocation = nullptr;
	IMAGE_SECTION_HEADER* sections = nullptr;
	DWORD file_size = 0;
	WORD optional_header_magic = 0;
	bool IsWin32()
	{
		return optional_header_magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC;
	}
	bool IsDLL()
	{
		return file_header->Characteristics & IMAGE_FILE_DLL;
	}
	PIMAGE_FILE_HEADER file_header = nullptr;
	PIMAGE_OPTIONAL_HEADER32 optional_header32 = nullptr;
	PIMAGE_OPTIONAL_HEADER64 optional_header64 = nullptr;
	PIMAGE_DATA_DIRECTORY get_directory(DATA_DIRECTORIES number);
	DWORD GetRVAOffsetToIATEntry(const char* moduleName, const char* funcName);
	std::wstring file_name;
	void ReadImportTable2();
	OFFSET VirtualToRaw(OFFSET virtualAddress);
	POINTER RawToVirtual(OFFSET rawlAddress);
	PIMAGE_SECTION_HEADER FindTextSection()
	{
		for (WORD i = 0; i < file_header->NumberOfSections; i++)
		{
			if (!strcmp(".text", (CHAR*)(sections[i].Name)))
				return &sections[i];
		}
		return nullptr;
	}
	PIMAGE_SECTION_HEADER FindCodeSection()
	{
		DWORD addressOfEntryPoint = optional_header32->AddressOfEntryPoint;
		for (DWORD i = 0; i < file_header->NumberOfSections; i++)
		{
			DWORD low = sections[i].VirtualAddress;
			DWORD high = sections[i].VirtualAddress + sections[i].Misc.VirtualSize;
			if (addressOfEntryPoint >= low && addressOfEntryPoint < high)
				return &sections[i];
		}
		return nullptr;
	}
	PIMAGE_SECTION_HEADER FindCodeSectionNew()
	{
		for (WORD i = 0; i < file_header->NumberOfSections; i++)
		{
			switch (optional_header_magic)
			{
			case IMAGE_NT_OPTIONAL_HDR32_MAGIC:
			{
				if (optional_header32->BaseOfCode == sections[i].VirtualAddress)
					return &sections[i];
				break;
			}
			case IMAGE_NT_OPTIONAL_HDR64_MAGIC:
			{
				if (optional_header64->BaseOfCode == sections[i].VirtualAddress)
					return &sections[i];
				break;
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
		return nullptr;
	}
	BOOL Parse();
	bool LoadFileToMemory(bool onlyRead);
	PortableExecutable(const std::wstring& path, bool onlyRead = true);
	PortableExecutable(HMODULE moduleHandle);
	//tricky relocation for raw file data (32 bit)
	BOOL BaseRelocation(POINTER allocatedAddress, POINTER newImageBase);
	BOOL LocalBaseRelocation(DWORD startVA, DWORD endVA, POINTER allocatedAddress, POINTER newImageBase);
	bool Reallocation(DWORD newSize);
	PIMAGE_SECTION_HEADER FindSectionByName(const char* name);
	PIMAGE_SECTION_HEADER AddSection(const char* name, DWORD characteristics, DWORD rawSize);
	bool SaveToFile(const std::wstring& fileName);
	POINTER VirtualToAllocated(OFFSET virtualAddress);
	~PortableExecutable();

	std::string Get_UTF8_PDB_FileName();
	std::string Get_Short_UTF8_PDB_FileName();
};




