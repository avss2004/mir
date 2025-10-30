@echo off
setlocal enabledelayedexpansion
cd /d %~dp0
cd ..

set CFG_URL=https://raw.githubusercontent.com/pjreddie/darknet/master/cfg/yolov3.cfg
set WEIGHTS_URL=https://pjreddie.com/media/files/yolov3.weights

echo Downloading yolov3.cfg...
curl -L -o yolov3.cfg %CFG_URL%

echo Downloading yolov3.weights (200+ MB)...
curl -L -o yolov3.weights %WEIGHTS_URL%

echo Done.