/*
 * Copyright (c) 2018, The Linux Foundation. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above
 *       copyright notice, this list of conditions and the following
 *       disclaimer in the documentation and/or other materials provided
 *       with the distribution.
 *     * Neither the name of The Linux Foundation nor the names of its
 *       contributors may be used to endorse or promote products derived
 *       from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef SRC_UTILS_LOG_H_
#define SRC_UTILS_LOG_H_

#include <cstdio>
#include <string>
#include <type_traits>

/// Syslog severity level
enum struct LogSeverity {
    kEmergency = 0,
    kAlert = 1,
    kCritical = 2,
    kError = 3,
    kWarning = 4,
    kNotice = 5,
    kInfo = 6,
    kDebug = 7
};

template <typename EnumType>
constexpr typename std::common_type<
    int, typename std::underlying_type<EnumType>::type>::type
toInt(const EnumType& v) {
    // Cast the enum to at least an int so that if the enum is a char, we still
    // print the value instead of the character. Also since "unsigned" has
    // priority over "signed", use "int" for the target type so that if the enum
    // has the same size as the target type, the cast will use the same sign as
    // the enum.
    return static_cast<typename std::common_type<
        int, typename std::underlying_type<EnumType>::type>::type>(v);
}

// Use macros so we can benefit from the compiler's format check
#define Log(severity, fmt, ...) \
    fprintf(stderr, "<%d>" fmt "\n", toInt(severity), ##__VA_ARGS__)

#define LogError(...) Log(LogSeverity::kError, __VA_ARGS__)
#define LogWarning(...) Log(LogSeverity::kWarning, __VA_ARGS__)
#define LogInfo(...) Log(LogSeverity::kInfo, __VA_ARGS__)
#define LogDebug(...) Log(LogSeverity::kDebug, __VA_ARGS__)

#endif  // SRC_UTILS_LOG_H_
