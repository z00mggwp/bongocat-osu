#include "header.hpp"

namespace taiko {
Json::Value rim_key_value[2], centre_key_value[2];
sf::Sprite bg, up[2], rim[2], centre[2];

keys::Order order[2] = {keys::Order(2), keys::Order(2)}; // rim, centre

bool init() {
    // getting configs
    bool chk[256];
    std::fill(chk, chk + 256, false);
    Json::Value taiko = data::cfg["taiko"];

    rim_key_value[0] = taiko["leftRim"];
    for (Json::Value &v : rim_key_value[0]) {
        chk[v.asInt()] = true;
    }
    centre_key_value[0] = taiko["leftCentre"];
    for (Json::Value &v : centre_key_value[0]) {
        if (chk[v.asInt()]) {
            data::error_msg("Overlapping osu!taiko keybinds", "Error reading configs");
            return false;
        }
    }

    std::fill(chk, chk + 256, false);
    rim_key_value[1] = taiko["rightRim"];
    for (Json::Value &v : rim_key_value[1]) {
        chk[v.asInt()] = true;
    }
    centre_key_value[1] = taiko["rightCentre"];
    for (Json::Value &v : centre_key_value[1]) {
        if (chk[v.asInt()]) {
            data::error_msg("Overlapping osu!taiko keybinds", "Error reading configs");
            return false;
        }
    }

    // importing sprites
    bg.setTexture(data::load_texture("img/taiko/bg.png"));
    up[0].setTexture(data::load_texture("img/taiko/leftup.png"));
    rim[0].setTexture(data::load_texture("img/taiko/leftrim.png"));
    centre[0].setTexture(data::load_texture("img/taiko/leftcentre.png"));
    up[1].setTexture(data::load_texture("img/taiko/rightup.png"));
    rim[1].setTexture(data::load_texture("img/taiko/rightrim.png"));
    centre[1].setTexture(data::load_texture("img/taiko/rightcentre.png"));

    return true;
}

void draw() {
    get_window().draw(bg);

    // 0 for left side, 1 for right side
    for (int i = 0; i < 2; i++) {
        order[i].set(0, input::is_any_pressed(rim_key_value[i]));
        order[i].set(1, input::is_any_pressed(centre_key_value[i]));

        switch (order[i].current()) {
        case 0:
            get_window().draw(rim[i]);
            break;
        case 1:
            get_window().draw(centre[i]);
            break;
        default:
            get_window().draw(up[i]);
        }
    }
}
}; // namespace taiko
