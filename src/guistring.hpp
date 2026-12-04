#ifndef GUISTRING_HPP
#define GUISTRING_HPP

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-nonliteral"
#endif
namespace GuiStr {

    inline auto Title = " ";
    // conf
    inline auto config = "dnconfig.ini";

    // Title
    inline auto Camera = "Camera";
    inline auto Shader = "Shader";
    inline auto UI = "UI";
    inline auto Debug = "Debug";
    inline auto Misc = "Misc";
    inline auto About = "About";

    // Camera
    inline auto CameraZoomVal = "Camera Zoom:";
    inline auto CameraZoom = "Camera Zoom";
    inline auto CameraShake = "Disable Camera Shake";
    inline auto CameraAnimation = "Disable Camera Animation";
    inline auto CameraFOV = "Field of View";
    inline auto CameraFOVEn = "Enable FOV";
    inline auto GuiFOV = "FOV:";
    inline auto FreeCamera = "Free Camera";
    inline auto CamAccel = "Camera Acceleration: ";
    inline auto CamAccelConf = "Camera Acceleration";
    inline auto CamAccelDummy = "##Camera Acceleration";
    inline auto CamNPC = "Disable NPC Camera Talk";

    // Shader
    inline auto GrayDead = "Disable Gray Screen on Dead";
    inline auto Outline = "Disable Outline";
    inline auto WeaponTrail = "Disable Weapon Trails";
    inline auto PostProcess = "Disable Color Post Process";

    // UI
    inline auto HitCombo = "Disable Hit Combo";
    inline auto ChatPickItem = "Disable Pick Item on Chat";
    inline auto GuideStar = "Disable Guide Star Alert";
    inline auto EquipLock = "Disable Equipment Locker";
    inline auto TotalDamage = "Disable Total Damage";

    // Misc
    inline auto FPS = "%.0F";
    inline auto Unload = "Unload DLL";
    inline auto GUI = "Show GUI";
    inline auto FPSGUI = "FPS GUI";
    inline auto FPSEnable = "FPS Meter";
    inline auto AreaX = "X:";
    inline auto AreaY = "Y:";
    inline auto AreaXDummy = "##X:";
    inline auto AreaYDummy = "##Y:";
    inline auto FPSX = "FPS-X";
    inline auto FPSY = "FPS-Y";
    inline auto ToolTips = "Show Tooltips";
    inline auto WindowGhosting = "Disable Window Ghosting";
    inline auto SkipCutscene = "Auto Skip Cutscene";
    inline auto SetGameThread = "Set Process Threads to High";
    inline auto SetGamePrio = "Set Process Priority";
    inline auto DummyStr = "##ioproperty";
    inline auto SetPrioID = "PrioID";
    inline auto PrioNormal = "Normal";
    inline auto PrioHigh = "High";
    inline auto PrioRealtime = "Realtime";
    inline auto BandiThread = "Disable Bandicam Thread";
    inline auto CurrFPS = "Current FPS";
    inline auto FPSLimit = "FPS Limiter";
    inline auto EFMStone = "Auto Click EFM Stone";
    inline auto BypassPak = "Bypass Pak Size";
    inline auto PlayerAttachCash = "Disable Players Wing, Tail and Ring";

    // Text
    inline auto FoundStr = "found";
    inline auto NotFoundStr = "not found";
    inline auto TrueStr = "True";
    inline auto FalseStr = "False";
    inline auto CTB = "Created by:";
    inline auto GitHub = "github.com/grazaerd";
    inline auto StringFormat = "%s";

    // Address string
    inline auto CamShakeCheck = "Camera Shake: %s";
    inline auto GrayDeadCheck = "Gray Screen: %s";
    inline auto HitComboCheck = "Hit Combo: %s";
    inline auto CamAnimCheck = "Camera Animation: %s";
    inline auto CamZoom1 = "Camera Zoom 1: %s";
    inline auto CamZoom2 = "Camera Zoom 2: %s";
    inline auto CamZoom3 = "Camera Zoom 3: %s";
    inline auto CamZoom4 = "Camera Zoom 4: %s";
    inline auto OutlineCheck = "Outline: %s";
    inline auto WeaponTrailCheck = "Weapon Trail: %s";
    inline auto PostProcessCheck = "Post Process: %s";
    inline auto ChatPickItemCheck = "Chat Pick Item: %s";
    inline auto GuideStarCheck = "Guide Star: %s";
    inline auto TotalDamageCheck = "Total Damage: %s";
    inline auto BandiThreadCheck = "Bandi Thrd: %s";
    inline auto EquipLockCheck = "Equip Locker: %s";

    // Not-so addresses
    inline auto FOV1Check = "FOV1: %s";
    inline auto FOV2Check = "FOV2: %s";
    inline auto CutsceneCam1Check = "Cutscene1: %s";
    inline auto CutsceneCam2Check = "Cutscene2: %s";
    inline auto CutsceneCam3Check = "Cutscene3: %s";
    inline auto CutsceneCam4Check = "Cutscene4: %s";
    inline auto CutsceneCam5Check = "Cutscene5: %s";
    inline auto CutsceneCam6Check = "Cutscene6: %s";
    inline auto CutsceneCam7Check = "Cutscene7: %s";
    inline auto CutsceneCam8Check = "Cutscene8: %s";
    inline auto CutsceneCam9Check = "Cutscene9: %s";
    inline auto CutsceneCam10Check = "Cutscene10: %s";
    inline auto Map1Check = "Map 1: %s";
    inline auto Map2Check = "Map 2: %s";
    inline auto LoadingEndCheck = "Loading End: %s";

    // func call
    inline auto ClickableCheck = "Clickable: %s";

    // Tooltips
    inline auto CamZoomToolTips = "If you don't like camera animation reverting the\nzoom value check the 'Disable Camera Animation'";
    inline auto WindowGhostToolTips = "This removes the 'Not Responding' window but makes it less responsive\non the alt-tab and moving window while on the loading screen.\nAfter enabling or disabling, restart your game.";
    inline auto FPSMeterToolTips = "The UI of the FPS meter is currently wonky at calculating the game window.";
    inline auto FreeCamToolTips = "Controls:\nWASD for movement\nShift for camera sprint\nRight click for camera movement\nScroll Up for increase speed\nScroll Down for decrease speed.";

    // Patch Byte
    inline auto Ret = "\xC3";
    inline auto Nop2 = "\x90\x90";
    inline auto Nop3 = "\x90\x90\x90";
    inline auto Nop4 = "\x90\x90\x90\x90";
    inline auto Nop5 = "\x90\x90\x90\x90\x90";
    inline auto Nop16 = "\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90\x90";
    inline auto xmm6 = "\x35";
    inline auto NopLongJmp = "\x90\xE9";
    inline auto Jmp = "\xEB";
    inline auto NullString = "\x78";
    inline auto XorAlRet = "\x30\xC0\xC3";
}

#endif
