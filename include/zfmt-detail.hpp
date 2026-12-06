#pragma once

#include <cstdint>
#include <type_traits>

namespace zfmt {

struct FormatContext;

template <class T>
struct Formatter {
    static void write(FormatContext&, T) {
        static_assert(!sizeof(T), "zfmt: unsupported formatter type");
    }
};

}

namespace zfmt::detail {

void format_integer(FormatContext& ctx, std::int64_t value);
void format_integer(FormatContext& ctx, std::uint64_t value);

struct FmtArg {
    const void* value;
    void (*format)(const void*, FormatContext&);
};

template <class T>
FmtArg make_fmtarg(T& val) {
    using U = std::remove_cvref_t<T>;

    return {
        &val, [](const void* value, FormatContext& ctx) {
            Formatter<U>::write(ctx, *static_cast<const U*>(value));
        }
    };
}

void vformat(FormatContext& ctx);

}
