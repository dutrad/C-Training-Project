# ESCS-CPPTraining project

## Environment

This project runs on a WSL environment. Clone it directly inside the Linux subsystem.

Install the required dependencies with the following command:

```
sudo apt install -y cmake build-essential libopencv-dev libprotobuf-dev protobuf-compiler gstreamer1.0-* qtbase5-dev qt5-qmake qtdeclarative5-dev qml-module-qtquick2 qml-module-qtquick-window2 qml-module-qtquick-layouts qml-module-qtquick-controls2 qml-module-qtquick-templates2 qml-module-qtgraphicaleffects
```

## Setup Camera Stream

We will use an RSTP stream created from the integrated camera from our laptop to grab frames and process them. This stream has to be available inside the DevContainer so the application can grab frames.

### MediMTX

Download the [MediaMTX](https://github.com/bluenviron/mediamtx/releases/download/v1.15.0/mediamtx_v1.15.0_windows_amd64.zip) application and unzip the folder in a convenient folder. This application will make the RTSP stream available for the DevContainer.

### FFMPEG

It will be responsible for opening the camera and sending this stream for MediaMTX. Download [FFMPEG](https://github.com/BtbN/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-win64-gpl-shared.zip) and unzip it. 


## Start Camera Stream

In a WSL command line, run the following comman and save the ip address displayed:
```bash
ip route list default | awk '{print $3}'
```

Our application will connect to this address to grab the frames sent by the RTSP server. Update the ip in the [main file](main.cpp) if needed.

The following instructions should be executed in the Windows environment.

Go to the MediaMTX folder and run the executable.

Then, replace the `ip` tag in the command below to start the FFMPEG application:

```bash
./ffmpeg -f dshow -i video="HP HD Camera" -framerate 30 -video_size 640x480 -f rtsp -rtsp_transport udp rtsp://<ip>:8554/webcam.h264
```

Other cameras can be found by running:
```bash
./ffmpeg -list_devices true -f dshow -i dummy
```

A more extensive explanation is available at https://gist.github.com/edjdavid/513cbee3f9a10cd06e9e49e8bdfa0f96
