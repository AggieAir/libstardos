#ifndef STARDOS_NODE_HPP
#define STARDOS_NODE_HPP

#include <cstdint>
#include <rclcpp/rclcpp.hpp>
#include <jsoncpp/json/json.h>

#include "stardos_interfaces/msg/node_heartbeat.hpp"

namespace stardos {

using namespace stardos_interfaces::msg;

class Node : public rclcpp::Node {
public:
	// Constructer to initialize node with ROS node name `name` and
	// STARDOS config dictionary `config`
        Node(
                const std::string& name,
                const Json::Value& config
        );

	static Node* get_instance();

protected:
        // ROS node name
        std::string name;
        // Configuration JSON
        Json::Value config;
	// Node heartbeat to publish
	NodeHeartbeat heartbeat;

	// Mutex that guards `heartbeat.state`
	// Relevant for multithreaded nodes so that you can check to make sure
	// that only one thread is working at a time.
	//
	// Example usage:
	//
	// ```
	// std::lock_guard lock(this->state_mutex);
	// if (heartbeat.state == RUNNING_STATE) {
	// 	// error: fulfilling two requests at once
	// } else {
	// 	heartbeat.state = RUNNING_STATE;
	// 	// do stuff
	// }
	// ```
        std::mutex state_mutex;
private:
        // Publishes heartbeats every second
        rclcpp::TimerBase::SharedPtr heartbeat_timer;
	// The publisher that publishes heartbeats
        rclcpp::Publisher<NodeHeartbeat>::SharedPtr heartbeat_publisher;
	// The function that publishes heartbeats
        void heartbeat_callback();

	static Node* instance;
};

}

#endif
