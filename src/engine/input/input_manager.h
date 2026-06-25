#pragma once
#include <string>
#include <unordered_map>  /*高速+无序*/
#include <vector>         /*简单+轻量*/
#include <SDL3/SDL_render.h>
#include <glm/vec2.hpp>
#include <variant>        /*容纳不同数据类型*/

namespace engine::core{
    class Config;
}

namespace engine::input{

enum class ActionState{  /*互斥，单一有限状态标识，状态机专用*/
    INACTIVE,
    PRESSED_THIS_FRAME,
    HELD_DOWN,
    RELEASED_THIS_FRAME
};

class InputManager final{
private:
    SDL_Renderer* sdl_renderer_;
    std::unordered_map<std::string, std::vector<std::string>> actions_to_keyname_map_;     /*值为vector，可一对多*/
    std::unordered_map<std::variant<SDL_Scancode, Uint32>, std::vector<std::string>> input_to_actions_map_;   /*自动转换数据类型*/

    std::unordered_map<std::string, ActionState> action_states_;    

    bool should_quit_ = false;
    glm::vec2 mouse_position_;
public:
    InputManager(SDL_Renderer* sdl_renderer, const engine::core::Config* config); /*指针vs引用：指针可传nullptr，需判空*/

    void update();

    bool isActionDown(const std::string& action_name) const;
    bool isActionPressed(const std::string& action_name) const;
    bool isActionReleased(const std::string& action_name) const;

    bool shouldQuit() const;
    void setShouldQuit(bool should_quit);

    glm::vec2 getMousePosition() const;
    glm::vec2 getLogicalMousePosition() const;    /*逻辑坐标，应对屏幕缩放*/
private:
    void processEvent(const SDL_Event& event);
    void initializeMappings(const engine::core::Config* config);

    void updateActionState(const std::string& action_name, bool is_input_active, bool is_repeat_event); 
    SDL_Scancode scancodeFromString(const std::string& key_name);                          
    Uint32 mouseButtonUint32FromString(const std::string& button_name);
};
    
}
