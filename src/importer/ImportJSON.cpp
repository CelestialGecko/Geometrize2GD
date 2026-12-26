#include "ImportJSON.h"


void ImportJSON::ImportJSONFile() {

    async::spawn(file::pick(file::PickMode::OpenFile, ALLOWED_TYPES_GEOMETRIZE),
        [this](Result<std::optional<asp::fs::Path>> res) {
            if (!res.isErr()) {
                auto opt = res.unwrap();
                if (opt) {
                    this->ImportObjects(opt.value().string());
                }
                else {
                }
            }
        }
    );
}

void ImportJSON::ImportObjects(const std::string& p) {
    if (!p.ends_with(".json")) {
        geode::createQuickPopup(
            "Error",
            "You need to use a .json file.",
            "OK", "Get help",
            [](auto, bool btn2) {
                if (btn2) {
                    web::openLinkInBrowser("https://celestialgecko.github.io/discord/");
                }
            }
        );
        return;
    }

    auto json = geode::utils::file::readJson(p);

    if(json.isErr()) {
        geode::createQuickPopup(
            "Error",
            "Failed to read the JSON file.",
            "OK", "Get help",
            [](auto, bool btn2) {
                if (btn2) {
                    web::openLinkInBrowser("https://celestialgecko.github.io/discord/");
                }
            }
        );
        return;
	}

	auto jsonObj = json.unwrap();

    if (auto t = jsonObj["shapes"].asArray()) {
        jsonObj = t.unwrap();
        isWeb = false;
    }
    else if (jsonObj.asArray().isOk()) {
        isWeb = true;
    }
    else {
        geode::createQuickPopup(
            "Error",
            "The JSON file is not in the correct format.",
            "OK", "Get help",
            [](auto, bool btn2) {
                if (btn2) {
                    web::openLinkInBrowser("https://celestialgecko.github.io/discord/");
                }
            }
        );
		return;
    }

	std::string result = Parse(jsonObj);

	result.pop_back();
    LevelEditorLayer* editorLayer = LevelEditorLayer::get();
    editorLayer->createObjectsFromString(result.c_str(), true, true);
    FLAlertLayer::create("Success!", "JSON was imported", "OK")->show();
    // this is too scary for me not to check
    closeMenu();
}

std::string ImportJSON::Parse(const matjson::Value& json) {
	
    currentZ = startingZ;
	objInLevel.str("");
    
    for (auto shape : json) {
        auto objScore = shape["score"].asFloat();
        //if (objScore.unwrap() <= 0) continue;

        posX = obj->getPositionX();
        posY = obj->getPositionY();
        scaleX = 1.0f;
        scaleY = 1.0f;
        rotation = 0.0f;

        float h = shape["color"][0].asFloat().unwrap();
        float s = shape["color"][1].asFloat().unwrap();
        float v = shape["color"][2].asFloat().unwrap();

        std::string objColour;
        formatHSV(h, s, v, objColour);


        // Validating types
        if (auto objType = shape["type"].asInt()) {
            if (validCircles.contains(objType.unwrap())) {

				if (!useCircles) continue;

                manageCircles(shape);

                if (scaleX <= 0.0f || scaleY <= 0.0f) continue;

                objInLevel << "1," << circleID << ",2," << posX << ",3," <<
                    posY << ",6," << rotation << ",21," << colourChannel << ",41,1,43," <<
                    objColour << ",25," << currentZ << ",128," << scaleX
                    << ",129," << scaleY << ",372,1;";
            }
            else if (validRectangles.contains(objType.unwrap())) {
                
				if (!useRects) continue;

				manageRectangles(shape);

				if (scaleX <= 0.0f || scaleY <= 0.0f) continue;

                objInLevel << "1," << rectangleID << ",2," << posX << ",3," <<
                    posY << ",6," << rotation << ",21," << colourChannel << ",41,1,43," <<
                    objColour << ",25," << currentZ << ",128," << scaleX * 0.6f
                    << ",129," << scaleY * 0.6f << ",372,1;";
            }
            else continue;
        }

        currentZ++;
    }

    //FLAlertLayer::create("Success!", std::to_string(currentZ), "OK")->show();
    return objInLevel.str();
}

