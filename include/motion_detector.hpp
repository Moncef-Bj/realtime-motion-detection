#ifndef MOTION_DETECTOR_HPP
#define MOTION_DETECTOR_HPP

#include <opencv2/opencv.hpp>
#include <opencv2/video/background_segm.hpp>
#include <string>
#include <chrono>

class MotionDetector {
public:
    MotionDetector() {
        bgSubtractor_ = cv::createBackgroundSubtractorMOG2(500, 16, true);
        sensitivity_ = 25;
        minArea_ = 500;
        frameCount_ = 0;
        fps_ = 0.0;
        lastTime_ = std::chrono::high_resolution_clock::now();
    }
    
    void processFrame(const cv::Mat& input, cv::Mat& output, cv::Mat& mask) {
        output = input.clone();
        bgSubtractor_->apply(input, mask);
        cv::threshold(mask, mask, 200, 255, cv::THRESH_BINARY);
        
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
        cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel);
        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel);
        cv::dilate(mask, mask, kernel, cv::Point(-1, -1), 2);
        
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask.clone(), contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        
        motionDetected_ = false;
        motionZones_ = 0;
        
        for (const auto& contour : contours) {
            double area = cv::contourArea(contour);
            if (area < minArea_) continue;
            
            motionDetected_ = true;
            motionZones_++;
            
            cv::Rect rect = cv::boundingRect(contour);
            cv::Scalar color = cv::Scalar(0, 255, 0);
            if (area > 5000) color = cv::Scalar(0, 165, 255);
            if (area > 15000) color = cv::Scalar(0, 0, 255);
            
            cv::rectangle(output, rect, color, 2);
            int percentage = static_cast<int>((area / (input.cols * input.rows)) * 100);
            std::string label = "Motion " + std::to_string(percentage) + "%";
            cv::putText(output, label, cv::Point(rect.x, rect.y - 10),
                       cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 2);
        }
        
        updateFPS();
        drawOverlay(output);
    }
    
    void increaseSensitivity() { if (minArea_ > 100) minArea_ -= 100; }
    void decreaseSensitivity() { if (minArea_ < 5000) minArea_ += 100; }
    void reset() { bgSubtractor_ = cv::createBackgroundSubtractorMOG2(500, 16, true); }
    
    bool isMotionDetected() const { return motionDetected_; }
    int getMotionZones() const { return motionZones_; }
    double getFPS() const { return fps_; }

private:
    cv::Ptr<cv::BackgroundSubtractorMOG2> bgSubtractor_;
    int sensitivity_;
    int minArea_;
    bool motionDetected_;
    int motionZones_;
    int frameCount_;
    double fps_;
    std::chrono::high_resolution_clock::time_point lastTime_;
    
    void updateFPS() {
        frameCount_++;
        auto currentTime = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double>(currentTime - lastTime_).count();
        if (elapsed >= 1.0) {
            fps_ = frameCount_ / elapsed;
            frameCount_ = 0;
            lastTime_ = currentTime;
        }
    }
    
    void drawOverlay(cv::Mat& frame) {
        cv::Mat overlay = frame.clone();
        cv::rectangle(overlay, cv::Point(0, 0), cv::Point(frame.cols, 70), 
                     cv::Scalar(0, 0, 0), -1);
        cv::addWeighted(overlay, 0.5, frame, 0.5, 0, frame);
        
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        std::string timestamp = std::ctime(&time);
        timestamp = timestamp.substr(0, timestamp.length() - 1);
        cv::putText(frame, timestamp, cv::Point(10, 25),
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 1);
        
        std::string fpsText = "FPS: " + std::to_string(static_cast<int>(fps_));
        cv::putText(frame, fpsText, cv::Point(frame.cols - 100, 25),
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
        
        std::string status = motionDetected_ ? 
            "MOTION DETECTED! (" + std::to_string(motionZones_) + " zones)" : "No motion";
        cv::Scalar statusColor = motionDetected_ ? cv::Scalar(0, 0, 255) : cv::Scalar(0, 255, 0);
        cv::putText(frame, status, cv::Point(10, 50),
                   cv::FONT_HERSHEY_SIMPLEX, 0.6, statusColor, 2);
        
        std::string sensText = "Sensitivity: " + std::to_string(5500 - minArea_);
        cv::putText(frame, sensText, cv::Point(frame.cols - 180, 50),
                   cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
        
        std::string instructions = "[Q] Quit  [R] Reset  [+/-] Sensitivity  [S] Screenshot";
        cv::putText(frame, instructions, cv::Point(10, frame.rows - 10),
                   cv::FONT_HERSHEY_SIMPLEX, 0.45, cv::Scalar(200, 200, 200), 1);
    }
};

#endif