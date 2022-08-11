#include "pipeline_node.hpp"
#include <functional>
#include <filesystem>

namespace stardos {

using namespace std::placeholders;

bool extract_pipeline_config(
        Json::Value& config_in,
        std::string& input_topic,
        Json::Value& config_out
) {
        if (!config_in.isObject() || !config_in["input"].isString() || !config_in["config"].isObject()) {
                return false;
        }

        input_topic = config_in["input"].asString();
        config_out = config_in["config"];
        return true;
}

PipelineNode::PipelineNode(const std::string& input_topic) {
        RCLCPP_INFO(get_logger(), "Creating STARDOS pipeline directories");
        data_out_path = std::string("/opt/stardos/tmp") + get_namespace();

        std::filesystem::create_directories(data_out_path);

        RCLCPP_INFO(get_logger(), "Creating STARDOS pipeline data pub/sub");
        data_subscription = this->create_subscription<SensorData>(
                input_topic,
                10,
                std::bind(&PipelineNode::sensor_data_received_callback, this, _1)
        );

        data_publisher = this->create_publisher<SensorData>(
                "data",
                10
        );

        if (!config["delete"].isBool()) {
                delete_images = config["delete_images"].asBool();
        }
}

}
