#include "IFrameReader.h"
#include "ISerializer.h"

#include <memory>

class TextGrabber : public IFrameReader
{
public:
    TextGrabber(const std::shared_ptr<ISerializer>& serializer, const std::string& directory = "processed_frames")
        : _directory(directory), _serializer(serializer) {};
    virtual ~TextGrabber() = default;
    bool start() override;
    bool readFrame(cv::Mat& frame) override;
private:
    std::string _directory;
    uint64_t _frameCount{0};

    inline std::string generateFilename() const;
    std::shared_ptr<ISerializer> _serializer;
};
