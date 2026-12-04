#include "camera.hpp"
#include "imgui.h"
#include "../guistring.hpp"
#include "../offset.hpp"
#include "../patch.hpp"
#include "../pfn.hpp"

void Camera::Gui() {
    
    static constexpr float Width = 75.0f;
	ImGui::PushItemWidth(Width);
	
	ImGui::AlignTextToFramePadding();
	
	ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CameraZoomVal));
	ImGui::SameLine();
	ImGui::InputFloat(GuiStr::Title, &ST::CamZoom, 0, 0, GuiStr::FPS, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_CharsNoBlank);
	
	ImGui::PopItemWidth();
	
	if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) && ST::Tooltips) { 
	    ImGui::SetTooltip(GuiStr::StringFormat, static_cast<const char*>(GuiStr::CamZoomToolTips)); 
	}

	if (ImGui::Checkbox(GuiStr::CameraShake, &ST::CamShake)) { pch::patch.at(MN::CamShakePatch)(); }
	
	if (ImGui::Checkbox(GuiStr::CameraAnimation, &ST::CamAnim)) { pch::patch.at(MN::CamAnimPatch)(); }
	
	ImGui::Checkbox(GuiStr::CameraFOVEn, &ST::CamFOV);
	
	if (ST::CamFOV) {
	
		ImGui::AlignTextToFramePadding();
		
		ImGui::Text(GuiStr::StringFormat, static_cast<const char*>(GuiStr::GuiFOV));
		
		ImGui::SameLine();
		
		if (ImGui::SliderFloat(GuiStr::DummyStr, &ST::FOV, ST::FOVmin, ST::FOVmax, GuiStr::FPS)) { 
		
			ST::FOV = std::clamp(ST::FOV, ST::FOVmin, ST::FOVmax); 
			
			if (ADRS::Data[PtrType::SystemSettingsCall] != nullptr && ADRS::Data[PtrType::SystemSettingsArgs] != nullptr) {
			
				if (mem::RWPtr(std::bit_cast<uintptr_t*>(PFN::SSCArgs))) {
				
					uint64_t dp_SSCArgs = *std::bit_cast<uint64_t*>(PFN::SSCArgs);

					if (mem::RWPtr(std::bit_cast<uintptr_t*>(dp_SSCArgs))) {
						PFN::SSC(dp_SSCArgs);
					}
					
				}
				
			}
			
		}
		
	}
	
}