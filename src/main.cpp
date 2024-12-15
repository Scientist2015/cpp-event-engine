#include "EventEngine.hpp"
#include <array>
#include <format>

struct SystemMetrics {
    double cpuLoad;
    double ramUsageGb;

    [[nodiscard]] std::string toString() const {
        return std::format("CPU Load: {:.1f}%, RAM: {:.2f} GB", cpuLoad, ramUsageGb);
    }
};

struct UserActivity {
    uint64_t userId;
    std::string action;

    [[nodiscard]] std::string toString() const {
        return std::format("User #{} performed: {}", userId, action);
    }
};

int main() {
    std::cout << "=== Senior C++20 Event Pipeline Engine ===\n\n";

    SeniorEngine::EventPipeline pipeline(4);

    pipeline.registerHandler([](const SeniorEngine::IEvent& event) {
        std::cout << std::format("[LOG] Type: {:<15} | Details: {}\n", 
                                 event.getType(), event.getDetails());
    });

    pipeline.registerHandler([](const SeniorEngine::IEvent& event) {
        if (event.getType() == "CRITICAL_METRIC") {
            std::cout << std::format("  >>> [ALERT] High priority event detected!\n");
        }
    });

    constexpr std::array<double, 5> cpuSamples = {22.4, 45.1, 89.9, 95.2, 31.0};
    
    for (size_t i = 0; i < cpuSamples.size(); ++i) {
        std::string_view type = (cpuSamples[i] > 80.0) ? "CRITICAL_METRIC" : "SYSTEM_METRIC";
        
        auto event = std::make_unique<SeniorEngine::ConcreteEvent<SystemMetrics>>(
            type, 
            SystemMetrics{ .cpuLoad = cpuSamples[i], .ramUsageGb = 8.4 + (i * 0.5) }
        );

        pipeline.submit(std::move(event));
    }

    const std::vector<std::pair<uint64_t, std::string>> userActions = {
        {101, "Login"},
        {102, "Checkout"},
        {101, "Logout"}
    };

    for (const auto& [userId, action] : userActions) {
        auto userEvent = std::make_unique<SeniorEngine::ConcreteEvent<UserActivity>>(
            "USER_ACTION",
            UserActivity{ .userId = userId, .action = action }
        );
        pipeline.submit(std::move(userEvent));
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    std::cout << "\nPipeline completed successfully.\n";
    return 0;
}
