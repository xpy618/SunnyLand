#pragma once
#include "../render/sprite.h"
#include "./component.h"
#include "../utils/alignment.h"
#include <string>
#include <optional>
#include <SDL3/SDL_rect.h>
#include <glm/vec2.hpp>

namespace engine::core {
    class Context;
}

namespace engine::resource {
    class ResourceManager;
}

namespace engine::component {
class TransformComponent;

class SpriteComponent : public engine::component::Component {
    friend class engine::object::GameObject;

private:
    engine::resource::ResourceManager* resource_manager_ = nullptr;
    TransformComponent* transform_ = nullptr;

    engine::render::Sprite sprite_;
    engine::utils::Alignment alignment_ = engine::utils::Alignment::NONE;
    glm::vec2 sprite_size_ = {0.0f, 0.0f};
    glm::vec2 offset_ = {0.0f, 0.0f};
    bool is_hidden_ = false;            /*是否隐藏*/

public:
    SpriteComponent(
        const std::string& texture_id,
        engine::resource::ResourceManager& resource_manager,
        engine::utils::Alignment alignment = engine::utils::Alignment::NONE,
        std::optional<SDL_FRect> sourc_rect_opt = std::nullopt,    /*源矩形容器*/
        bool is_flipped = false 
    );
    ~SpriteComponent() override = default;

    SpriteComponent(const SpriteComponent&) = delete;
    SpriteComponent& operator=(const SpriteComponent&) = delete;
    SpriteComponent(SpriteComponent&&) = delete;
    SpriteComponent& operator=(SpriteComponent&&) = delete;

    void updateOffset();

    //Gettters
    const engine::render::Sprite& getSprite() const { return sprite_; }
    const std::string& getTextureId() const { return sprite_.getTextureId(); }
    bool isHidden() const { return is_hidden_; }
    bool isFlipped() const { return sprite_.isFlipped(); }
    const glm::vec2& getSpriteSize() const { return sprite_size_; }
    const glm::vec2& getOffset() const { return offset_; }
    engine::utils::Alignment getAlignment() const { return alignment_; }

    //Setters
    void setSpriteById(const std::string& texture_id, const std::optional<SDL_FRect>& source_rect_opt = std::nullopt);
    void setFlipped(bool flipped) { sprite_.setFlipped(flipped); }
    void setHidden(bool hidden) { is_hidden_ = hidden; }
    void setSourceRect(const std::optional<SDL_FRect>& source_rect_opt);
    void setAlignment(engine::utils::Alignment anchor);

private:
    void updateSpriteSize();

    void init() override;
    void update(float, engine::core::Context&) override {}
    void render(engine::core::Context& context) override;

};
}