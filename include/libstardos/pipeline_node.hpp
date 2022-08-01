#ifndef STARDOS_PIPELINE_NODE_HPP
#define STARDOS_PIPELINE_NODE_HPP

#include "stardos_interfaces/msg/sensor_data.hpp"

#include "node.hpp"

namespace stardos {

class PipelineNode: public virtual Node {
public:
        PipelineNode(const std::string& input_topic);

protected:
        rclcpp::Subscription<SensorData>::SharedPtr data_subscription;
        rclcpp::Publisher<SensorData>::SharedPtr data_publisher;

        virtual void sensor_data_received_callback(SensorData::SharedPtr msg) = 0;
};

}

#endif
