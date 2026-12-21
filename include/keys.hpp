#pragma once
// Names of keys for config.json, and which paw to show when several keys are held.
// Nothing here needs a window, so that it can be tested.

#include <algorithm>
#include <cctype>
#include <map>
#include <string>
#include <vector>

#include "json/json.h"

namespace keys {

// The code of a key from its name ("W", "space", "left"), or -1. The codes are those of Windows.
inline int code_of(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });

    if (name.size() == 1 && ((name[0] >= 'a' && name[0] <= 'z') || (name[0] >= '0' && name[0] <= '9'))) {
        return std::toupper(static_cast<unsigned char>(name[0]));
    }
    static const std::map<std::string, int> names = [] {
        std::map<std::string, int> n = {
            {"left click", 1}, {"right click", 2}, {"middle click", 4}, {"mouse4", 5}, {"mouse5", 6},
            {"backspace", 8}, {"tab", 9}, {"enter", 13}, {"shift", 16}, {"ctrl", 17}, {"control", 17}, {"alt", 18},
            {"pause", 19}, {"caps lock", 20}, {"capslock", 20}, {"esc", 27}, {"escape", 27}, {"space", 32}, {" ", 32},
            {"page up", 33}, {"pageup", 33}, {"page down", 34}, {"pagedown", 34}, {"end", 35}, {"home", 36},
            {"left", 37}, {"up", 38}, {"right", 39}, {"down", 40}, {"insert", 45}, {"delete", 46},
            {"num *", 106}, {"num +", 107}, {"num -", 109}, {"num .", 110}, {"num /", 111},
            {";", 186}, {"=", 187}, {",", 188}, {"-", 189}, {".", 190}, {"/", 191}, {"`", 192},
            {"[", 219}, {"\\", 220}, {"]", 221}, {"'", 222},
        };
        for (int i = 0; i <= 9; i++) {
            n["num " + std::to_string(i)] = 96 + i;
            n["num" + std::to_string(i)] = 96 + i;
        }
        for (int i = 1; i <= 15; i++) {
            n["f" + std::to_string(i)] = 111 + i;
        }
        return n;
    }();
    auto found = names.find(name);
    return found == names.end() ? -1 : found->second;
}

// Turns the names in a list of keys into codes. Returns what is wrong, or an empty string.
inline std::string to_codes(Json::Value &list) {
    for (Json::Value &key : list) {
        if (key.isString()) {
            int code = code_of(key.asString());
            if (code < 0) {
                return "There is no key with the name \"" + key.asString() + "\"";
            }
            key = code;
        } else if (!key.isInt() || key.asInt() < 0 || key.asInt() > 255) {
            return "This is not a key: " + key.toStyledString();
        }
    }
    return "";
}

// Remembers in which order keys were pressed. The current one is the last that is still held.
class Order {
    std::vector<unsigned long long> pressed_at;
    unsigned long long count = 0;

public:
    explicit Order(size_t size = 0) : pressed_at(size, 0) {}

    void set(size_t key, bool pressed) {
        if (!pressed) {
            pressed_at[key] = 0;
        } else if (pressed_at[key] == 0) {
            pressed_at[key] = ++count;
        }
    }

    // The position of the key, or -1 when none is held
    int current() const {
        auto last = std::max_element(pressed_at.begin(), pressed_at.end());
        return last == pressed_at.end() || *last == 0 ? -1 : static_cast<int>(last - pressed_at.begin());
    }
};

}; // namespace keys
