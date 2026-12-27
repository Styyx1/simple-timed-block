#pragma once
#include <cstdint>

#include "SKSE/Impl/PCH.h"
#define NOMINMAX
#include <RE/Skyrim.h>

#include <SKSE/SKSE.h>

#include <CLIBUtil/utils.hpp>
#include <REX/REX/TOML.h>
#include <styyx-utils.h>

using namespace StyyxUtil;
using namespace clib_util;
using namespace std::literals;
namespace logs = SKSE::log;

#if defined(SKYRIM_SUPPORT_AE) || defined(ENABLE_SKYRIM_AE)
#define SKSE_TEMPLATE_SKYRIM_AE 1
#elif defined(SKYRIM_SUPPORT_VR) || defined(ENABLE_SKYRIM_VR)
#define SKSE_TEMPLATE_SKYRIM_VR 1
#else
#define SKSE_TEMPLATE_SKYRIM_SE 1
#endif

#ifdef SKSE_TEMPLATE_SKYRIM_AE
#define REL_ID(se, ae) REL::ID(ae)
#define REL_ID_3(se, ae, vr) REL::ID(ae)
#define OFFSET(se, ae) ae
#define OFFSET_3(se, ae, vr) ae
#elif defined(SKSE_TEMPLATE_SKYRIM_VR)
#define REL_ID(se, ae) REL::ID(se)
#define REL_ID_3(se, ae, vr) REL::ID(vr)
#define OFFSET(se, ae) se
#define OFFSET_3(se, ae, vr) vr
#else
#define REL_ID(se, ae) REL::ID(se)
#define REL_ID_3(se, ae, vr) REL::ID(se)
#define OFFSET(se, ae) se
#define OFFSET_3(se, ae, vr) se
#endif

#define DLLEXPORT __declspec(dllexport)

//! CONSTANTS
namespace STBL
{
inline constexpr auto TOML_DEF              = "Data/SKSE/Plugins/timed-block.toml";
inline constexpr auto TOML_CUS              = "Data/SKSE/Plugins/timed-block_custom.toml";
inline constexpr auto TRANSLATION_FILE_NAME = "simple-timed-block";
inline constexpr auto SEC_SETTINGS          = "Settings";

inline constexpr auto MOD_NAME                              = "Simple Timed Block";
inline constexpr auto MOD_FILE                              = "SimpleTimedBlock.esp";
inline constexpr RE::FormID ID_PARRY_SPELL                  = 0x803;
inline constexpr RE::FormID ID_PARRY_WINDOW_SPELL           = 0x802;
inline constexpr RE::FormID ID_PARRY_SELF_BUFF              = 0x80B;
inline constexpr RE::FormID ID_PARRY_WINDOW_EFFECT          = 0x801;
inline constexpr RE::FormID ID_DAMAGE_PREVENT_PERK_FALLBACK = 0x800;
inline constexpr RE::FormID ID_STAGGER_PERK_FALLBACK        = 0x80D;
inline constexpr RE::FormID ID_BLOCK_EXPLOSION              = 0x805;
inline constexpr RE::FormID ID_TIMEDBLOCK_COUNTER_GLOB      = 0x80E;

inline constexpr auto EventReturn = RE::BSEventNotifyControl::kContinue;

namespace DEFAULTS
{

inline constexpr bool DEF_PERKLOCK          = false;
inline constexpr bool DEF_ONLYSHIELD        = false;
inline constexpr bool DEF_STAGGERPERKLOCK   = false;
inline constexpr uint32_t DEF_DUALBLOCKKEY  = 47;
inline constexpr float DEF_STAGGERDIST      = 128.0f;
inline constexpr auto DEF_DAMAGEPREVENTPERK = "Skyrim.esm|0x58f68";
inline constexpr auto DEF_STAGGERPERK       = "Skyrim.esm|0x58f68";
inline constexpr float DEF_MINIMUSKILL      = 30.0f;
inline constexpr bool DEF_NPCTB             = true;
inline constexpr uint32_t DEF_DUALBLOCKGP   = 275;

} // namespace DEFAULTS

namespace HOOKS
{

inline constexpr auto COMBAT_HIT_ID     = RELOCATION_ID(37673, 38627);
inline constexpr auto COMBAT_HIT_OFFSET = OFFSET(0x3c0, 0x4a8);
inline constexpr auto BLOCKSTART_ID     = RELOCATION_ID(00000, 00000);
inline constexpr auto BLOCKSTART_OFFSET = OFFSET(0x0, 0x0);


} // namespace HOOKS

} // namespace STBL
