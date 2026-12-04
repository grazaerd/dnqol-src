#ifndef PATCH_HPP
#define PATCH_HPP

#include <bit>
#include <cstdint>
#include <unordered_map>
#include <functional>

#include "state.hpp"
#include "mem.hpp"
#include "offset.hpp"
#include "guistring.hpp"

namespace MN {

    enum ModNames {
        CamShakePatch = 0,
        GrayDeadPatch,
        HitComboPatch,
        CamAnimPatch,
        OutlinePatch,
        WeaponTrailPatch,
        PostProcessPatch,
        TotalDamagePatch,
        ChatPickItemPatch,
        GuideStarPatch,
        BandiThreadPatch,
        EquipLockPatch,
        BypassPakPatch,
        CamFOVParticleCullPatch,
        PlayerAttachCashPatch,
        NPCCameraPatch,
    };
}

/******************** Camera **********************/

inline void CamShakePatch() {
    ST::CamShake ?
    mem::Patch(ADRS::Data[PtrType::CamShake], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::CamShake], &SP::CamShakeSave, range::one);
}

inline void CamAnimPatch() {
    ST::CamAnim ?
    mem::Patch(ADRS::Data[PtrType::CamAnim], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::CamAnim], &SP::CamAnimSave, range::one);
}

inline void CamFOVParticleCullPatch() {
    ST::CamFOV ?
    mem::Patch(ADRS::Data[PtrType::CamFOVParticleCull], GuiStr::Nop16, range::sixteen) :
    mem::Patch(ADRS::Data[PtrType::CamFOVParticleCull], &SP::CamFOVParticleCull, range::sixteen);
}

inline void NPCCameraPatch() {
    ST::CamNPC ?
    mem::Patch(ADRS::Data[PtrType::CamNPC], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::CamNPC], &SP::CamNPCSave, range::one);
}

/******************** SHADER **********************/

inline void GrayDeadPatch() {
    ST::GrayDead ?
    mem::Patch(ADRS::Data[PtrType::GrayDead], GuiStr::xmm6, range::one) :
    mem::Patch(ADRS::Data[PtrType::GrayDead], &SP::GrayDeadSave, range::one);
}

inline void OutlinePatch() {
    ST::Outline ?
    mem::Patch(ADRS::Data[PtrType::Outline], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::Outline], &SP::OutlineSave, range::one);
}

inline void WeaponTrailPatch() {
    ST::WeaponTrail ?
    mem::Patch(ADRS::Data[PtrType::WeaponTrail], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::WeaponTrail], &SP::WeaponTrailSave, range::one);
}

inline void PostProcessPatch() {

    ST::PostProcess ?
    mem::Patch(ADRS::Data[PtrType::PostProcess], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::PostProcess], &SP::PostProcessSave, range::one);
}

/******************** UI **********************/

inline void HitComboPatch() {
    ST::HitCombo ?
    mem::Patch(ADRS::Data[PtrType::HitCombo], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::HitCombo], &SP::HitComboSave, range::one);
}

inline void TotalDamagePatch() {
    ST::TotalDamage ?
    mem::Patch(ADRS::Data[PtrType::TotalDamage], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::TotalDamage], &SP::TotalDamageSave, range::one);
}

inline void ChatPickItemPatch() {
    ST::ChatPickItem ?
    mem::Patch(ADRS::Data[PtrType::ChatPickItem], GuiStr::Jmp, range::one) :
    mem::Patch(ADRS::Data[PtrType::ChatPickItem], &SP::ChatPickItemSave, range::one);
}

inline void GuideStarPatch() {
    ST::GuideStar ?
    mem::Patch(ADRS::Data[PtrType::GuideStar], GuiStr::NopLongJmp, range::two) :
    mem::Patch(ADRS::Data[PtrType::GuideStar], &SP::GuideStarSave, range::two);
}

inline void EquipLockPatch() {
    ST::EquipLock ?
    mem::Patch(ADRS::Data[PtrType::EquipLock], GuiStr::Nop5, range::five) :
    mem::Patch(ADRS::Data[PtrType::EquipLock], &SP::EquipLockSave, range::five);
}

/******************** Misc **********************/


inline void BandiThreadPatch() {
    ST::BandiThread ?
    mem::Patch(ADRS::Data[PtrType::BandiThread], GuiStr::XorAlRet, range::three) :
    mem::Patch(ADRS::Data[PtrType::BandiThread], &SP::BandiThreadSave, range::three);
}

inline void BypassPakPatch() {
    ST::BypassPak ?
    mem::Patch(ADRS::Data[PtrType::BypassPak], GuiStr::Jmp, range::one) :
    mem::Patch(ADRS::Data[PtrType::BypassPak], &SP::BypassPakSave, range::one);
}

inline void PlayerAttachCashPatch() {
    ST::PlayerAttachCash ?
    mem::Patch(ADRS::Data[PtrType::PlayerAttachCash], GuiStr::Ret, range::one) :
    mem::Patch(ADRS::Data[PtrType::PlayerAttachCash], &SP::PlayerAttachCash, range::one);
}

/******************** End **********************/
namespace pch {

    inline std::unordered_map<std::uint8_t, std::function<void()>> patch = {
        { MN::CamShakePatch, []{ CamShakePatch(); } },
        { MN::GrayDeadPatch, []{ GrayDeadPatch(); } },
        { MN::HitComboPatch, []{ HitComboPatch(); } },
        { MN::CamAnimPatch, []{ CamAnimPatch(); } },
        { MN::OutlinePatch, []{ OutlinePatch(); } },
        { MN::WeaponTrailPatch, []{ WeaponTrailPatch(); } },
        { MN::PostProcessPatch, []{ PostProcessPatch(); } },
        { MN::TotalDamagePatch, []{ TotalDamagePatch(); } },
        { MN::ChatPickItemPatch, []{ ChatPickItemPatch(); } },
        { MN::GuideStarPatch, []{ GuideStarPatch(); } },
        { MN::BandiThreadPatch, []{ BandiThreadPatch(); } },
        { MN::EquipLockPatch, []{ EquipLockPatch(); } },
        { MN::BypassPakPatch, []{ BypassPakPatch(); } },
        { MN::CamFOVParticleCullPatch, []{ CamFOVParticleCullPatch(); } },
        { MN::PlayerAttachCashPatch, []{ PlayerAttachCashPatch(); } },
        { MN::NPCCameraPatch, []{ NPCCameraPatch(); } },

    };
}

#endif
