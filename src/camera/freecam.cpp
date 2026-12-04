#include "freecam.hpp"
#include "../pfn.hpp"
#include "../mem.hpp"
#include "../guistring.hpp"
#include "../state.hpp"
#include "../offset.hpp"
#include "imgui.h"
#include "polyhook2/Detour/x64Detour.hpp"
#include "../util.hpp"

#include <bit>
#include <cstring>

// much easier would be:
// 40 57 48 83 EC ?? 48 C7 44 24 ?? ?? ?? ?? ?? 48 89 5C 24 ?? 48 89 74 24 ?? 48 8B F9 E8 ?? ?? ?? ?? 90 48 8D 9F ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 89 03 33 F6 66 89 73 ?? 40 88 73 ?? 48 89 73 ?? 48 89 73 ?? 48 89 73 ?? 48 8D 4B ?? 33 D2 41 B8 ?? ?? ?? ?? E8 ?? ?? ?? ?? 33 C0 48 89 83 ?? ?? ?? ?? 48 89 83 ?? ?? ?? ?? 48 89 83 ?? ?? ?? ?? 48 8D 8B ?? ?? ?? ?? 33 D2 41 B8 ?? ?? ?? ?? E8 ?? ?? ?? ?? 8D 56 ?? 48 8B CB E8 ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 89 07 48 8D 05 ?? ?? ?? ?? 48 89 03 C7 87
// hook and get rax
// just + 8 and copy xmm0 (16 bytes)
// pros? easier
// cons? I think I need a counter per in and out of stages/villages
//
// To add when free cam is enabled
// [ ] disable gray screen
// [x] auto hide UI
// [ ] force camera to be free cam?
// [x] fix water? // copy 141 bytes to free camera, to get address, camera address + 0x40
namespace freecam {
    // saving unless its needed
    // 48 89 bb ?? ?? ?? ?? 48 8b d5
    // detour for rdi then get rdi
    // rdi + c58 check if valid
    //

    std::unique_ptr<PLH::x64Detour> pID;
    std::unique_ptr<PLH::x64Detour> pID2;
    uint64_t cbID = 0ull;
    uint64_t cbID2 = 0ull;
    // possible bug here is that the game might not change address?
    uint64_t rdic58 = 0ull;
    uint64_t rdic48 = 0ull;

    uint64_t pUI = 0ull;

    __attribute__((naked))
    void AsmRAX() {
        asm volatile(
            "mov %%rax, %[id]   \n\t"
            "jmp *%[jmpcb] \n\t"
        ::
        [id] "m" (rdic58),
        [jmpcb] "m" (cbID)
        : "memory"
        );
    }
    __attribute__((naked))
    void AsmRAX2() {
        asm volatile(
            "mov %%rax, %[id]   \n\t"
            "jmp *%[jmpcb] \n\t"
        ::
        [id] "m" (rdic48),
        [jmpcb] "m" (cbID2)
        : "memory"
        );
    }
    void Initialize() {
        if (ADRS::Data[PtrType::GameUI] != nullptr) {
    		pUI = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::GameUI], 3);
    	}
    }

    void Hook() {
        if (ADRS::Data[PtrType::CameraFree] != nullptr) {
            pID = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CameraFree]), std::bit_cast<uint64_t>(&AsmRAX), &cbID);
      		pID->hook();
        }
        if (ADRS::Data[PtrType::CameraPlayer] != nullptr) {
            pID2 = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CameraPlayer]), std::bit_cast<uint64_t>(&AsmRAX2), &cbID2);
      		pID2->hook();
        }
    }
    void ChangeCamera() {
        util::HighResSleep(33);
        if (ST::FreeCam) {
            if (ADRS::Data[PtrType::CameraFree] != nullptr) {
                if (rdic58 != 0ull) {
                    if (rdic48 != 0ull) {
                        const uint64_t playercaminfo = rdic48 + 64;
                        const uint64_t freecaminfo = rdic58 + 64;
                        memcpy(std::bit_cast<void*>(freecaminfo), std::bit_cast<const void*>(playercaminfo), 128);
                    }
               	    const uint64_t pfreecam = std::bit_cast<const uint64_t>(__builtin_alloca(16));
                    *std::bit_cast<uint64_t*>(pfreecam) = *std::bit_cast<uint64_t*>(rdic58 + 8);
                    *std::bit_cast<uint64_t*>(pfreecam + 8) = *std::bit_cast<uint64_t*>(rdic58 + 16);

                    PFN::XchgCam(&*std::bit_cast<uint64_t*>(pfreecam), true);
                    if (ADRS::Data[PtrType::GameUI] != nullptr && pUI != 0ull) {
                        *std::bit_cast<uint8_t*>(pUI) = 0;
                    }
                }
            }
        } else {
            if (ADRS::Data[PtrType::CameraPlayer] != nullptr) {
                if (rdic48 != 0ull) {
               	    const uint64_t pfreecam2 = std::bit_cast<const uint64_t>(__builtin_alloca(16));
                    *std::bit_cast<uint64_t*>(pfreecam2) = *std::bit_cast<uint64_t*>(rdic48 + 8);
                    *std::bit_cast<uint64_t*>(pfreecam2 + 8) = *std::bit_cast<uint64_t*>(rdic48 + 16);

                    PFN::XchgCam(&*std::bit_cast<uint64_t*>(pfreecam2), true);
                    if (ADRS::Data[PtrType::GameUI] != nullptr && pUI != 0ull) {
                        *std::bit_cast<uint8_t*>(pUI) = 1;
                    }
                }
            }
        }
    }

    void Camera() {
        // todo check crash
        // breakpoint the following
        // freecam memory creation and ChangeCamera function
        if (ImGui::Checkbox(GuiStr::FreeCamera, &ST::FreeCam)) {
            ChangeCamera();
        }
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) && ST::Tooltips) { ImGui::SetTooltip(GuiStr::StringFormat, static_cast<const char*>(GuiStr::FreeCamToolTips)); }

    }

}
