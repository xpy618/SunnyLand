#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3/SDL_render.h>
#include <glm/glm.hpp>

namespace engine::resource {
    
class TextureManager final{
    friend class ResourceManager;  //友元，可用private
private:
    //SDL资源使用智能指针不能默认delete，所以需要自定义删除器
    struct SDLTextureDeleter{
        void operator()(SDL_Texture* texture){  /*仿函数，没太懂*/
            if(texture){
                SDL_DestroyTexture(texture);
            }
        }
    };
    //容器
    std::unordered_map<std::string, std::unique_ptr<SDL_Texture, SDLTextureDeleter>> textures_;

    SDL_Renderer* renderer_ = nullptr;

public:
    explicit TextureManager(SDL_Renderer* renderer);

    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;
    TextureManager(TextureManager&&) = delete;
    TextureManager& operator=(TextureManager&&) = delete;

private:
    SDL_Texture* loadTexture(const std::string& file_path);
    SDL_Texture* getTexture(const std::string& file_path);
    glm::vec2 getTextureSize(const std::string& file_path);
    void unloadTexture(const std::string& file_path);
    void clearTextures();
};


}