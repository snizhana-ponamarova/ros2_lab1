FROM ros:lyrical-ros-base

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake git python3-colcon-common-extensions \
    ros-lyrical-rclcpp ros-lyrical-rclcpp-components \
    ros-lyrical-rclcpp-lifecycle ros-lyrical-lifecycle-msgs \
    ros-lyrical-ros2component ros-lyrical-ros2lifecycle \
    && rm -rf /var/lib/apt/lists/*

COPY entrypoint.sh /entrypoint.sh
RUN sed -i 's/\r$//' /entrypoint.sh && chmod +x /entrypoint.sh
WORKDIR /ros2_ws
COPY ros2_ws/src ./src
ENTRYPOINT ["/entrypoint.sh"]
CMD ["bash"]
