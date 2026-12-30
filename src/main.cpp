#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdio>
#include <emmintrin.h>
#include <memory>
#include <mutex>
#include <processthreadsapi.h>
#include <synchapi.h>
#include <thread>
#include <chrono>
#include <winnt.h>
#include <winscard.h>
#include "gui.hpp"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include "kiero.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include "mem.hpp"
#include "guistring.hpp"
#include "state.hpp"
#include "offset.hpp"
#include "patch.hpp"
#include "polyhook2/PE/IatHook.hpp"
#include "polyhook2/Detour/x64Detour.hpp"
#include "config/config.hpp"
#include <cstdint>
#include <cstdlib>
#include "d3dx9math.h"
#include <bcrypt.h>
#include <wintrust.h>
#include <Softpub.h>
#include <timeapi.h>
#include "main.hpp"
#include "thread.hpp"
#include "camera/fov.hpp"
#include "util.hpp"
#include "pfn.hpp"
#include "autologin.hpp"
#include "log.hpp"
#include "misc/autoclick.hpp"
#include "fpslimit.hpp"
#include "camera/freecam.hpp"
#include "camera/cameraaccel.hpp"

using Present = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
using ResizeBuffers = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);
using WNDPROC = LRESULT(STDMETHODCALLTYPE*)(HWND, UINT, WPARAM, LPARAM);

using SystemSettingClose = std::uintptr_t(__fastcall*)(std::uintptr_t);
SystemSettingClose SSC = nullptr;
std::uint64_t SSCArgs = 0u;

using CameraZoomHook = void(STDMETHODCALLTYPE*)();
CameraZoomHook CZH = nullptr;
std::uint64_t hookcam = 0ull;

using CameraOnMountHook = void(STDMETHODCALLTYPE*)();
CameraOnMountHook CMH = nullptr;
std::uint64_t onmount = 0ull;

using UIInput = void(__fastcall*)(uint64_t, char);
UIInput UII = nullptr;

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
// HMODULE ourModule = nullptr;
Present oPresent = nullptr;
ResizeBuffers oResizeBuffers = nullptr;
HWND window = nullptr;
WNDPROC oWndProc = nullptr;
ID3D11Device* pDevice = nullptr;
ID3D11DeviceContext* pContext = nullptr;
ID3D11RenderTargetView* mainRenderTargetView = nullptr;

bool initRelease = false;
bool KeyPress = false;

std::unique_ptr<PLH::x64Detour> g_cam_detour;
std::unique_ptr<PLH::x64Detour> g_cam_mount_detour;

std::once_flag InitSwapChain;

void* hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_SET_INFORMATION, false, GetCurrentProcessId());
// https://github.com/ocornut/imgui/issues/4356
// f3 0f 11 8f ?? ?? ?? ?? 44 89 b7
// Example: https://github.com/stevemk14ebr/PolyHook_2_0/issues/160

// Namespace
float ZoomPreviousValue = 600.0F;
std::uint64_t ZoomOffset1 = 0u; // BF8 //Scrollable Zoom
std::uint64_t ZoomOffset2 = 0u; // C24 //Current Zoom
std::uint64_t ZoomOffset3 = 0u; // 108 //Mount Off Zoom but unknown tbh
std::uint64_t ZoomMountOffStatic = 0ull;

std::uint64_t addresshook = 0ull;
std::uint64_t addresshook2 = 0ull;
std::uint64_t CutsceneArgAddress = 0ull; //*(uint64_t*)(mem::moduleBase + 0x122DD20);
std::uint32_t CutsceneArgOffset = 0u; // uint64_t var2 = *(uint64_t*)(CutsceneArgAddress + 0x160);

// to remove
// "dragonnest_x64.exe"+01229DE8
using MonsterCall = void(__fastcall*)(std::uint64_t a1);
MonsterCall MCCache = nullptr;

