#include "font_manager.h"
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace engine::resource {
FontManager::FontManager()
{
    if (!TTF_WasInit() && !TTF_Init()) 
    {
    throw std::runtime_error("FontManager 错误: TTF_Init 失败：" + std::string(SDL_GetError()));
    }
    spdlog::trace("FontManager 构造成功。");
}

FontManager::~FontManager()
{
    if (!fonts_.empty()) {
        spdlog::debug("FontManager 不为空，调用 clearFonts 处理清理逻辑。");
        clearFonts();       
    }
    TTF_Quit();
    spdlog::trace("FontManager 析构成功。");
}

TTF_Font *FontManager::loadFont(const std::string &file_path, int point_size)
{
    if (point_size <= 0) {
        spdlog::error("无法加载字体 '{}'：无效的点大小 {}。", file_path, point_size);
        return nullptr;
    }

    FontKey key = {file_path, point_size};

    auto it = fonts_.find(key);
    if (it != fonts_.end()) {
        return it->second.get();
    }

    spdlog::debug("加载字体 '{}'，大小 {}。", file_path, point_size);
    TTF_Font* raw_font = TTF_OpenFont(file_path.c_str(), point_size);
    if (!raw_font) {
        spdlog::error("无法加载字体 '{}':{}", file_path, SDL_GetError());
        return nullptr;
    }

    fonts_.emplace(key, std::unique_ptr<TTF_Font, SDLFontDeleter>(raw_font));
    spdlog::debug("字体 '{}' 加载成功。", file_path);
    return raw_font;
}

TTF_Font *FontManager::getFont(const std::string &file_path, int point_size)
{
    FontKey key = {file_path, point_size};

    auto it = fonts_.find(key);
    if (it != fonts_.end()) {
        return it->second.get();
    }
    spdlog::warn("字体 '{}'，大小 {} 未找到。", file_path, point_size);
    return loadFont(file_path, point_size);
}

void FontManager::unloadFont(const std::string &file_path, int point_size)
{
    FontKey key = {file_path, point_size};

    auto it = fonts_.find(key);
    if (it != fonts_.end()) {
        fonts_.erase(it);
        spdlog::debug("字体 '{}'，大小 {} 卸载成功。", file_path, point_size);
    } else {
        spdlog::warn("字体 '{}'，大小 {} 未找到，无法卸载。", file_path, point_size);
    }
}

void FontManager::clearFonts()
{
    if(!fonts_.empty()) {
        spdlog::debug("正在清理所有 {} 个缓存的字体。", fonts_.size());
        fonts_.clear();
    }
}
}