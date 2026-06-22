#pragma once 
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>      //for std::pair
#include <functional>   //for std::hash
#include <SDL3_ttf/SDL_ttf.h>

namespace engine::resource {

using FontKey = std::pair<std::string, int>;  //using关键字：定义别名

struct FontKeyHash {
    std::size_t operator()(const FontKey& key) const {
        std::hash<std::string> string_hasher;
        std::hash<int> int_hasher;
        return string_hasher(key.first) ^ int_hasher(key.second);
    }
};

class FontManager final{
    friend class ResourceManager;
private:
    struct SDLFontDeleter{
        void operator()(TTF_Font* font) const{    /*struct自定数据类型+operator仿函数*/
            if (font){
                TTF_CloseFont(font);
            }
        }
    };

    //键+值（智能指针）+哈希转换器（自定义键无法自动转）
    std::unordered_map<FontKey, std::unique_ptr<TTF_Font, SDLFontDeleter>, FontKeyHash> fonts_;
public:
    FontManager();
    ~FontManager();

    FontManager(const FontManager&) = delete;
    FontManager& operator=(const FontManager&) = delete;
    FontManager(FontManager&&) = delete;
    FontManager& operator=(FontManager&&) = delete;
private:
    TTF_Font* loadFont(const std::string& file_path, int point_size);
    TTF_Font* getFont(const std::string& file_path, int point_size);
    void unloadFont(const std::string& file_path, int point_size);
    void clearFonts();
};
}