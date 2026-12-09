#pragma once

#include <string>

namespace RevisionEngine
{

class IProgressUpdate
{
public:
    virtual ~IProgressUpdate() = default;
    virtual void printText(const std::string& s) = 0;
    virtual void displaySavingString(const std::string& s) = 0;
    virtual void displayLoadingString(const std::string& s) = 0;
    virtual void setLoadingProgress(int i) = 0;
};

} // namespace RevisionEngine
