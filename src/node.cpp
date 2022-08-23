#include <chrono>

#include "node.hpp"

namespace stardos {

Node::Node(
        const std::string& name,
        const Json::Value& config
): rclcpp::Node(name),
        name(name),
        config(config),
        state(0)
{
        RCLCPP_INFO(get_logger(), "Initializing STARDOS heartbeat publisher");

        heartbeat_publisher = this->create_publisher<NodeHeartbeat>(
                "heartbeat",
                10
        );

        heartbeat_timer = this->create_wall_timer(
                std::chrono::seconds(1),
                std::bind(&Node::heartbeat_callback, this)
        );
}

void Node::heartbeat_callback() {
        NodeHeartbeat hb;
        hb.state    = state;
        hb.requests = requests;
        hb.failures = failures;

        hb.errors[0] |= errors & 0x0000FF;
        hb.errors[1] |= errors & 0x00FF00;
        hb.errors[2] |= errors & 0xFF0000;

        this->heartbeat_publisher->publish(hb);
}

}
