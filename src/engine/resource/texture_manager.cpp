#include "texture_manager.h"
#include <SDL3_image/SDL_image.h>
#include <spdlog/spdlog.h>
#include <stdexcept>  //异常库

namespace engine::resource {
TextureManager::TextureManager(SDL_Renderer *renderer) : renderer_(renderer) /*初始化列表*/
{
    if (renderer_ == nullptr) {
        throw std::runtime_error("TextureManager: Renderer is null");
    }
    spdlog::trace("TextureManager: Created");
}

SDL_Texture *TextureManager::loadTexture(const std::string &file_path)
{
    auto it = textures_.find(file_path);  //.find,找key
    if (it != textures_.end()) {
        return it->second.get();          //second,返回value
    }
    //优先it查询，没有则加载
    SDL_Texture * raw_texture = IMG_LoadTexture(renderer_, file_path.c_str());
    
    if (raw_texture == nullptr) {
        spdlog::error("加载纹理失败: {} : {}", file_path, SDL_GetError());
        return nullptr;  //只要return就必退出函数，nullptr适用指针
    }

    textures_.emplace(file_path, std::unique_ptr<SDL_Texture, SDLTextureDeleter>(raw_texture)); /*emplace专门传键值对*/
    spdlog::debug("成功加载并缓存纹理: {}", file_path);

    return raw_texture;
}

SDL_Texture *TextureManager::getTexture(const std::string &file_path)
{
    auto it = textures_.find(file_path);
    if (it != textures_.end()) {
        return it->second.get();
    }

    spdlog::warn("纹理未找到: {}", file_path);
    return loadTexture(file_path);
}

glm::vec2 TextureManager::getTextureSize(const std::string &file_path)
{
    // 获取纹理
    SDL_Texture *texture = getTexture(file_path);
    if (texture == nullptr) {
        spdlog::error("纹理未找到: {}", file_path);
        return glm::vec2(0);
    }
    // 获取纹理尺寸
    glm::vec2 size;
    if(!SDL_GetTextureSize(texture, &size.x, &size.y)) {
        spdlog::error("获取纹理尺寸失败: {}", file_path);
        return glm::vec2(0);
    }
    return size;
}

void TextureManager::unloadTexture(const std::string &file_path)
{
    auto it = textures_.find(file_path);
    if (it != textures_.end()) {
        spdlog::debug("卸载纹理: {}", file_path);
        textures_.erase(it);
    } else {
        spdlog::warn("纹理未找到: {}", file_path);
    }
}

void TextureManager::clearTextures()
{
    if (!textures_.empty()) {  //empty判空
        spdlog::debug("正在清除所有 {} 个缓存的纹理。", textures_.size());
        textures_.clear();     //容器自带函数，清空键值对
    }
}

}