void FuncHT() {
	// inline asm is reverse, quick check on CE
	// xorps %xmm0, %xmm1  => xorps xmm1, xmm0
	// m is memory operand
	// https://stackoverflow.com/questions/68726410/double-colon-operator-in-c-assembly
	// https://gcc.gnu.org/onlinedocs/gcc/extensions-to-the-c-language-family/how-to-use-inline-assembly-language-in-c-code.html
	// https://stackoverflow.com/questions/30697959/square-brackets-in-inline-assembly
	// %0 = first variable in output or input then the next variable will be %1
	// "=m" (var) == %0, "r" (var) == %1 and so on

	// Reminder that movss only works on xmm so if you want to move a value use general purpose registers
	// Ex. "movss %[testasm], %%xmm3 \n\t"
	//   "movss %%xmm3, (%%rdi)  \n\t"
	// () dereference for MSVC NASM its []

	// Clobber do pop and push registers so you dont need to do
	// Ex. "mov %%rdi, %[addressbytesasm]"
	//	   "mov %[addressbytesasm], %%rdi \n\t" // last part of asm
	// SO: https://stackoverflow.com/questions/69453851/why-we-need-clobbered-registers-list-in-inline-assembly

	asm goto
		("movss %[ZoomValueAsm], %%xmm3 \n\t" // move inputted float to xmm3
		"comiss %[ZoomPreviousValueAsm], %%xmm3 \n\t" // compare if xmm3 is similar to previous zoom float
		"je %l[jmpend] \n\t"
		"movss %%xmm3, %[ZoomPreviousValueAsm] \n\t" // copy xmm3 to zoom previous value for comparison later
	    "add %[ZoomOffset1Asm], %%rdi \n\t" // rdi address + offset1 = zoom address to be dereference to float
		"movss %%xmm3, (%%rdi)  \n\t" // xmm3 value is modified by CamZoom which goes to rdi dereference
		"sub %[ZoomOffset1Asm], %%rdi \n\t" // revert rdi original address
		"add %[ZoomOffset2Asm], %%rdi \n\t" // rdi address + offset2 = zoom address to be dereference to float
		"movss %%xmm3, (%%rdi) \n\t" // xmm3 value is modified by CamZoom which goes to rdi dereference
		// "xor %%rdi, %%rdi \n\t" // revert rdi to be used in new rdi ; actually this might not needed
		"mov %[ZoomMountOffStatic], %%rdi \n\t" // move static address to rdi
		"mov (%%rdi), %%rdi \n\t" // dereference rdi to move at rdi
		"add %[ZoomOffset3Asm], %%rdi \n\t" // add rdi + offset3 = zoom address for zoom mount
		"movss %%xmm3, (%%rdi) \n\t" // xmm3 value is modified by CamZoom which goes to rdi dereference
	::
	[ZoomOffset1Asm] "m" (ZoomOffset1),
	[ZoomOffset2Asm] "m" (ZoomOffset2),
	[ZoomOffset3Asm] "m" (ZoomOffset3),
	[ZoomValueAsm] "m" (ST::CamZoom),
	[ZoomPreviousValueAsm] "m" (ZoomPreviousValue),
	[ZoomMountOffStatic] "m" (ZoomMountOffStatic)
	: "rdi" : jmpend);
jmpend:
	return PLH::FnCast(hookcam, CZH)();
}

void FuncHT2() {
    asm volatile(
        "movss %[ZoomValueAsm], %%xmm6  \n\t"
        "movq %%rbx, %%rax \n\t"
        "movq %%rcx, %%rdx \n\t"
        "addq %[ZoomOffset1Asm], %%rax \n\t"
        "addq %[ZoomOffset2Asm], %%rdx \n\t"
        "movss %%xmm6, (%%rax) \n\t"
        "movss %%xmm6, (%%rdx) \n\t"
        ::
       	[ZoomOffset1Asm] "m" (ZoomOffset1),
        [ZoomOffset2Asm] "m" (ZoomOffset2),
        [ZoomValueAsm] "m" (ST::CamZoom)
    );
    return PLH::FnCast(onmount, CMH)();
}

uint64_t CalCutOffset = 0ull;

void CutsceneDetour() {
	if (ST::SkipCutscene && CutsceneArgAddress != 0ull && CutsceneArgOffset != 0ull) {
		asm("mov %%rsi, %[address2] \n\t"
		:: [address2] "m" (addresshook2));
		// Need to check first because Calderock TP cutscene crashes
		const std::uintptr_t pCutscene = mem::FindAddress(CutsceneArgAddress, { CutsceneArgOffset, 0x0 });
		if (pCutscene != 0ull && addresshook2 != 0ull) {
			std::uintptr_t pEsc = addresshook2 + 0xE6C;
			*std::bit_cast<uint16_t*>(pEsc) = 257; // 01 00 -> 01 01
			PFN::fnc2(pCutscene, 10, 5, 0, 0, 0, 0);
		} else {
			// Calderock Cutscene boat like
			const std::uintptr_t pCalCutOffset = *std::bit_cast<std::uintptr_t*>(CalCutOffset);
			if (pCalCutOffset != 0ull) {
				const std::uintptr_t tevar = PFN::CalCut(pCalCutOffset, "CommonTask");
				if (tevar != 0ull) {
					PFN::CalCut2(tevar);
				}
			}
		}
	}
	return PLH::FnCast(PFN::CutCamULL, PFN::CutCam)();
}
std::unique_ptr<PLH::x64Detour> CutsceneDetourPLH;

