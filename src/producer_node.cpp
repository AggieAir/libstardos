#include <chrono>
#include <filesystem>
#include <sstream>

#include "producer_node.hpp"

namespace stardos {

using namespace std::placeholders;

ProducerNode::ProducerNode():
        output_directory{std::string{"/opt/stardos/tmp"} + get_namespace()}
{
        sensor_data_publisher = this->create_publisher<SensorData>("data", 10);

        std::filesystem::path path(this->get_namespace());
        std::string group_nspace = path.parent_path().parent_path().c_str();

        capture_group_subscription = this->create_subscription<Control>(
                group_nspace + "/capture",
                10,
                std::bind(&ProducerNode::capture, this, _1)
        );
}

void ProducerNode::publish_sensor_data(
        const std::vector<std::string>& content,
        const Json::Value& metadata,
        uint32_t index
) {
        SensorData sd;
        sd.content = content;
        sd.index = index;

        std::ostringstream stream;
        stream << metadata;
        sd.metadata = stream.str();

        {
                using namespace std::chrono;
                sd.collected_at = duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
        }

        sensor_data_publisher->publish(sd);
}

}
