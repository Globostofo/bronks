#include "bronks/input/inputmanager.h"

BronksGL::InputManager::InputManager(Window &window)
{
    glfwSetWindowUserPointer(window.get_native_window(), this);
    
    glfwSetKeyCallback(window.get_native_window(), [](GLFWwindow *window, int key, int, int action, int) {
        InputManager *m = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
        std::unordered_map<int, std::function<void(int)>>::iterator it = m->key_callbacks.find(key);
        if (it != m->key_callbacks.end())
            it->second(action);
    });

    glfwSetMouseButtonCallback(window.get_native_window(), [](GLFWwindow *window, int button, int action, int) {
        InputManager *m = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
        std::unordered_map<int, std::function<void(int)>>::iterator it = m->click_callbacks.find(button);
        if (it != m->click_callbacks.end())
            it->second(action);
    });

    glfwSetCursorPosCallback(window.get_native_window(), [](GLFWwindow *window, double x, double y) {
        InputManager *m = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
        if (m->cursor_pos_callback)
            m->cursor_pos_callback({x, y});
    });

    glfwSetScrollCallback(window.get_native_window(), [](GLFWwindow *window, double x, double y) {
        InputManager *m = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
        if (m->scroll_callback)
            m->scroll_callback({x, y});
    });
}

void BronksGL::InputManager::register_key_callback(const int key, std::function<void(int)> callback)
{
    key_callbacks[key] = callback;
}

void BronksGL::InputManager::register_click_callback(const int click, std::function<void(int)> callback)
{
    click_callbacks[click] = callback;
}

void BronksGL::InputManager::register_cursor_pos_callback(std::function<void(glm::vec2)> callback)
{
    cursor_pos_callback = callback;
}

void BronksGL::InputManager::register_scroll_callback(std::function<void(glm::vec2)> callback)
{
    scroll_callback = callback;
}
