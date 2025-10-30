#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <fstream>
#include <iostream>
#include <string>

using namespace cv;
using namespace dnn;
using std::string;
using std::vector;

static void ensureFileExists(const string& path, const string& hint) {
    std::ifstream f(path);
    if (!f.good()) {
        std::cerr << "[ERROR] Missing file: " << path << "\n";
        std::cerr << "Hint: " << hint << "\n";
        std::exit(1);
    }
}

int main(int argc, char** argv) {
    // Paths (relative to working dir). You can pass video path as argv[1].
    string cfg = "yolov3.cfg";
    string weights = "yolov3.weights";
    string names = "data/coco.names";

    ensureFileExists(cfg, "Run scripts/download_yolo.* to fetch cfg/weights, or put them next to the exe.");
    ensureFileExists(weights, "Run scripts/download_yolo.* to fetch cfg/weights, or put them next to the exe.");
    ensureFileExists(names, "coco.names should be inside data/ folder.");

    // Load class names
    vector<string> classNames;
    {
        std::ifstream classFile(names);
        string line;
        while (std::getline(classFile, line)) {
            if(!line.empty()) classNames.push_back(line);
        }
        if (classNames.empty()) {
            std::cerr << "[ERROR] No class names loaded from " << names << "\n";
            return 1;
        }
    }

    // Load network
    Net net = readNetFromDarknet(cfg, weights);
    // Use CUDA if available (comment these two lines if your OpenCV isn't built with CUDA)
    // net.setPreferableBackend(DNN_BACKEND_CUDA);
    // net.setPreferableTarget(DNN_TARGET_CUDA);
    // CPU fallback
    net.setPreferableBackend(DNN_BACKEND_OPENCV);
    net.setPreferableTarget(DNN_TARGET_CPU);

    // Open source: webcam if no arg, else treat arg as video/image path
    string source = (argc > 1) ? argv[1] : "";
    bool isImage = false;
    VideoCapture cap;
    Mat image;

    if (source.empty()) {
        cap.open(0);
        if (!cap.isOpened()) {
            std::cerr << "[ERROR] Cannot open default camera.\n";
            return 1;
        }
        std::cout << "[INFO] Using webcam (ESC to quit)\n";
    } else {
        // Try image first
        image = imread(source);
        if (!image.empty()) {
            isImage = true;
            std::cout << "[INFO] Running on image: " << source << "\n";
        } else {
            cap.open(source);
            if (!cap.isOpened()) {
                std::cerr << "[ERROR] Cannot open: " << source << "\n";
                return 1;
            }
            std::cout << "[INFO] Running on video: " << source << " (ESC to quit)\n";
        }
    }

    auto processFrame = [&](Mat& frame) {
        Mat blob;
        blobFromImage(frame, blob, 1.0/255.0, Size(416, 416), Scalar(), true, false);
        net.setInput(blob);

        vector<String> layerNames = net.getUnconnectedOutLayersNames();
        vector<Mat> outs;
        net.forward(outs, layerNames);

        vector<int> classIds;
        vector<float> confidences;
        vector<Rect> boxes;

        for (auto& out : outs) {
            const float* data = (float*)out.data;
            for (int i = 0; i < out.rows; ++i, data += out.cols) {
                Mat scores = out.row(i).colRange(5, out.cols);
                Point classIdPoint;
                double confidence;
                minMaxLoc(scores, 0, &confidence, 0, &classIdPoint);
                if (confidence > 0.5) {
                    int centerX = (int)(data[0] * frame.cols);
                    int centerY = (int)(data[1] * frame.rows);
                    int width   = (int)(data[2] * frame.cols);
                    int height  = (int)(data[3] * frame.rows);
                    int left = centerX - width / 2;
                    int top  = centerY - height / 2;
                    classIds.push_back(classIdPoint.x);
                    confidences.push_back((float)confidence);
                    boxes.emplace_back(left, top, width, height);
                }
            }
        }

        vector<int> indices;
        NMSBoxes(boxes, confidences, 0.5f, 0.4f, indices);
        for (int idx : indices) {
            Rect box = boxes[idx];
            rectangle(frame, box, Scalar(0, 255, 0), 2);
            string label = classNames[classIds[idx]] + " " + cv::format("%.2f", confidences[idx]);
            int baseLine = 0;
            Size labelSize = getTextSize(label, FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseLine);
            int top = std::max(box.y, labelSize.height);
            rectangle(frame, Point(box.x, top - labelSize.height),
                      Point(box.x + labelSize.width, top + baseLine), Scalar(0, 255, 0), FILLED);
            putText(frame, label, Point(box.x, top), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0,0,0), 1);
        }
    };

    if (isImage) {
        processFrame(image);
        imshow("YOLO Detection (Image)", image);
        cv::waitKey(0);
    } else {
        Mat frame;
        while (true) {
            if (!cap.read(frame) || frame.empty()) break;
            processFrame(frame);
            imshow("YOLO Detection", frame);
            if (cv::waitKey(1) == 27) break; // ESC
        }
    }
    return 0;
}