#ifndef OFFSET_HPP
#define OFFSET_HPP

#include "mem.hpp"
#include <array>
#include <unordered_map>

enum class PtrType {
    // Camera
    CamShake,
    CamAnim,
    CamZoomMount,
    CamFOVParticleCull,
    ChangeCamera,
    CamAccel,
    CamNPC,

    // Shader
    GrayDead,
    Outline,
    WeaponTrail,
    PostProcess,

    // UI
    HitCombo,
    TotalDamage,
    ChatPickItem,
    GuideStar,
    EquipLock,
    GameUI,

    // Misc
    BandiThread,
    BypassPak,
    CamZoomMountOffOffset,
    CamZoomCurrentOffset,
    CamZoomScrollOffset,
    CamZoomMountOffStatic,
    CamZoomHook,
    CamZoomOnMount,
    CutsceneCall,
    CutsceneEscOffset,
    CutsceneDetourNCall,
    CutsceneArg1,
    CutsceneArg1Offset,
    CutsceneCalCut,
    CutsceneCalCut2,
    CutsceneLoaderEnd,
    CalCutStaticOffset,
    SystemSettingsArgs,
    SystemSettingsCall,
    AutoLoginIdPass,
    UITextInput,
    LoginOK,
    LoginCallBack,
    GoConnect,
    NumPadKey,
    NumPadEnter,
    NumPadConnect,
    ClickableCall,
    MapIdAddress,
    MapIdOffset,
    LoadingEnd,
    MonsterCall,
    CameraFree,
    CameraPlayer,
    FreeCamPatch,
    PlayerAttachCash
};

namespace ADRS {

    inline std::unordered_map<PtrType, void*> Data {

        // Camera
        {PtrType::CamShake, nullptr},
        {PtrType::CamAnim, nullptr},
        {PtrType::CamZoomMount, nullptr},
        {PtrType::CamFOVParticleCull, nullptr},
        {PtrType::ChangeCamera, nullptr},
        {PtrType::CamAccel, nullptr},
        {PtrType::CamNPC, nullptr},

        // Shader
        {PtrType::GrayDead, nullptr},
        {PtrType::Outline, nullptr},
        {PtrType::WeaponTrail, nullptr},
        {PtrType::PostProcess, nullptr},

        // UI
        {PtrType::HitCombo, nullptr},
        {PtrType::TotalDamage, nullptr},
        {PtrType::ChatPickItem, nullptr},
        {PtrType::GuideStar, nullptr},
        {PtrType::EquipLock, nullptr},
        {PtrType::GameUI, nullptr},

        // Misc
        {PtrType::BandiThread, nullptr},
        {PtrType::BypassPak, nullptr},
        {PtrType::CamZoomMountOffOffset, nullptr},
        {PtrType::CamZoomCurrentOffset, nullptr},
        {PtrType::CamZoomScrollOffset, nullptr},
        {PtrType::CamZoomMountOffStatic, nullptr},
        {PtrType::CamZoomHook, nullptr},
        {PtrType::CutsceneCall, nullptr},
        {PtrType::CutsceneEscOffset, nullptr},
        {PtrType::CutsceneDetourNCall, nullptr},
        {PtrType::CutsceneArg1, nullptr},
        {PtrType::CutsceneArg1Offset, nullptr},
        {PtrType::CutsceneCalCut, nullptr},
        {PtrType::CutsceneCalCut2, nullptr},
        {PtrType::CutsceneLoaderEnd, nullptr},
        {PtrType::CalCutStaticOffset, nullptr},
        {PtrType::SystemSettingsArgs, nullptr},
        {PtrType::SystemSettingsCall, nullptr},
        {PtrType::AutoLoginIdPass, nullptr},
        {PtrType::UITextInput, nullptr},
        {PtrType::LoginOK, nullptr},
        {PtrType::LoginCallBack, nullptr},
        {PtrType::GoConnect, nullptr},
        {PtrType::NumPadKey, nullptr},
        {PtrType::NumPadEnter, nullptr},
        {PtrType::NumPadConnect, nullptr},
        {PtrType::ClickableCall, nullptr},
        {PtrType::MapIdAddress, nullptr},
        {PtrType::MapIdOffset, nullptr},
        {PtrType::LoadingEnd, nullptr},
        {PtrType::MonsterCall, nullptr},
        {PtrType::CameraFree, nullptr},
        {PtrType::CameraPlayer, nullptr},
        {PtrType::FreeCamPatch, nullptr},
        {PtrType::PlayerAttachCash, nullptr},
        
    };
    
}

