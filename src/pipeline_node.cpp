#include "pipeline_node.hpp"
#include <functional>

namespace stardos {

using namespace std::placeholders;

PipelineNode::PipelineNode(const std::string& input_topic) {
        data_subscription = this->create_subscription<SensorData>(
                input_topic,
                10,
                std::bind(&PipelineNode::sensor_data_received_callback, this, _1)
        );

        data_publisher = this->create_publisher<SensorData>(
                "data",
                10
        );
}

}
