import rclpy
from rclpy.node import Node
from tf2_ros import StaticTransformBroadcaster
from geometry_msgs.msg import TransformStamped
from tf_transformations import quaternion_from_euler#欧拉角转四元数
import math#角度转弧度
class StaticTfBroadcaster(Node):
    def __init__(self):
        super().__init__('static_tf_broadcaster')
        self.static_tf_broadcaster=StaticTransformBroadcaster(self)
    def publish_static_tf(self):
        #base_link到camera_link之间的关系
        transform=TransformStamped()
        transform.header.stamp=self.get_clock().now().to_msg()
        transform.header.frame_id='base_link'
        transform.child_frame_id='camera_link'
        transform.transform.translation.x=0.5
        transform.transform.translation.y=0.3
        transform.transform.translation.z=0.6
        #欧拉角转四元数
        q=quaternion_from_euler(math.radians(180),math.radians(0),math.radians(0))
        #旋转，x,y,z,w
        transform.transform.rotation.x=q[0]
        transform.transform.rotation.y=q[1]
        transform.transform.rotation.z=q[2] 
        transform.transform.rotation.w=q[3]
        self.static_tf_broadcaster.sendTransform(transform)
def main(args=None):
    rclpy.init(args=args)
    node=StaticTfBroadcaster()
    node.publish_static_tf()#发布一次，可以缓存，之后的订阅则可以直接获取
    rclpy.spin(node)
    rclpy.shutdown()
