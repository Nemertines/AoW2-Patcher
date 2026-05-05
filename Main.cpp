#include <Windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstring>
#include <Shlwapi.h>
#pragma comment(lib, "Shlwapi.lib")

#include "CommonHeader.h"
#include "ShadowShiftErrors.h"
#include "PortableExecutable.h"
#include "CodeWriter.h"

// Per-build base name. All target file names are derived from it:
//   <base>.exe         - the game executable the patcher writes
//   <base>Compat.exe   - secondary write target (kept for backward compat)
//   <base>_origin.exe  - clean copy used as input for re-patching
#ifdef SM
constexpr const wchar_t* kGameBase = L"AoWSM";
#else
constexpr const wchar_t* kGameBase = L"AoW2";
#endif

static std::wstring g_basePath;

void PrintMenu()
{
    printf("\n=== AoWPatcher ===\n");
    printf("  1 - Patch exe\n");
    printf("  0 - Exit\n");
    printf("> ");
}

// Copy patch-function bytes out of the named section in our own exe and emit
// them through `cw`. Functions are placed into named sections via
// `#pragma code_seg` in ExtendShadowShift.cpp / VisionPenalty.cpp so we can
// pull their compiled bytes out by section name.
static bool GetFunctionFromSection(CodeWriter& cw, const char* sectionName, DWORD& pointerToAllocFunc)
{
    wchar_t selfPath[MAX_PATH];
    if (!GetModuleFileNameW(NULL, selfPath, MAX_PATH))
    {
        printf("GetModuleFileNameW failed: %lu\n", GetLastError());
        return false;
    }

    PortableExecutable selfExe(selfPath, true);  // mappedFile mode
    if (selfExe.mode == PEAllocationMode::none)
    {
        printf("self-exe load failed: %ls (lastError=%lu)\n", selfPath, selfExe.lastError);
        return false;
    }
    auto* sec = selfExe.FindSectionByName(sectionName);
    if (!sec)
    {
        printf("section %s not found in %ls\n", sectionName, selfPath);
        return false;
    }
    pointerToAllocFunc = cw.Mark();
    cw.Bytes(selfExe.file_allocation + sec->PointerToRawData, sec->Misc.VirtualSize);
    return true;
}

// If <base>_origin.exe doesn't exist yet, seed it from the first available
// candidate in `seedSources`.
static bool SeedOriginIfMissing(const std::wstring& origPath,
                                std::initializer_list<const wchar_t*> seedSources)
{
    if (PathFileExistsW(origPath.c_str()))
        return true;

    const wchar_t* src = nullptr;
    for (const wchar_t* candidate : seedSources)
    {
        if (PathFileExistsW(candidate)) { src = candidate; break; }
    }
    if (!src)
    {
        printf("No source EXE to seed %ls at %ls\n", origPath.c_str(), g_basePath.c_str());
        return false;
    }
    if (!CopyFileW(src, origPath.c_str(), FALSE))
    {
        printf("Failed to copy %ls -> %ls (err=%lu)\n", src, origPath.c_str(), GetLastError());
        return false;
    }
    printf("Seeded %ls from %ls\n", origPath.c_str(), src);
    return true;
}

