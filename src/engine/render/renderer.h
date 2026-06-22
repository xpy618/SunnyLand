#pragma once
#include "sprite.h"
#include <string>
#include <optional>
#include <glm/glm.hpp>

struct SDL_Renderer;  //能前向声明就不引头文件
struct SDL_FRect;

namespace engine::resource{
    class ResourceManager;
}

namespace engine::render{
class Camera;

class Renderer final{
private:
    SDL_Renderer* renderer_;
    engine::resource::ResourceManager* resource_manager_;  //使用裸指针因为不管理生命周期

public:
    Renderer(SDL_Renderer* sdl_renderer, engine::resource::ResourceManager* resourceManager);

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    void drawSprite(const Camera& camera, const Sprite& sprite, const glm::vec2& position,   /*传引用是避免拷贝，相当于借给函数*/
                    const glm::vec2& scale = {1.0f, 1.0f}, double angle = 0.0f);

    void drawParallax(const Camera& camera, const Sprite& sprite, const glm::vec2& position, 
                      const glm::vec2& scroll_factor, const glm::bvec2& repeat = {true, true}, const glm::vec2& scale = {1.0f, 1.0f});

    void drawUISprite(const Sprite& sprite, const glm::vec2& position, const std::optional<glm::vec2>& size = std::nullopt);

    void present();
    void clearScreen();

    void setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);
    void setDrawcolorFloat(float r, float g, float b, float a = 1.0f);

    SDL_Renderer* getSDLRenderer() const { return renderer_; }

private:
    std::optional<SDL_FRect> getSpriteRect(const Sprite& sprite);
    bool isRectInViewport(const Camera& camera, const SDL_FRect& rect);
};

}