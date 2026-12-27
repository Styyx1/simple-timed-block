#pragma once

#include "RE/B/BSTEvent.h"
#include "RE/I/IAnimationGraphManagerHolder.h"
#include "REL/Relocation.h"
namespace STBL
{

void InstallHitHooks();

struct CombatHelper
{
    static void PreventDamage(RE::Actor* a_actor, RE::HitData* a_hitData);
    static bool IsDamagePreventionPerkLocked();
    static bool CanPreventDamageWithLock(RE::Actor* a_defender);
    static bool HasMinimumSkillToTB(RE::Actor* a_actor);
    static float GetSkillChanceTB(RE::Actor* a_actor);
};

struct StartsBlocking
{

    static RE::BSEventNotifyControl Call(RE::BSTEventSink<RE::BSAnimationGraphEvent>* a_sink,
                                         RE::BSAnimationGraphEvent* a_event,
                                         RE::BSTEventSource<RE::BSAnimationGraphEvent>* a_eventSource);
    static inline REL::Relocation<decltype(Call)> func;
};

struct CombatHit
{
    static void Call(RE::Actor* a_this, RE::HitData* a_hitData);
    static inline REL::Relocation<decltype(Call)> func;
};


} // namespace STBL