#include "menu.h"

#include "pch.h"

#include "API/FUCK_API.h"
#include "CLIBUtil/hotkeys.hpp"
#include "CLIBUtil/string.hpp"
#include "config.h"
#include "imgui.h"
#include "input.h"
#include "st-fui.h"

namespace STBL
{

void IGMenu::OnOpen()
{
    LoadSettings();
}
void IGMenu::OnClose()
{
    CONF::UpdateSettings(true);
}
void IGMenu::Draw()
{
    if (FUCK::CollapsingHeader("$STBL_SETTINGS"_T, ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSettings();
    }
    if (FUCK::CollapsingHeader("$STBL_SYSTEM"_T, ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSystem();
    }
}
bool IGMenu::OnAsyncInput(const void* e)
{

    if (FUCK::UpdateManagedHotkey(e, _dualBlockKeyInt))
    {
        SaveKeybinds();
        return true;
    }
    return false;
}


void IGMenu::DrawSettings()
{
    constexpr float f_min = 10.f;
    constexpr float f_max = 1024.f;

    /*
    std::string TIT_RESET           = "$STBL_RESET"_T;
    std::string LAB_DUALBLOCKKEY    = "$STBL_DUALBLOCKKEY"_T;
    std::string HEL_DUALBLOCKKEY    = "$STBL_TOOLDUALBLOCKKEY"_T;
    */

    FUCKUtil::Checkbox("$STBL_DAMAGEPERKLOCK"_T, m_PerkLockDamage, CONF::perk_locked_block,
                       "$STBL_TOOLDAMAGEPERKLOCK"_T);
    FUCKUtil::Checkbox("$STBL_STAGGERPERKLOCK"_T, m_PerkLockStagger, CONF::perk_locked_stagger,
                       "$STBL_TOOLSTAGGERPERKLOCK"_T);
    FUCKUtil::Checkbox("$STBL_ONLYSHIELD"_T, m_OnlyShield, CONF::only_shield_timed_block, "$STBL_TOOLONLYSHIELD"_T);
    FUCKUtil::Checkbox("$STBL_NPCTB"_T, m_CanNPCTB, CONF::can_npc_tb, "$STBL_TOOLNPCTB"_T);

    FUCKUtil::SliderFloat("$STBL_STAGGERDISTANCE"_T, m_StaggerDistance, CONF::stagger_distance, f_min, f_max,
                          "$STBL_TOOLSTAGGERDIST"_T);
    FUCKUtil::SliderFloat("$STBL_MINSKILLLEVEL"_T, m_MinimumSkillLevel, CONF::minimum_npc_block_level, 5.0f, 101.0f,
                          "$STBL_TOOLMINSKILL"_T);

    FUCKUtil::SliderFloat("$STBL_LEVELCURVE"_T, m_levelCurveModi, CONF::curve_modifier, 0.1f, 2.5f,
                          "$STBL_TOOLCURVE"_T);
    ShowModifierAtWork();

    DrawHotkeySelector();
}
void IGMenu::DrawSystem()
{
    if (FUCK::Button("$STBL_RESET"_T))
    {
        ResetSettings();
    }
}
void IGMenu::LoadSettings()
{
    m_PerkLockDamage      = CONF::perk_locked_block.GetValue();
    m_PerkLockStagger     = CONF::perk_locked_stagger.GetValue();
    m_OnlyShield          = CONF::only_shield_timed_block.GetValue();
    m_StaggerDistance     = CONF::stagger_distance.GetValue();
    m_MinimumSkillLevel   = CONF::minimum_npc_block_level.GetValue();
    m_CanNPCTB            = CONF::can_npc_tb.GetValue();
    m_levelCurveModi      = CONF::curve_modifier.GetValue();
    _dualBlockKeyInt.kKey = CONF::dual_block_key.GetValue();
    _dualBlockKeyInt.gKey = FUCK::Keys::FromSKSE(CONF::dual_block_key_gamepad.GetValue());
}
void IGMenu::ResetSettings()
{
    m_PerkLockDamage      = DEFAULTS::DEF_PERKLOCK;
    m_PerkLockStagger     = DEFAULTS::DEF_STAGGERPERKLOCK;
    m_OnlyShield          = DEFAULTS::DEF_ONLYSHIELD;
    m_StaggerDistance     = DEFAULTS::DEF_STAGGERDIST;
    m_DualBlockKey        = DEFAULTS::DEF_DUALBLOCKKEY;
    m_MinimumSkillLevel   = DEFAULTS::DEF_MINIMUSKILL;
    m_CanNPCTB            = DEFAULTS::DEF_NPCTB;
    _dualBlockKeyInt.kKey = DEFAULTS::DEF_DUALBLOCKKEY;
    _dualBlockKeyInt.gKey = FUCK::Keys::FromSKSE(DEFAULTS::DEF_DUALBLOCKGP);
    m_levelCurveModi      = 0.9f;

    CONF::perk_locked_block.SetValue(m_PerkLockDamage);
    CONF::perk_locked_stagger.SetValue(m_PerkLockStagger);
    CONF::only_shield_timed_block.SetValue(m_OnlyShield);
    CONF::stagger_distance.SetValue(m_StaggerDistance);
    CONF::dual_block_key.SetValue(m_DualBlockKey);
    CONF::minimum_npc_block_level.SetValue(m_MinimumSkillLevel);
    CONF::can_npc_tb.SetValue(m_CanNPCTB);
    CONF::dual_block_key.SetValue(_dualBlockKeyInt.kKey);
    CONF::dual_block_key_gamepad.SetValue(_dualBlockKeyInt.gKey - FUCK::Keys::kGPBase);
    CONF::curve_modifier.SetValue(m_levelCurveModi);
    CONF::UpdateSettings(true);
}
void IGMenu::SaveKeybinds()
{
    CONF::dual_block_key.SetValue(_dualBlockKeyInt.kKey);
    CONF::dual_block_key_gamepad.SetValue(_dualBlockKeyInt.gKey - FUCK::Keys::kGPBase);
    CONF::UpdateSettings(true);
}
void IGMenu::UnbindKey(const char* label, FUCK::ManagedHotkey& a_hotkey)
{
    if (FUCK::Button(label))
    {
        a_hotkey.Clear();
    }
}
void IGMenu::DrawHotkeySelector()
{
    FUCK::DrawManagedHotkey("$STBL_DUALBLOCKKEY"_T, _dualBlockKeyInt);
    UnbindKey("$STBL_UNBINDDUALBLOCK"_T, _dualBlockKeyInt);
}
void IGMenu::ShowModifierAtWork()
{
    FUCK::Text("$STBL_MODIEXPLAIN"_T);
    auto res = std::format("{}", 85.0f * std::pow((40.0f / 100.0f), m_levelCurveModi));
    FUCK::Text(res.c_str());
}


void RegisterMenu()
{
    if (FUCK::Connect("simple-timed-block"))
    {
        FUCK::RegisterTool(&g_STBLMenu);
    }
}
} // namespace STBL