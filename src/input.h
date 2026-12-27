#pragma once

#include "RE/B/BSTEvent.h"
#include "REX/REX/Singleton.h"
namespace STBL
{

using RES = RE::BSEventNotifyControl;

void RegisterInput();

struct TBInput : REX::Singleton<TBInput>, RE::BSTEventSink<RE::InputEvent*>
{

  private:
    bool ProcessTimedBlockButton();
    bool ProcessBlockingKey(RE::InputEvent* const* a_event);

  protected:
    RES ProcessEvent(RE::InputEvent* const* a_event, RE::BSTEventSource<RE::InputEvent*>*) override;
};
} // namespace STBL