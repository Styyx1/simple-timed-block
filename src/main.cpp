#include "SKSE/API.h"
#include "SKSE/Interfaces.h"
#include "config.h"
#include "forms.h"
#include "hits.h"
#include "hooks.h"
#include "input.h"
#include "menu.h"
void List(SKSE::MessagingInterface::Message* a_msg)
{
    switch (a_msg->type)
    {
        case SKSE::MessagingInterface::kInputLoaded:
            STBL::RegisterInput();
            break;
        case SKSE::MessagingInterface::kDataLoaded:
            STBL::LoadForms();
            STBL::RegisterMenu();
            STBL::HitReg();
            break;
        default:
            break;
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);
    SKSE::AllocTrampoline(14 * 1);
    STBL::CONF::UpdateSettings();
    STBL::InstallHitHooks();
    if (!SKSE::GetMessagingInterface()->RegisterListener(List))
    {
        return false;
    }
    return true;
}