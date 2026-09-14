#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>

namespace RevisionEngine::nbt::io
{

void writeByte(std::ostream& out, std::int8_t value);
void writeShort(std::ostream& out, std::int16_t value);
void writeInt(std::ostream& out, std::int32_t value);
void writeLong(std::ostream& out, std::int64_t value);
void writeFloat(std::ostream& out, float value);
void writeDouble(std::ostream& out, double value);
void writeBytes(std::ostream& out, const std::uint8_t* data, std::size_t count);
void writeUTF(std::ostream& out, const std::string& utf8);

std::int8_t readByte(std::istream& in);
std::int16_t readShort(std::istream& in);
std::int32_t readInt(std::istream& in);
std::int64_t readLong(std::istream& in);
float readFloat(std::istream& in);
double readDouble(std::istream& in);
void readFully(std::istream& in, std::uint8_t* data, std::size_t count);
std::string readUTF(std::istream& in);

std::string valueToString(std::int8_t value);
std::string valueToString(std::int16_t value);
std::string valueToString(std::int32_t value);
std::string valueToString(std::int64_t value);
std::string valueToString(float value);
std::string valueToString(double value);

} // namespace RevisionEngine::nbt::io
