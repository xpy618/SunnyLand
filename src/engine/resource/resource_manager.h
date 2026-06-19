#pragma once
#include <memory>  //to 智能指针
#include <string>  
#include <glm/glm.hpp>

struct SDL_Renderer;
struct SDL_Texture;
struct Mix_Chunk;
struct Mix_Music;
struct TTF_Font;

namespace engine::resource {

class TextureManager;
class AudioManager;
class FontManager;

class ResourceManager final{
private:
    std::unique_ptr<TextureManager> texture_manager_;
    std::unique_ptr<AudioManager> audio_manager_;
    std::unique_ptr<FontManager> font_manager_;
public:
    explicit ResourceManager(SDL_Renderer* renderer);  //单一参数可用 -> 防隐式转换
    ~ResourceManager();  //前向声明类 + 智能指针，须显式声明析构函数

    void clear();

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;

    //---统一资源访问接口---
    //--Texture--
    SDL_Texture* loadTexture(const std::string& file_path);
    SDL_Texture* getTexture(const std::string& file_path);
    void unloadTexture(const std::string& file_path);
    glm::vec2 getTextureSize(const std::string& file_path);
    void clearTextures();

    //--Sound--
    Mix_Chunk* loadSound(const std::string& file_path);
    Mix_Chunk* getSound(const std::string& file_path);
    void unloadSound(const std::string& file_path);
    void clearSounds();

    //--Music--
    Mix_Music* loadMusic(const std::string& file_path);
    Mix_Music* getMusic(const std::string& file_path);
    void unloadMusic(const std::string& file_path);
    void clearMusic();

    //--Font--
    TTF_Font* loadFont(const std::string& file_path, int point_size);
    TTF_Font* getFont(const std::string& file_path, int point_size);
    void unloadFont(const std::string& file_path, int point_size);
    void clearFonts();


};

}