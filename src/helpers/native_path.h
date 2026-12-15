// SPDX-License-Identifier: MIT

#pragma once

#include <string>
#include <vector>

#include <godot_cpp/variant/string.hpp>

#ifdef _WIN32
// Declared directly instead of including <windows.h>, whose macros (FAILED, ERROR, ...)
// collide with Godot's identifiers.
extern "C" __declspec(dllimport) unsigned long __stdcall GetShortPathNameW(const wchar_t*, wchar_t*, unsigned long);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int, unsigned long, const wchar_t*, int, char*, int, const char*, int*);
#endif

namespace gdvosk
{
    /**
     * Converts a filesystem path to the narrow encoding Vosk/Kaldi expect.
     * They open files with narrow C/C++ APIs, which on Windows interpret paths in the active
     * ANSI code page rather than UTF-8. The 8.3 short name is preferred because it is ASCII
     * whenever short names are enabled on the volume.
     */
    inline std::string to_native_path(const godot::String& path)
    {
#ifdef _WIN32
        auto wide = path.replace("/", "\\").utf16();
        auto* wide_path = reinterpret_cast<const wchar_t*>(wide.get_data());

        std::vector<wchar_t> short_path(32768);
        auto short_length = GetShortPathNameW(wide_path, short_path.data(), static_cast<unsigned long>(short_path.size()));
        const wchar_t* source = short_length > 0 && short_length < short_path.size() ? short_path.data() : wide_path;

        constexpr unsigned int CP_ACP_VALUE = 0;
        auto size = WideCharToMultiByte(CP_ACP_VALUE, 0, source, -1, nullptr, 0, nullptr, nullptr);
        if (size > 0)
        {
            std::string narrow(static_cast<size_t>(size), '\0');
            WideCharToMultiByte(CP_ACP_VALUE, 0, source, -1, narrow.data(), size, nullptr, nullptr);
            narrow.resize(static_cast<size_t>(size - 1));
            return narrow;
        }
#endif
        return std::string(path.utf8().get_data());
    }
}
