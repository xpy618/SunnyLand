#include "game_app.h"
#include "time.h"
#include "config.h"
#include "context.h"
#include "../resource/resource_manager.h"
#include "../render/renderer.h"
#include "../render/camera.h"
#include "../input/input_manager.h"
#include "../object/game_object.h"
#include "../component/sprite_component.h"
#include "../component/transform_component.h"
#include <stdexcept>
#include <SDL3/SDL.h>  //窗口，纯色图形，按键输入
#include <spdlog/spdlog.h>

namespace engine::core {

engine::object::GameObject game_object("test_game_object");

GameApp::GameApp() = default;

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
    while(is_running_){
        time_->update();
        float delta_time = time_->getDeltaTime();
        input_manager_->update();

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
    if(!initConfig()) return false;
    if(!initSDL()) return false;
    if(!initTime()) return false;
    if(!initResourceManager()) return false;
    if(!initRenderer()) return false;
    if(!initCamera()) return false;
    if(!initInputManager()) return false;

    if(!initContext()) return false;

    testResourceManager();

    is_running_ = true;
    spdlog::trace("GameApp::init success");
    testGameObject();
    return true;
}

bool GameApp::initConfig()
{
    try {
        config_ = std::make_unique<engine::core::Config>("assets/config.json");
    } catch (const std::exception& e) {
        spdlog::error("GameApp::initConfig() failed: {}", e.what());
        return false;
    }
    spdlog::trace("initConfig success");
    return true;
}

bool GameApp::initSDL()
{
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){  //叠写，返回值是bool值，初始化了窗口、渲染、键鼠+音频
        spdlog::error("SDL_Init failed");
        return false;
    }
    window_ = SDL_CreateWindow(config_->window_title_.c_str(), config_->window_width_, config_->window_height_, SDL_WINDOW_RESIZABLE);
    if(window_ == nullptr){
        spdlog::error("SDL_CreateWindow failed");
        return false;
    }
    sdl_renderer_ = SDL_CreateRenderer(window_, nullptr);
    if(sdl_renderer_ == nullptr){
        spdlog::error("SDL_CreateRenderer failed");
        return false;      
    }

    // 设置 VSync (开启 VSync：渲染器尽量等显示器刷新时再 present，减少画面撕裂。)
    int vsync_mode = config_->vsync_enabled_ ? SDL_RENDERER_VSYNC_ADAPTIVE : SDL_RENDERER_VSYNC_DISABLED;
    SDL_SetRenderVSync(sdl_renderer_, vsync_mode);
    spdlog::trace("VSync 设置为: {}", config_->vsync_enabled_ ? "Enabled" : "Disabled");

    /*设计逻辑分辨率
    （游戏内部按照 640 x 360 这个虚拟画布来画，SDL 最后再把它缩放到真实窗口大小）：
    1.坐标系统更稳定，游戏里可以一直按 640 x 360 的坐标思考
    2.适合像素风游戏
    */
    SDL_SetRenderLogicalPresentation(sdl_renderer_, config_->window_width_ / 2, config_->window_height_ / 2, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    spdlog::trace("SDL 初始化成功。");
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
        time_ = std::make_unique<engine::core::Time>();
    } catch (const std::exception& e) {
        spdlog::error("GameApp::initTime() failed: {}", e.what());
        return false;
    }
    time_->setTargetFPS(config_->target_fps_);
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
        camera_ = std::make_unique<engine::render::Camera>(glm::vec2(config_->window_width_ / 2, config_->window_height_ / 2));
    } catch (const std::exception& e) {
        spdlog::error("初始化相机失败: {}", e.what());
        return false;
    }
    spdlog::trace("相机初始化成功。");
    return true;
}

bool GameApp::initInputManager()
{
    try {
        input_manager_ = std::make_unique<engine::input::InputManager>(sdl_renderer_, config_.get());
    } catch (const std::exception& e) {
        spdlog::error("初始化输入管理器失败: {}", e.what());
        return false;
    }
    spdlog::trace("输入管理器初始化成功。");
    return true;
}

bool GameApp::initContext()
{
    try {
        context_ = std::make_unique<engine::core::Context>(*input_manager_, *renderer_, *camera_, *resource_manager_);
    } catch (const std::exception& e) {
        spdlog::error("初始化上下文失败: {}", e.what());
        return false;
    }
    return true;
}

void GameApp::handleEvents() {
    if (input_manager_->shouldQuit()) {
        spdlog::trace("GameApp 收到来自 InputManager 的退出请求。");
        is_running_ = false;
        return;
    }

    testInputManager();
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
    game_object.render(*context_);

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
void GameApp::testInputManager()
{
    std::vector<std::string> actions = {
        "move_up",
        "move_down",
        "move_left",
        "move_right",
        "jump",
        "attack",
        "pause",
        "MouseLeftClick",
        "MouseRightClick"
    };

    for (const auto& action : actions) {
        if (input_manager_->isActionPressed(action)) {
            spdlog::info(" {} 按下 ", action);
        }
        if (input_manager_->isActionReleased(action)) {
            spdlog::info(" {} 抬起 ", action);
        }
        if (input_manager_->isActionDown(action)) {
            spdlog::info(" {} 按下中 ", action);
        }
    }
}

void GameApp::testGameObject()
{
    game_object.addComponent<engine::component::TransformComponent>(glm::vec2(100, 100));
    game_object.addComponent<engine::component::SpriteComponent>("assets/textures/Props/big-crate.png", *resource_manager_, engine::utils::Alignment::CENTER);
    game_object.getComponent<engine::component::TransformComponent>()->setScale(glm::vec2(2.0f, 2.0f));
    game_object.getComponent<engine::component::TransformComponent>()->setRotation(30.0f);
}
}
