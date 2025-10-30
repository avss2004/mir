# PowerShell: download YOLOv3 cfg and weights next to the executable (project root)
$ErrorActionPreference = "Stop"
Set-Location -Path (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location ..

$cfgUrl = "https://raw.githubusercontent.com/pjreddie/darknet/master/cfg/yolov3.cfg"
$weightsUrl = "https://pjreddie.com/media/files/yolov3.weights"

Write-Host "Downloading yolov3.cfg..."
Invoke-WebRequest -Uri $cfgUrl -OutFile "yolov3.cfg"

Write-Host "Downloading yolov3.weights (200+ MB)..."
Invoke-WebRequest -Uri $weightsUrl -OutFile "yolov3.weights"

Write-Host "Done."