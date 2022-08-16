#ifndef STARDOS_PIPELINE_NODE_HPP
#define STARDOS_PIPELINE_NODE_HPP

#include "stardos_interfaces/msg/sensor_data.hpp"

#include "node.hpp"

namespace stardos {

bool extract_pipeline_config(
        Json::Value& config_in,
        std::string& input_topic,
        Json::Value& config_out
);

class PipelineNode: public virtual Node {
public:
        PipelineNode(const std::string& input_topic);

protected:
        std::string data_out_path;

        rclcpp::Subscription<SensorData>::SharedPtr data_subscription;
        rclcpp::Publisher<SensorData>::SharedPtr data_publisher;

        bool delete_images = true;

        virtual void sensor_data_received_callback(SensorData::SharedPtr msg) = 0;
};

}

#endif
