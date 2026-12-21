#include "header.hpp"

#include <filesystem>

#if !defined(__unix__) && !defined(__unix)
#include <windows.h>
#endif

// Not a global object: SFML has to be ready first, and the order of global objects is by chance.
sf::RenderWindow &get_window() {
    static sf::RenderWindow window;
    return window;
}

// The pictures and config.json are next to the program, but a shortcut can start it elsewhere.
void find_files() {
    namespace fs = std::filesystem;
    std::error_code error;
    if (fs::exists("img", error)) {
        return;
    }
#if defined(__unix__) || defined(__unix)
    fs::path folder = fs::read_symlink("/proc/self/exe", error).parent_path();
#else
    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(NULL, path, MAX_PATH);
    fs::path folder = fs::path(path).parent_path();
#endif
    if (fs::exists(folder / "img", error)) {
        fs::current_path(folder, error);
    }
}

#if defined(__unix__) || defined(__unix)
int main(int argc, char ** argv) {
#else
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
#endif

    find_files();
    get_window().create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Bongo Cat for osu!", sf::Style::Titlebar | sf::Style::Close);
    get_window().setFramerateLimit(MAX_FRAMERATE);

    // loading configs
    while (!data::init()) {
        continue;
    }

    // initialize input
    if (!input::init()) {
        return EXIT_FAILURE;
    }

    bool is_reload = false;
    bool is_show_input_debug = false;

    while (get_window().isOpen()) {
        sf::Event event;
        while (get_window().pollEvent(event)) {
            switch (event.type) {
            case sf::Event::Closed:
                get_window().close();
                break;

            case sf::Event::KeyPressed:
                // get reload config prompt
                if (event.key.code == sf::Keyboard::R && event.key.control) {
                    if (!is_reload) {
                        while (!data::init()) {
                            continue;
                        }
                        input::load_config();
                    }
                    is_reload = true;
                    break;
                }

                // toggle joystick debug panel
                if (event.key.code == sf::Keyboard::D && event.key.control) {
                    is_show_input_debug = !is_show_input_debug;
                    break;
                }

            default:
                is_reload = false;
            }
        }

        int mode = data::cfg["mode"].asInt();

        Json::Value rgb = data::cfg["decoration"]["rgb"];
        int red_value = rgb[0].asInt();
        int green_value = rgb[1].asInt();
        int blue_value = rgb[2].asInt();
        int alpha_value = rgb.size() == 3 ? 255 : rgb[3].asInt();

        get_window().clear(sf::Color(red_value, green_value, blue_value, alpha_value));
        switch (mode) {
        case 1:
            osu::draw();
            break;
        case 2:
            taiko::draw();
            break;
        case 3:
            ctb::draw();
            break;
        case 4:
            mania::draw();
            break;
        case 5:
            custom::draw();
        }

        if (is_show_input_debug) {
            input::drawDebugPanel();
        }

        get_window().display();
    }

    input::cleanup();
    data::cleanup();
    return 0;
}

