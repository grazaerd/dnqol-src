#include <cstdint>
#include <minwindef.h>

#include "guistring.hpp"
#include "offset.hpp"
#include "patch.hpp"
#include "imgui.h"
#include "ui.hpp"

void UI::Gui () {

	if (ImGui::Checkbox(GuiStr::HitCombo, &ST::HitCombo)) { pch::patch.at(MN::HitComboPatch)(); }
	if (ImGui::Checkbox(GuiStr::TotalDamage, &ST::TotalDamage)) { pch::patch.at(MN::TotalDamagePatch)(); }
	if (ImGui::Checkbox(GuiStr::ChatPickItem, &ST::ChatPickItem)) { pch::patch.at(MN::ChatPickItemPatch)(); }
	if (ImGui::Checkbox(GuiStr::GuideStar, &ST::GuideStar)) { pch::patch.at(MN::GuideStarPatch)(); }
}