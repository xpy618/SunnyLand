#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3_mixer/SDL_mixer.h>

namespace engine::resource {

class AudioManager final{
    friend class ResourceManager;
private:
    struct SDLMixChunkDeleter {
        void operator()(Mix_Chunk* chunk) const {
            if (chunk) {
                Mix_FreeChunk(chunk);
            }
        }
    };

    struct SDLMixMusicDeleter {
        void operator()(Mix_Music* music) const {
            if (music) {
                Mix_FreeMusic(music);
            }
        }
    };

    std::unordered_map<std::string, std::unique_ptr<Mix_Chunk, SDLMixChunkDeleter>> sounds_;
    std::unordered_map<std::string, std::unique_ptr<Mix_Music, SDLMixMusicDeleter>> music_;

public:
    AudioManager();
    ~AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;
    AudioManager(AudioManager&&) = delete;
    AudioManager& operator=(AudioManager&&) = delete;

private:
    Mix_Chunk* loadSound(const std::string& file_path);
    Mix_Chunk* getSound(const std::string& file_path);
    void unloadSound(const std::string& file_path);
    void clearSounds();

    Mix_Music* loadMusic(const std::string& file_path);
    Mix_Music* getMusic(const std::string& file_path);
    void unloadMusic(const std::string& file_path);
    void clearMusic();

    void clearAudio();
};
    
}