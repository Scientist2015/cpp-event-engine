#pragma once

#include <iostream>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <memory>
#include <concepts>
#include <string_view>
#include <chrono>

namespace SeniorEngine {

// --- C++20 Concepts: Compile-time payload verification ---
template <typename T>
concept ValidPayload = requires(T a) {
    { a.toString() } -> std::same_as<std::string>;
};

// --- Event Interface & Type Erasure ---
class IEvent {
public:
    virtual ~IEvent() = default;
    [[nodiscard]] virtual std::string_view getType() const noexcept = 0;
    [[nodiscard]] virtual std::string getDetails() const = 0;
};

template <ValidPayload T>
class ConcreteEvent final : public IEvent {
public:
    ConcreteEvent(std::string_view type, T payload)
        : m_type(type), m_payload(std::move(payload)) {}

    [[nodiscard]] std::string_view getType() const noexcept override {
        return m_type;
    }

    [[nodiscard]] std::string getDetails() const override {
        return m_payload.toString();
    }

private:
    std::string m_type;
    T m_payload;
};

// --- High-Performance Asynchronous Event Pipeline ---
class EventPipeline {
public:
    explicit EventPipeline(size_t workerThreads) : m_stopping(false) {
        m_workers.reserve(workerThreads);
        for (size_t i = 0; i < workerThreads; ++i) {
            m_workers.emplace_back([this](std::stop_token stopToken) {
                workerLoop(stopToken);
            });
        }
    }

    ~EventPipeline() {
        shutdown();
    }

    EventPipeline(const EventPipeline&) = delete;
    EventPipeline& operator=(const EventPipeline&) = delete;

    void submit(std::unique_ptr<IEvent> event) {
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (m_stopping) return;
            m_queue.push(std::move(event));
        }
        m_cv.notify_one();
    }

    template <typename Fn>
    void registerHandler(Fn&& handler) {
        std::lock_guard<std::mutex> lock(m_handlerMutex);
        m_handlers.emplace_back(std::forward<Fn>(handler));
    }

private:
    void workerLoop(std::stop_token stopToken) {
        while (!stopToken.stop_requested()) {
            std::unique_ptr<IEvent> event;
            {
                std::unique_lock<std::mutex> lock(m_queueMutex);
                m_cv.wait(lock, [this, &stopToken] {
                    return m_stopping || !m_queue.empty() || stopToken.stop_requested();
                });

                if ((m_stopping || stopToken.stop_requested()) && m_queue.empty()) {
                    return;
                }

                if (!m_queue.empty()) {
                    event = std::move(m_queue.front());
                    m_queue.pop();
                }
            }

            if (event) {
                dispatch(*event);
            }
        }
    }

    void dispatch(const IEvent& event) {
        std::lock_guard<std::mutex> lock(m_handlerMutex);
        for (const auto& handler : m_handlers) {
            handler(event);
        }
    }

    void shutdown() {
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            m_stopping = true;
        }
        m_cv.notify_all();
    }

    std::vector<std::jthread> m_workers;
    std::queue<std::unique_ptr<IEvent>> m_queue;
    std::vector<std::function<void(const IEvent&)>> m_handlers;
    
    std::mutex m_queueMutex;
    std::mutex m_handlerMutex;
    std::condition_variable m_cv;
    bool m_stopping{false};
};

} // namespace SeniorEngine
