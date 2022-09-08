#include "node.hpp"

#include <memory>
#include <rclcpp/rclcpp.hpp>

int main(int argc, char *argv[]) {
	rclcpp::init(argc, argv);

	rclcpp::spin(std::make_shared<stardos::Node>("dummy_node", Json::nullValue));

	rclcpp::shutdown();
	return 0;
}
