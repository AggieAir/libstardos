#ifndef STARDOS_PIPELINE_NODE_HPP
#define STARDOS_PIPELINE_NODE_HPP

#include <semaphore.h>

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

        virtual void process(SensorData::SharedPtr msg) = 0;
private:
	// A thread on which all the computations will run
	std::thread work_thread;
	// Controls write-access to buffered_control_message
	std::mutex work_queue_mutex;
	// Allows waiting on the work queue for work
	sem_t work_queue_sem;
	// Whether or not we should exit the work thread
	std::atomic<bool> thread_exit;
	// A control message that we keep until we need to run computations
	std::deque<SensorData::SharedPtr> work_queue;

	// This function is run in a thread, and does all of the actual
	// processing. It needs to be in its own thread so that we can refuse
	// any requests that come in while we're still working.
	//
	// Polls for buffered_control_message and, when it is filled, runs
	// `capture` on it.
	void work_function();
	// This function is called every time we get a Control message on the
	// namespace's capture node.
	void processing_request_received_callback(SensorData::SharedPtr msg);
	// Handle a SIGTERM
	void handle_sigterm();

	static void handle_sigterm(int signal);
};

}

#endif
