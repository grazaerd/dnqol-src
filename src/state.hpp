#ifndef STATE_HPP
#define STATE_HPP

#include <string>
#include <cstdint>

namespace ST {
    inline std::uint8_t tab = 1;

    // Camera
    inline float CamZoom = 600.0F;
    inline bool CamShake = false;
    inline bool CamAnim = false;
    inline bool CamFOV = false;
    inline bool FreeCam = false;
    inline float CamAccel = 500.0f;
    inline float CamAccelMin = 500.0f;
    inline float CamAccelMax = 5000.0f;
    inline bool CamNPC = false;

    // Shader
    inline bool GrayDead = false;
    inline bool Outline = false;
    inline bool WeaponTrail = false;
    inline bool PostProcess = false;

    // UI
    inline bool HitCombo = false;
    inline bool TotalDamage = false;
    inline bool ChatPickItem = false;
    inline bool GuideStar = false;
    inline bool EquipLock = false;

    // Misc
    inline bool FPSMeter = false;
    inline float FPSX = 0.5F;
    inline float FPSY = 0.5F;
    inline bool ZoomPatch = false;
    inline bool Tooltips = true;
    inline bool WindowGhosting = false;
    inline bool SetThread = false;
    inline bool SetGamePrio = false;
    inline std::string ComboPrev = "";
    inline float FOV = 45.0F;
    inline bool BandiThread = false;
    inline bool FPSLimiter = false;
    inline int32_t TargetFPS = 120;
    inline bool SkipCutscene = false;
    inline bool EFMStone = false;
    inline bool BypassPak = true; // by default should be on
    inline bool PlayerAttachCash = false; // by default should be on

    // Clamp
    inline constexpr float FOVmin = 10.0F;
    inline constexpr float FOVmax = 140.0F;
    inline constexpr float FPSXYmin = 0.0F;
    inline constexpr float FPSXmax = 1.0F;
    inline constexpr float FPSYmax = 1.0F;
    inline constexpr int FPSLimitmin = 30;
    inline constexpr int FPSLimitmax = 300;

    // GUI
    inline bool Show = true;
}


#endif
