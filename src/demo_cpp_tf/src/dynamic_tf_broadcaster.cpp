#include "geometry_msgs/msg/transform_stamped.hpp" //消息接口
#include "rclcpp/rclcpp.hpp"
// #include "tf2_ros/static_transform_broadcaster.h" //提供静态坐标变换的广播器
#include "tf2_ros/transform_broadcaster.h"
#include "tf2/LinearMath/Quaternion.h"             //提供四元数的类
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp" //提供四元数和欧拉角的转换
using namespace std::chrono_literals;
class TfBroadcaster : public rclcpp::Node
{
public:
    TfBroadcaster() : Node("tf_broadcaster")
    {
        broadcaster = std::make_shared<tf2_ros::TransformBroadcaster>(this);
        timer_ = this->create_wall_timer(
            5s,
            [this]() { this->publish_static_transform(); });
    }
    void publish_static_transform()
    {
        RCLCPP_INFO(this->get_logger(), "发布一次动态tf变换");
        geometry_msgs::msg::TransformStamped transform_stamped;

        // 设置父坐标系和子坐标系
        transform_stamped.header.frame_id = "map";
        transform_stamped.child_frame_id = "myself";

        // 设置变换的时间戳
        transform_stamped.header.stamp = this->get_clock()->now();

        // 设置平移部分
        transform_stamped.transform.translation.x = 2.0;
        transform_stamped.transform.translation.y = 3.0;
        transform_stamped.transform.translation.z = 6.0;

        // 设置旋转部分（四元数）
        tf2::Quaternion q;
        q.setRPY(5 * M_PI / 180, 10 * M_PI / 180, 60 * M_PI / 180); // 欧拉角转四元数，单位为弧度
        transform_stamped.transform.rotation = tf2::toMsg(q);       // 和python中的用法略有不同，cpp中需要使用tf2::toMsg()函数将tf2::Quaternion转换为geometry_msgs::msg::Quaternion类型。
        // 而在python中，tf2_ros库提供了一个直接的函数tf2_ros.transformations.quaternion_from_euler()，得到一个四元数的元组

        // 发布静态坐标变换
        this->broadcaster->sendTransform(transform_stamped);
    }

private:
    std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster;
    rclcpp::TimerBase::SharedPtr timer_;
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TfBroadcaster>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}