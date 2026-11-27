#include <iostream>
#include <stdio.h>
#include <memory>
#include "ShowFrame.h"
#include "Base64Serializer.h"
#include "QtFrameGrabber.h"

int main(int argc, char** argv)
{
    QtFrameGrabber frameReader(std::make_shared<Base64Serializer>());
    if (!frameReader.start()) {
        std::cerr << "ERROR! Unable to read frames\n";
        return -1;
    }

    std::shared_ptr<IExportFrame> exporter = std::make_shared<ShowFrame>();
    cv::Mat frame;
    while(true) {
        if (!frameReader.readFrame(frame)) {
            std::cerr << "ERROR! Unable to grab frame\n";
            break;
        }

        exporter->exportFrame(frame);
    }

    return 0;
}
