#include "hooks.h"

#include "pch.h"

#include "RE/B/BSFixedString.h"
#include "config.h"
#include "forms.h"
#include "st-hooks.h"
#include "st-random.h"

namespace STBL
{

void InstallHitHooks()
{
    HookUtils::WriteCall5<CombatHit>(HOOKS::COMBAT_HIT_ID, HOOKS::COMBAT_HIT_OFFSET);
    HookUtils::WriteVFunc<RE::Character, 2, 0x1, StartsBlocking>();
}
void CombatHelper::PreventDamage(RE::Actor* a_actor, RE::HitData* a_hitData)
{
    if (!a_actor || !a_hitData)
    {
        return;
    }
    if (!CanPreventDamageWithLock(a_actor))
    {
        return;
    }
    const bool gotBlocked = a_hitData->flags.any(RE::HitData::Flag::kBlocked);
    if (!gotBlocked)
    {
        return;
    }

    if (!a_actor->IsBlocking())
    {
        return;
    }

    if (!a_actor->HasEffectActive(g_ParryWindowEffect))
    {
        return;
    }

    a_hitData->totalDamage        = 0.0f;
    a_hitData->stagger            = 0.0f;
    a_hitData->criticalDamageMult = 0.0f;
}
bool CombatHelper::IsDamagePreventionPerkLocked()
{
    if (CONF::perk_locked_block.GetValue())
    {
        if (g_DamagePreventPerk)
        {
            return true;
        }
    }
    return false;
}
bool CombatHelper::CanPreventDamageWithLock(RE::Actor* a_defender)
{
    if (a_defender && IsDamagePreventionPerkLocked())
    {
        return a_defender->HasPerk(g_DamagePreventPerk);
    }
    return true;
}
bool CombatHelper::HasMinimumSkillToTB(RE::Actor* a_actor)
{
    if (!a_actor)
    {
        return false;
    }

    if (!CONF::can_npc_tb.GetValue())
    {
        return false;
    }

    auto lvl = a_actor->GetActorValue(RE::ActorValue::kBlock);
    return lvl >= CONF::minimum_npc_block_level.GetValue();
}
float CombatHelper::GetSkillChanceTB(RE::Actor* a_actor)
{

    if (!a_actor)
    {
        return 0.0f;
    }
    if (HasMinimumSkillToTB(a_actor))
    {
        // calc: https://www.desmos.com/calculator/yv0qpbr6tb
        float p    = CONF::curve_modifier.GetValue();
        float calc = 85.0f * (std::pow((a_actor->GetActorValue(RE::ActorValue::kBlock) / 100.f), p));
        logs::info("calculated percentage result is: {}", calc);
        return calc;
    }
    return 0.0f;
}


void CombatHit::Call(RE::Actor* a_this, RE::HitData* a_hitData)
{
    CombatHelper::PreventDamage(a_this, a_hitData);
    func(a_this, a_hitData);
}

RE::BSEventNotifyControl StartsBlocking::Call(RE::BSTEventSink<RE::BSAnimationGraphEvent>* a_sink,
                                              RE::BSAnimationGraphEvent* a_event,
                                              RE::BSTEventSource<RE::BSAnimationGraphEvent>* a_eventSource)
{
    if (!a_event->holder)
    {
        return func(a_sink, a_event, a_eventSource);
    }
    auto act = const_cast<RE::TESObjectREFR*>(a_event->holder)->As<RE::Actor>();
    if (!act)
    {
        return func(a_sink, a_event, a_eventSource);
    }
    // logs::info("current tag is:  {}", a_event->tag.c_str());
    static const RE::BSFixedString blockStartOut{"blockStartOut"};
    static const RE::BSFixedString blockStart{"blockStart"};
    if (a_event->tag == blockStartOut || a_event->tag == blockStart)
    {
        if (RandomiserUtil::IsPercentageChanceFloat(CombatHelper::GetSkillChanceTB(act)))
        {
            if (!act->HasEffectActive(g_ParryWindowEffect))
            {
                act->ApplySpellToSelf(g_ParryWindowSpell);
                logs::info("applied {} to {}", g_ParryWindowSpell->GetName(), act->GetName());
            }
        }
    }
    return func(a_sink, a_event, a_eventSource);
}
} // namespace STBL