static void PatchGame()
{
    // === Build paths from a single base ===
    const std::wstring base = g_basePath + kGameBase;
    const std::wstring exePath    = base + L".exe";
    const std::wstring compatPath = base + L"Compat.exe";
    const std::wstring origPath   = base + L"_origin.exe";

    // === Make sure we have a clean *_origin.exe to patch from ===
    if (!SeedOriginIfMissing(origPath, { compatPath.c_str(), exePath.c_str() }))
        return;
    if (!PathFileExistsW(origPath.c_str()))
    {
        printf("Origin EXE missing after seed: %ls\n", origPath.c_str());
        return;
    }

    // === Load origin and add the empty `aow_ex` payload section ===
    PortableExecutable pe(origPath.c_str(), false);
    auto cs    = pe.FindCodeSectionNew();
    auto new_s = pe.AddSection("aow_ex", cs->Characteristics, 0x400);
    CodeWriter cw(pe, new_s);

    // === Build-specific patches ===
#ifdef SM
    // ----- ExtendShadowShift patch (handles teleport between map levels) -----
    DWORD extendShadowShiftPtr;
    if (!GetFunctionFromSection(cw, ".ExSS", extendShadowShiftPtr))
        return;

    DWORD trampoline = cw.Mark();
    cw.PatchJmp(0x00512FEE, trampoline);

    cw.U8(0x53) //save ebx
        .Bytes({ 0x8B, 0xD8, 0x8D, 0x54, 0x24,
            0x24, //fix because push ebx
            0x8B, 0xC3, 0x8B, 0x08, 0xFF, 0x91, 0x34, 0x01, 0x00, 0x00 })
        .U8(0x58)  //pop eax (can use eax)
        .U8(0x60)  //pushad
        .U8(0x50)  //push eax
        .Bytes({ 0x8d, 0x44, 0x24, 0x44 })
        .U8(0x50)  //push eax
        .Call32(extendShadowShiftPtr)
        .Bytes({ 0x83, 0xC4, 8 })
        .U8(0x61)              //popad
        .Jmp32(0x513015);

    // ----- IsShadowShiftAllowed gate + Delphi AnsiString error table -----
    DWORD shadowShiftErrorHandler;
    if (!GetFunctionFromSection(cw, ".sseh", shadowShiftErrorHandler))
        return;

    // Strings emitted as Delphi/Borland AnsiString literals — engine assigns
    // them via @System@@LStrLAsg which dereferences [ptr-8]/[ptr-4] for
    // RefCount/Length. RefCount = -1 marks a constant literal so RTL never
    // inc/dec or frees it.
    //   [ptr-8] : Int32  RefCount = -1
    //   [ptr-4] : Int32  Length (excluding NUL)
    //   [ptr+0] : chars + '\0'
    DWORD stringVAs[(size_t)ShadowShiftError::Count];
    for (size_t i = 0; i < (size_t)ShadowShiftError::Count; ++i)
    {
        const char* s = kShadowShiftErrorTexts[i];
        DWORD len = (DWORD)strlen(s);
        cw.U32(0xFFFFFFFF);              // RefCount = -1 (literal marker)
        cw.U32(len);                     // Length (no NUL)
        stringVAs[i] = cw.Mark();        // pointer points at first char
        cw.Bytes(s, len + 1);            // chars + '\0'
    }
    DWORD errorTableVA = cw.Mark();
    for (DWORD va : stringVAs) cw.U32(va);

    trampoline = cw.Mark();
    cw.PatchJmp(0x00512D19, trampoline);

    cw.U8(0x68).U32(errorTableVA)            // push errorTableVA  (arg2)
        .U8(0x60)                             // pushad             (arg1 = REGISTERS)
        .Call32(shadowShiftErrorHandler)
        .Bytes({ 0x84, 0xC0 })                // test al, al
        .U8(0x61)                             // popad (ZF preserved)
        .Bytes({ 0x8D, 0x64, 0x24, 0x04 })    // lea esp, [esp+4] (clean arg2 without touching flags)
        .Jcc32(0x84, 0x00512D42)
        .Jmp32(0x00512D49);
    //00512D1F if underground error
    //00512D2C if any error (error text must be in [ebp - 1c])

#else
    // ----- AoW2: night-vision exploration patch -----
    DWORD hook1 = cw.Mark();
    cw.Bytes({ 0xC6, 0x44, 0x24, 0x04, 0x00 })
        .Bytes({ 0x80, 0x7C, 0x20, 0x2E, 0x00 })
        .Jcc32(0x84, 0x005A6105)
        .Jmp32(0x005A61C5);
    cw.PatchJmp(0x005A6100, hook1);

    // ----- SetVisionPenalty patch (army, &vision, BYTE* table, uint32_t count) -----
    // Function does its own modulo via `div [ebp+14h]`, so emit logic doesn't
    // care about size. Table values must fit in a byte (so 0..255 of penalty).
    constexpr uint8_t penaltyTable[] = { 1,1,1,  0,0,0,  0,0,0,  0,0,0,  1,1,1,  2,2,2 };
    constexpr uint32_t penaltyN = sizeof(penaltyTable) / sizeof(penaltyTable[0]);
    static_assert(penaltyN > 0, "penaltyTable must be non-empty (div by zero otherwise)");

    DWORD penaltyTableVA = cw.Mark();
    for (uint8_t v : penaltyTable) cw.U8(v);

    DWORD hook2;
    if (!GetFunctionFromSection(cw, ".vphook", hook2))
        return;

    // Trampoline for site 0x004D5ADD: cdecl call with 4 args.
    //   pushad; mov eax,esp (=&saved_edi);
    //   push count; push tablePtr; push eax (&vision); push ebp (army);
    //   call SetVisionPenalty; add esp,16; popad;
    //   <5 saved bytes>; jmp back+5
    constexpr DWORD visionHookSrc = 0x004D5ADD;
    BYTE saved[5];
    cw.ReadAt(visionHookSrc, saved, 5);  // read BEFORE we patch the site

    DWORD visionTrampoline = cw.Mark();
    cw.U8(0x60)                              // pushad      ; saves edi at [esp+0]
        .Bytes({ 0x89, 0xE0 })                 // mov eax, esp ; eax = &saved_edi
        .U8(0x68).U32(penaltyN)                // push imm32   ; arg4 = count
        .U8(0x68).U32(penaltyTableVA)          // push imm32   ; arg3 = tablePtr
        .U8(0x50)                              // push eax    ; arg2 = &vision
        .U8(0x55)                              // push ebp    ; arg1 = army
        .Call32(hook2)                         // call SetVisionPenalty
        .Bytes({ 0x83, 0xC4, 0x10 })           // add esp, 16
        .U8(0x61)                              // popad       ; restores (modified) edi
        .Bytes(saved, 5)                       // <-- original 5 bytes (NB: must not be a relative jmp/call)
        .Jmp32(visionHookSrc + 5);             // jmp back to original+5

    cw.PatchJmp(visionHookSrc, visionTrampoline);
#endif

    // === Save patched binary to both names ===
    if (!pe.SaveToFile(compatPath.c_str()))
        printf("save %ls failed: %lu\n", compatPath.c_str(), pe.lastError);
    if (!pe.SaveToFile(exePath.c_str()))
        printf("save %ls failed: %lu\n", exePath.c_str(), pe.lastError);
}

int wmain(int argc, wchar_t* argv[])
{
    if (argc < 2)
    {
        printf("Usage: AoWPatcher.exe <path-to-game-folder>\n");
        printf("Example: AoWPatcher.exe \"C:\\Games\\Age of Wonders - Shadow Magic\"\n");
        return 1;
    }

    g_basePath = argv[1];
    if (!g_basePath.empty() && g_basePath.back() != L'\\' && g_basePath.back() != L'/')
        g_basePath += L'\\';

    if (!PathIsDirectoryW(g_basePath.c_str()))
    {
        printf("Not a directory: %ls\n", g_basePath.c_str());
        return 1;
    }
    printf("Install dir: %ls\n", g_basePath.c_str());

    bool running = true;
    while (running)
    {
        PrintMenu();
        int choice = 0;
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1: PatchGame(); break;
        case 0: running = false; break;
        default: printf("Unknown command.\n"); break;
        }
    }
    return 0;
}
