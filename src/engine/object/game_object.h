#pragma once
#include "../component/component.h"
#include <memory>
#include <unordered_map>
#include <typeindex>
#include <utility>
#include <spdlog/spdlog.h>

namespace engine::object {
    
class GameObject final {
private:
    std::string name_;
    std::string tag_;
    std::unordered_map<std::type_index, std::unique_ptr<engine::component::Component>> components_; /*std::type_index大小，速度，性能强于string*/
    bool need_remove_ = false;

public:
    GameObject(const std::string& name = "", const std::string& tag = "");  /*默认名字标签为空*/

    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;
    GameObject(GameObject&&) = delete;
    GameObject& operator=(GameObject&&) = delete;

    //setters and getters
    void setName(const std::string& name) { name_ = name; }
    const std::string& getName() const { return name_; }
    void setTag(const std::string& tag) { tag_ = tag; }
    const std::string& getTag() const { return tag_; }
    void setNeedRemove(bool need_remove) { need_remove_ = need_remove; }
    bool isNeedRemove() const { return need_remove_; }

    template<typename T, typename... Args>  /*模版函数：满足不同数据类型的调用，T*/
    T* addComponent(Args&&... args) {
        // 检测组件是否合法。     /*  static_assert(condition, message)：静态断言, 必须满足cond,不然报错msg*/
                                /* std::is_base_of<Base, Derived>::value -- T 必须继承自 Component */
        static_assert(std::is_base_of<engine::component::Component, T>::value, "T 必须继承自Component");
        // 获取类型标识。    /* typeid(T) -- 获取类型信息 */
                            /* std::type_index -- 将std::type_info对象的包装为键*/
        auto type_index = std::type_index(typeid(T));
        if (hasComponent<T>()){
            return getComponent<T>();
        }
        // 如果不存在则创建组件     /* std::forward -- 用于实现完美转发。传递多个参数的时候使用...标识 */
        auto new_component = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = new_component.get();   /*.get是智能指针标配，交出裸指针但所有权不变*/
        new_component->setOwner(this);
        components_[type_index] = std::move(new_component);  /*不拷贝放入容器，且new_component置空*/
        ptr->init();
        spdlog::debug("GameObject::addComponent: {} added component {}", name_, typeid(T).name());
        return ptr;
    }

    template<typename T>
    T* getComponent() const {
        static_assert(std::is_base_of<engine::component::Component, T>::value, "T 必须继承自Component");
        auto type_index = std::type_index(typeid(T));
        auto it = components_.find(type_index);
        if (it != components_.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    template<typename T>
    bool hasComponent() const {
        static_assert(std::is_base_of<engine::component::Component, T>::value, "T 必须继承自Component");
        return components_.contains(std::type_index(typeid(T)));  /*c++20新增，判断key是否存在，返回bool值*/
    }

    template<typename T>
    void removeComponent() {
        static_assert(std::is_base_of<engine::component::Component, T>::value, "T 必须继承自Component");
        auto type_index = std::type_index(typeid(T));
        auto it = components_.find(type_index);
        if (it != components_.end()) {
            it->second->clean();
            components_.erase(it);  /*erase从哈希表中移除该键值对*/
        }
    }

    void handleInput(engine::core::Context& context);
    void update(float delta_time, engine::core::Context& context);
    void render(engine::core::Context& context);
    void clean();
};
}