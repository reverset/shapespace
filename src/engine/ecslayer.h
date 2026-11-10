
#ifndef SHAPESPACE_ECSLAYER_H
#define SHAPESPACE_ECSLAYER_H

#include <type_traits>

#include "entt/entt.hpp"

template<typename... T>
using With = entt::get_t<T...>;

template<typename... T>
using Without = entt::exclude_t<T...>;

using Entity = entt::entity;

namespace ECSLayer {
    inline entt::registry registry;

    template<typename... Args>
        entt::entity makeEntity(Args&&... args) {
        const auto entity = registry.create();

        // remove_cvref_t changes a type and if its a reference it'll remove it.
        // for example if Sprite& is passed in, it'll take it as Sprite instead.
        (registry.emplace<std::remove_cvref_t<Args>>(entity, std::forward<Args>(args)), ...);

        return entity;
    }

    template<typename... Components, typename Func> std::function<void()> createCallableSystem(Func&& f) {
        return [fn = std::forward<Func>(f)] {
            auto view = registry.view<Components...>();
            fn(view);
        };
    }

    template<typename... Components, typename Func> std::function<void()> createCallableSystemNoView(Func&& f) {
        return [fn = std::forward<Func>(f)] {
            auto view = registry.view<Components...>();
            view.each(fn);
        };
    }

    // class ECSManager { // non-static implementation?
    //     entt::registry registry;
    //
    // public:
    //     template<typename... Args>
    //     entt::entity makeEntity(Args&&... args) {
    //         const auto entity = registry.create();
    //
    //         (registry.emplace<Args>(entity, std::forward<Args>(args)), ...);
    //
    //         return entity;
    //     }
    //
    //     template<typename... Components, typename Func> std::function<void()> createCallableSystem(Func&& f) {
    //         return [&] {
    //             auto view = registry.view<Components...>();
    //             f(view);
    //         };
    //     }
    // };

    class Schedule {
        using Callback = std::function<void()>;

        std::vector<Callback> callbacks;
    public:

        template <typename... Components, typename Func>
        Schedule& registerSystem(Func&& f) {
            const auto sys = createCallableSystem<Components...>(f);
            callbacks.push_back(sys);

            return *this;
        }

        template <typename... Components, typename Func>
        Schedule& registerSystemNoView(Func&& f) {
            const auto sys = createCallableSystemNoView<Components...>(f);
            callbacks.push_back(sys);

            return *this;
        }

        Schedule& registerCallable(const Callback& f) {
            callbacks.push_back(f);
            return *this;
        }

        void tick() const {
            for (auto& c : callbacks) {
                c();
            }
        }
    };


    // DUPLICATE CODE!@!!!! its ok tho
    class IrregularSchedule {
        using Callback = std::function<void()>;

        std::vector<Callback> callbacks;

        std::size_t maxStepsPerTick = 20;
        std::size_t progress = 0;

        double tickDelay = 0;
        double lastTick = 0;
    public:

        explicit IrregularSchedule() = default;

        explicit IrregularSchedule(const std::size_t maxStepsPerTick, const double tickDelay) {
            this->maxStepsPerTick = maxStepsPerTick;
            this->tickDelay = tickDelay;
        }

        template <typename... Components, typename Func>
        IrregularSchedule& registerSystem(Func&& f) {
            const auto sys = createCallableSystem<Components...>(f);
            callbacks.push_back(sys);

            return *this;
        }

        IrregularSchedule& registerCallable(const Callback& f) {
            callbacks.push_back(f);
            return *this;
        }

        void tick(const double time) {
            if (lastTick + tickDelay > time) return;
            lastTick = time;

            for (std::size_t i = 0; i < maxStepsPerTick && progress < callbacks.size(); ++i) {
                callbacks[progress++]();
            }

            if (progress >= callbacks.size()) progress = 0;
        }
    };
}

#endif //SHAPESPACE_ECSLAYER_H
