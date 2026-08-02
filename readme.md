装了rqt插件，要先删除配置文件
 rm -rf ~/.config/ros.org/rqt_gui.ini
 rviz2也可以可视化
 bag可以记录话题和播放
 ros2 bag record 话题名
 ros2 bag play 生成的文件名，把监听到的话题发出来，控制小海龟