#include "input.h"

#include "pch.h"

#include "RE/B/BSInputDeviceManager.h"
#include "RE/I/InputDevices.h"
#include "RE/P/PlayerCharacter.h"
#include "SKSE/InputMap.h"
#include "config.h"
#include "forms.h"

namespace STBL
{

void RegisterInput()
{
    if (const auto man = RE::BSInputDeviceManager::GetSingleton(); man)
    {
        man->AddEventSink(TBInput::GetSingleton());
        logs::info("Registered for Input Event");
        return;
    }
}

bool TBInput::ProcessTimedBlockButton()
{
    const auto player = RE::PlayerCharacter::GetSingleton();
    if (!player)
    {
        return false;
    }
    if (!player->HasEffectActive(g_ParryWindowEffect))
    {
        player->ApplySpellToSelf(g_ParryWindowSpell);
        return true;
    }
    return false;
}
bool TBInput::ProcessBlockingKey(RE::InputEvent* const* a_event)
{
    for (auto evn = *a_event; evn; evn = evn->next)
    {
        if (const auto butt = evn->AsButtonEvent())
        {
            if (!butt || !butt->IsDown())
            {
                continue;
            }
            if (butt->userEvent == RE::UserEvents::GetSingleton()->leftAttack)
            {
                if (ProcessTimedBlockButton())
                {
                    return true;
                }
            }

            auto id = butt->GetIDCode();

            switch (butt->GetDevice())
            {
                case RE::INPUT_DEVICE::kMouse:
                    id += SKSE::InputMap::kMacro_MouseButtonOffset;
                    break;
                case RE::INPUT_DEVICE::kGamepad:
                    id = SKSE::InputMap::GamepadMaskToKeycode(id);
                    break;
                default:
                    break;
            }
            if (id == 1)
            {
                continue;
            }
            if(id == CONF::dual_block_key.GetValue() || id == CONF::dual_block_key_gamepad.GetValue()){
                return ProcessTimedBlockButton();
            }
            
        }
    }
    return false;
}
RES TBInput::ProcessEvent(RE::InputEvent* const* a_event, RE::BSTEventSource<RE::InputEvent*>*)
{

    if (!a_event)
    {
        return EventReturn;
    }
    ProcessBlockingKey(a_event);
    return EventReturn;
}


} // namespace STBL