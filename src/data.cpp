#include "header.hpp"
#define BONGO_ERROR 1

#if defined(__unix__) || defined(__unix)
#include <unistd.h>
#include <limits.h>

extern "C" {
#include <SDL2/SDL.h>
}
#else
#include <windows.h>
#endif

namespace data {
Json::Value cfg;
std::map<std::string, sf::Texture> img_holder;

void cleanup() {
    img_holder.clear();
}

void create_config() {
    const char *s =
        R"V0G0N({
    "mode": 1,
    "resolution": {
        "letterboxing": false,
        "width": 1920,
        "height": 1080,
        "horizontalPosition": 0,
        "verticalPosition": 0
    },
    "decoration": {
        "leftHanded": false,
        "rgb": [255, 255, 255],
        "offsetX": [0, 11],
        "offsetY": [0, -65],
        "scalar": [1.0, 1.0]
    },
    "osu": {
        "mouse": true,
        "toggleSmoke": false,
        "paw": [255, 255, 255],
        "pawEdge": [0, 0, 0],
        "key1": [90],
        "key2": [88],
        "smoke": [67],
        "wave": []
    },
    "taiko": {
        "leftCentre": [88],
        "rightCentre": [67],
        "leftRim": [90],
        "rightRim": [86]
    },
    "catch": {
        "left": [37],
        "right": [39],
        "dash": [16]
    },
    "mania": {
        "4K": true,
        "key4K": [68, 70, 74, 75],
        "key7K": [83, 68, 70, 32, 74, 75, 76]
    },
    "custom": {
        "background": "img/osu/mousebg.png",
        "mouse": false,
        "mouseImage": "img/osu/mouse.png",
        "mouseOnTop": true,
        "offsetX": 0,
        "offsetY": 0,
        "scalar": 1.0,
        "paw": [255, 255, 255],
        "pawEdge": [0, 0, 0],
        "keyContainers": []
    },
    "mousePaw": {
        "mousePawComment": "coordinates start in the top left of the window",
        "pawStartingPoint": [211, 159],
        "pawEndingPoint": [258, 228]
    }
})V0G0N";
    std::string error;
    Json::CharReaderBuilder cfg_builder;
    Json::CharReader *cfg_reader = cfg_builder.newCharReader();
    cfg_reader->parse(s, s + strlen(s), &cfg, &error);
    delete cfg_reader;
}

void error_msg(std::string error, std::string title) {
    std::cerr << title << ": " << error << std::endl;
#if defined(__unix__) || defined(__unix)

    SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "Retry" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, "Cancel" },
    };

    SDL_MessageBoxColorScheme colorScheme = {
        { /* .colors (.r, .g, .b) */
     /* [SDL_MESSAGEBOX_COLOR_BACKGROUND] */
        { 255, 255,255 },
        /* [SDL_MESSAGEBOX_COLOR_TEXT] */
        { 0, 0, 0 },
        /* [SDL_MESSAGEBOX_COLOR_BUTTON_BORDER] */
        { 0, 0, 0 },
        /* [SDL_MESSAGEBOX_COLOR_BUTTON_BACKGROUND] */
        { 255,255, 255 },
        /* [SDL_MESSAGEBOX_COLOR_BUTTON_SELECTED] */
        { 128, 128, 128 }
        }
    };

    SDL_MessageBoxData messagebox_data = {
    	SDL_MESSAGEBOX_ERROR,
    	NULL,
    	title.c_str(),
    	error.c_str(),
    	SDL_arraysize(buttons),
    	buttons,
    	&colorScheme
    };

    int button_id = 1; // when the box cannot be shown, there is nobody who can press Retry

    SDL_ShowMessageBox(&messagebox_data, &button_id);

    if (button_id == -1 || button_id == 1) {
#else
    if (MessageBoxA(NULL, error.c_str(), title.c_str(), MB_ICONERROR | MB_RETRYCANCEL) == IDCANCEL) {
#endif
        cleanup();
        exit(BONGO_ERROR);
    }
}

// 1 and 1.0 are both fine for a number
bool is_same_type(const Json::Value &a, const Json::Value &b) {
    return a.type() == b.type() || (a.isNumeric() && b.isNumeric());
}

