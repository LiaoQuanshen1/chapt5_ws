import rclpy
from rclpy.node import Node
from tf2_ros import TransformListener,Buffer
from geometry_msgs.msg import TransformStamped
from tf_transformations import euler_from_quaternion
import math#角度转弧度
class TfListener(Node):
    def __init__(self):
        super().__init__('tf_listener')
        self.buffer_=Buffer()
        self.listener_=TransformListener(self.buffer_,self)#把听到的tf信息放入buffer中
        self.timer_=self.create_timer(1.0,self.get_transform)
    def get_transform(self):
        try:
            result=self.buffer_.lookup_transform('base_link','bottle_link',rclpy.time.Time(seconds=0, nanoseconds=0),rclpy.duration.Duration(seconds=1.0))#实时读取最新的时间的信息
            transform=result.transform
            self.get_logger().info(f'Translation: x={transform.translation.x}, y={transform.translation.y}, z={transform.translation.z}')
            self.get_logger().info(f'Rotation: x={transform.rotation.x}, y={transform.rotation.y}, z={transform.rotation.z}, w={transform.rotation.w}')
            #将四元数转换为欧拉角
            euler_angles=euler_from_quaternion([transform.rotation.x,transform.rotation.y,transform.rotation.z,transform.rotation.w])
            self.get_logger().info(f'Euler angles: roll={math.degrees(euler_angles[0])}, pitch={math.degrees(euler_angles[1])}, yaw={math.degrees(euler_angles[2])}')
        except Exception as e:
            self.get_logger().error(f'获取 transform 时发生错误: {e}')
            return

def main(args=None):
    rclpy.init(args=args)
    node=TfListener()
    rclpy.spin(node)
    rclpy.shutdown()