enum range {
    one = 1, two, three, four, five, sixteen = 16, twenty = 20
};
// "format_on_save": true,
// "remove_trailing_whitespace_on_save": true,
// "ensure_final_newline_on_save": true
namespace SP {
    // Use unsigned char to avoid FFs
    // https://stackoverflow.com/questions/31090616/printf-adds-extra-ffffff-to-hex-print-from-a-char-array

    // Camera
    inline std::array<unsigned char, one> CamShakeSave{}; // Ret
    inline std::array<unsigned char, one> CamAnimSave{}; // Ret
    inline std::array<unsigned char, twenty> CamZoomMountSave{}; //Nop x20
    inline std::array<unsigned char, sixteen> CamFOVParticleCull{}; //Nop x16
    inline std::array<unsigned char, one> CamNPCSave{}; //Ret

    // Shader
    inline std::array<unsigned char, one> GrayDeadSave{}; // xmm6 - 1 byte
    inline std::array<unsigned char, one> OutlineSave{}; // Ret
    inline std::array<unsigned char, one> WeaponTrailSave{}; // Ret
    inline std::array<unsigned char, one> PostProcessSave{}; // Ret

    // UI
    inline std::array<unsigned char, three> HitComboSave{}; // Ret
    inline std::array<unsigned char, one> TotalDamageSave{}; // Ret
    inline std::array<unsigned char, one> ChatPickItemSave{}; // Jmp
    inline std::array<unsigned char, two> GuideStarSave{}; // NopLongJmp
    inline std::array<unsigned char, five> EquipLockSave{}; // Nop - 5 bytes

    // Misc
    inline std::array<unsigned char, three> BandiThreadSave{}; // xor al, al ret
    inline std::array<unsigned char, one> BypassPakSave{}; // xor al, al ret
    inline std::array<unsigned char, one> PlayerAttachCash{}; // Ret

}

