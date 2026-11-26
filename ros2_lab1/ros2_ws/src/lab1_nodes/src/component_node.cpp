#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>

namespace lab1
{
class ComponentNode : public rclcpp::Node
{
public:
  explicit ComponentNode(const rclcpp::NodeOptions & options)
  : rclcpp::Node("lab_component", options)
  {
    RCLCPP_INFO(get_logger(), "Component loaded: %s", get_name());
  }
};
}  // namespace lab1

// Register the class for runtime loading from a shared library.
RCLCPP_COMPONENTS_REGISTER_NODE(lab1::ComponentNode)
