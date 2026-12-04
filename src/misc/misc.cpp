#include "misc.hpp"
#include "imgui.h"

#include "../guistring.hpp"
#include "../patch.hpp"

void Misc::Gui() {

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
			// GamePriority(hProcess, 1);
		}
		if (ImGui::Selectable(GuiStr::PrioHigh)) {
			ST::ComboPrev = static_cast<std::string>(GuiStr::PrioHigh);
			// GamePriority(hProcess, 2);
		}
		if (ImGui::Selectable(GuiStr::PrioRealtime)) {
			ST::ComboPrev = static_cast<std::string>(GuiStr::PrioRealtime);
			// GamePriority(hProcess, 3);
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
}