class OFS {
public:
    OFS() {
        // Camera
        mem::PatternScan(CamShakeByte, ADRS::Data[PtrType::CamShake]);
        mem::PatternScan(CamAnimByte, ADRS::Data[PtrType::CamAnim]);
        mem::PatternScan(CamZoomMountByte, ADRS::Data[PtrType::CamZoomMount]);
        mem::PatternScan(CamFOVParticleCullByte, ADRS::Data[PtrType::CamFOVParticleCull]);
        mem::PatternScan(ChangeCameraByte, ADRS::Data[PtrType::ChangeCamera]);
        mem::PatternScan(CameraPlayerByte, ADRS::Data[PtrType::CameraPlayer]);
        mem::PatternScan(FreeCamPatchByte, ADRS::Data[PtrType::FreeCamPatch]);
        mem::PatternScan(CameraFreeByte, ADRS::Data[PtrType::CameraFree]);
        mem::PatternScan(CamAccelByte, ADRS::Data[PtrType::CamAccel]);
        mem::PatternScan(CamNPCByte, ADRS::Data[PtrType::CamNPC]);

        // Shader
        mem::PatternScan(GrayDeadByte, ADRS::Data[PtrType::GrayDead]);
        mem::PatternScan(OutlineByte, ADRS::Data[PtrType::Outline]);
        mem::PatternScan(WeaponTrailByte, ADRS::Data[PtrType::WeaponTrail]);
        mem::PatternScan(PostProcessByte, ADRS::Data[PtrType::PostProcess]);

        // UI
        mem::PatternScan(HitComboByte, ADRS::Data[PtrType::HitCombo]);
        mem::PatternScan(TotalDamageByte, ADRS::Data[PtrType::TotalDamage]);
        mem::PatternScan(ChatPickItemByte, ADRS::Data[PtrType::ChatPickItem]);
        mem::PatternScan(GuideStarByte, ADRS::Data[PtrType::GuideStar]);
        mem::PatternScan(EquipLockByte, ADRS::Data[PtrType::EquipLock]);
        mem::PatternScan(GameUIByte, ADRS::Data[PtrType::GameUI]);

        // Misc
        mem::PatternScan(BandiThreadByte, ADRS::Data[PtrType::BandiThread]);
        mem::PatternScan(BypassPakByte, ADRS::Data[PtrType::BypassPak]);
        mem::PatternScan(PlayerAttachCashByte, ADRS::Data[PtrType::PlayerAttachCash]);

        // Offset
        mem::PatternScan(CamZoomMountOffOffset, ADRS::Data[PtrType::CamZoomMountOffOffset]);
        mem::PatternScan(CamZoomCurrentOffset, ADRS::Data[PtrType::CamZoomCurrentOffset]);
        mem::PatternScan(CamZoomScrollOffset, ADRS::Data[PtrType::CamZoomScrollOffset]);
        mem::PatternScan(CamZoomMountOffStatic, ADRS::Data[PtrType::CamZoomMountOffStatic]);
        mem::PatternScan(CamZoomHook, ADRS::Data[PtrType::CamZoomHook]);
        mem::PatternScan(CamZoomOnMount, ADRS::Data[PtrType::CamZoomOnMount]);
        mem::PatternScan(SystemSettingsArgs, ADRS::Data[PtrType::SystemSettingsArgs]);
        mem::PatternScan(SystemSettingsCall, ADRS::Data[PtrType::SystemSettingsCall]);

        mem::PatternScan(CutsceneCall, ADRS::Data[PtrType::CutsceneCall]);
        mem::PatternScan(CutsceneEscOffset, ADRS::Data[PtrType::CutsceneEscOffset]);
        mem::PatternScan(CutsceneDetourNCall, ADRS::Data[PtrType::CutsceneDetourNCall]);
        mem::PatternScan(CutsceneArg1, ADRS::Data[PtrType::CutsceneArg1]);
        mem::PatternScan(CutsceneArg1Offset, ADRS::Data[PtrType::CutsceneArg1Offset]);
        mem::PatternScan(CutsceneCalCut, ADRS::Data[PtrType::CutsceneCalCut]);
        mem::PatternScan(CutsceneCalCut2, ADRS::Data[PtrType::CutsceneCalCut2]);
        mem::PatternScan(CutsceneArg1Offset, ADRS::Data[PtrType::CutsceneArg1Offset]);
        mem::PatternScan(CalCutStaticOffset, ADRS::Data[PtrType::CalCutStaticOffset]);
        mem::PatternScan(CutsceneLoaderEnd, ADRS::Data[PtrType::CutsceneLoaderEnd]);
        mem::PatternScan(AutoLoginIdPass, ADRS::Data[PtrType::AutoLoginIdPass]);
        mem::PatternScan(UITextInput, ADRS::Data[PtrType::UITextInput]);
        mem::PatternScan(LoginOK, ADRS::Data[PtrType::LoginOK]);
        mem::PatternScan(LoginCallBack, ADRS::Data[PtrType::LoginCallBack]);
        mem::PatternScan(GoConnect, ADRS::Data[PtrType::GoConnect]);
        mem::PatternScan(NumPadKey, ADRS::Data[PtrType::NumPadKey]);
        mem::PatternScan(NumPadEnter, ADRS::Data[PtrType::NumPadEnter]);
        mem::PatternScan(NumPadConnect, ADRS::Data[PtrType::NumPadConnect]);

        mem::PatternScan(ClickableCall, ADRS::Data[PtrType::ClickableCall]);
  		mem::PatternScan(MapIdAddress, ADRS::Data[PtrType::MapIdAddress]);
		mem::PatternScan(MapIdOffset, ADRS::Data[PtrType::MapIdOffset]);
        mem::PatternScan(LoadingEndDetour, ADRS::Data[PtrType::LoadingEnd]);

        mem::PatternScan(MonsterCall, ADRS::Data[PtrType::MonsterCall]);

    }

private:
    // Camera
    const char* const CamShakeByte = "48 89 5C 24 ?? 48 89 6C 24 ?? 56 57 41 56 48 83 EC ?? 0F 29 74 24 ?? 48 8B F1 0F 29 7C 24 ?? B9 ?? ?? ?? ?? 0F 28 FA"; //C3
    const char* const CamBlurByte = "40 55 53 48 8B EC 48 83 EC ?? 80 3D"; //C3
    const char* const CamAnimByte = "48 8B C4 55 41 54 41 55 41 56 41 57 48 8D 68 ?? 48 81 EC ?? ?? ?? ?? 48 C7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 4D 8B F9"; //C3
    const char* const CamBlindByte = "40 53 48 83 EC ?? 48 8B 51 ?? 48 8B D9 48 85 D2 75 ?? 33 C9 EB ?? 48 8B 49 ?? E8 ?? ?? ?? ?? 84 C0 75 ?? 33 C9 EB ?? 48 8B 4B ?? 4C 8D 0D ?? ?? ?? ?? C7 44 24 ?? ?? ?? ?? ?? 4C 8D 05 ?? ?? ?? ?? 33 D2 E8 ?? ?? ?? ?? 48 85 C0"; //C3
    const char* const CamZoomMountByte = "c7 83 ?? ?? ?? ?? ?? ?? ?? ?? c7 83 ?? ?? ?? ?? ?? ?? ?? ?? 48 8b d6"; //Nop x20
    const char* const CamLockByte = "40 53 48 83 EC ?? 48 8D 99 ?? ?? ?? ?? 48 8B 13"; //C3
    const char* const CamFOVParticleCullByte = "48 8b cb e8 ?? ?? ?? ?? 84 c0 0f 85 ?? ?? ?? ?? 48 8b 4b"; //Nop x16
    const char* const CamAccelByte = "F3 41 0F 5C C0 0F 5A C8 0F 54 0D";
    const char* const CamNPCByte = "40 55 56 57 41 56 41 57 48 8b ec 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 9c 24 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 45 ?? 48 8b fa";

