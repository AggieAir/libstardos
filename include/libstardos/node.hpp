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
        Node(
                const std::string& name,
                const Json::Value& config
        );

protected:
        // ROS node name
        std::string name;
        // Configuration JSON
        Json::Value config;

        int8_t  state;
        uint16_t errors;
        uint16_t requests, failures;

        std::mutex state_mutex;
private:
        // Publishes heartbeats every second
        rclcpp::TimerBase::SharedPtr heartbeat_timer;

        rclcpp::Publisher<NodeHeartbeat>::SharedPtr heartbeat_publisher;

        void heartbeat_callback();
};

}

#endif
