#include <windows.h>
#include <iostream>

void WriteToMemory(DWORD_PTR address, const char* bytes, size_t size)
{
    DWORD_PTR baseAddress = (DWORD_PTR)GetModuleHandle(NULL);
    if (baseAddress == 0)
    {
        return;
    }
    DWORD_PTR patchAddress = baseAddress + address;
    DWORD oldProtect;
    if (!VirtualProtect((LPVOID)patchAddress, size, PAGE_EXECUTE_READWRITE, &oldProtect))
    {
        return;
    }
    memcpy((LPVOID)patchAddress, bytes, size);
    VirtualProtect((LPVOID)patchAddress, size, oldProtect, &oldProtect);
}


BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        const char patch1_bytes[] = { (char)0x04 };
        WriteToMemory(0x73D7F3, patch1_bytes, sizeof(patch1_bytes));
        const char patch2_bytes[] = { (char)0x10 };
        WriteToMemory(0x73DA10, patch2_bytes, sizeof(patch2_bytes));
        const char patch3_bytes[] = { (char)0x08 };
        WriteToMemory(0x73DAEA, patch3_bytes, sizeof(patch3_bytes));
        const char patch4_bytes[] = { (char)0x08 };
        WriteToMemory(0x73DB5B, patch4_bytes, sizeof(patch4_bytes));
    }
    return TRUE;
}