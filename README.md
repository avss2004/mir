# YOLO Detector (C++ + OpenCV DNN)

A minimal, ready-to-build YOLOv3 object detector in **C++** using **OpenCV DNN**. Works with **webcam**, **image**, or **video**.

## 1) Prerequisites
- CMake 3.12+
- A C++17 compiler (Visual Studio / MinGW / Clang / GCC)
- OpenCV (with `dnn` module)

### Windows (Visual Studio)
1. Install OpenCV (from https://opencv.org/releases/).
2. Start **x64 Native Tools Command Prompt for VS**.
3. Add `opencv\build\x64\vcXX\bin` to your PATH (replace `XX`).

### Windows (MinGW)
- Install MSYS2 or MinGW, and ensure `g++` and `mingw32-make` are on PATH.

### Linux/macOS
```bash
sudo apt-get install libopencv-dev cmake g++   # Ubuntu/Debian
# or brew install opencv cmake                  # macOS
```

## 2) Download model files
Use one of the scripts to download the files next to the executable:
- `yolov3.weights`
- `yolov3.cfg`

**Option A: Windows PowerShell**
```powershell
cd scripts
./download_yolo.ps1
```

**Option B: Windows CMD**
```bat
cd scripts
download_yolo.bat
```

**Option C: Linux/macOS**
```bash
cd scripts
bash download_yolo.sh
```

> If the download links ever change, open the script and update the URLs.

## 3) Build
From the project root:
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

If you see an error like `Running 'nmake' '-?' no such file or directory`, you launched CMake from a shell that doesn't have a compiler.
- For Visual Studio: use **x64 Native Tools Command Prompt for VS**.
- For MinGW: generate with `-G "MinGW Makefiles"` and build using `mingw32-make`:

```bash
cmake -G "MinGW Makefiles" ..
mingw32-make
```

## 4) Run
Copy or run from the build folder where `yolov3.cfg` and `yolov3.weights` exist.

- Webcam:
```bash
./yolodetector
```

- Image:
```bash
./yolodetector path/to/image.jpg
```

- Video:
```bash
./yolodetector path/to/video.mp4
```

## 5) Notes
- For CUDA acceleration, build OpenCV with CUDA and switch backend/target in `main.cpp`:
```cpp
// net.setPreferableBackend(DNN_BACKEND_CUDA);
// net.setPreferableTarget(DNN_TARGET_CUDA);
```
- Thresholds are set to 0.5 (confidence) and 0.4 (NMS). Adjust as needed.