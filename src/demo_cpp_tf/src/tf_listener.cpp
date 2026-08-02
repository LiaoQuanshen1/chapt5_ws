#include "geometry_msgs/msg/transform_stamped.hpp" //消息接口
#include "rclcpp/rclcpp.hpp"
// #include "tf2_ros/static_transform_broadcaster.h" //提供静态坐标变换的广播器
#include "tf2_ros/transform_listener.h"
// #include "tf2/LinearMath/Quaternion.h"             //提供四元数的类
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp" //消息类型转换
#include "tf2_ros/buffer.h"
#include "chrono"
#include "tf2/utils.h"//四元数转欧拉角
using namespace std::chrono_literals;
class TfListener : public rclcpp::Node
{
public:
    TfListener() : Node("tf_listener")
    {
        // 初始化TF监听器
        buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        listener_ = std::make_shared<tf2_ros::TransformListener>(*buffer_, this);

        timer_ = this->create_wall_timer(
            6s,
            [this]() { this->getTransform("target_point", "myself"); });
    }
    void getTransform(const std::string &target_frame, const std::string &source_frame)
    {
        
        try
        {
            // 尝试获取坐标变换
            const auto result = buffer_->lookupTransform(target_frame, source_frame, this->get_clock()->now(), rclcpp::Duration(2.0s));
            auto transform=result.transform;
            auto rotation=transform.rotation;
            auto translation=transform.translation;
            double y,p,r;
            tf2::getEulerYPR(rotation, y, p, r);//把rotation四元数转换为欧拉角，放在yaw、pitch、roll中
            RCLCPP_INFO(this->get_logger(), "Transform from %s to %s: translation: [%.2f, %.2f, %.2f], rotation (Euler angles): [yaw: %.2f, pitch: %.2f, roll: %.2f]",
                        target_frame.c_str(), source_frame.c_str(),
                        translation.x, translation.y, translation.z,
                        y, p, r);
            
        }
        catch (const std::exception &ex)
        {
            RCLCPP_ERROR(this->get_logger(), "Could not get transform from %s to %s: %s",
                        target_frame.c_str(), source_frame.c_str(), ex.what());
        }
    }

private:
    std::shared_ptr<tf2_ros::TransformListener> listener_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::shared_ptr<tf2_ros::Buffer> buffer_;
};
int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TfListener>();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}