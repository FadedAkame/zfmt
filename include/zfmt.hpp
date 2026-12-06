#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <string_view>

#include "zfmt-detail.hpp"

namespace zfmt {

/* --- Data Structures -------------------------- */
struct Buffer {
    char* data { };
    std::size_t capacity { };
    std::size_t size { };

    void append(char val);
    void append(std::string_view val);
    void reset();
};

struct FormatContext {
    Buffer& buffer;
    std::string_view fmt;
    std::span<const detail::FmtArg> vargs;
};

/* --- API -------------------------------------- */
template <class... Args>
inline void format(Buffer& buffer, std::string_view fmt, Args&&... args) {
    std::array<detail::FmtArg, sizeof...(Args) + 1> vargs { detail::make_fmtarg(args)..., { } };
    FormatContext ctx(buffer, fmt, vargs);
    detail::vformat(ctx);
}

}

/* --- Formatters ------------------------------- */
namespace zfmt {

template <>
struct Formatter<char> {
    static void write(FormatContext& ctx, char value) {
        ctx.buffer.append(value);
    }
};

template <>
struct Formatter<bool> {
    static void write(FormatContext& ctx, bool value) {
        ctx.buffer.append(value ? "true" : "false");
    }
};

template <class T>
    requires(std::is_integral_v<T> && !std::is_same_v<T, char> && !std::is_same_v<T, bool>)
struct Formatter<T> {
    static void write(FormatContext& ctx, T value) {
        detail::format_integer(ctx, value);
    }
};

template <class T>
    requires std::is_convertible_v<const T&, std::string_view>
struct Formatter<T> {
    static void write(FormatContext& ctx, const T& value) {
        ctx.buffer.append(std::string_view(value));
    }
};

}
