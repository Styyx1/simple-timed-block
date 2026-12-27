#include "hits.h"

#include "pch.h"

#include "RE/A/Actor.h"
#include "RE/S/ScriptEventSourceHolder.h"
#include "config.h"
#include "forms.h"
#include "st-actor.h"
#include "st-math.h"

namespace STBL
{

void HitEvent::RegisterForHit()
{
    if (const auto man = RE::ScriptEventSourceHolder::GetSingleton(); man)
    {
        man->AddEventSink(this);
        logs::info("Registered for Hit Event");
    }
}
void HitEvent::ProcessParry(RE::Actor* a_aggressor, RE::Actor* a_target, bool a_HandToHand)
{
    if (!a_target)
    {
        return;
    }
    if (!a_target->HasEffectActive(g_ParryWindowEffect))
    {
        return;
    }
    if (!a_HandToHand)
    {
        a_target->PlaceObjectAtMe(g_ParryExplosion, false);
    }
    if (!a_aggressor)
    {
        return;
    }
    if (a_target->IsPlayerRef())
    {
        SendTBModEventPlayer(a_target, a_aggressor);
    }
    if (!CanStaggerWithLock(a_target))
    {
        return;
    }
    if(a_aggressor->IsPlayerRef()){
        a_aggressor->TryStagger(1.0, a_target);
    }
    StaggerNearbyEnemies(a_target, a_aggressor);
}
bool HitEvent::IsStaggerPerkLocked() const
{

    return CONF::perk_locked_stagger.GetValue() && g_StaggerPerk != nullptr;
}
bool HitEvent::CanStaggerWithLock(RE::Actor* a_target)
{
    if (!a_target)
    {
        return false;
    }
    if (!a_target->IsPlayerRef())
    {
        return true;
    }
    if (IsStaggerPerkLocked())
    {
        return a_target->HasPerk(g_StaggerPerk);
    }
    return true;
}

void HitEvent::IncreaseTBCounterPlayer()
{
    if (!g_TimedBlockCounter)
    {
        return;
    }
    // no idea why, but keeping it capped made sense
    g_TimedBlockCounter->value += 1.0f;
    if (g_TimedBlockCounter->value > 5000.0f)
    {
        g_TimedBlockCounter->value = 5000.0f;
    }
}
void HitEvent::SendTBModEventPlayer(RE::Actor* a_defender, RE::Actor* a_attacker)
{

    const auto attackerID = a_attacker ? a_attacker->GetFormID() : 0x0;
    const auto level      = a_attacker ? a_attacker->GetLevel() : 0;
    const auto level_arg  = static_cast<float>(level);

    const SKSE::ModCallbackEvent modEvent{.eventName = RE::BSFixedString("STBL_OnTimedBlockDefender"),
                                          .strArg    = RE::BSFixedString(std::to_string(attackerID)),
                                          .numArg    = level_arg,
                                          .sender    = a_defender};
    const SKSE::ModCallbackEvent modEventATK{.eventName = RE::BSFixedString("STBL_OnTimedBlockAttacker"),
                                             .strArg    = RE::BSFixedString(),
                                             .numArg    = level_arg,
                                             .sender    = a_attacker};
    SKSE::GetModCallbackEventSource()->SendEvent(&modEvent);
    SKSE::GetModCallbackEventSource()->SendEvent(&modEventATK);
}
void HitEvent::StaggerNearbyEnemies(RE::Actor* a_defender, RE::Actor* a_attacker)
{

    if (!a_attacker || !a_defender)
    {
        return;
    }

    if (a_attacker != a_defender && a_attacker->Is3DLoaded() && !a_attacker->IsDead())
    {
        a_defender->ApplySpell(a_attacker, g_ParrySpell);
    }
    for (const auto& enemy : ActorUtil::GetNearbyActors(a_defender, CONF::stagger_distance.GetValue(), true))
    {
        if (enemy && enemy != a_defender && enemy != a_attacker && enemy->Is3DLoaded() && !enemy->IsDead())
        {
            a_defender->ApplySpell(enemy, g_ParrySpell);
        }
    }
}
HitEvent::RES HitEvent::ProcessEvent(const RE::TESHitEvent* a_event, RE::BSTEventSource<RE::TESHitEvent>*)
{
    using HitFlag = RE::TESHitEvent::Flag;

    if (!a_event || !a_event->cause || !a_event->source || !a_event->target || a_event->projectile)
    {
        return EventReturn;
    }

    const auto defender = a_event->target ? a_event->target->As<RE::Actor>() : nullptr;
    if (!defender || !defender->Is3DLoaded() || !defender->GetHighProcess())
    {
        return EventReturn;
    }

    const auto attacker = a_event->cause ? a_event->cause->As<RE::Actor>() : nullptr;
    if (!attacker || !attacker->Is3DLoaded() || !attacker->GetHighProcess())
    {
        return EventReturn;
    }

    const bool hitBlocked = a_event->flags.any(HitFlag::kHitBlocked);
    if (!hitBlocked)
    {
        return EventReturn;
    }

    const auto attackWeapon = RE::TESForm::LookupByID<RE::TESObjectWEAP>(a_event->source);
    if (!attackWeapon || !attackWeapon->IsMelee())
    {
        return EventReturn;
    }

    const bool isH2H  = attackWeapon->IsHandToHandMelee();
    const auto leftH  = defender->GetEquippedObject(true);
    const auto rightH = defender->GetEquippedObject(false);

    if (leftH && leftH->IsArmor())
    {
        ProcessParry(attacker, defender, isH2H);
        return EventReturn;
    }

    if (rightH && rightH->IsWeapon())
    {
        if (!CONF::only_shield_timed_block.GetValue())
        {
            ProcessParry(attacker, defender, isH2H);
            return EventReturn;
        }
    }

    return EventReturn;
}


void HitReg()
{
    HitEvent::GetSingleton()->RegisterForHit();
}
} // namespace STBL