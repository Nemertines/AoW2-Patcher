#pragma once
#include <Windows.h>
#include <initializer_list>
#include "PortableExecutable.h"

class CodeWriter
{
public:
	CodeWriter(PortableExecutable& pe, PIMAGE_SECTION_HEADER section)
		: m_pe(pe), m_imageBase(GetImageBase(pe))
	{
		m_cursor = m_imageBase + section->VirtualAddress;
	}

	DWORD VA() const   { return m_cursor; }
	DWORD Mark() const { return m_cursor; }
	void  SetVA(DWORD va) { m_cursor = va; }

	CodeWriter& Bytes(std::initializer_list<BYTE> b)
	{
		for (BYTE v : b) Write(&v, 1);
		return *this;
	}
	CodeWriter& Bytes(const void* data, size_t n) { Write(data, n); return *this; }

	void ReadAt(DWORD srcVA, void* dst, size_t n) const
	{
		const BYTE* src = m_pe.VirtualToAllocated(srcVA - m_imageBase);
		memcpy(dst, src, n);
	}
	CodeWriter& U8 (BYTE  v) { Write(&v, 1); return *this; }
	CodeWriter& U16(WORD  v) { Write(&v, 2); return *this; }
	CodeWriter& U32(DWORD v) { Write(&v, 4); return *this; }

	CodeWriter& Jmp32 (DWORD targetVA)             { U8(0xE9);            U32(Rel32(targetVA)); return *this; }
	CodeWriter& Call32(DWORD targetVA)             { U8(0xE8);            U32(Rel32(targetVA)); return *this; }
	CodeWriter& Jcc32 (BYTE op2, DWORD targetVA)   { U8(0x0F); U8(op2);   U32(Rel32(targetVA)); return *this; }
	CodeWriter& JmpShort(DWORD targetVA)           { U8(0xEB);            U8 (Rel8 (targetVA)); return *this; }
	CodeWriter& JccShort(BYTE op, DWORD targetVA)  { U8(op);              U8 (Rel8 (targetVA)); return *this; }

	void PatchJmp(DWORD srcVA, DWORD targetVA)
	{
		DWORD saved = m_cursor;
		m_cursor = srcVA;
		Jmp32(targetVA);
		m_cursor = saved;
	}
	void PatchBytes(DWORD srcVA, std::initializer_list<BYTE> b)
	{
		DWORD saved = m_cursor;
		m_cursor = srcVA;
		Bytes(b);
		m_cursor = saved;
	}

private:
	static DWORD GetImageBase(PortableExecutable& pe)
	{
		switch (pe.optional_header_magic)
		{
		case IMAGE_NT_OPTIONAL_HDR32_MAGIC: return pe.optional_header32->ImageBase;
		case IMAGE_NT_OPTIONAL_HDR64_MAGIC: return (DWORD)pe.optional_header64->ImageBase;
		default: return 0;
		}
	}

	// disp computed AFTER opcode emission — m_cursor already points past opcode bytes,
	// so disp = target - (m_cursor + sizeof(disp))
	DWORD Rel32(DWORD targetVA) const { return DWORD(INT32(targetVA) - INT32(m_cursor + 4)); }
	BYTE  Rel8 (DWORD targetVA) const { return BYTE (INT32(targetVA) - INT32(m_cursor + 1)); }

	void Write(const void* data, size_t n)
	{
		BYTE* dst = m_pe.VirtualToAllocated(m_cursor - m_imageBase);
		memcpy(dst, data, n);
		m_cursor += (DWORD)n;
	}

	PortableExecutable& m_pe;
	DWORD m_imageBase;
	DWORD m_cursor;
};
