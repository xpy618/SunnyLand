#include "renderer.h"
#include "../resource/resource_manager.h"
#include "camera.h"
#include "sprite.h"
#include <SDL3/SDL.h>
#include <stdexcept>
#include <spdlog/spdlog.h>

namespace engine::render {
Renderer::Renderer(SDL_Renderer *sdl_renderer, engine::resource::ResourceManager *resourceManager)
    : renderer_(sdl_renderer), resource_manager_(resourceManager)
{
    spdlog::trace("构造 Renderer...");
    if(renderer_ == nullptr){
        throw std::runtime_error("Renderer is null");
    }
    if(resource_manager_ == nullptr){
        throw std::runtime_error("ResourceManager is null");
    }
    setDrawColor(255, 255, 255, 255);
    spdlog::trace("Renderer 构造成功");
}

void Renderer::drawSprite(const Camera &camera, const Sprite &sprite, const glm::vec2 &position, const glm::vec2 &scale, double angle)
{
    /*获取资源*/
    auto texture = resource_manager_->getTexture(sprite.getTextureId());
    if (texture == nullptr) {
        spdlog::error("无法为 ID {} 获取纹理。", sprite.getTextureId());
        return;
    }

    /*获取源矩形*/
    auto src_rect = getSpriteRect(sprite);
    if (!src_rect.has_value()) {
        spdlog::error("无法获取纹理 {} 的矩形。", sprite.getTextureId());
        return;
    }

    /*坐标转换*/
    glm::vec2 position_screen = camera.worldToScreen(position);

    /*缩放+得到目标矩形*/
    float scaled_w = src_rect.value().w * scale.x;
    float scaled_h = src_rect.value().h * scale.y;
    SDL_FRect dest_rect = {
        position_screen.x,
        position_screen.y,
        scaled_w,
        scaled_h
    };

    /*超出屏幕不绘制*/
    if (!isRectInViewport(camera, dest_rect)) {  
        return;
    }

    /*绘制*/
    if (!SDL_RenderTextureRotated(renderer_, texture, &src_rect.value(), &dest_rect, angle, NULL, sprite.isFlipped() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)) {
        spdlog::error("SDL_RenderCopyExF Error: {}", SDL_GetError());
    }
}

void Renderer::drawParallax(const Camera &camera, const Sprite &sprite, const glm::vec2 &position, const glm::vec2 &scroll_factor, const glm::bvec2 &repeat, const glm::vec2 &scale)
{
    auto texture = resource_manager_->getTexture(sprite.getTextureId());
    if (texture == nullptr) {
        spdlog::error("无法为 ID {} 获取纹理。", sprite.getTextureId());
        return;
    }

    auto src_rect = getSpriteRect(sprite);
    if (!src_rect.has_value()) {
        spdlog::error("无法获取纹理 {} 的矩形。", sprite.getTextureId());
        return;
    }

    glm::vec2 position_screen = camera.worldToScreenWithParallax(position, scroll_factor);

    float scaled_tex_w = src_rect.value().w * scale.x;
    float scaled_tex_h = src_rect.value().h * scale.y;

    glm::vec2 start, stop;
    glm::vec2 viewport_size = camera.getViewportSize();

    if (repeat.x) {     /*repeat"瓷砖"*/
        start.x = glm::mod(position_screen.x, scaled_tex_w) - scaled_tex_w;  /*计算背景错开了多少+让第一张图从屏幕外开始画*/
        stop.x = viewport_size.x;
    } else {
        start.x = position_screen.x;
        stop.x = glm::min(position_screen.x + scaled_tex_w, viewport_size.x);
    }
    if (repeat.y) {
        start.y = glm::mod(position_screen.y, scaled_tex_h) - scaled_tex_h;
        stop.y = viewport_size.y;
    }else {
        start.y = position_screen.y;
        stop.y = glm::min(position_screen.y + scaled_tex_h, viewport_size.y);
    }

     for (float y = start.y; y < stop.y; y += scaled_tex_h) {
        for (float x = start.x; x < stop.x; x += scaled_tex_w) {
            SDL_FRect dest_rect = {x, y, scaled_tex_w, scaled_tex_h};
            if (!SDL_RenderTexture(renderer_, texture, nullptr, &dest_rect)) {
                spdlog::error("渲染视差纹理失败(ID: {}):{}", sprite.getTextureId(), SDL_GetError());
                return;
            }
        }
    }
}

void Renderer::drawUISprite(const Sprite &sprite, const glm::vec2 &position, const std::optional<glm::vec2> &size)  /*直接传屏幕坐标*/
{
    auto texture = resource_manager_->getTexture(sprite.getTextureId());
    if (texture == nullptr) {
        spdlog::error("无法为 ID {} 获取纹理。", sprite.getTextureId());
        return;
    }

    auto src_rect = getSpriteRect(sprite);
    if (!src_rect.has_value()) {
        spdlog::error("无法获取纹理 {} 的矩形。", sprite.getTextureId());
        return;
    }

    SDL_FRect dest_rect = {position.x, position.y, 0, 0};
    if (size.has_value()) {
        dest_rect.w = size.value().x;
        dest_rect.h = size.value().y;
    } else {
        dest_rect.w = src_rect.value().w;
        dest_rect.h = src_rect.value().h;
    }

    if (!SDL_RenderTextureRotated(renderer_, texture, &src_rect.value(), &dest_rect, 0.0, nullptr, sprite.isFlipped() ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)) {
        spdlog::error("渲染 UI Sprite 失败 (ID: {}): {}", sprite.getTextureId(), SDL_GetError());
    }
}

void Renderer::present() /*Clear → 绘制(后台缓冲区) → Present(翻新画布)*/
{
    SDL_RenderPresent(renderer_);
}

void Renderer::clearScreen()
{
    if (!SDL_RenderClear(renderer_)) {
        spdlog::error("SDL_RenderClear Error: {}", SDL_GetError());
    }
}

void Renderer::setDrawColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    if (!SDL_SetRenderDrawColor(renderer_, r, g, b, a)) {
        spdlog::error("SDL_SetRenderDrawColor Error: {}", SDL_GetError());
    }
}

