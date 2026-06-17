#include "game_app.h"
#include "time.h"
#include <SDL3/SDL.h>  //窗口，纯色图形，按键输入
#include <spdlog/spdlog.h>

namespace engine::core {

GameApp::GameApp()
{
    time_ = std::make_unique<Time>();
}

GameApp::~GameApp()
{
    if (is_running_){ //problem
        spdlog::warn("~GameApp() is_running_");
        close();
    }
}

void GameApp::run()
{
    if (!init()){
        spdlog::error("GameApp::run() init failed");
        return;
    }
    time_->setTargetFPS(144);  //临时
    while(is_running_){
        time_->update();
        float delta_time = time_->getDeltaTime();

        handleEvents();
        update(delta_time);
        render();

        spdlog::info("delta_time: {}", delta_time);
    }
    close();
}

bool GameApp::init()
{
    spdlog::trace("GameApp::init");
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){  //叠写，返回值是bool值，初始化了窗口、渲染、键鼠+音频
        spdlog::error("SDL_Init failed");
        return false;
    }
    window_ = SDL_CreateWindow("SunnyLand", 1280, 720, SDL_WINDOW_RESIZABLE);
    if(window_ == nullptr){
        spdlog::error("SDL_CreateWindow failed");
        return false;
    }
    sdl_renderer_ = SDL_CreateRenderer(window_, nullptr);
    if(sdl_renderer_ == nullptr){
        spdlog::error("SDL_CreateRenderer failed");
        return false;      
    }
    is_running_ = true;
    return true;
}

void GameApp::handleEvents()
{
    SDL_Event event;
    while(SDL_PollEvent(&event)){
        if (event.type == SDL_EVENT_QUIT){
            is_running_ = false;
        }
    }
}

void GameApp::update(float /*delta_time*/)
{
    //todo
}

void GameApp::render()
{
    //todo
}

void GameApp::close()
{
    spdlog::trace("GameApp::close");
    if(sdl_renderer_ != nullptr){
        SDL_DestroyRenderer(sdl_renderer_);
        sdl_renderer_ = nullptr;
    }
    if(window_ != nullptr){
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    SDL_Quit();
    is_running_ = false;
    }

}
