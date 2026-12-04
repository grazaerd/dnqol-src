#include <cstdint>
#include <minwindef.h>

#include "guistring.hpp"
#include "offset.hpp"
#include "patch.hpp"
#include "imgui.h"
#include "shader.hpp"

void Shader::Gui() {

	if (ImGui::Checkbox(GuiStr::GrayDead, &ST::GrayDead)) { pch::patch.at(MN::GrayDeadPatch)(); }
	if (ImGui::Checkbox(GuiStr::Outline, &ST::Outline)) { pch::patch.at(MN::OutlinePatch)(); }
	if (ImGui::Checkbox(GuiStr::WeaponTrail, &ST::WeaponTrail)) { pch::patch.at(MN::WeaponTrailPatch)(); }
	if (ImGui::Checkbox(GuiStr::PostProcess, &ST::PostProcess)) { pch::patch.at(MN::PostProcessPatch)(); }
}