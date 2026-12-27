#pragma once
#include <st-fui.h>
#include <string_view>

#include "API/FUCK_API.h"

namespace STBL
{

void RegisterMenu();

struct IGMenu : FUCK::ITool
{
    const char* Name() const override { return "$STBL_MODNAME"_T; }
    const char* PluginName() const override { return "simple-timed-block"; }
    const char* Group() const override { return "Gameplay"; }
    void OnOpen() override;
    void OnClose() override;
    void Draw() override;
    bool OnAsyncInput(const void*) override;

  private:
    void DrawSettings();
    void DrawSystem();
    void LoadSettings();
    void ResetSettings();
    void SaveKeybinds();
    void UnbindKey(const char* label, FUCK::ManagedHotkey& a_hotkey);
    void DrawHotkeySelector();
    void ShowModifierAtWork();

    bool m_PerkLockDamage{false};
    bool m_OnlyShield{false};
    bool m_PerkLockStagger{false};
    uint32_t m_DualBlockKey{47};
    float m_StaggerDistance{128.0f};
    float m_MinimumSkillLevel{30.0f};
    bool m_CanNPCTB{true};
    float m_levelCurveModi{0.9f};
    FUCK::ManagedHotkey _dualBlockKeyInt;
};

inline IGMenu g_STBLMenu;


} // namespace STBL