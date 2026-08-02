#include "geometry_msgs/msg/transform_stamped.hpp" //消息接口
#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/static_transform_broadcaster.h" //提供静态坐标变换的广播器
// #include "tf2_ros/transform_broadcaster.h"
#include "tf2/LinearMath/Quaternion.h"             //提供四元数的类
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp" //提供四元数和欧拉角的转换

class StaticTfBroadcaster : public rclcpp::Node
{
public:
    StaticTfBroadcaster() : Node("static_tf_broadcaster")
    {
        // 创建静态坐标变换广播器
        static_broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
        // 发布一次静态变换（静态 TF 只需发布一次，靠延迟话题缓存）
        this->publish_static_transform();
    }
    void publish_static_transform()
    {
        geometry_msgs::msg::TransformStamped static_transform_stamped;

        // 设置父坐标系和子坐标系
        static_transform_stamped.header.frame_id = "map";
        static_transform_stamped.child_frame_id = "target_point";

        // 设置变换的时间戳
        static_transform_stamped.header.stamp = this->get_clock()->now();

        // 设置平移部分
        static_transform_stamped.transform.translation.x = 1.0;
        static_transform_stamped.transform.translation.y = 2.0;
        static_transform_stamped.transform.translation.z = 3.0;

        // 设置旋转部分（四元数）
        tf2::Quaternion q;
        q.setRPY(0, 0, 60 * M_PI / 180);                             // Roll, Pitch, Yaw
        static_transform_stamped.transform.rotation = tf2::toMsg(q); // 和python中的用法略有不同，cpp中需要使用tf2::toMsg()函数将tf2::Quaternion转换为geometry_msgs::msg::Quaternion类型。
        // 而在python中，tf2_ros库提供了一个直接的函数tf2_ros.transformations.quaternion_from_euler()，得到一个四元数的元组

        // 发布静态坐标变换
        this->static_broadcaster_->sendTransform(static_transform_stamped);
    }

private:
    std::shared_ptr<tf2_ros::StaticTransformBroadcaster> static_broadcaster_;
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<StaticTfBroadcaster>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}