#include <chrono>
#include <filesystem>
#include <mutex>
#include <sstream>

#include "producer_node.hpp"
#include "stardos_states.hpp"

namespace stardos {

using namespace std::placeholders;

ProducerNode::ProducerNode():
        output_directory{std::string{"/opt/stardos/tmp"} + get_namespace()},
	work_thread(&ProducerNode::work_function, this)
{
        sensor_data_publisher = this->create_publisher<SensorData>("data", 10);

	std::filesystem::create_directories(std::string("/opt/stardos/tmp") + this->get_namespace());

        std::filesystem::path path(this->get_namespace());
        std::string group_nspace = path.parent_path().parent_path().c_str();

        capture_group_subscription = this->create_subscription<Control>(
                group_nspace + "/capture",
                10,
                std::bind(&ProducerNode::capture_request, this, _1)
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

void ProducerNode::work_function() {
	while (true) {
		std::lock_guard lock(this->control_message_mutex);
		if (buffered_control_message) {
			capture(buffered_control_message);
			buffered_control_message = NULL;
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}
}

void ProducerNode::capture_request(Control::SharedPtr msg) {
	std::lock_guard lock(this->state_mutex);
	this->heartbeat.requests++;
	if (!is_running_state(this->heartbeat.state)) {
		// Should only be unlocked if the work thread is not running
		std::lock_guard lock2(this->control_message_mutex);
		buffered_control_message = msg;
	} else {
		RCLCPP_ERROR(this->get_logger(), "Unready to take capture");
		this->heartbeat.failures++;
	}
}

}
