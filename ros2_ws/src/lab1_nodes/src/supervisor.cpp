#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <rclcpp/rclcpp.hpp>
#include <lifecycle_msgs/msg/state.hpp>
#include <lifecycle_msgs/msg/transition.hpp>
#include <lifecycle_msgs/srv/change_state.hpp>
#include <lifecycle_msgs/srv/get_state.hpp>

using namespace std::chrono_literals;
using lifecycle_msgs::msg::State;
using lifecycle_msgs::msg::Transition;
using lifecycle_msgs::srv::ChangeState;
using lifecycle_msgs::srv::GetState;

namespace lab1
{
class Supervisor : public rclcpp::Node
{
public:
  Supervisor() : Node("supervisor") {}

  bool bring_up(const std::string & name)
  {
    auto get = create_client<GetState>(name + "/get_state");
    auto change = create_client<ChangeState>(name + "/change_state");
    if (!get->wait_for_service(10s) || !change->wait_for_service(10s)) {
      RCLCPP_ERROR(get_logger(), "%s: lifecycle services unavailable", name.c_str());
      return false;
    }
    auto state = read_state(get);
    if (state == State::PRIMARY_STATE_UNCONFIGURED) {
      if (!transition(change, Transition::TRANSITION_CONFIGURE)) { return false; }
      state = read_state(get);
    }
    if (state == State::PRIMARY_STATE_INACTIVE) {
      if (!transition(change, Transition::TRANSITION_ACTIVATE)) { return false; }
      state = read_state(get);
    }
    if (state != State::PRIMARY_STATE_ACTIVE) {
      RCLCPP_ERROR(get_logger(), "%s: failed to reach active", name.c_str());
      return false;
    }
    RCLCPP_INFO(get_logger(), "%s: active", name.c_str());
    return true;
  }

private:
  uint8_t read_state(const rclcpp::Client<GetState>::SharedPtr & client)
  {
    auto future = client->async_send_request(std::make_shared<GetState::Request>());
    if (rclcpp::spin_until_future_complete(get_node_base_interface(), future, 5s) !=
        rclcpp::FutureReturnCode::SUCCESS) {
      client->remove_pending_request(future);
      RCLCPP_ERROR(get_logger(), "GetState request failed or timed out");
      return State::PRIMARY_STATE_UNKNOWN;
    }
    const auto state = future.get()->current_state;
    RCLCPP_INFO(get_logger(), "Current state: %s", state.label.c_str());
    return state.id;
  }

  bool transition(const rclcpp::Client<ChangeState>::SharedPtr & client, uint8_t id)
  {
    auto request = std::make_shared<ChangeState::Request>();
    request->transition.id = id;
    auto future = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(get_node_base_interface(), future, 5s) !=
        rclcpp::FutureReturnCode::SUCCESS) {
      client->remove_pending_request(future);
      RCLCPP_ERROR(get_logger(), "Transition %u timed out", static_cast<unsigned>(id));
      return false;
    }
    if (!future.get()->success) {
      RCLCPP_ERROR(get_logger(), "Transition %u rejected", static_cast<unsigned>(id));
      return false;
    }
    RCLCPP_INFO(get_logger(), "Transition %u succeeded", static_cast<unsigned>(id));
    return true;
  }
};
}  // namespace lab1

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto supervisor = std::make_shared<lab1::Supervisor>();
  bool ok = true;
  for (const std::string & name : std::vector<std::string>{"/sensor_node", "/controller_node"}) {
    // Bring up the sensor first. Do not activate the controller if the sensor failed.
    if (!supervisor->bring_up(name)) { ok = false; break; }
  }
  if (ok) {
    RCLCPP_INFO(supervisor->get_logger(), "Both managed nodes are active");
  }
  rclcpp::shutdown();
  return ok ? 0 : 1;
}
