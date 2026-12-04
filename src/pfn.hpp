#ifndef DNQOL_PFN_HPP
#define DNQOL_PFN_HPP

#include <cstdint>
#include <d3d11.h>

namespace PFN {

using Present = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
using ResizeBuffers = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
using WNDPROC = LRESULT(STDMETHODCALLTYPE*)(HWND, UINT, WPARAM, LPARAM);

using HookCut = void(STDMETHODCALLTYPE*)();

using CutsceneCam = void(*)();
inline CutsceneCam CutCam = nullptr;
inline uint64_t CutCamULL = 0ull;

using idkfunc2 = __int64(__fastcall*)(uintptr_t a1, uint32_t a2, char a3, uintptr_t a4, uintptr_t a5, uint32_t a6, uint8_t a7);
inline idkfunc2 fnc2 = nullptr;

using clickablebtn = __int64(__fastcall*)(uint32_t a1, uint16_t a2, uintptr_t a3, uint32_t a4);
inline clickablebtn cbtn = nullptr;

using SystemSettingClose = uintptr_t(__fastcall*)(uintptr_t a1);
inline SystemSettingClose SSC = nullptr;
inline uint64_t SSCArgs = 0u;

using CalderockCut = uintptr_t(__fastcall*)(uintptr_t a1, const char* a2);
inline CalderockCut CalCut = nullptr;

using CalderockCut2 = void(__fastcall*)(uintptr_t a1);
inline CalderockCut2 CalCut2 = nullptr;

using CameraZoomHook = void(STDMETHODCALLTYPE*)();
inline CameraZoomHook CZH = nullptr;
inline uint64_t hookcam = 0ull;

// a1 = Camera Address
// a2 = always true havent tried false
using ChangeCam = void(__fastcall*)(uint64_t* a1, bool a2);
inline ChangeCam XchgCam = nullptr;

}

#endif
