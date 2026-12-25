#include "importer/MainMenu.h"
#include "importer/ImportJSON.h"
#include <Geode/Geode.hpp>
#include <functional>
#include <Geode/modify/CCLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <alphalaneous.editortab_api/API.hpp>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
public:

    // the shit that does stuff
    struct Fields {
		ImportJSON importer;
        MainMenu* menu = nullptr;
    };

    // triggered when button is clicked
    void onImport(CCObject*) {
        GameObject* ob = CCArrayExt<GameObject*>(this->getSelectedObjects())[0];
        // check if exactly one object is selected
        if (this->getSelectedObjects()->count() == 1) {

            m_fields->importer.setSelectedObject(ob);
            // creates a menu and gets a pointer to a method to close it outside of the menu
            m_fields->menu = MainMenu::create(this->getSelectedObjects(), &m_fields->importer);
            m_fields->importer.setCloseMenu(std::bind(&MainMenu::removeFromParent, m_fields->menu));
            CCScene::get()->addChild(m_fields->menu);
        }
        else {
            // show an error message if not exactly one object is selected
            FLAlertLayer::create("Error", "You need to select <cr>one</c> object!", "OK")->show();
        }
    }

    // if the player has this dependency then my other codes messes up everyone else buttons
    bool init(LevelEditorLayer * layer) {
        if (!EditorUI::init(layer)) return false;
        
        CCMenuItemSpriteExtra* btn = alpha::editor_tabs::createEditButton(CCSprite::createWithSpriteFrameName("geoArtToolBtn.png"_spr), 1, [this](CCObject*) {
            this->onImport(nullptr);
            });
        btn->setID("json-import-button");
        alpha::editor_tabs::getMode(alpha::editor_tabs::Edit)->getTab("edit")->getNode()->addItem(btn);

        return true;
    }
};