    const char* const CutsceneEscOffset = "80 b9 ?? ?? ?? ?? ?? 48 8b d9 0f 85 ?? ?? ?? ?? f7 c2";
    const char* const CutsceneDetourNCall = "48 8b d8 41 80 be";
    const char* const CutsceneCall = "40 53 b8 ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 2b e0 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 0f";
    const char* const CutsceneArg1 = "48 8b 3d ?? ?? ?? ?? fe";
    // 48 89 0d ?? ?? ?? ?? 48 8d 79
    // 48 8b 3d ?? ?? ?? ?? fe c2
    const char* const CutsceneArg1Offset = "48 8b 89 ?? ?? ?? ?? 49 8b e9";
    // 48 8b 89 ?? ?? ?? ?? 49 8b e9
    // 48 89 be ?? ?? ?? ?? 48 8d 46
    const char* const CutsceneCalCut = "48 89 5c 24 ?? 48 89 7c 24 ?? 48 8b 59 ?? 45 33 d2"; //GetField needs to be call
    const char* const CutsceneCalCut2 = "48 83 ec ?? 48 83 b9 ?? ?? ?? ?? ?? 74 ?? c6 81";
    const char* const CalCutStaticOffset = "4C 8B 35 ?? ?? ?? ?? 44 8B 6D"; // + 3

