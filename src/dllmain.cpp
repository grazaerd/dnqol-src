#include <libloaderapi.h>
#include <minwindef.h>
#include <thread>

#include "config/config.hpp"
#include "proxy.hpp"
#include "main.hpp"
#include "kiero.h"

BOOL DllMain(HMODULE hMod, DWORD dwReason, [[maybe_unused]] LPVOID lpReserved) {
	switch (dwReason) {
		case DLL_PROCESS_ATTACH:
		    // Sleep(10000);
			ourModule = hMod;
			DisableThreadLibraryCalls(hMod);
			Proxy_Attach();
			std::thread(Hook::MainThread).detach();
			std::thread(Hook::InitOnThread).detach();
			break;
		case DLL_PROCESS_DETACH:
			kiero::shutdown();
			Proxy_Detach();
			break;
	}
	return TRUE;
}