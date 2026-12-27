#pragma once

#include "pch.h"
namespace STBL
{

inline RE::BGSPerk* g_DamagePreventPerk{nullptr};
inline RE::BGSPerk* g_StaggerPerk{nullptr};

inline RE::SpellItem* g_ParrySpell{nullptr};
inline RE::SpellItem* g_ParryWindowSpell{nullptr};
inline RE::SpellItem* g_ParryBuffSpell{nullptr};

inline RE::EffectSetting* g_ParryWindowEffect{nullptr};

inline RE::BGSExplosion* g_ParryExplosion{nullptr};

inline RE::TESGlobal* g_TimedBlockCounter{nullptr};

bool AllFormsValid();
void LoadForms();
RE::BGSPerk* LoadPerkFromConfig(std::string_view a_perkString, RE::FormID a_fallbackID,
                                std::string_view a_fallbackModName = MOD_FILE);

} // namespace STBL