void InitVar() {
    // char buffer[100];
    // sprintf(buffer, "Function address: %p", CutsceneDetour);

    // MessageBoxA(NULL, buffer, "Address", MB_OK);
	if (ADRS::Data[PtrType::CamZoomScrollOffset] != nullptr) {
		ZoomOffset1 = *std::bit_cast<uint32_t*>(std::bit_cast<uintptr_t>(ADRS::Data[PtrType::CamZoomScrollOffset]) + 4);
	}
	if (ADRS::Data[PtrType::CamZoomCurrentOffset] != nullptr) {
		ZoomOffset2 = *std::bit_cast<uint32_t*>(std::bit_cast<uintptr_t>(ADRS::Data[PtrType::CamZoomCurrentOffset]) + 4);
	}
	if (ADRS::Data[PtrType::CamZoomMountOffOffset] != nullptr) {
		ZoomOffset3 = *std::bit_cast<uint32_t*>(std::bit_cast<uintptr_t>(ADRS::Data[PtrType::CamZoomMountOffOffset]) + 4);
	}
	if (ADRS::Data[PtrType::CamZoomMountOffStatic] != nullptr) {
		ZoomMountOffStatic = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::CamZoomMountOffStatic], 3);
	}
	if (ADRS::Data[PtrType::CutsceneDetourNCall] != nullptr) {
		CutsceneDetourPLH = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CutsceneLoaderEnd]), std::bit_cast<uint64_t>(&CutsceneDetour), &PFN::CutCamULL);
		CutsceneDetourPLH->hook();
	}
	if (ADRS::Data[PtrType::CutsceneCall] != nullptr) {
		PFN::fnc2 = std::bit_cast<PFN::idkfunc2>(ADRS::Data[PtrType::CutsceneCall]);
	}
	if (ADRS::Data[PtrType::CutsceneCalCut] != nullptr) {
		PFN::CalCut = std::bit_cast<PFN::CalderockCut>(ADRS::Data[PtrType::CutsceneCalCut]);
	}
	if (ADRS::Data[PtrType::CutsceneCalCut2] != nullptr) {
		PFN::CalCut2 = std::bit_cast<PFN::CalderockCut2>(ADRS::Data[PtrType::CutsceneCalCut2]);
	}
	if (ADRS::Data[PtrType::CalCutStaticOffset] != nullptr) {
		CalCutOffset = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::CalCutStaticOffset], 3);
	}
	if (ADRS::Data[PtrType::CutsceneArg1] != nullptr) {
		CutsceneArgAddress = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::CutsceneArg1], 3);
	}
	if (ADRS::Data[PtrType::CutsceneArg1Offset] != nullptr) {
		CutsceneArgOffset = *std::bit_cast<uint32_t*>(std::bit_cast<uintptr_t>(ADRS::Data[PtrType::CutsceneArg1Offset]) + 3);
	}
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;
	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(pDevice, pContext);

	if (ADRS::Data[PtrType::CamZoomHook] != nullptr) {
		g_cam_detour = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CamZoomHook]), std::bit_cast<uint64_t>(&FuncHT), &hookcam);
		g_cam_detour->hook();
	}
	if (ADRS::Data[PtrType::SystemSettingsCall] != nullptr) {
		SSC = std::bit_cast<SystemSettingClose>(ADRS::Data[PtrType::SystemSettingsCall]);
	}
	if (ADRS::Data[PtrType::SystemSettingsArgs] != nullptr) {
		SSCArgs = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::SystemSettingsArgs], 3);
	}
	if (ADRS::Data[PtrType::UITextInput] != nullptr) {
	    UII = std::bit_cast<UIInput>(ADRS::Data[PtrType::UITextInput]);
	}
	if (ADRS::Data[PtrType::MonsterCall] != nullptr) {
		MCCache = std::bit_cast<MonsterCall>(ADRS::Data[PtrType::MonsterCall]);
	}
	if (ADRS::Data[PtrType::ChangeCamera] != nullptr) {
	    PFN::XchgCam = std::bit_cast<PFN::ChangeCam>(ADRS::Data[PtrType::ChangeCamera]);
	}
	if (ADRS::Data[PtrType::CamZoomOnMount] != nullptr) {
    	g_cam_mount_detour = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CamZoomOnMount]), std::bit_cast<uint64_t>(&FuncHT2), &onmount);
    	g_cam_mount_detour->hook();
	}
	freecam::Initialize();
	freecam::Hook();
	CamAccel::hook();
}
bool myKeys[256] = { false };

bool KeyState(int key) {
    return myKeys[key];
}

