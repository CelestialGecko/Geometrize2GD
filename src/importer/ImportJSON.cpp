#include "ImportJSON.h"


void ImportJSON::ImportJSONFile() {
	hasFailed = false;

    async::spawn(file::pick(file::PickMode::OpenFile, ALLOWED_TYPES_GEOMETRIZE),
        [this](Result<std::optional<asp::fs::Path>> res) {
            if (!res.isErr()) {
                auto opt = res.unwrap();
                if (opt) {
                    this->ImportObjects(opt.value().string());
                }
                else 
                {
					ErrorMessage("No file was selected.");
				}
            }
            else
            {
                ErrorMessage("There was an error selecting the file.");
            }
        }
    );
}

void ImportJSON::ImportObjects(const std::string& p) {


    if (!p.ends_with(".json")) {
		ErrorMessage("You need to use a .json file.");
        return;
    }

    auto json = geode::utils::file::readJson(p);

	auto jsonObj = json.unwrapOrElse(cantUnwrapCall);
	if (hasFailed) return;


    if (auto t = jsonObj["shapes"].asArray()) {
        if (t.isErr()) {
			cantUnwrapCall();
            return;
        }
        jsonObj = t.unwrap();
        isWeb = false;
    }
    else if (jsonObj.asArray().isOk()) {
        isWeb = true;
    }
    else {
		cantUnwrapCall();
		return;
    }

	std::string result = Parse(jsonObj);
    if (hasFailed) return;

	result.pop_back();
    LevelEditorLayer* editorLayer = LevelEditorLayer::get();
    editorLayer->createObjectsFromString(result.c_str(), false, true);
    FLAlertLayer::create("Success!", "JSON was imported", "OK")->show();
    closeMenu();
}

// parses the JSON into a format that the GD level editor can understand
std::string ImportJSON::Parse(const matjson::Value& json) {
    
    currentZ = startingZ;
	objInLevel.str("");
    
    for (auto shape : json) {

        if (hasFailed) return "";
        
        posX = obj->getPositionX();
        posY = obj->getPositionY();
        scaleX = 1.0f;
        scaleY = 1.0f;
        rotation = 0.0f;

        float h = shape["color"][0].asFloat().unwrapOrElse(cantUnwrapCall);
        float s = shape["color"][1].asFloat().unwrapOrElse(cantUnwrapCall);
        float v = shape["color"][2].asFloat().unwrapOrElse(cantUnwrapCall);

        std::string objColour;
        formatHSV(h, s, v, objColour);

        int objType = shape["type"].asInt().unwrapOrElse(cantUnwrapCall);

        if (validCircles.contains(objType)) {

            if (!useCircles) continue;

            manageCircles(shape);

            if (scaleX <= 0.0f || scaleY <= 0.0f) continue;

            objInLevel << "1," << circleID << ",2," << posX << ",3," <<
                posY << ",6," << rotation << ",21," << colourChannel << ",41,1,43," <<
                objColour << ",25," << currentZ << ",128," << scaleX
                << ",129," << scaleY << ",372,1;";
        }
        else if (validRectangles.contains(objType)) {

            if (!useRects) continue;

            manageRectangles(shape);

            if (scaleX <= 0.0f || scaleY <= 0.0f) continue;

            objInLevel << "1," << rectangleID << ",2," << posX << ",3," <<
                posY << ",6," << rotation << ",21," << colourChannel << ",41,1,43," <<
                objColour << ",25," << currentZ << ",128," << scaleX * 0.6f
                << ",129," << scaleY * 0.6f << ",372,1;";
        }
        else continue;

        currentZ++;
    }

    return objInLevel.str();
}

void ImportJSON::manageCircles(matjson::Value& shape) {
    
    if (float posXResult = shape["data"][0].asFloat().unwrapOr(0))posX += posXResult * scale;

    if (float posYResult = shape["data"][1].asFloat().unwrapOr(0))posY -= posYResult * scale;

    if (float scaleXResult = shape["data"][2].asFloat().unwrapOr(0)) scaleX = scaleXResult * scale / 4 * 0.16;

    if (float scaleYResult = shape["data"][3].asFloat().unwrapOr(0)) scaleY = scaleYResult * scale / 4 * 0.16;
    else scaleY = scaleX;

    if (float rotationResult = shape["data"][4].asFloat().unwrapOr(0)) rotation = rotationResult;
}

void ImportJSON::manageRectangles(matjson::Value& shape) {
    
    float Ax;
	float Ay;
	float Bx;
	float By;

    if (float AxResult = shape["data"][0].asFloat().unwrapOr(0)) Ax = AxResult * scale;
    if (float AyResult = shape["data"][1].asFloat().unwrapOr(0)) Ay = AyResult * scale;
    if (float BxResult = shape["data"][2].asFloat().unwrapOr(0)) Bx = BxResult * scale;
    if (float ByResult = shape["data"][3].asFloat().unwrapOr(0)) By = ByResult * scale;
    posX += (Ax + Bx) / 2;
    posY -= (Ay + By) / 2;
    scaleX = std::abs(Ax - Bx) / 4 * 0.16;
	scaleY = std::abs(Ay - By) / 4 * 0.16;

    if (float rotationResult = shape["data"][4].asFloat().unwrapOr(0)) rotation = rotationResult;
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


// this is for all unwraps
float ImportJSON::CantUnwrap() {
	if (hasFailed) return 0.0f;
    ErrorMessage("The JSON file is not in a valid format. Please check the file and try again.");
	hasFailed = true;
	return 0.0f;
}

// my default error is spam everywhere
void ImportJSON::ErrorMessage(const std::string& msg) const {
    geode::createQuickPopup(
        "Error",
        msg,
        "OK", "Get help",
        [](auto, bool btn2) {
            if (btn2) {
                web::openLinkInBrowser("https://celestialgecko.github.io/discord/");
            }
        }
    );
}


void ImportJSON::UpdateSettings() {
	startingZ = Mod::get()->getSettingValue<int>("Z-order");
	scale = Mod::get()->getSettingValue<float>("Scale");
	colourChannel = Mod::get()->getSettingValue<int>("Colour-channel");
	useCircles = Mod::get()->getSettingValue<bool>("Circles");
	useRects = Mod::get()->getSettingValue<bool>("Rectangles");
}