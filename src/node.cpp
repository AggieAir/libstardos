#include <chrono>

#include "node.hpp"

namespace stardos {

Node* Node::instance = NULL;

Node::Node(
        const std::string& name,
        const Json::Value& config
): rclcpp::Node(name),
        name(name),
        config(config)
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

	instance = this;
}

Node* Node::get_instance() {
	return Node::instance;
}

void Node::heartbeat_callback() {
        this->heartbeat_publisher->publish(this->heartbeat);
}

}
