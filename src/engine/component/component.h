#pragma once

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
    virtual void handleInput() {}
    virtual void update(float) {}
    virtual void render() {}
    virtual void clean() {}
};
}