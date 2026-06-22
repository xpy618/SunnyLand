#include "game_app.h"
#include "time.h"
#include "../resource/resource_manager.h"
#include "../render/renderer.h"
#include "../render/camera.h"
#include <stdexcept>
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

        // spdlog::info("delta_time: {}", delta_time);
    }
    close();
}

bool GameApp::init()
{
    spdlog::trace("GameApp::init...");
    if(!initSDL()) return false;
    if(!initTime()) return false;
    if(!initResourceManager()) return false;
    if(!initRenderer()) return false;
    if(!initCamera()) return false;

    testResourceManager();

    is_running_ = true;
    spdlog::trace("GameApp::init success");
    return true;
}

bool GameApp::initSDL()
{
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

    SDL_SetRenderLogicalPresentation(sdl_renderer_, 640, 360, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    spdlog::trace("SDL_Init success");
    return true;
}

bool GameApp::initTime()
{
    /*
    time_ = std::make_unique<Time>();约等于time_ = std::unique_ptr<Time>(new Time());
    1.在堆上创建一个 Time 对象。
    2.调用 Time::Time() 构造函数。
    3.如果构造成功，把这个对象交给 std::unique_ptr<Time> 管理。
    4.以后 unique_ptr 析构时，会自动 delete 这个 Time 对象。
    */
    try {
        time_ = std::make_unique<Time>();
    } catch (const std::exception& e) {
        spdlog::error("GameApp::initTime() failed: {}", e.what());
        return false;
    }
    spdlog::trace("initTime success");
    return true;
}

bool GameApp::initResourceManager()
{
    /*try catch ：不让程序直接崩掉，而是优雅失败*/
    try {
        resource_manager_ = std::make_unique<engine::resource::ResourceManager>(sdl_renderer_);
    } catch (const std::exception& e) {
        spdlog::error("GameApp::initResourceManager() failed: {}", e.what());
        return false;
    }
    spdlog::trace("initResourceManager success");
    return true;
}

bool GameApp::initRenderer() {
    try {
        renderer_ = std::make_unique<engine::render::Renderer>(sdl_renderer_, resource_manager_.get());
    } catch (const std::exception& e) {
        spdlog::error("初始化渲染器失败: {}", e.what());
        return false;
    }
    spdlog::trace("渲染器初始化成功。");
    return true;
}

bool GameApp::initCamera() {
    try {
        camera_ = std::make_unique<engine::render::Camera>(glm::vec2(640, 360));
    } catch (const std::exception& e) {
        spdlog::error("初始化相机失败: {}", e.what());
        return false;
    }
    spdlog::trace("相机初始化成功。");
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
    testCamera();
}

void GameApp::render()
{
    // 1. 清除屏幕
    renderer_->clearScreen();

    // 2. 具体渲染代码
    testRenderer();

    // 3. 更新屏幕显示
    renderer_->present();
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

// --- 测试用函数 ---
void GameApp::testResourceManager()
{
    resource_manager_->getTexture("assets/textures/Actors/eagle-attack.png");
    resource_manager_->getFont("assets/fonts/VonwaonBitmap-16px.ttf", 16);
    resource_manager_->getSound("assets/audio/button_click.wav");

    resource_manager_->unloadTexture("assets/textures/Actors/eagle-attack.png");
    resource_manager_->unloadFont("assets/fonts/VonwaonBitmap-16px.ttf", 16);
    resource_manager_->unloadSound("assets/audio/button_click.wav");
}

void GameApp::testRenderer()
{
    engine::render::Sprite sprite_world("assets/textures/Actors/frog.png");
    engine::render::Sprite sprite_ui("assets/textures/UI/buttons/Start1.png");
    engine::render::Sprite sprite_parallax("assets/textures/Layers/back.png");

    static float rotation = 0.0f;
    rotation += 0.5f;

    // 注意渲染顺序
    renderer_->drawParallax(*camera_, sprite_parallax, glm::vec2(100, 100), glm::vec2(0.5f, 0.5f), glm::bvec2(true, false));
    renderer_->drawSprite(*camera_, sprite_world, glm::vec2(200, 200), glm::vec2(1.0f, 1.0f), rotation);
    renderer_->drawUISprite(sprite_ui, glm::vec2(100, 100));

}

void GameApp::testCamera()
{
    auto key_state = SDL_GetKeyboardState(nullptr);
    if (key_state[SDL_SCANCODE_UP]) camera_->move(glm::vec2(0, -1));   
    if (key_state[SDL_SCANCODE_DOWN]) camera_->move(glm::vec2(0, 1));
    if (key_state[SDL_SCANCODE_LEFT]) camera_->move(glm::vec2(-1, 0));
    if (key_state[SDL_SCANCODE_RIGHT]) camera_->move(glm::vec2(1, 0));
}
}
