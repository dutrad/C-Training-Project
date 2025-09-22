# ESCS-CPPTraining project


## Setup Camera Stream

We will use an RSTP stream created from the integrated camera from our laptop to grab frames and process them. This stream has to be available inside the DevContainer so the application can grab frames.

### MediMTX

Download the [MediaMTX](https://github.com/bluenviron/mediamtx/releases/download/v1.15.0/mediamtx_v1.15.0_windows_amd64.zip) application and unzip the folder in a convenient folder. This application will make the RTSP stream available for the DevContainer.

### FFMPEG

It will be responsible for opening the camera and sending this stream for MediaMTX. Download [FFMPEG](https://github.com/BtbN/FFmpeg-Builds/releases/download/latest/ffmpeg-master-latest-win64-gpl-shared.zip) and unzip it. 


## Start Camera Stream

Go to the MediaMTX folder and run the executable. Then, run the [open_cam](open_cam.bat) batch file to start the FFMPEG with the correct configurations.
