#ifndef LIBSTARDOS_PRODUCER_NODE_HPP
#define LIBSTARDOS_PRODUCER_NODE_HPP

#include <jsoncpp/json/value.h>

#include "node.hpp"

#include "stardos_interfaces/msg/sensor_data.hpp"
#include "stardos_interfaces/msg/control.hpp"

namespace stardos {

using namespace stardos_interfaces::msg;

class ProducerNode: public virtual stardos::Node {
public: 
        ProducerNode();
protected:
        rclcpp::Subscription<Control>::SharedPtr capture_group_subscription;
        rclcpp::Publisher<SensorData>::SharedPtr sensor_data_publisher;

        std::string output_directory;

        virtual void capture(Control::SharedPtr msg) = 0;

        virtual void publish_sensor_data(
                const std::vector<std::string>& content,
                const Json::Value& metadata,
                uint32_t index
        );
};

}

#endif
