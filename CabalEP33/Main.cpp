#include "Base.h"
#include "Game/Game.h"
#include "PacketManager/PacketManager.h"
#include "GameVersion/GameVersion.h"
#include "Basic/Basic.h"
#include "Discord/Discord.h"
#include "DLLSec/DLLSec.h"
#include "Screen/Screen.h"
#include "WndProc/WndProc.h"
#include "Proc/Proc.h"
#include "GameCustom/MacroBM3/BM3Macro.h"
#include "GameCustom/BattleMode/Battlemode.h"
#include <iostream>
#include <windows.h>
#include <string>

extern "C" __declspec(dllexport) void Episode33()
{
    std::cout << "Exported function called!" << std::endl;
}


#include <windows.h>
#include <iostream>
#include <string>
#include <thread>

typedef void* (*FREEMEMORY_FUNC)();
typedef void (*DISCORDCALL_FUNC)();

HMODULE hFMU = nullptr;
HMODULE hDiscord = nullptr;

FREEMEMORY_FUNC freememory = nullptr;
//DISCORDCALL_FUNC discordcall = nullptr;

void MostrarError(const char* modulo, DWORD codigo) {
    char buffer[256];
    sprintf_s(buffer, "[%s] Error %lu", modulo, codigo);
    MessageBoxA(nullptr, buffer, "DLL Loader", MB_ICONERROR);
}

void CargarFMU() {
    hFMU = LoadLibraryA("fmu.dll");
    if (!hFMU) {
        MostrarError("fmu.dll", GetLastError());
        return;
    }

    freememory = (FREEMEMORY_FUNC)GetProcAddress(hFMU, "freememory");
    if (!freememory) {
        MostrarError("GetProcAddress(fmu.dll)", GetLastError());
        return;
    }

    std::cout << "[libvorbisn] fmu.dll cargada correctamente." << std::endl;
    freememory();
}

/*void CargarDiscord() {
    hDiscord = LoadLibraryA("discordgame.dll");
    if (!hDiscord) {
        MostrarError("discordgame.dll", GetLastError());
        return;
    }

    discordcall = (DISCORDCALL_FUNC)GetProcAddress(hDiscord, "discordcall");
    if (!discordcall) {
        MostrarError("GetProcAddress(discordgame.dll)", GetLastError());
        return;
    }

    std::cout << "[libvorbisn] discordgame.dll cargada correctamente." << std::endl;
    discordcall();
}*/

void InicializarDependencias() {
    CargarFMU();
 //   CargarDiscord();
}

// ✅ Crear hilo para evitar el loader lock
DWORD WINAPI InicializacionThread(LPVOID) {
    InicializarDependencias();
    return 0;
}





void InitAll()
{
  
    g_Procedures->SetHooks();
    g_pBM3Macro->Init(); // BM3 Auto Skill
    WindowProc::InitHooks(); // R-shaped light adjustment subdivision  F9
    Game::MemoryChecks::InitMemoryChanges(); 
    DirectX::InitHooks(); 
    GameVersion::SetHooks(); // Change Version XOR
    PacketManager::SetHooks(); 
    Basic::SetHooks(); 
    DLLSec::SetHooks(); 
    Screen::InitHooks(); 
    BattleMode::SetHooks(); // BM3 Skip Animation

}

#ifdef DEV_MODE
void allocConsole()
{
    AllocConsole();

    freopen("CONIN$", "r", stdin);
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stderr);

    std::wcout.clear();
    std::cout.clear();
    std::wcerr.clear();
    std::cerr.clear();
    std::wcin.clear();
    std::cin.clear();
}
#endif

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
#ifdef DEV_MODE
        allocConsole();
#endif
        InitAll();
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, InicializacionThread, nullptr, 0, nullptr);
        break;
    case DLL_PROCESS_DETACH:
        if (hFMU) FreeLibrary(hFMU);
        if (hDiscord) FreeLibrary(hDiscord);
        break;
    }
    return TRUE;
}


