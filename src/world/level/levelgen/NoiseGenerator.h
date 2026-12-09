#pragma once

namespace RevisionEngine
{

// Base class for noise generators.
class NoiseGenerator
{
public:
    NoiseGenerator() = default;
    virtual ~NoiseGenerator() = default;

    NoiseGenerator(const NoiseGenerator&) = delete;
    NoiseGenerator& operator=(const NoiseGenerator&) = delete;
};

} // namespace RevisionEngine