void ImportJSON::manageCircles(matjson::Value& shape) {
    if (auto posXResult = shape["data"][0].asFloat())posX += posXResult.unwrap() * scale;

    if (auto posYResult = shape["data"][1].asFloat())posY -= posYResult.unwrap() * scale;

    if (auto scaleXResult = shape["data"][2].asFloat()) scaleX = scaleXResult.unwrap() * scale / 4 * 0.16;

    if (auto scaleYResult = shape["data"][3].asFloat()) scaleY = scaleYResult.unwrap() * scale / 4 * 0.16;
    else scaleY = scaleX;

    if (auto rotationResult = shape["data"][4].asFloat()) rotation = rotationResult.unwrap();


}

void ImportJSON::manageRectangles(matjson::Value& shape) {
    
    float Ax;
	float Ay;
	float Bx;
	float By;

    if (auto AxResult = shape["data"][0].asFloat()) Ax = AxResult.unwrap() * scale;
    if (auto AyResult = shape["data"][1].asFloat()) Ay = AyResult.unwrap() * scale;
    if (auto BxResult = shape["data"][2].asFloat()) Bx = BxResult.unwrap() * scale;
    if (auto ByResult = shape["data"][3].asFloat()) By = ByResult.unwrap() * scale;
    posX += (Ax + Bx) / 2;
    posY -= (Ay + By) / 2;
    scaleX = std::abs(Ax - Bx) / 4 * 0.16;
	scaleY = std::abs(Ay - By) / 4 * 0.16;

    if (auto rotationResult = shape["data"][4].asFloat()) rotation = rotationResult.unwrap();
}


// formats the hasv values in a way that GD can understand
void ImportJSON::formatHSV(float r, float g, float b, std::string& objColour) const {
    RGBtoHSV(r, g, b);
    g = (g * 100) / 100;
    b = (b * 100) / 100;

    // formats the HSV values into a string
    objColour = std::to_string(r) + "a" + std::to_string(g)
        + "a" + std::to_string(b) + "a1a1";
}



// faster version that I made for university
void ImportJSON::RGBtoHSV(float& r, float& g, float& b) const {
    // need them to be between 1 and 0
    r /= 255.0f;
    g /= 255.0f;
    b /= 255.0f;

    // gets the largest, smallest and the difference
    float max = (std::max)(r, (std::max)(g, b));

    float min = (std::min)(r, (std::min)(g, b));

    float del = max - min;
    float hue = 0.0f, sat = 0.0f, vibe = max;
    // calculates the rest of the values (sat and hue)
    // when delta is 0 the the brightness is 0 so black
    if (del > 0.0f) {
        sat = del / max;
        // checks which colour is the highest
        // between -60 and 60 
        if (max == r) hue = 60.0f * ((g - b) / del);
        // between 60 and 180 
        else if (max == g) hue = 60.0f * (((b - r) / del) + 2.0f);
        // 180 to 300
        else hue = 60.0f * (((r - g) / del) + 4.0f);
    }
    // this is for the red so that the negative value converts to being between 300 and 360
    if (hue < 0.0f) hue += 360.0f;
    hue = ((static_cast<int>(hue) + 180) % 360) - 180;
    // for some reason hue 0 is weird
    if (hue == 0.0f) hue++;
    r = hue;
    g = sat;
    b = vibe;
}


void ImportJSON::UpdateSettings() {
	// update settings here
	startingZ = Mod::get()->getSettingValue<int>("Z-order");
	scale = Mod::get()->getSettingValue<float>("Scale");
	colourChannel = Mod::get()->getSettingValue<int>("Colour-channel");
	useCircles = Mod::get()->getSettingValue<bool>("Circles");
	useRects = Mod::get()->getSettingValue<bool>("Rectangles");
}