#include "config.h"

void STBL::CONF::UpdateSettings(bool a_save)
{

    auto t = REX::Singleton<REX::TOML::SettingStore>::GetSingleton();
    t->Init(TOML_DEF, TOML_CUS);
    if (a_save)
    {
        t->Save();
        return;
    }
    else
    {
        t->Load();
    }
}