    // Shader
    const char* const GrayDeadByte = "0D ?? ?? ?? ?? 0F C6 F6 ?? F3 0F 10 F4";  //35
    const char* const OutlineByte = "48 8B C4 48 89 48 08 55 56 57 41 54 41 55 41 56 41 57 48 8D 68 B8 48 81 EC ?? ?? ?? ?? 48 C7 45 ?? ?? ?? ?? ?? 48 89 58 10 0F 29 70 B8 0F 29 78 A8 44 0F 29 40 ?? 0F 28 F1"; //C3
    const char* const WeaponTrailByte = "40 55 53 57 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 0F 29 B4 24"; //C3
    const char* const PostProcessByte = "40 53 48 83 EC ?? 80 3D ?? ?? ?? ?? ?? 48 8B D9 0F 84"; //C3

    // UI
    const char* const HitComboByte = "48 8b c4 55 53 57 48 8d 68"; //C3
    const char* const TotalDamageByte = "48 89 5c 24 ?? 57 48 83 ec ?? 48 8b d9 0f b6 fa 48 8b 89 ?? ?? ?? ?? 48 8b 01 ff 50 ?? c6 83"; // C3
    const char* const ChatPickItemByte = "74 ?? 0f b6 43 ?? 88 85"; //EB
    const char* const GuideStarByte = "0f 84 ?? ?? ?? ?? 66 0f 6f 05 ?? ?? ?? ?? f3 0f 7f 44 24 ?? 45 33 f6 66 44 89 74 24 ?? 33"; //90 E9
    const char* const EquipLockByte = "e8 ?? ?? ?? ?? 81 bd ?? ?? ?? ?? ?? ?? ?? ?? 75 ?? 48 8b 87"; //Nop x5
    const char* const GameUIByte = "40 38 3d ?? ?? ?? ?? 0f 84 ?? ?? ?? ?? 48 8b 05";

    // Misc
    const char* const InvControlByte = "40 53 48 83 EC ?? 48 8B 51 ?? 48 8B D9 48 85 D2 0F 84 ?? ?? ?? ?? 48 8B 49 ?? E8 ?? ?? ?? ?? 84 C0 74 ?? 48 8B 53"; //C3
    const char* const AttachEffectByte = "48 89 5c 24 ?? 48 89 6c 24 ?? 57 48 83 ec ?? 48 83 b9 ?? ?? ?? ?? ?? 41 0f b6 e8"; //C3
    const char* const BandiThreadByte = "48 89 5c 24 ?? 48 89 6c 24 ?? 48 89 74 24 ?? 57 41 56 41 57 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 48 8b d9"; //30 C0 C3
    const char* const BypassPakByte = "74 ?? 4d 85 e4 0f 84"; //EB
    const char* const PlayerAttachCashByte = "40 55 56 41 54 41 55 41 56 48 83 ec"; // C3


