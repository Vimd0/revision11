#pragma once

#include <string>

namespace RevisionEngine
{

// Interface for progress displays shown during world loading and saving.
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