void Renderer::setDrawcolorFloat(float r, float g, float b, float a)
{
    if (!SDL_SetRenderDrawColorFloat(renderer_, r, g, b, a)) {
        spdlog::error("SDL_SetRenderDrawColorFloat Error: {}", SDL_GetError());
    }
}

std::optional<SDL_FRect> Renderer::getSpriteRect(const Sprite &sprite)
{
    SDL_Texture *texture = resource_manager_->getTexture(sprite.getTextureId());
    if (texture == nullptr) {
        spdlog::error("无法为 ID {} 获取纹理。", sprite.getTextureId());
        return std::nullopt;
    }

    auto src_rect = sprite.getSourceRect();
    if (src_rect.has_value()) {
        if (src_rect.value().w <= 0 || src_rect.value().h <= 0) {
            spdlog::error("纹理 {} 的矩形无效。", sprite.getTextureId());
            return std::nullopt;
        }
        return src_rect;
    } else {
        SDL_FRect result = {0,0,0,0}; /*x,y,w,h*/
        /*SDL_GetTextureSize 不是通过返回值把宽高返回给你，而是通过参数“写出来”*/
        if (!SDL_GetTextureSize(texture, &result.w, &result.h)) {
            spdlog::error("无法获取纹理尺寸,ID: {}", sprite.getTextureId());
            return std::nullopt;
        }
        return result; 
    }
}

bool Renderer::isRectInViewport(const Camera &camera, const SDL_FRect &rect)
{
    glm::vec2 viewport_size = camera.getViewportSize();
    return rect.x + rect.w >= 0 && rect.x <= viewport_size.x &&     // 相当于 AABB碰撞检测
           rect.y + rect.h >= 0 && rect.y <= viewport_size.y;
}
}