LRESULT WndProc(const HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (ST::Show) {
		const HWND cap = GetCapture();
		const LRESULT r = ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
		if (GetCapture() != cap && !ImGui::GetIO().WantCaptureMouse) {
			if (cap) { SetCapture(cap); } else { ReleaseCapture(); }
		}
		if (r) { return true; }
	}

	switch (uMsg) {
	    case WM_KEYDOWN:
			myKeys[wParam] = true;
            if (unlikely(wParam == 187)) {
                if (KeyState(189)) {
                    ST::Show = !ST::Show;
                    conf::SaveConfig();
                }
            }
            break;
        case WM_KEYUP:
            myKeys[wParam] = false;
            break;
	}
	// HandleHotkeys();

	return CallWindowProcW(oWndProc, hWnd, uMsg, wParam, lParam);
}

inline bool PresentInit(IDXGISwapChain* pSwapChain) {
	if (FAILED(pSwapChain->GetDevice(__uuidof(pDevice), std::bit_cast<void**>(&pDevice)))) { return false; }
	pDevice->GetImmediateContext(&pContext);
	pContext->OMGetRenderTargets(1, &mainRenderTargetView, nullptr);
	DXGI_SWAP_CHAIN_DESC sd;
	pSwapChain->GetDesc(&sd);
	window = sd.OutputWindow;
	if (!mainRenderTargetView) {
		ID3D11Texture2D* pBackBuffer = nullptr;
		if (FAILED(pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), std::bit_cast<LPVOID*>(&pBackBuffer)))) { return false; }
		pDevice->CreateRenderTargetView(pBackBuffer, nullptr, &mainRenderTargetView);
		pContext->OMSetRenderTargets(1, &mainRenderTargetView, nullptr);
		pBackBuffer->Release();
		oWndProc = std::bit_cast<WNDPROC>(SetWindowLongPtrA(window, GWLP_WNDPROC, std::bit_cast<LONG_PTR>(&WndProc)));
		InitVar();
	}

	return true;
}
[[noreturn]] DWORD CloseDLL(LPVOID lpReserved) {
	while(!initRelease) { util::HighResSleep(0.1); }
	util::HighResSleep(5000);
	FreeLibraryAndExitThread(static_cast<HMODULE>(lpReserved), 0);
}

bool ReleaseHooks() {
	kiero::shutdown();
	pDevice->Release();
	pDevice = nullptr;
	pContext->Release();
	pContext = nullptr;
	mainRenderTargetView->Release();
	mainRenderTargetView = nullptr;
	oResizeBuffers = nullptr;
	oPresent = nullptr;
	oWndProc = std::bit_cast<WNDPROC>(SetWindowLongPtrA(window, GWLP_WNDPROC, std::bit_cast<LONG_PTR>(oWndProc)));
	return true;
}

