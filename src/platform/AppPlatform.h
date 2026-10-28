#pragma once

#include <filesystem>
#include <string>

namespace RevisionEngine::platform
{

std::filesystem::path appDataDir();

std::filesystem::path gameResourcesDir();

void showErrorDialog(const std::string& title, const std::string& message);

std::filesystem::path showOpenFileDialog(const std::string& title, const std::string& filterDescription, const std::string& filterPatterns);

} // namespace RevisionEngine::platform