    // Offset, Hooks and Call
    const char* const CutsceneLoaderEnd = "41 5d 41 5c 5f 5e 5b 5d c3 e8 ?? ?? ?? ?? cc cc cc 48 89 5c 24";
    const char* const CamZoomMountOffOffset = "F3 0F 10 88 ?? ?? ?? ?? 0F 2F C8 72"; //104
    const char* const CamZoomMountOffStatic = "48 8B 05 ?? ?? ?? ?? F3 0F 10 88 ?? ?? ?? ?? 0F 2F C8 72"; //104 static address
    const char* const CamZoomCurrentOffset = "f3 0f 11 8f ?? ?? ?? ?? 44 89 b7"; //C24
    const char* const CamZoomScrollOffset = "f3 0f 10 8f ?? ?? ?? ?? f3 0f 5e 05"; //BF8
    const char* const CamZoomOnMount = "48 8b d6 49 8b ce e8 ?? ?? ?? ?? 84 c0 75 ?? 41 c7 07 ?? ?? ?? ?? 48 8b 15"; //hook
    const char* const CamZoomHook = "f3 0f 10 9f ?? ?? ?? ?? 0f 28 cb";
    const char* const SystemSettingsArgs = "48 8b 1d ?? ?? ?? ?? 48 89 b4 24";
    const char* const SystemSettingsCall = "40 53 48 83 ec ?? 83 79 ?? ?? 48 8b d9 c7 41";
    const char* const AutoLoginIdPass = "40 53 48 83 EC ?? 45 33 C0 48 8D 15 ?? ?? ?? ?? 48 8B D9 E8 ?? ?? ?? ?? 45 33 C0 48 89 83 ?? ?? ?? ?? 48 8D 15 ?? ?? ?? ?? 48 8B CB E8 ?? ?? ?? ?? 45 33 C0 48 89 83 ?? ?? ?? ?? 48 8D 15 ?? ?? ?? ?? 48 8B CB E8 ?? ?? ?? ?? 48 85 C0 74 ?? 4C 8B 00 33 D2 48 8B C8 41 FF 50 ?? 45 33 C0 48 8D 15 ?? ?? ?? ?? 48 8B CB E8 ?? ?? ?? ?? 48 85 C0 74 ?? 4C 8B 00 33 D2 48 8B C8 41 FF 50 ?? C6 83 ?? ?? ?? ?? ?? 48 83 C4 ?? 5B C3";
    const char* const UITextInput = "48 89 5c 24 ?? 48 89 6c 24 ?? 48 89 74 24 ?? 57 48 83 ec ?? 0f b7 fa";
    const char* const LoginOK = "b2 ?? 48 8b c8 4c 8b 00 48 8b 5c 24";
    const char* const LoginCallBack = "40 53 55 56 57 41 56 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 45 0f b6 f0 48 8d b9";
    const char* const GoConnect = "4c 8b 81 ?? ?? ?? ?? 45 33 e4 48 8b 81 ?? ?? ?? ?? 4c 8b fa 49 2b c0 44 89 a4 24";
    const char* const NumPadKey = "48 89 44 24 ?? 48 8b 53 ?? 48 39 53 ?? 74 ?? 48 89 02 48 83 43 ?? ?? eb ?? 4c 8d 44 24 ?? 48 8b cb e8 ?? ?? ?? ?? 48 8b 03 49 8b 0c 07 48 8b 01 ff 50 ?? 4c 89 64 24 ?? 48 c7 44 24 ?? ?? ?? ?? ?? 66 44 89 64 24 ?? 4c 8b c7 66 0f 1f 84 00 ?? ?? ?? ?? 49 ff c0 66 42 83 3c 40 ?? 75 ?? 48 8b d0 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 90 49 8b 95 ?? ?? ?? ?? 49 39 95 ?? ?? ?? ?? 74 ?? 0f 10 44 24 ?? 0f 11 02 0f 10 4c 24 ?? 0f 11 4a ?? ba ?? ?? ?? ?? 66 44 89 64 24 ?? 49 83 85 ?? ?? ?? ?? ?? eb ?? 4c 8d 44 24 ?? 49 8d 8d ?? ?? ?? ?? e8 ?? ?? ?? ?? 48 8b 54 24 ?? 48 83 fa ?? 72 ?? 48 8d 14 55 ?? ?? ?? ?? 48 8b 4c 24 ?? 48 8b c1 48 81 fa ?? ?? ?? ?? 72 ?? 48 83 c2 ?? 48 8b 49 ?? 48 2b c1 48 83 c0 ?? 48 83 f8 ?? 0f 87 ?? ?? ?? ?? e8 ?? ?? ?? ?? 41 ff c6 49 83 c7 ?? 41 83 fe ?? 0f 8c ?? ?? ?? ?? 45 33 c0 48 8d 15 ?? ?? ?? ?? 49 8b cd e8 ?? ?? ?? ?? 49 89 85 ?? ?? ?? ?? 4c 8b 00 33 d2 48 8b c8 41 ff 50 ?? 49 8b 8d ?? ?? ?? ?? 48 8b 01 ff 90 ?? ?? ?? ?? 45 33 c0 48 8d 15 ?? ?? ?? ?? 49 8b cd e8 ?? ?? ?? ?? 49 89 85 ?? ?? ?? ?? 33 d2 41 b8 ?? ?? ?? ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 44 8b cf ba ?? ?? ?? ?? 41 b8 ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? e8 ?? ?? ?? ?? 4c 8b c0 c7 44 24 ?? ?? ?? ?? ?? ba ?? ?? ?? ?? 41 b9 ?? ?? ?? ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 66 0f 6f 05 ?? ?? ?? ?? f3 0f 7f 44 24 ?? 66 44 89 64 24 ?? 48 8d 44 24 ?? 48 ff c7 66 83 3c 78 ?? 75 ?? 4c 8b c7 48 8d 54 24 ?? 48 8d 4c 24 ?? e8 ?? ?? ?? ?? 90 45 33 c0 48 8d 15 ?? ?? ?? ?? 49 8b cd e8 ?? ?? ?? ?? 4c 8b 08 f3 0f 10 1d ?? ?? ?? ?? f3 0f 11 5c 24 ?? 45 33 c0 48 8d 54 24 ?? 48 8b c8 41 ff 51 ?? 90 48 8b 54 24 ?? 48 83 fa ?? 72 ?? 48 8d 14 55 ?? ?? ?? ?? 48 8b 4c 24 ?? 48 8b c1 48 81 fa ?? ?? ?? ?? 72 ?? 48 83 c2 ?? 48 8b 49 ?? 48 2b c1 48 83 c0 ?? 48 83 f8 ?? 77 ?? e8 ?? ?? ?? ?? 45 33 c0";
    const char* const NumPadEnter = "48 89 85 ?? ?? ?? ?? 45 33 c0 48 8d 15 ?? ?? ?? ?? 48 8b cd e8 ?? ?? ?? ?? 48 89 85 ?? ?? ?? ?? 48 8b 8c 24";
    const char* const NumPadConnect = "40 55 56 57 41 54 41 55 41 56 41 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 9c 24 ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 44 24 ?? 4d 8b f9";

