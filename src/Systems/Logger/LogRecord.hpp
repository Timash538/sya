#pragma once

#include <array>
#include <chrono>
#include <source_location>
#include <string_view>

#include <LogBuffer.hpp>
#include <LogLevel.hpp>

namespace sya::logging
{

struct LogRecord
{
    static constexpr std::size_t MessageCapacity = 512;
    template <typename... Args>
    LogRecord(LogLevel level, std::source_location location, std::string_view title, Args&&... args) noexcept
        : m_level(level), m_timestamp(std::chrono::system_clock::now()), m_location(location)
    {
        LogBuffer logBuffer(m_message);
        logBuffer.append(title);
        ((logBuffer.append(" | "), logBuffer.appendValue(args)), ...);
        m_messageSize = logBuffer.size();
        m_truncated = logBuffer.truncated();
    }

    std::string_view text() const noexcept
    {
        return {m_message.data(), m_messageSize};
    }
    LogLevel m_level;

    std::chrono::system_clock::time_point m_timestamp;

    std::source_location m_location;

    std::array<char, MessageCapacity> m_message{};
    std::size_t m_messageSize{0};
    bool m_truncated{false};
};
} // namespace sya::logging
