#pragma once
#include <memory>

struct SDL_Window;
struct SDL_Renderer;

namespace engine::core{
class Time;

class GameApp final{    
private:
    SDL_Window* window_ = nullptr;
    SDL_Renderer* sdl_renderer_ = nullptr;
    bool is_running_ = false;

    //引擎组件
    std::unique_ptr<engine::core::Time> time_;

public:
    GameApp();
    ~GameApp();

    void run();
    //删除拷贝和移动
    GameApp(const GameApp&) = delete;
    GameApp& operator=(const GameApp&) = delete;
    GameApp(GameApp&&) = delete;
    GameApp& operator=(GameApp&&) = delete;

private:
    [[nodiscard]] bool init();  //必须接受返回值
    void handleEvents();
    void update(float delta_time);
    void render();
    void close();

};
}