import os
import cv2
import rclpy

from rclpy.node import Node
from sensor_msgs.msg import Image


class TankImagePublisher(Node):

    def __init__(self):
        super().__init__('tank_image_publisher')

        self.publisher = self.create_publisher(
            Image, '/camera', 10
        )

        image_path = os.path.expanduser(
            "~/Downloads/vs/tank-dataset/test/images/images-6-_jpg.rf.6bebdb5b5e4387ee962c6579cb67cf94.jpg"
        )

        self.image = cv2.imread(image_path)

        if self.image is None:
            raise RuntimeError(f'Cannot load image: {image_path}')

        self.height, self.width, self.channels = self.image.shape

        self.msg = Image()
        self.msg.header.frame_id = 'camera_frame'
        self.msg.height = self.height
        self.msg.width = self.width
        self.msg.encoding = 'bgr8'
        self.msg.is_bigendian = 0
        self.msg.step = self.width * self.channels
        self.msg.data = self.image.tobytes()

        self.count = 0
        self.max_messages = 5

        self.get_logger().info(
            f'Loaded tank image: {self.width}x{self.height}'
        )
        self.get_logger().info('Waiting for detector subscription...')

        self.timer = self.create_timer(0.5, self.publish_image)

    def publish_image(self):

        if self.publisher.get_subscription_count() == 0:
            self.get_logger().info(
                'Waiting for /camera subscriber...'
            )
            return

        self.msg.header.stamp = self.get_clock().now().to_msg()
        self.publisher.publish(self.msg)

        self.count += 1

        self.get_logger().info(
            f'Published image {self.count}/{self.max_messages}'
        )

        if self.count >= self.max_messages:
            self.timer.cancel()
            self.get_logger().info('Finished publishing tank images.')
            self.shutdown_timer = self.create_timer(
                1.0, self.shutdown_node
            )

    def shutdown_node(self):
        self.shutdown_timer.cancel()
        self.get_logger().info('Publisher shutting down.')
        rclpy.shutdown()


def main(args=None):

    rclpy.init(args=args)
    node = TankImagePublisher()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
