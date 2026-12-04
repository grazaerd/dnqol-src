#ifndef MAIN_HPP
#define MAIN_HPP

#include <minwindef.h>
#include <d3d11.h>

namespace Hook {
    void MainThread();
    void InitOnThread();
    HRESULT hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
    bool ReleaseHooks();
}

inline HMODULE ourModule = nullptr;
inline bool ThreadLoop = true;

#endif 