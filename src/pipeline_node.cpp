#include <exception>
#include <functional>
#include <filesystem>

#include "pipeline_node.hpp"
#include "stardos_states.hpp"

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

	sem_init(&work_queue_sem, 0, 0);

        RCLCPP_INFO(get_logger(), "Creating STARDOS pipeline data pub/sub");
        data_subscription = this->create_subscription<SensorData>(
                input_topic,
                10,
                std::bind(&PipelineNode::processing_request_received_callback, this, _1)
        );

        data_publisher = this->create_publisher<SensorData>(
                "data",
                10
        );

	signal(SIGTERM, &PipelineNode::handle_sigterm);
	signal(SIGINT, &PipelineNode::handle_sigterm);

	work_thread = std::thread(&PipelineNode::work_function, this);
}

void PipelineNode::work_function() {
	while (true) {
		sem_wait(&work_queue_sem);

		if (thread_exit) {
			return;
		}

		SensorData::SharedPtr data;
		{
			std::lock_guard lock(work_queue_mutex);
			data = work_queue.front();
			work_queue.pop_front();
		}

		{
			using namespace std::chrono;

			try {
				auto before_time = system_clock::now().time_since_epoch();
				process(data);
				auto after_time = system_clock::now().time_since_epoch();

				long performance = duration_cast<milliseconds>(after_time - before_time).count();

				std::lock_guard lock(state_mutex);
				this->heartbeat.performance = performance;
			} catch (std::exception& e) {
				RCLCPP_ERROR(
					this->get_logger(),
					"Error while processing request %d: '%s'",
					data->index,
					e.what()
				);

				std::lock_guard lock(state_mutex);
				this->heartbeat.failures++;
			}

			std::lock_guard lock2(work_queue_mutex);
			this->heartbeat.queue_length = std::min(work_queue.size(), static_cast<size_t>(255));
		}

		RCLCPP_INFO(this->get_logger(), "Finished processing");
	}
}

void PipelineNode::processing_request_received_callback(SensorData::SharedPtr msg) {
	RCLCPP_INFO(this->get_logger(), "Got processing request");
	{
		std::lock_guard lock(this->state_mutex);
		this->heartbeat.requests++;
		std::lock_guard lock2(this->work_queue_mutex);
		work_queue.push_back(msg);
		sem_post(&work_queue_sem);
		this->heartbeat.queue_length = work_queue.size();
	}
}

void PipelineNode::handle_sigterm() {
	thread_exit = true;
	sem_post(&work_queue_sem);

	work_thread.join();
	rclcpp::shutdown();
}

void PipelineNode::handle_sigterm(int) {
	dynamic_cast<PipelineNode*>(PipelineNode::get_instance())->handle_sigterm();
}

}
