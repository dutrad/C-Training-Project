#include "FaceDetection.h"
#include <opencv2/objdetect.hpp>

void FaceDetection::process(cv::Mat &frame)
{
    cv::CascadeClassifier face_cascade;
    face_cascade.load("../haarcascade_frontalface_default.xml");

    std::vector<cv::Rect> faces;

    face_cascade.detectMultiScale(frame, faces);

    for (size_t i = 0; i < faces.size(); i++) {
        cv::rectangle(frame, faces[i], cv::Scalar(255, 0, 0), 2);
    }
}