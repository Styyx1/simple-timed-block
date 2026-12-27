#pragma once

#include "RE/A/Actor.h"
#include "RE/B/BSTEvent.h"
#include "RE/T/TESHitEvent.h"
#include "REX/REX/Singleton.h"
namespace STBL
{

void HitReg();

struct HitEvent : REX::Singleton<HitEvent>, RE::BSTEventSink<RE::TESHitEvent>
{
    using RES = RE::BSEventNotifyControl;
    void RegisterForHit();

  private:
    void ProcessParry(RE::Actor* a_aggressor, RE::Actor* a_target, bool a_HandToHand);
    bool IsStaggerPerkLocked() const;
    bool CanStaggerWithLock(RE::Actor* a_target);
    void IncreaseTBCounterPlayer();
    void SendTBModEventPlayer(RE::Actor* a_defender, RE::Actor* a_attacker);
    void StaggerNearbyEnemies(RE::Actor* a_defender, RE::Actor* a_attacker);

  protected:
    RES ProcessEvent(const RE::TESHitEvent* a_event, RE::BSTEventSource<RE::TESHitEvent>*) override;
};

} // namespace STBL