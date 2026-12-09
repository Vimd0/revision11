#pragma once

namespace RevisionEngine
{

// A queued write job for the background file I/O thread.
class IThreadedFileIO
{
public:
    virtual ~IThreadedFileIO() = default;
    virtual bool writeNextIO() = 0;
};

} // namespace RevisionEngine
