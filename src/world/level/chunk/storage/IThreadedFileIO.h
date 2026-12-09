#pragma once

namespace RevisionEngine
{

class IThreadedFileIO
{
public:
    virtual ~IThreadedFileIO() = default;
    virtual bool writeNextIO() = 0;
};

} // namespace RevisionEngine
