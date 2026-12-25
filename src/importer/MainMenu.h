#pragma once
#include <Geode/Bindings.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/Utils.hpp>
#include "ImportJSON.h"

using namespace geode::prelude;

class MainMenu : public geode::Popup {
private:
    ImportJSON* importer = nullptr;
    bool imported = false;
protected:
    bool init(CCArray* startObj, ImportJSON* importer);

    // runs the importer
    void importJSON(CCObject* sender);
    // opens info
    void openInfo(CCObject* sender);
    // lets user change the settings of the mod
    void openSettings(CCObject* sender) { openSettingsPopup(Mod::get()); }
    // temp - restart the game
    //void restartGame(CCObject* sender) { game::restart(); }
public:
    static MainMenu* create(CCArray* startObj, ImportJSON* importer);
};