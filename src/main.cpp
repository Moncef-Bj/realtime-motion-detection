#include <iostream>
#include <opencv2/opencv.hpp>
#include "motion_detector.hpp"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   REALTIME MOTION DETECTION SYSTEM    " << std::endl;
    std::cout << "========================================" << std::endl;
    
    cv::VideoCapture cap(0);
    
    if (!cap.isOpened()) {
        std::cerr << "[ERROR] Cannot open webcam!" << std::endl;
        return -1;
    }
    
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    cap.set(cv::CAP_PROP_FPS, 30);
    cap.set(cv::CAP_PROP_BUFFERSIZE, 1);
    
    std::cout << "[INFO] Webcam opened successfully!" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  [Q] - Quit" << std::endl;
    std::cout << "  [R] - Reset background" << std::endl;
    std::cout << "  [+] - Increase sensitivity" << std::endl;
    std::cout << "  [-] - Decrease sensitivity" << std::endl;
    std::cout << "  [S] - Screenshot" << std::endl;
    std::cout << "  [M] - Toggle multi-view" << std::endl;
    
    MotionDetector detector;
    
    cv::Mat frame, output, mask;
    bool multiView = true;
    int screenshotCount = 0;
    
    while (true) {
        cap >> frame;
        if (frame.empty()) break;
        
        detector.processFrame(frame, output, mask);
        
        if (multiView) {
            cv::Mat maskBGR;
            cv::cvtColor(mask, maskBGR, cv::COLOR_GRAY2BGR);
            
            cv::Mat originalLabeled = frame.clone();
            cv::Mat maskLabeled = maskBGR.clone();
            
            cv::rectangle(originalLabeled, cv::Point(0, frame.rows - 30), 
                         cv::Point(120, frame.rows), cv::Scalar(0, 0, 0), -1);
            cv::rectangle(maskLabeled, cv::Point(0, frame.rows - 30), 
                         cv::Point(120, frame.rows), cv::Scalar(0, 0, 0), -1);
            
            cv::putText(originalLabeled, "ORIGINAL", cv::Point(10, frame.rows - 10),
                       cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
            cv::putText(maskLabeled, "MASK", cv::Point(10, frame.rows - 10),
                       cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
            
            cv::Mat topRow;
            cv::hconcat(originalLabeled, maskLabeled, topRow);
            
            cv::Mat outputResized;
            cv::resize(output, outputResized, cv::Size(topRow.cols, output.rows));
            
            cv::Mat display;
            cv::vconcat(topRow, outputResized, display);
            
            cv::Mat finalDisplay;
            cv::resize(display, finalDisplay, cv::Size(), 0.6, 0.6);
            
            cv::imshow("Motion Detection System", finalDisplay);
        } else {
            cv::imshow("Motion Detection System", output);
        }
        
        int key = cv::waitKey(1) & 0xFF;
        
        if (key == 'q' || key == 'Q') break;
        else if (key == 'r' || key == 'R') {
            detector.reset();
            std::cout << "[INFO] Background reset!" << std::endl;
        }
        else if (key == '+' || key == '=') {
            detector.increaseSensitivity();
            std::cout << "[INFO] Sensitivity increased" << std::endl;
        }
        else if (key == '-') {
            detector.decreaseSensitivity();
            std::cout << "[INFO] Sensitivity decreased" << std::endl;
        }
        else if (key == 's' || key == 'S') {
            std::string filename = "screenshot_" + std::to_string(screenshotCount++) + ".png";
            cv::imwrite(filename, output);
            std::cout << "[INFO] Screenshot saved: " << filename << std::endl;
        }
        else if (key == 'm' || key == 'M') {
            multiView = !multiView;
            cv::destroyAllWindows();
            std::cout << "[INFO] Multi-view: " << (multiView ? "ON" : "OFF") << std::endl;
        }
    }
    
    cap.release();
    cv::destroyAllWindows();
    std::cout << "[INFO] Program ended." << std::endl;
    return 0;
}