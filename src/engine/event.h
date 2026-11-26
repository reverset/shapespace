#ifndef GAME_EVENT_H
#define GAME_EVENT_H

#include <algorithm>
#include <functional>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

#define EVENT_STORAGE(type) static EventStorage<type>& getEventStoreStatically() { static EventStorage<type> eventStorage; return eventStorage; }

namespace Events {
    class ListenerStorage {
    public:
        virtual ~ListenerStorage() = default;
        virtual void clearListeners() = 0;
    };

    namespace Detail {
        inline auto& storages() {
            static std::vector<std::weak_ptr<ListenerStorage>> instances;
            return instances;
        }
    }

    inline void clearAllListeners() {
        auto& instances = Detail::storages();
        std::erase_if(instances, [](const auto& instance) { return instance.expired(); });
        // Clearing callbacks may create or destroy other event stores.
        const auto current = instances;
        for (const auto& instance : current) {
            if (const auto storage = instance.lock()) storage->clearListeners();
        }
    }
}

template <typename T>
class EventStorage {
public:
    using ListenerId = std::uint64_t;

private:
    using Listener = std::function<void(T&)>;
    struct Entry {
        ListenerId id;
        Listener callback;
        bool active = true;
        bool persistent = false;
    };

    struct State : Events::ListenerStorage {
        std::vector<std::shared_ptr<Entry>> listeners;
        ListenerId nextId = 1;

        void clearListeners() override {
            std::erase_if(listeners, [](const auto& entry) {
                if (entry->persistent) return false;
                entry->active = false;
                return true;
            });
        }
    };

    std::shared_ptr<State> state = std::make_shared<State>();

public:
    EventStorage() {
        Events::Detail::storages().push_back(state);
    }

    EventStorage(const EventStorage&) = delete;
    EventStorage& operator=(const EventStorage&) = delete;

    void propagate(T& event) {
        // A clone lets callbacks subscribe/unsubscribe during execution of callbacks
        const auto currentListeners = state->listeners;
        for (const auto& entry : currentListeners) {
            if (entry->active) entry->callback(event);
        }
    }

    ListenerId listen(Listener listener, const bool persistent = false) {
        const auto id = state->nextId++;
        state->listeners.push_back(std::make_shared<Entry>(Entry{id, std::move(listener), true, persistent}));
        return id;
    }

    bool unlisten(const ListenerId id) {
        auto& listeners = state->listeners;
        for (auto it = listeners.begin(); it != listeners.end(); ++it) {
            if ((*it)->id != id) continue;
            (*it)->active = false;
            listeners.erase(it);
            return true;
        }
        return false;
    }

    void clearListeners() {
        const auto current = state;
        current->clearListeners();
    }
};

template <typename T>
class Event {
public:
    using ListenerId = EventStorage<T>::ListenerId;

    EventStorage<T>& getEventStorage() const {
        return T::getEventStoreStatically();
    }

    void send() {
        getEventStorage().propagate(*static_cast<T*>(this));
    }

    static ListenerId listen(const std::function<void(T&)>& listener, const bool persistent = false) {
        return T::getEventStoreStatically().listen(listener, persistent);
    }

    static bool unlisten(const ListenerId id) {
        return T::getEventStoreStatically().unlisten(id);
    }

    static void clearListeners() {
        T::getEventStoreStatically().clearListeners();
    }
};


#endif

