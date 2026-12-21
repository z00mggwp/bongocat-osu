#include "header.hpp"

namespace ctb {
Json::Value left_key_value, right_key_value, dash_key_value;
sf::Sprite bg, mid, left, right, dash, up;

keys::Order order(2); // left, right

bool init() {
    // getting configs
    Json::Value ctb = data::cfg["catch"];

    bool chk[256];
    std::fill(chk, chk + 256, false);
    left_key_value = ctb["left"];
    for (Json::Value &v : left_key_value) {
        chk[v.asInt()] = true;
    }
    right_key_value = ctb["right"];
    for (Json::Value &v : right_key_value) {
        if (chk[v.asInt()]) {
            data::error_msg("Overlapping osu!catch keybinds", "Error reading configs");
            return false;
        }
    }
    dash_key_value = ctb["dash"];

    // importing sprites
    bg.setTexture(data::load_texture("img/catch/bg.png"));
    mid.setTexture(data::load_texture("img/catch/mid.png"));
    left.setTexture(data::load_texture("img/catch/left.png"));
    right.setTexture(data::load_texture("img/catch/right.png"));
    dash.setTexture(data::load_texture("img/catch/dash.png"));
    up.setTexture(data::load_texture("img/catch/up.png"));

    return true;
}

void draw() {
    get_window().draw(bg);
    
    // drawing left-right keypresses
    order.set(0, input::is_any_pressed(left_key_value));
    order.set(1, input::is_any_pressed(right_key_value));

    switch (order.current()) {
    case 0:
        get_window().draw(left);
        break;
    case 1:
        get_window().draw(right);
        break;
    default:
        get_window().draw(mid);
    }

    bool is_dash = false;
    for (Json::Value &v : dash_key_value) {
        if (input::is_pressed(v.asInt())) {
            get_window().draw(dash);
            is_dash = true;
            break;
        }
    }
    if (!is_dash) {
        get_window().draw(up);
    }
}
}; // namespace ctb
