#pragma once
#include <Geode/Geode.hpp>
#include <Geode/Bindings.hpp>
#include <Geode/utils/file.hpp>
#include <Geode/utils/async.hpp>


using namespace geode::prelude;

static auto ALLOWED_TYPES_GEOMETRIZE = file::FilePickOptions{
    std::nullopt,
    {
        {
            "JSON Files",
            { "*.json" }
        }
    }
};


class ImportJSON final {
private:
    // closing the menu after complete
    std::function<void()> closeMenu = nullptr;

	GameObject* obj = nullptr;

    std::function<float()> cantUnwrapCall;

    // settings values
	int startingZ = 1;
    float scale = 1.0f;
	int colourChannel = 1010;
	bool useRects = true;
	bool useCircles = true;

    // dynamic values
    std::ostringstream objInLevel;
	int currentZ = 1;
    bool isWeb = false;
    bool hasFailed = false;

    // valid types, only circles and rectangle things for now
    const std::set<int> validCircles = { 8, 16, 32, 3, 5, 4 };
	const std::set<int> validRectangles = { 1, 2, 0 };

    // runtime values
    float posX;
    float posY;
    float scaleX;
    float scaleY;
    float rotation;

    // object ids
	int circleID = 497;
	int rectangleID = 495;

    // methods
    void ImportObjects(const std::string& p);
	std::string Parse(const matjson::Value& json);
	void RGBtoHSV(float& r, float& g, float& b) const;
    void formatHSV(float r, float g, float b, std::string& objColour) const;

    void manageCircles(matjson::Value& shape);
	void manageRectangles(matjson::Value& shape);

    void ErrorMessage(const std::string& msg) const;
    float CantUnwrap();

public:
    ImportJSON() { cantUnwrapCall = std::bind(&ImportJSON::CantUnwrap, this); }
    ~ImportJSON() {};

    // importing the art
    void ImportJSONFile();

    // changes the settings before the art is imported
    void UpdateSettings();

    // setters
    void setSelectedObject(GameObject* o) { obj = o; }
    void setCloseMenu(std::function<void()> c) { closeMenu = c; }
};