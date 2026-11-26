#include <chrono>
#include <memory>
#include <string>
#include <rclcpp/rclcpp.hpp>
#include <rclcpp_lifecycle/lifecycle_node.hpp>

using namespace std::chrono_literals;

namespace lab1
{
class ManagedNode : public rclcpp_lifecycle::LifecycleNode
{
  using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;
  using State = rclcpp_lifecycle::State;

public:
  explicit ManagedNode(const std::string & name)
  : LifecycleNode(name)
  {
    RCLCPP_INFO(get_logger(), "Created; state: unconfigured");
  }

  CallbackReturn on_configure(const State &) override
  {
    // Allocate the timer but do not run work in the inactive state.
    timer_ = create_wall_timer(2s, [this]() {
      RCLCPP_INFO(get_logger(), "Active: executing periodic task");
    });
    timer_->cancel();
    RCLCPP_INFO(get_logger(), "Configured");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_activate(const State &) override
  {
    if (!timer_) {
      return CallbackReturn::FAILURE;
    }
    timer_->reset();
    RCLCPP_INFO(get_logger(), "Activated");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const State &) override
  {
    if (timer_) { timer_->cancel(); }
    RCLCPP_INFO(get_logger(), "Deactivated");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_cleanup(const State &) override
  {
    timer_.reset();
    RCLCPP_INFO(get_logger(), "Resources released");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_shutdown(const State &) override
  {
    timer_.reset();
    RCLCPP_INFO(get_logger(), "Shutdown");
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_error(const State &) override
  {
    timer_.reset();
    RCLCPP_ERROR(get_logger(), "Error: resources released");
    return CallbackReturn::SUCCESS;
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
};
}  // namespace lab1

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto sensor = std::make_shared<lab1::ManagedNode>("sensor_node");
  auto controller = std::make_shared<lab1::ManagedNode>("controller_node");
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(sensor->get_node_base_interface());
  executor.add_node(controller->get_node_base_interface());
  // The executor is started only after construction of both nodes.
  executor.spin();
  rclcpp::shutdown();
  return 0;
}
