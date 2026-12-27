#pragma once

#include "pch.h"

#include "REX/REX/TOML.h"
namespace STBL
{
namespace CONF
{

inline REX::TOML::Bool perk_locked_block{SEC_SETTINGS, "bPerkLockedBlock", DEFAULTS::DEF_PERKLOCK};
inline REX::TOML::Bool only_shield_timed_block{SEC_SETTINGS, "bOnlyShieldBlock", DEFAULTS::DEF_ONLYSHIELD};
inline REX::TOML::Bool perk_locked_stagger{SEC_SETTINGS, "bPerkLockStagger", DEFAULTS::DEF_STAGGERPERKLOCK};
inline REX::TOML::U32 dual_block_key{SEC_SETTINGS, "uDualBlockKey", DEFAULTS::DEF_DUALBLOCKKEY};
inline REX::TOML::F64 stagger_distance{SEC_SETTINGS, "fStaggerDistance", DEFAULTS::DEF_STAGGERDIST};
inline REX::TOML::Str damage_prevent_perk_form{SEC_SETTINGS, "sDamagePreventPerk", DEFAULTS::DEF_DAMAGEPREVENTPERK};
inline REX::TOML::Str stagger_perk_form{SEC_SETTINGS, "sStaggerPerk", DEFAULTS::DEF_STAGGERPERK};
inline REX::TOML::F32 minimum_npc_block_level{SEC_SETTINGS, "fMinimumBlockLevelNPC", DEFAULTS::DEF_MINIMUSKILL};
inline REX::TOML::Bool can_npc_tb{SEC_SETTINGS, "bNPCTimedBlock", DEFAULTS::DEF_NPCTB};
inline REX::TOML::U32 dual_block_key_gamepad{SEC_SETTINGS, "uDualBlockGamepad", DEFAULTS::DEF_DUALBLOCKGP};
inline REX::TOML::F32 curve_modifier{SEC_SETTINGS, "fNPCTimedBlockModifier", 0.9f};
void UpdateSettings(bool a_save = false);

} // namespace CONF
} // namespace STBL