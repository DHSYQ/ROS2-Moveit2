#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

/* 定义节点类，继承自 rclcpp::Node */
class MyFirstNode : public rclcpp::Node
{
public:
  MyFirstNode()
  : Node("my_first_node"), count_(0)
  {
    // 创建发布者，话题名为 "my_topic"，队列大小 10
    publisher_ = this->create_publisher<std_msgs::msg::String>("my_topic", 10);
    
    // 创建定时器，每 500ms 调用一次 timer_callback
    timer_ = this->create_wall_timer(
      500ms, std::bind(&MyFirstNode::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello, ROS2! 第 " + std::to_string(count_++) + " 次发布";
    
    RCLCPP_INFO(this->get_logger(), "发布: '%s'", message.data.c_str());
    publisher_->publish(message);
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  // 初始化 ROS2
  rclcpp::init(argc, argv);
  
  // 创建节点对象，并保持运行
  auto node = std::make_shared<MyFirstNode>();
  rclcpp::spin(node);
  
  // 关闭 ROS2
  rclcpp::shutdown();
  return 0;
}