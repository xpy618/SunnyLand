#pragma once

namespace engine::core {
    class Context;
}

namespace engine::object {
    class GameObject;
}

namespace engine::component {
    
class Component {
    friend class engine::object::GameObject;

protected:
    engine::object::GameObject* owner_ = nullptr;

public:
    Component() = default;
    virtual ~Component() = default;  /*保证析构时调用子类的析构*/

    Component(const Component&) = delete;
    Component& operator=(const Component&) = delete;
    Component(Component&&) = delete;
    Component& operator=(Component&&) = delete;

    void setOwner(engine::object::GameObject* owner) { owner_ = owner; }
    engine::object::GameObject* getOwner() const { return owner_; }

protected: /*只有gameobject和子类可以访问*/
    virtual void init() {}
    virtual void handleInput(engine::core::Context& context) {}
    virtual void update(float delta_time, engine::core::Context& context) = 0; //纯虚，子类必须复现
    virtual void render(engine::core::Context& context) {}
    virtual void clean() {}
};
}