/*
作用：坐标转换并限制边界
*/

#pragma once
#include "../utils/math.h"
#include <optional>

namespace engine::render {

class Camera final {
private:
    glm::vec2 viewport_size_;   //视窗大小
    glm::vec2 position_; 
    std::optional<engine::utils::Rect> limit_bounds_;  //可选是否限制相机

public:
    Camera(const glm::vec2& viewport_size, const glm::vec2& position = glm::vec2(0), const std::optional<engine::utils::Rect>& limit_bounds = std::nullopt);

    Camera(const Camera& other) = delete;
    Camera& operator=(const Camera& other) = delete;
    Camera(Camera&& other) = delete;
    Camera& operator=(Camera&& other) = delete;

    void update(float delta_time); 
    void move (const glm::vec2& offset);

    glm::vec2 worldToScreen(const glm::vec2& world_pos) const; 
    glm::vec2 worldToScreenWithParallax(const glm::vec2& world_pos, const glm::vec2& scroll_factor) const;  //视差滚动
    glm::vec2 screenToWorld(const glm::vec2& screen_pos) const;

    //getters and setters
    const glm::vec2& getPosition() const;
    std::optional<engine::utils::Rect> getLimitBounds() const;
    glm::vec2 getViewportSize() const;

    void setPosition(const glm::vec2& position);
    void setLimitBounds(const engine::utils::Rect& bounds);

private:
    void clampPosition();  //限制相机位置
    
};
}