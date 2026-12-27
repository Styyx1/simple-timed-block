#include "forms.h"

#include "pch.h"

#include "RE/B/BGSExplosion.h"
#include "RE/E/EffectSetting.h"
#include "RE/S/SpellItem.h"
#include "SKSE/Impl/PCH.h"
#include "SKSE/Logger.h"
#include "config.h"
#include "st-forms.h"

namespace STBL
{

bool AllFormsValid()
{
    return g_ParryBuffSpell != nullptr && g_ParrySpell != nullptr && g_ParryWindowSpell != nullptr &&
           g_ParryWindowEffect != nullptr && g_ParryExplosion != nullptr && g_TimedBlockCounter != nullptr;
}

void LoadForms()
{

    const auto dh = RE::TESDataHandler::GetSingleton();

    if (!MiscUtil::IsModLoaded(MOD_FILE))
    {
        const auto fail_msg = std::format("Can not find forms from {}! Make sure the mod is enabled. \n Forcing the "
                                          "game to load regardless will cause crashes!",
                                          MOD_FILE);
        SKSE::stl::report_and_fail(fail_msg.c_str());
    }

    g_TimedBlockCounter = dh->LookupForm<RE::TESGlobal>(ID_TIMEDBLOCK_COUNTER_GLOB, MOD_FILE);
    g_ParryExplosion    = dh->LookupForm<RE::BGSExplosion>(ID_BLOCK_EXPLOSION, MOD_FILE);
    g_ParryWindowEffect = dh->LookupForm<RE::EffectSetting>(ID_PARRY_WINDOW_EFFECT, MOD_FILE);
    g_ParryWindowSpell  = dh->LookupForm<RE::SpellItem>(ID_PARRY_WINDOW_SPELL, MOD_FILE);
    g_ParrySpell        = dh->LookupForm<RE::SpellItem>(ID_PARRY_SPELL, MOD_FILE);
    g_ParryBuffSpell    = dh->LookupForm<RE::SpellItem>(ID_PARRY_SELF_BUFF, MOD_FILE);

    if (!AllFormsValid())
    {
        SKSE::stl::report_and_fail(
            "Can not find all forms, please update or resete Simple Timed Block and make sure it is not overwritten!");
    }


    g_StaggerPerk = LoadPerkFromConfig(CONF::stagger_perk_form.GetValue(), ID_STAGGER_PERK_FALLBACK);

    if (g_StaggerPerk)
    {
        logs::debug("found stagger perk, it is: {}", g_StaggerPerk->GetName());
    }
    else
    {
        logs::warn("can not find stagger perk or fallback for it, check your config and please report to the author!");
    }


    g_DamagePreventPerk =
        LoadPerkFromConfig(CONF::damage_prevent_perk_form.GetValue(), ID_DAMAGE_PREVENT_PERK_FALLBACK);

    if (g_DamagePreventPerk)
    {
        logs::debug("found damage prevent perk, it is: {}", g_DamagePreventPerk->GetName());
    }
    else
    {
        logs::warn("can not fine damage prevent perk or fallback");
    }
}

RE::BGSPerk* LoadPerkFromConfig(std::string_view a_perkString, RE::FormID a_fallbackID,
                                std::string_view a_fallbackModName)
{
    RE::BGSPerk* return_form{nullptr};
    if (!a_perkString.empty())
    {
        return_form = FormUtil::GetPerkFromString(a_perkString.data());
    }
    if (return_form == nullptr)
    {
        const auto dh = RE::TESDataHandler::GetSingleton();
        return_form   = dh->LookupForm<RE::BGSPerk>(a_fallbackID, a_fallbackModName);
    }
    return return_form;
}


} // namespace STBL