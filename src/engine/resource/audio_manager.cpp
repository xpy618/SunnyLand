#include "audio_manager.h"
#include <spdlog/spdlog.h>
#include <stdexcept>  //for std::runtime_error

namespace engine::resource {
AudioManager::AudioManager()
{
    MIX_InitFlags flags = MIX_INIT_OGG | MIX_INIT_MP3;
    if ((Mix_Init(flags) & flags) != flags) {
        throw std::runtime_error("AudioManager 错误: Mix_Init 失败: " + std::string(SDL_GetError()));
    }

    if (!Mix_OpenAudio(0, nullptr)) {
        Mix_Quit(); // 如果OpenAudio失败，先清理Mix_Init，再抛出异常
        throw std::runtime_error("AudioManager 错误: Mix_OpenAudio 失败: " + std::string(SDL_GetError()));
    }
    spdlog::trace("AudioManager 构造成功。");

}

AudioManager::~AudioManager()
{
    //停止所有音频播放
    Mix_HaltChannel(-1);
    Mix_HaltMusic();

    clearSounds();
    clearMusic();

    Mix_CloseAudio();
    Mix_Quit();
    spdlog::trace("AudioManager 析构成功。");
}

Mix_Chunk *AudioManager::loadSound(const std::string &file_path)
{
    auto it = sounds_.find(file_path);
    if (it != sounds_.end()) {
        return it->second.get();
    }

    spdlog::debug("加载音效: {}", file_path);
    Mix_Chunk *raw_chunk = Mix_LoadWAV(file_path.c_str());
    if (raw_chunk == nullptr) {
        spdlog::error("加载音效失败: {}", file_path);
        return nullptr;
    }

    sounds_.emplace(file_path, std::unique_ptr<Mix_Chunk, SDLMixChunkDeleter>(raw_chunk));
    spdlog::debug("加载并缓存音效成功: {}", file_path);
    return raw_chunk;
}

Mix_Chunk *AudioManager::getSound(const std::string &file_path)
{
    auto it = sounds_.find(file_path);
    if (it != sounds_.end()) {
        return it->second.get();
    }
    spdlog::warn("音效未找到: {}", file_path);
    return loadSound(file_path);
}

void AudioManager::unloadSound(const std::string &file_path)
{
    auto it = sounds_.find(file_path);
    if (it != sounds_.end()) {
        spdlog::debug("卸载音效: {}", file_path);
        sounds_.erase(it);
    } else {
        spdlog::warn("音效未找到: {}", file_path);
    }
}

void AudioManager::clearSounds()
{
    if (!sounds_.empty()) {
        spdlog::debug("正在清除所有 {} 个缓存的音效。", sounds_.size());
        sounds_.clear();
    }
}

Mix_Music *AudioManager::loadMusic(const std::string &file_path)
{
    auto it = music_.find(file_path);
    if (it != music_.end()) {
        return it->second.get();
    }

    spdlog::debug("加载音乐: {}", file_path);
    Mix_Music *raw_music = Mix_LoadMUS(file_path.c_str());
    if (raw_music == nullptr) {
        spdlog::error("加载音乐失败: {}", file_path);
        return nullptr;
    }

    music_.emplace(file_path, std::unique_ptr<Mix_Music, SDLMixMusicDeleter>(raw_music));
    spdlog::debug("加载并缓存音乐成功: {}", file_path);
    return raw_music;
}

Mix_Music *AudioManager::getMusic(const std::string &file_path)
{
    auto it = music_.find(file_path);
    if (it != music_.end()) {
        return it->second.get();
    }
    spdlog::warn("音乐未找到: {}", file_path);
    return loadMusic(file_path);
}

void AudioManager::unloadMusic(const std::string &file_path)
{
    auto it = music_.find(file_path);
    if (it != music_.end()) {
        spdlog::debug("卸载音乐: {}", file_path);
        music_.erase(it);
    } else {
        spdlog::warn("音乐未找到: {}", file_path);
    }
}

void AudioManager::clearMusic()
{
    if (!music_.empty()) {
        spdlog::debug("正在清除所有 {} 个缓存的音乐。", music_.size());
        music_.clear();
    }
}

void AudioManager::clearAudio()
{
    clearSounds();
    clearMusic();
}

}