#pragma once

#include "bronks/core/window.h"
#include <glm/vec2.hpp>
#include <unordered_map>

namespace BronksGL
{
    
class InputManager
{
public:
    InputManager(Window &window);

    void register_key_callback(const int key, std::function<void(int)> callback);
    void register_click_callback(const int click, std::function<void(int)> callback);
    void register_cursor_pos_callback(std::function<void(glm::vec2)> callback);
    void register_scroll_callback(std::function<void(glm::vec2)> callback);

    std::unordered_map<int, std::function<void(int)>> key_callbacks;
    std::unordered_map<int, std::function<void(int)>> click_callbacks;
    std::function<void(glm::vec2)> cursor_pos_callback;
    std::function<void(glm::vec2)> scroll_callback;
};

} // namespace BronksGL