void AddressValid() {

	// Camera
	ImGui::Text(GuiStr::CamShakeCheck, (ADRS::Data[PtrType::CamShake] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CamZoom1, (ADRS::Data[PtrType::CamZoomScrollOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CamZoom2, (ADRS::Data[PtrType::CamZoomCurrentOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CamZoom3, (ADRS::Data[PtrType::CamZoomMountOffOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CamZoom4, (ADRS::Data[PtrType::CamZoomMountOffStatic] ? GuiStr::FoundStr : GuiStr::NotFoundStr));

	// Shader
	ImGui::Text(GuiStr::GrayDeadCheck, (ADRS::Data[PtrType::GrayDead] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::OutlineCheck, (ADRS::Data[PtrType::Outline] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::WeaponTrailCheck, (ADRS::Data[PtrType::WeaponTrail] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::PostProcessCheck, (ADRS::Data[PtrType::PostProcess] ? GuiStr::FoundStr : GuiStr::NotFoundStr));

	// UI
	ImGui::Text(GuiStr::HitComboCheck, (ADRS::Data[PtrType::HitCombo] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::TotalDamageCheck, (ADRS::Data[PtrType::TotalDamage] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::ChatPickItemCheck, (ADRS::Data[PtrType::ChatPickItem] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::GuideStarCheck, (ADRS::Data[PtrType::GuideStar] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::EquipLockCheck, (ADRS::Data[PtrType::EquipLock] ? GuiStr::FoundStr : GuiStr::NotFoundStr));

	// Misc
	ImGui::Text(GuiStr::BandiThreadCheck, (ADRS::Data[PtrType::BandiThread] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam1Check, (ADRS::Data[PtrType::CutsceneCall] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam2Check, (ADRS::Data[PtrType::CutsceneEscOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam3Check, (ADRS::Data[PtrType::CutsceneDetourNCall] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam4Check, (ADRS::Data[PtrType::CutsceneArg1] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam5Check, (ADRS::Data[PtrType::CutsceneArg1Offset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam6Check, (ADRS::Data[PtrType::CutsceneCalCut] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam7Check, (ADRS::Data[PtrType::CutsceneCalCut2] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam8Check, (ADRS::Data[PtrType::CutsceneArg1Offset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam9Check, (ADRS::Data[PtrType::CalCutStaticOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::CutsceneCam10Check, (ADRS::Data[PtrType::CutsceneLoaderEnd] ? GuiStr::FoundStr : GuiStr::NotFoundStr));

	ImGui::Text(GuiStr::ClickableCheck, (ADRS::Data[PtrType::ClickableCall] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::Map1Check, (ADRS::Data[PtrType::MapIdAddress] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::Map2Check, (ADRS::Data[PtrType::MapIdOffset] ? GuiStr::FoundStr : GuiStr::NotFoundStr));
	ImGui::Text(GuiStr::LoadingEndCheck, (ADRS::Data[PtrType::LoadingEnd] ? GuiStr::FoundStr : GuiStr::NotFoundStr));

	// if (ImGui::Button(GuiStr::Unload, ImVec2(80,20))) {
	// 	CreateThread(nullptr, 0, CloseDLL, ourModule, 0, nullptr);
	// 	// std::thread(CloseDLL, ourModule).detach();
	// 	ThreadLoop = false;
	// 	conf::SaveConfig();
	// 	initRelease = ReleaseHooks();
	// }
}

void Tab() {
	static constexpr float FloatX = 50.0F;
	static constexpr float FloatY = 30.0F;

	if (ImGui::Button(GuiStr::Camera, ImVec2(FloatX, FloatY))) { ST::tab = 1; }
	ImGui::SameLine();
	if (ImGui::Button(GuiStr::Shader, ImVec2(FloatX, FloatY))) { ST::tab = 2; }
	ImGui::SameLine();
	if (ImGui::Button(GuiStr::UI, ImVec2(FloatX, FloatY))) { ST::tab = 3; }
	ImGui::SameLine();
	if (ImGui::Button(GuiStr::Misc, ImVec2(FloatX, FloatY))) { ST::tab = 4; }
	ImGui::SameLine();
	if (ImGui::Button(GuiStr::Debug, ImVec2(FloatX, FloatY))) { ST::tab = 5; }
	ImGui::SameLine();
	if (ImGui::Button(GuiStr::About, ImVec2(FloatX, FloatY))) { ST::tab = 6; }
}
// using ID = void(__fastcall*)(__int64, char);
// ID id = (ID)0x7FF789EEDCD0;
// std::uint64_t addvar = 0x53C7F720;
// char buf[80] = {0};
// std::array<char, 80> buf = {};
// std::array<char, 20> passbuff = {};
// float speed = 0.5f;
// uint64_t speedcb = 0ull;
// std::unique_ptr<PLH::x64Detour> speeddetour;
// __attribute((naked))
// void fas() {
//     asm volatile(
//         "movss %[id], %%xmm6 \n\t"
//         "jmp *%[jmpcb] \n\t"
//     ::
//     [id] "m" (speed),
//     [jmpcb] "m" (speedcb)
//     : "memory"
//     );
// }
void Camera() {

	ImGui::PushItemWidth(75);
	ImGui::AlignTextToFramePadding();
	ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CameraZoomVal));
	ImGui::SameLine();
	ImGui::DragFloat(GuiStr::Title, &ST::CamZoom, 0.2f, 0.0f, 0.0f, GuiStr::FPS);
	ImGui::PopItemWidth();
	if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) && ST::Tooltips) { ImGui::SetTooltip(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CamZoomToolTips)); }

	if (ImGui::Checkbox(GuiStr::CameraShake, &ST::CamShake)) { pch::patch.at(MN::CamShakePatch)(); }
	if (ImGui::Checkbox(GuiStr::CameraAnimation, &ST::CamAnim)) { pch::patch.at(MN::CamAnimPatch)(); }
	if (ImGui::Checkbox(GuiStr::CamNPC, &ST::CamNPC)) { pch::patch.at(MN::NPCCameraPatch)(); }
	if (ImGui::Checkbox(GuiStr::CameraFOVEn, &ST::CamFOV)) { goto settings; }
	if (ST::CamFOV) {
		ImGui::AlignTextToFramePadding();
		ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::GuiFOV));
		ImGui::SameLine();
		if (ImGui::SliderFloat(GuiStr::DummyStr, &ST::FOV, ST::FOVmin, ST::FOVmax, GuiStr::FPS)) {
			ST::FOV = std::clamp(ST::FOV, ST::FOVmin, ST::FOVmax);
		settings:
			if (ADRS::Data[PtrType::SystemSettingsCall] != nullptr && ADRS::Data[PtrType::SystemSettingsArgs] != nullptr) {
				if (mem::RWPtr(std::bit_cast<uintptr_t*>(SSCArgs))) {
					std::uint64_t dp_SSCArgs = *std::bit_cast<std::uint64_t*>(SSCArgs);
					if (mem::RWPtr(std::bit_cast<uintptr_t*>(dp_SSCArgs))) {
						SSC(dp_SSCArgs);
					}
				}
			}
		}
		pch::patch.at(MN::CamFOVParticleCullPatch)();
	}
	freecam::Camera();
	CamAccel::camera();
	// ImGui::Text("%.10f", static_cast<double>(speed));
	// ImGui::SliderFloat("test speed", &speed, -0.f, 0.5f, "%.10F");
	// if (ImGui::Button("+0.01"))
 //        speed = std::min(speed + 0.0001f, 0.5f);
	// if (ImGui::InputText("User", buf.data(), sizeof(buf))) {
	//     // id(addvar, *buf.data());
	// }
	// if (ImGui::InputText("Pass", buf.data(), sizeof(buf))) {
	//     // id(addvar, *buf.data());
	// }
	// for(auto i = 0; i != login::mNumPadKey.size(); i++) {
	//     if (login::mNumPadKey[i] != 0ull) {
	// 		ImGui::Text("%c", *((uint8_t*)(login::mNumPadKey[i]) + 0x10));
	// 	}
	// }
	// for(auto i = 0; i != login::mNumPad.size(); i++) {
	// 	ImGui::Text("%p", login::mNumPad[i]);
	// }
	// ImGui::Separator();
	// for(auto i = 0; i != login::mNumPad.size(); i++) {
	// 	if (login::mNumPad[i] != 0ull) {
	// 	    ImGui::Text("%p", (uint8_t*)(login::mNumPad[i]) + 17);
	// 	}
	// }
}

void Shader() {

	if (ImGui::Checkbox(GuiStr::GrayDead, &ST::GrayDead)) { pch::patch.at(MN::GrayDeadPatch)(); }
	if (ImGui::Checkbox(GuiStr::Outline, &ST::Outline)) { pch::patch.at(MN::OutlinePatch)(); }
	if (ImGui::Checkbox(GuiStr::WeaponTrail, &ST::WeaponTrail)) { pch::patch.at(MN::WeaponTrailPatch)(); }
	if (ImGui::Checkbox(GuiStr::PostProcess, &ST::PostProcess)) { pch::patch.at(MN::PostProcessPatch)(); }
}

void UI() {

	if (ImGui::Checkbox(GuiStr::HitCombo, &ST::HitCombo)) { pch::patch.at(MN::HitComboPatch)(); }
	if (ImGui::Checkbox(GuiStr::TotalDamage, &ST::TotalDamage)) { pch::patch.at(MN::TotalDamagePatch)(); }
	if (ImGui::Checkbox(GuiStr::ChatPickItem, &ST::ChatPickItem)) { pch::patch.at(MN::ChatPickItemPatch)(); }
	if (ImGui::Checkbox(GuiStr::GuideStar, &ST::GuideStar)) { pch::patch.at(MN::GuideStarPatch)(); }
	if (ImGui::Checkbox(GuiStr::EquipLock, &ST::EquipLock)) { pch::patch.at(MN::EquipLockPatch)(); }
}


void GamePriority(void* process, uint8_t value) {
	if (value == 1) {
		SetPriorityClass(process, 0x00000020);
	} else if (value == 2) {
		SetPriorityClass(process, 0x00000080);
	} else if (value == 3) {
		SetPriorityClass(process, 0x00000100);
	}
}

void Misc() {

	ImGui::Checkbox(GuiStr::FPSEnable, &ST::FPSMeter);
	if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) && ST::Tooltips) { ImGui::SetTooltip(GuiStr::StringFormat, static_cast<const char*>(GuiStr::FPSMeterToolTips)); }

	if (ST::FPSMeter) {
		ImGui::PushItemWidth(144);
		ImGui::AlignTextToFramePadding();
		ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::AreaX));
		ImGui::SameLine();
		ImGui::DragFloat(GuiStr::AreaXDummy, &ST::FPSX, 0.005f, 0.0F, 0.9740F);
		ImGui::SameLine();
		ImGui::AlignTextToFramePadding();
		ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::AreaY));
		ImGui::SameLine();
		ImGui::DragFloat(GuiStr::AreaYDummy, &ST::FPSY, 0.005f, 0.0F, 0.9670F);
		ImGui::PopItemWidth();
	}
	ImGui::Checkbox(GuiStr::ToolTips, &ST::Tooltips);
	ImGui::Checkbox(GuiStr::WindowGhosting, &ST::WindowGhosting);
	if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) && ST::Tooltips) { ImGui::SetTooltip(GuiStr::StringFormat, static_cast<const char*>(GuiStr::WindowGhostToolTips)); }

	ImGui::Checkbox(GuiStr::SetGameThread, &ST::SetThread);
	ImGui::PushID(GuiStr::SetPrioID);
	ImGui::PushItemWidth(144);
	if (ImGui::BeginCombo(GuiStr::SetGamePrio, ST::ComboPrev.c_str(), 0)) {
		if (ImGui::Selectable(GuiStr::PrioNormal)) {
			ST::ComboPrev = static_cast<std::string>(GuiStr::PrioNormal);
			GamePriority(hProcess, 1);
		}
		if (ImGui::Selectable(GuiStr::PrioHigh)) {
			ST::ComboPrev = static_cast<std::string>(GuiStr::PrioHigh);
			GamePriority(hProcess, 2);
		}
		if (ImGui::Selectable(GuiStr::PrioRealtime)) {
			ST::ComboPrev = static_cast<std::string>(GuiStr::PrioRealtime);
			GamePriority(hProcess, 3);
		}
		ImGui::EndCombo();
	}
	ImGui::PopItemWidth();
	ImGui::PopID();
	if (ImGui::Checkbox(GuiStr::BandiThread, &ST::BandiThread)) { pch::patch.at(MN::BandiThreadPatch)(); }
	ImGui::Checkbox(GuiStr::SkipCutscene, &ST::SkipCutscene);
	ImGui::Checkbox(GuiStr::FPSLimit, &ST::FPSLimiter);
	if (ST::FPSLimiter) {
		ImGui::SliderInt(GuiStr::CurrFPS, &ST::TargetFPS, ST::FPSLimitmin, ST::FPSLimitmax);
	}
	ImGui::Checkbox(GuiStr::EFMStone, &ST::EFMStone);
	ImGui::Checkbox(GuiStr::BypassPak, &ST::BypassPak);
	if (ImGui::Checkbox(GuiStr::PlayerAttachCash, &ST::PlayerAttachCash)) { pch::patch.at(MN::PlayerAttachCashPatch)(); }

}

void About() {
	ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CTB));
	ImGui::SameLine();
	ImGui::TextLink(GuiStr::GitHub);
}

// https://github.com/ocornut/imgui/issues/3518 gui rework
void MainGUI() {

	static constexpr auto flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoNav;
	dnqol::gui globals(GuiStr::Title, nullptr, flags);

	Tab();
	ImGui::Separator();
	if (ST::tab == 1) { Camera(); }
	if (ST::tab == 2) { Shader(); }
	if (ST::tab == 3) { UI(); }
	if (ST::tab == 4) { Misc(); }
	if (ST::tab == 5) { AddressValid(); }
	if (ST::tab == 6) { About(); }
	ImGui::Separator();
}


// const char* email = "example@gmail.com";
// const char* pass = "XD";
// auto var = strlen(email);
float raw_fps = 16.0f;
HRESULT Hook::hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {

	std::call_once(InitSwapChain, [&](){
		PresentInit(pSwapChain);
		fpslimit::InitHighResSleep();

		// std::reverse_copy(email, email + var + 1, buf.begin());
		// std::copy(pass, pass + strlen(pass) + 1, passbuff.begin());
	});
	// for timing stuff on camera
	raw_fps = 1.0f / ImGui::GetIO().DeltaTime;

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	if (ST::FPSLimiter) { fpslimit::FrameLimit(); }

	if (ST::FPSMeter) {

		float volatile dummy = 0.0F;
		static constexpr auto flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar;
		ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * ST::FPSX, ImGui::GetIO().DisplaySize.y * ST::FPSY), ImGuiCond_None, ImVec2(dummy,dummy));
		dnqol::gui FPSGUI(GuiStr::FPSGUI, nullptr, flags);
		ImGui::Text(GuiStr::FPS, static_cast<double>(ImGui::GetIO().Framerate));
		//TODO
		//DisplaySize.x * windowpos.x = 0.0 - 1.0f ??
		//DisplaySize.y * windowpos.y = 0.0 - 1.0f ??
	}
	if(ST::Show) { MainGUI(); }

	ImGui::Render();
	if (pContext != nullptr) { pContext->OMSetRenderTargets(1, &mainRenderTargetView, nullptr); }
	if (initRelease) { return 0; }
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	if (kiero::getRenderType() != kiero::RenderType::Vulkan) {
	    SyncInterval = 0;
	    Flags = DXGI_PRESENT_ALLOW_TEARING;
	}
	return oPresent(pSwapChain, SyncInterval, Flags);
}

HRESULT hkResizeBuffers(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags) {
	if (mainRenderTargetView != nullptr) {
		mainRenderTargetView->Release();
		mainRenderTargetView = nullptr;
	}
	const HRESULT res = oResizeBuffers(pSwapChain, BufferCount, Width, Height, NewFormat, SwapChainFlags);
	ID3D11Texture2D* pBuffer = nullptr;
	pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), std::bit_cast<void**>(&pBuffer));
	if (pBuffer != nullptr) {
		pDevice->CreateRenderTargetView(pBuffer, nullptr, &mainRenderTargetView);
		pBuffer->Release();
		pBuffer = nullptr;
	}
	return res;
}

void Hook::InitOnThread() {
	while(ThreadLoop) {
	    util::HighResSleep(1000);
		if (ST::SetThread) {
			Threading::SetThrdRtlPrio();
		}
		// if (MCCache != nullptr) {
  //   		if(mem::KeyState(VK_F1)) {
  //     		    uint64_t var = *(uint64_t*)0x7FF642C19DE8;
  //    			MCCache(var);
  //   		}
		// }
	}
}
// using TestFn2 = void(__fastcall*)(uint64_t, int, uint64_t, uint64_t, int);
// TestFn2 fc2 = nullptr; // 40 53 55 56 57 41 56 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 45 0f b6 f0 48 8d b9
// using TestFn3 = void(__fastcall*)(uint64_t, int, uint64_t, uint64_t, int);
// TestFn3 fc3 = nullptr;
void Hook::MainThread() {
	mem::modulesz = mem::GetModuleSize(std::bit_cast<HMODULE>(mem::moduleBase));
	static const OFS OFS;
	SaveByte::SVFunc();
	conf::GetConfig();
	conf::GenerateConfig();
	bool init_hook = false;
	while(!init_hook) {
	    util::HighResSleep(16);
		if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success ||
		    kiero::init(kiero::RenderType::Vulkan) == kiero::Status::Success) {

    		kiero::bind(8, std::bit_cast<void**>(&oPresent), std::bit_cast<void*>(&Hook::hkPresent));
    		kiero::bind(13, std::bit_cast<void**>(&oResizeBuffers), std::bit_cast<void*>(&hkResizeBuffers));
    		init_hook = true;
		}
	}

	if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioNormal) == 0) {
		GamePriority(hProcess, 1);
	} else if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioHigh) == 0) {
		GamePriority(hProcess, 2);
	} else if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioRealtime) == 0) {
		GamePriority(hProcess, 3);
	}
	if (ST::WindowGhosting) { DisableProcessWindowsGhosting(); }
	FOV::Hook();
	autoclick::Hook();
	// speeddetour = std::make_unique<PLH::x64Detour>((uint64_t)0x7FF6DF30F693, (uint64_t)fas, &speedcb);
	// speeddetour->hook();
	// while(ThreadLoop) {
	//     util::HighResSleep(33);
	// 	_mm_pause();
	// 	if (mem::KeyState2(0x52) && ST::FreeCam == false) {
	// 	    ST::FreeCam = true;
	// 	    freecam::ChangeCamera();
	// 	    util::HighResSleep(1000);
	// 	}

	// 	if (mem::KeyState2(0x54) && ST::FreeCam == true) {
 //            ST::FreeCam = false;
	// 	    freecam::ChangeCamera();
	// 	    util::HighResSleep(1000);
	// 	}
	// }
	// for GGDN pserver testing
	// void* dual = nullptr;
	// const char* var = "79 14 49 8b ce ff 15";
	// mem::PatternScan(var, dual);
	// if (var != nullptr) {
	//     mem::Patch(dual, (const void*)"\xEB", 1);
	// }

	// login::hook();
	// // std::string xd = "x@gmail.com";
	// // std::string s = "x@";
	// // std::ranges::reverse(xd);
	// // std::ranges::reverse(s);

	// // while (true) {
 // //        if (login::mID != 0ull && login::Login) {
 // //            for (char c : xd) {
 // //                UII(login::mID, c);
 // //            }
 // //            break;
 // //        }
 // //    }
	// // while (true) {
 // //        if (login::mPass != 0ull && login::Login) {
 // //            for (char c : s) {
 // //                UII(login::mPass, c);
 // //            }
 // //            break;
 // //        }
 // //    }
 //    fc2 = (TestFn2)ADRS::LoginCallBack;
	// fc3 = (TestFn3)ADRS::NumPadConnect;
	// while (true) {
 //    	if (mem::KeyState(VK_F1)) {
 //         Sleep(1000);
 //            uint64_t login = *(uint64_t*)(login::mOK + 0x230);

 //            fc2(login, 0x101, 1, login::mOK, 0x00000202);
 //            // login::pLogin->unHook();
 //            // break;
 //    	}
 //    	if (mem::KeyState(VK_F2)) {
 //            Sleep(1000);
 //            uint64_t numenter = *(uint64_t*)(login::mNumpadEnter + 0x230);
 //            // wrong ID Button
 //            fc3(numenter, 0x101, 1, login::mNumpadEnter, 0x202);
 //    	}
 //    }
	// fc3(numpadenter + (0x230), 0x101, 1, numpadenter,0x00000202);

}
