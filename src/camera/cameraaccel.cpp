#include "cameraaccel.hpp"
#include "../offset.hpp"
#include "../mem.hpp"
#include "../state.hpp"
#include "imgui.h"
#include "../guistring.hpp"

#include "polyhook2/Detour/x64Detour.hpp"
#include <cstdint>
#include <memory>

namespace CamAccel {
    std::unique_ptr<PLH::x64Detour> g_cam;
    uint64_t cb_cam = 0ull;
    void detour() {
        asm volatile(
            "movss %%xmm2, %%xmm11 \n\t"
            "mulss %[bump], %%xmm11   \n\t"
        ::
        [bump] "m" (ST::CamAccel)
        : "memory"
        );
        return std::bit_cast<void(*)()>(cb_cam)();
    }

    void camera() {
       	ImGui::PushItemWidth(180);
    	ImGui::AlignTextToFramePadding();
    	ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CamAccel));
    	ImGui::SameLine();
        ImGui::SliderFloat(GuiStr::CamAccelDummy, &ST::CamAccel, ST::CamAccelMin, ST::CamAccelMax, GuiStr::FPS);
    	ImGui::PopItemWidth();
    }
    
    void hook() {
        if (ADRS::Data[PtrType::CamAccel] != nullptr) {
            g_cam = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::CamAccel]), std::bit_cast<uint64_t>(&detour), &cb_cam);
            g_cam->hook();
        }
    }
    
}