// These lists can have names of keys instead of codes
const std::map<std::string, std::vector<std::string>> KEY_LISTS = {
    {"osu", {"key1", "key2", "smoke", "wave"}},
    {"taiko", {"leftCentre", "rightCentre", "leftRim", "rightRim"}},
    {"catch", {"left", "right", "dash"}},
    {"mania", {"key4K", "key7K"}},
};

bool is_key_list(const std::string &section, const std::string &key) {
    auto found = KEY_LISTS.find(section);
    return found != KEY_LISTS.end() && std::find(found->second.begin(), found->second.end(), key) != found->second.end();
}

bool read_keys(Json::Value &list, const std::string &where) {
    std::string wrong = keys::to_codes(list);
    if (!wrong.empty()) {
        error_msg(wrong + "\n(in " + where + " in config.json)", "Error reading configs");
    }
    return wrong.empty();
}

// Replaces the names of keys by their codes
bool read_all_keys(Json::Value &cfg) {
    for (const auto &[section, lists] : KEY_LISTS) {
        for (const auto &list : lists) {
            if (!read_keys(cfg[section][list], "\"" + section + "\", \"" + list + "\"")) {
                return false;
            }
        }
    }
    for (Json::Value &container : cfg["custom"]["keyContainers"]) {
        if (!container.isObject() || !container["keys"].isArray()) {
            continue; // custom::init() has a message for this
        }
        for (Json::Value &key : container["keys"]) {
            if (key.isObject() && key["keyCodes"].isArray() && !read_keys(key["keyCodes"], "\"custom\", \"keyCodes\"")) {
                return false;
            }
        }
    }
    return true;
}

bool update(Json::Value &cfg_default, Json::Value &cfg, const std::string &section = "") {
    if (!cfg.isObject()) {
        error_msg("config.json must begin with { and end with }", "Error reading configs");
        return false;
    }
    bool is_update = true;
    for (const auto &key : cfg.getMemberNames()) {
        if (cfg_default.isMember(key)) {
            if (!is_same_type(cfg_default[key], cfg[key])) {
                error_msg("Value type error in config.json: \"" + key + "\"", "Error reading configs");
                return false;
            }
            if (cfg_default[key].isArray() && !cfg_default[key].empty() && !is_key_list(section, key)) {
                for (Json::Value &v : cfg[key]) {
                    if (!is_same_type(cfg_default[key][0], v)) {
                        error_msg("Value type in array error in config.json: \"" + key + "\"", "Error reading configs");
                        return false;
                    }
                }
            }
            if (cfg_default[key].isObject()) {
                is_update &= update(cfg_default[key], cfg[key], key);
            } else {
                cfg_default[key] = cfg[key];
            }
        } else {
            cfg_default[key] = cfg[key];
        }
    }
    return is_update;
}

bool init() {
    while (true) {
        create_config();
        std::ifstream cfg_file("config.json", std::ifstream::binary);
        if (!cfg_file.good()) {
            break;
        }
        std::string cfg_string((std::istreambuf_iterator<char>(cfg_file)), std::istreambuf_iterator<char>()), error;
        Json::CharReaderBuilder cfg_builder;
        Json::CharReader *cfg_reader = cfg_builder.newCharReader();
        Json::Value cfg_read;
        if (!cfg_reader->parse(cfg_string.c_str(), cfg_string.c_str() + cfg_string.size(), &cfg_read, &error)) {
            delete cfg_reader;
            error_msg("Syntax error in config.json:\n" + error, "Error reading configs");
        } else {
            delete cfg_reader;
            if (update(cfg, cfg_read) && read_all_keys(cfg)) {
                break;
            }
        }
    }

    img_holder.clear();

    int mode = data::cfg["mode"].asInt();

    switch (mode) {
    case 1:
        return osu::init();
    case 2:
        return taiko::init();
    case 3:
        return ctb::init();
    case 4:
        return mania::init();
    case 5:
        return custom::init();
    default:
        error_msg("Mode value is not correct", "Error reading configs");
        return false;
    }
}

sf::Texture &load_texture(std::string path) {
    if (img_holder.find(path) == img_holder.end()) {
        while (!img_holder[path].loadFromFile(path)) {
            error_msg("Cannot find file " + path, "Error importing images");
        }
    }
    return img_holder[path];
}
}; // namespace data