   	const char* const MapIdAddress = "48 8b 05 ?? ?? ?? ?? 44 3b 80";
	const char* const MapIdOffset = "44 8b b0 ?? ?? ?? ?? 8d 56";
    const char* const ClickableCall = "40 53 56 57 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 33 C4 48 89 84 24 ?? ?? ?? ?? 49 8B C0";
    const char* const LoadingEndDetour = "48 2B DE 48 C1 FB ?? 48 85 DB 74 ?? 48 8B C7";

    const char* const MonsterCall = "40 57 48 83 ec ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 5c 24 ?? 48 89 74 24 ?? 48 8b d9 48 8b 51";

    const char* const ChangeCameraByte = "48 8b c4 57 41 54 41 55 41 56 41 57 48 83 ec ?? 48 c7 40 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 68 ?? 48 89 70 ?? 48 8b f1 84 d2";

    const char* const CameraFreeByte = "40 57 48 83 EC ?? 48 C7 44 24 ?? ?? ?? ?? ?? 48 89 5C 24 ?? 48 89 74 24 ?? 48 8B F9 E8 ?? ?? ?? ?? 90 48 8D 9F ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 89 03 33 F6 66 89 73 ?? 40 88 73 ?? 48 89 73 ?? 48 89 73 ?? 48 89 73 ?? 48 8D 4B ?? 33 D2 41 B8 ?? ?? ?? ?? E8 ?? ?? ?? ?? 33 C0 48 89 83 ?? ?? ?? ?? 48 89 83 ?? ?? ?? ?? 48 89 83 ?? ?? ?? ?? 48 8D 8B ?? ?? ?? ?? 33 D2 41 B8 ?? ?? ?? ?? E8 ?? ?? ?? ?? 8D 56 ?? 48 8B CB E8 ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 89 07 48 8D 05 ?? ?? ?? ?? 48 89 03 C7 87";
    const char* const CameraPlayerByte = "48 89 4C 24 ?? 57 48 83 EC ?? 48 C7 44 24 ?? ?? ?? ?? ?? 48 89 5C 24 ?? 48 8B F9 E8 ?? ?? ?? ?? 90 B2";
    const char* const FreeCamPatchByte = "E8 ?? ?? ?? ?? 84 C0 74 ?? 48 8B 5F ?? 48 8B 74 24";

};

