#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image
from cv_bridge import CvBridge


class BGRToRGBBridge(Node):

    def __init__(self):
        super().__init__('bgr_to_rgb_bridge')

        self.bridge = CvBridge()

        self.subscription = self.create_subscription(
            Image,
            '/detector/debug_image',
            self.image_callback,
            10
        )

        self.publisher = self.create_publisher(
            Image,
            '/detector/debug_image_rgb',
            10
        )

        self.get_logger().info(
            'BGR to RGB conversion node started'
        )

    def image_callback(self, msg):

        try:
            rgb_image = self.bridge.imgmsg_to_cv2(
                msg,
                desired_encoding='rgb8'
            )

            rgb_msg = self.bridge.cv2_to_imgmsg(
                rgb_image,
                encoding='rgb8'
            )

            rgb_msg.header = msg.header

            self.publisher.publish(rgb_msg)

        except Exception as e:
            self.get_logger().error(str(e))


def main(args=None):

    rclpy.init(args=args)

    node = BGRToRGBBridge()

    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
