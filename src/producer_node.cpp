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
	thread_exit(false),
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

	signal(SIGTERM, &ProducerNode::handle_sigterm);
	signal(SIGINT, &ProducerNode::handle_sigterm);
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

	sd.collected_at = cached_capture_time;

        sensor_data_publisher->publish(sd);
}

void ProducerNode::cache_current_time() {
	using namespace std::chrono;
	cached_capture_time = duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

void ProducerNode::work_function() {
	std::unique_lock ulock(control_message_mutex);
	RCLCPP_INFO(this->get_logger(), "Started work function");

	while (true) {
		cv.wait(ulock, [this]{
			return this->buffered_control_message != NULL || thread_exit;
		});

		if (thread_exit) {
			RCLCPP_INFO(this->get_logger(), "Exiting work thread");
			return;
		}

		{
			using namespace std::chrono;

			auto before_time = system_clock::now().time_since_epoch();
			capture(buffered_control_message);
			auto after_time = system_clock::now().time_since_epoch();

			long performance = duration_cast<milliseconds>(after_time - before_time).count();

			std::lock_guard lock(state_mutex);
			this->heartbeat.performance = performance;
			
			this->heartbeat.queue_length = 0;
		}

		RCLCPP_INFO(this->get_logger(), "Completed capture");
		buffered_control_message = NULL;
	}
}

void ProducerNode::capture_request(Control::SharedPtr msg) {
	RCLCPP_INFO(this->get_logger(), "Got capture request (options='%s')", msg->options.c_str());
	std::lock_guard lock(this->state_mutex);
	this->heartbeat.requests++;
	if (!is_running_state(this->heartbeat.state)) {
		// Should only be unlocked if the work thread is not running
		std::lock_guard lock2(this->control_message_mutex);
		this->heartbeat.queue_length = 1;
		buffered_control_message = msg;
		cv.notify_one();
	} else {
		RCLCPP_ERROR(this->get_logger(), "Unready to take capture");
		this->heartbeat.failures++;
	}
}

void ProducerNode::handle_sigterm() {
	RCLCPP_INFO(this->get_logger(), "Shutting down.");
	thread_exit = true;
	cv.notify_one();

	work_thread.join();
	rclcpp::shutdown();
}

void ProducerNode::handle_sigterm(int) {
	dynamic_cast<ProducerNode*>(ProducerNode::get_instance())->handle_sigterm();
}

}
