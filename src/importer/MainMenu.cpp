#include "MainMenu.h"

bool MainMenu::init(CCArray* startObj, ImportJSON* importer) {
    if (!Popup::init(240.0f, 130.0f)) return false;

    this->setTitle(" Choose a JSON file to import ");

	this->importer = importer;

    // imports the JSON
    CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Choose a file"),
        this,
        menu_selector(MainMenu::importJSON)
    );
    btn->setPosition(MainMenu::m_size.width / 2, MainMenu::m_size.height / 2 + 7.5f);
    this->m_buttonMenu->addChild(btn);

    // opens the settings menu
    btn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Settings"),
        this,
        menu_selector(MainMenu::openSettings)
    );
    btn->setPosition(MainMenu::m_size.width / 2, MainMenu::m_size.height / 2 - 32.5f);
    this->m_buttonMenu->addChild(btn);

    // info menu
    btn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"),
        this,
        menu_selector(MainMenu::openInfo)
    );
    btn->setPosition(MainMenu::m_size.width, MainMenu::m_size.height);
    this->m_buttonMenu->addChild(btn);

    //btn = CCMenuItemSpriteExtra::create(
    //    ButtonSprite::create("Restart"),
    //    this,
    //    menu_selector(MainMenu::restartGame)
    //);
    //btn->setPosition(MainMenu::m_size.width / 2, MainMenu::m_size.height / 2 - 100.0f);
    //this->m_buttonMenu->addChild(btn);

    return true;
}

// create the menu
MainMenu* MainMenu::create(CCArray* startObj, ImportJSON* importer) {
    MainMenu* ret = new MainMenu();
    // new sigma shit
    if (ret->init(startObj, importer)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

// info menu that also contain another discord plug
// discord grind never stops
void MainMenu::openInfo(CCObject* sender) {
    geode::createQuickPopup(
        "Info",
        "Imports JSON files into the editor using different shaped objects.\nOnly works with <cg>.JSON</c> files.\nIf you dont know how to use this then use the <cg>guide</c>.",
        "OK", "Guide",
        [](auto, bool btn2) {
            if (btn2) {
                web::openLinkInBrowser("https://github.com/CelestialGecko/Geometrize2GD/wiki/guide");
            }
        }
    );
}

// updates settings and then imports the JSON
void MainMenu::importJSON(CCObject* sender) {
    importer->UpdateSettings();
    importer->ImportJSONFile();
}