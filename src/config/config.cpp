#include <io.h>
#include <sys/stat.h>
#define MINI_CASE_SENSITIVE
#include "config.hpp"
#include "../guistring.hpp"
#include "../state.hpp"
#include "../patch.hpp"
#include "mini/ini.h"

#include <mutex>

std::mutex g_config = {};

namespace conf {

    void GenerateConfig() {
        const std::lock_guard<std::mutex> lock(g_config);
        if(!std::filesystem::exists(static_cast<const char*>(GuiStr::config))) {
            _chmod(GuiStr::config, _S_IREAD | _S_IWRITE);
            const mINI::INIFile file(static_cast<const char*>(GuiStr::config));
            mINI::INIStructure ini;

            // Camera
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraZoom)] = mem::ftos(ST::CamZoom);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraShake)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraAnimation)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOV)] = mem::ftos(ST::FOV);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOVEn)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamAccelConf)] = mem::ftos(ST::CamAccel);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamNPC)] = static_cast<const char*>(GuiStr::FalseStr);

            // Shader
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::GrayDead)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::Outline)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::WeaponTrail)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::PostProcess)] = static_cast<const char*>(GuiStr::FalseStr);

            // UI
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::HitCombo)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::TotalDamage)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::ChatPickItem)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::GuideStar)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::EquipLock)] = static_cast<const char*>(GuiStr::FalseStr);

            // Misc
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::GUI)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSEnable)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSX)] = mem::ftos(ST::FPSX);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSY)] = mem::ftos(ST::FPSY);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::WindowGhosting)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SkipCutscene)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SetGameThread)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SetGamePrio)] = static_cast<const char*>(GuiStr::PrioNormal);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BandiThread)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSLimit)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::CurrFPS)] = mem::itos(ST::TargetFPS);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::EFMStone)] = static_cast<const char*>(GuiStr::FalseStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BypassPak)] = static_cast<const char*>(GuiStr::TrueStr);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::PlayerAttachCash)] = static_cast<const char*>(GuiStr::FalseStr);


            file.generate(ini, true);
        }
    }

    void GetConfig() {
        const mINI::INIFile file(static_cast<const char*>(GuiStr::config));
        mINI::INIStructure ini;
        if (file.read(ini)) {

            // Camera
            ST::CamZoom = mem::stofmem(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraZoom)]);
            ST::CamShake = mem::stob(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraShake)]);
            ST::CamAnim = mem::stob(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraAnimation)]);
            ST::FOV = mem::stofmem(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOV)]);
            ST::FOV = std::clamp(ST::FOV, ST::FOVmin, ST::FOVmax);
            ST::CamFOV = mem::stob(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOVEn)]);
            ST::CamAccel = mem::stofmem(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamAccelConf)]);
            ST::CamAccel = std::clamp(ST::CamAccel, ST::CamAccelMin, ST::CamAccelMax);
            ST::CamNPC = mem::stob(ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamNPC)]);

            // Shader
            ST::GrayDead = mem::stob(ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::GrayDead)]);
            ST::Outline = mem::stob(ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::Outline)]);
            ST::WeaponTrail = mem::stob(ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::WeaponTrail)]);
            ST::PostProcess = mem::stob(ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::PostProcess)]);

            // UI
            ST::HitCombo = mem::stob(ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::HitCombo)]);
            ST::TotalDamage = mem::stob(ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::TotalDamage)]);
            ST::ChatPickItem = mem::stob(ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::ChatPickItem)]);
            ST::GuideStar = mem::stob(ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::GuideStar)]);
            ST::EquipLock = mem::stob(ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::EquipLock)]);

            // Misc
            ST::Show = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::GUI)]);
            ST::FPSMeter = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSEnable)]);
            ST::FPSX = mem::stofmem(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSX)]);
            ST::FPSX = std::clamp(ST::FPSX, ST::FPSXYmin, ST::FPSXmax);
            ST::FPSY = mem::stofmem(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSY)]);
            ST::FPSY = std::clamp(ST::FPSY, ST::FPSXYmin, ST::FPSY);
            ST::WindowGhosting = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::WindowGhosting)]);
            ST::SkipCutscene = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SkipCutscene)]);
            ST::SetThread = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SetGameThread)]);
            ST::ComboPrev = ini[static_cast<std::string>(GuiStr::Misc)][static_cast<std::string>(GuiStr::SetGamePrio)];
            // TODO fix this
            if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioNormal) == 0) {
            } else if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioHigh) == 0) {
            } else if (std::strcmp(ST::ComboPrev.c_str(), GuiStr::PrioRealtime) == 0) {
            } else {
                ST::ComboPrev = static_cast<std::string>(GuiStr::PrioNormal);
            }
            ST::BandiThread = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BandiThread)]);
            ST::FPSLimiter = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSLimit)]);
            ST::TargetFPS = mem::stoimem(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::CurrFPS)]);
            ST::EFMStone = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::EFMStone)]);
            ST::BypassPak = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BypassPak)]);
            ST::PlayerAttachCash = mem::stob(ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::PlayerAttachCash)]);
        }
        for (std::uint8_t i = 0; i != pch::patch.size(); i++) { pch::patch.at(i)(); }
    }

    void SaveConfig() {
        const mINI::INIFile file(static_cast<const char*>(GuiStr::config));
        mINI::INIStructure ini;
        if (file.read(ini)) {
            // Camera
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraZoom)] = mem::ftos(ST::CamZoom);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraShake)] = mem::btos(ST::CamShake);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraAnimation)] = mem::btos(ST::CamAnim);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOV)] = mem::ftos(ST::FOV);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CameraFOVEn)] = mem::btos(ST::CamFOV);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamAccelConf)] = mem::ftos(ST::CamAccel);
            ini[static_cast<const char*>(GuiStr::Camera)][static_cast<const char*>(GuiStr::CamNPC)] = mem::btos(ST::CamNPC);

            // Shader
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::GrayDead)] = mem::btos(ST::GrayDead);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::Outline)] = mem::btos(ST::Outline);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::WeaponTrail)] = mem::btos(ST::WeaponTrail);
            ini[static_cast<const char*>(GuiStr::Shader)][static_cast<const char*>(GuiStr::PostProcess)] = mem::btos(ST::PostProcess);

            // UI
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::HitCombo)] = mem::btos(ST::HitCombo);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::TotalDamage)] = mem::btos(ST::TotalDamage);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::ChatPickItem)] = mem::btos(ST::ChatPickItem);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::GuideStar)] = mem::btos(ST::GuideStar);
            ini[static_cast<const char*>(GuiStr::UI)][static_cast<const char*>(GuiStr::EquipLock)] = mem::btos(ST::EquipLock);

            // Misc
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::GUI)] = mem::btos(ST::Show);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSEnable)] = mem::btos(ST::FPSMeter);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSX)] = mem::ftos(ST::FPSX);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSY)] = mem::ftos(ST::FPSY);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::WindowGhosting)] = mem::btos(ST::WindowGhosting);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SkipCutscene)] = mem::btos(ST::SkipCutscene);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SetGameThread)] = mem::btos(ST::SetThread);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::SetGamePrio)] = ST::ComboPrev;
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BandiThread)] = mem::btos(ST::BandiThread);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::FPSLimit)] = mem::btos(ST::FPSLimiter);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::CurrFPS)] = mem::itos(ST::TargetFPS);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::EFMStone)] = mem::btos(ST::EFMStone);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::BypassPak)] = mem::btos(ST::BypassPak);
            ini[static_cast<const char*>(GuiStr::Misc)][static_cast<const char*>(GuiStr::PlayerAttachCash)] = mem::btos(ST::PlayerAttachCash);
            file.write(ini, true);
        }
    }

}