template <typename T, std::size_t size>
class SavePattern {
public:
	SavePattern() = default;
	SavePattern(std::array<T, size>* t_Values, void* t_Address)
		: m_Values(t_Values),
		m_Address(t_Address) {

		SaveScan(m_Values, m_Address);
	}

private:
	static void SaveScan(std::array<T, size>* values, void* address);

	std::array<T, size>* m_Values{};
	void* m_Address = nullptr;

};

template <typename T, std::size_t size>
void SavePattern<T, size>::SaveScan(std::array<T, size>* values, void* address) {
    if (address != nullptr) {
	    std::copy(static_cast<T*>(address), static_cast<T*>(address) + values->size(), values->begin());
    }
    return;
}

namespace SaveByte {
    inline void SVFunc() {
        // Camera
        SavePattern CamShake(&SP::CamShakeSave, ADRS::Data[PtrType::CamShake]);
        SavePattern CamAnim(&SP::CamAnimSave, ADRS::Data[PtrType::CamAnim]);
        SavePattern CamZoomMount(&SP::CamZoomMountSave, ADRS::Data[PtrType::CamZoomMount]);
        SavePattern CamFOVParticleCull(&SP::CamFOVParticleCull, ADRS::Data[PtrType::CamFOVParticleCull]);
        SavePattern CamNPC(&SP::CamNPCSave, ADRS::Data[PtrType::CamNPC]);

        // Shader
        SavePattern GrayDead(&SP::GrayDeadSave, ADRS::Data[PtrType::GrayDead]);
        SavePattern Outline(&SP::OutlineSave, ADRS::Data[PtrType::Outline]);
        SavePattern WeaponTrail(&SP::WeaponTrailSave, ADRS::Data[PtrType::WeaponTrail]);
        SavePattern PostProcess(&SP::PostProcessSave, ADRS::Data[PtrType::PostProcess]);

        // UI
        SavePattern HitCombo(&SP::HitComboSave, ADRS::Data[PtrType::HitCombo]);
        SavePattern TotalDamage(&SP::TotalDamageSave, ADRS::Data[PtrType::TotalDamage]);
        SavePattern ChatPickItem(&SP::ChatPickItemSave, ADRS::Data[PtrType::ChatPickItem]);
        SavePattern GuideStar(&SP::GuideStarSave, ADRS::Data[PtrType::GuideStar]);
        SavePattern EquipLock(&SP::EquipLockSave, ADRS::Data[PtrType::EquipLock]);

        // Misc
        SavePattern BandiThread(&SP::BandiThreadSave, ADRS::Data[PtrType::BandiThread]);
        SavePattern BypassPak(&SP::BypassPakSave, ADRS::Data[PtrType::BypassPak]);
        SavePattern PlayerAttachCash(&SP::PlayerAttachCash, ADRS::Data[PtrType::PlayerAttachCash]);
    }
}

#endif
