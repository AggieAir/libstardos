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
	// Listens for messages from our capture group.
        rclcpp::Subscription<Control>::SharedPtr capture_group_subscription;
	// Sends messages used by the nodes further down in the pipeline.
        rclcpp::Publisher<SensorData>::SharedPtr sensor_data_publisher;

	// The directory where we will write images to (on the ramdisk)
        std::string output_directory;

	// The code to actually capture an image
        virtual void capture(Control::SharedPtr msg) = 0;

	// Overridable function, publishes onto the data topic given most of
	// the contents of the capture, but generates the collected_at
	// field.
        virtual void publish_sensor_data(
                const std::vector<std::string>& content,
                const Json::Value& metadata,
                uint32_t index
        );

	// The cached time of the previous capture
	// It's the subclass's job to set this, preferably using cache_current_time()
	long cached_capture_time;

	// Cache the current time
	void cache_current_time();
private:
	// A thread on which all the computations will run
	std::thread work_thread;
	// Controls access to buffered_control_message
	std::mutex control_message_mutex;
	// Notifies the work thread once we're ready
	std::condition_variable cv;
	// Whether or not we should exit the work thread
	std::atomic<bool> thread_exit;
	// A control message that we keep until we need to run computations
	Control::SharedPtr buffered_control_message;

	// This function is run in a thread, and does all of the actual
	// processing. It needs to be in its own thread so that we can refuse
	// any requests that come in while we're still working.
	//
	// Polls for buffered_control_message and, when it is filled, runs
	// `capture` on it.
	void work_function();
	// This function is called every time we get a Control message on the
	// namespace's capture node.
	void capture_request(Control::SharedPtr msg);
	// Handle a SIGTERM
	void handle_sigterm();

	static void handle_sigterm(int signal);
};

}

#endif
