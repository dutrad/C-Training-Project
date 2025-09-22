::Get WSL Gateway IP
for /f "tokens=*" %%i in ('wsl -e sh -c "ip route list default | awk '{print $3}'"') do set WSL_IP=%%i

::Start streaming from webcam to MediaMTX server
start ..\ffmpeg-master-latest-win64-gpl-shared\bin\ffmpeg.exe -f dshow -i video="HP HD Camera" -framerate 30 -video_size 640x480 -f rtsp -rtsp_transport udp rtsp://%WSL_IP%:8554/webcam.h264