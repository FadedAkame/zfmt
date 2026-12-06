# zfmt
zfmt is a small C++20 formatting library meant to be minimal, performant and not bloat your binary.
zfmt intentionally removes a lot of formatting features, like float/double formatting, all to be as small as possible.

## Why
zfmt was an idea for my compiler Zink, as std::format and {fmt} both had its ups and downs, so I made my own to learn and have a reuseable small formatting library for simple use cases.

## Capabilities
zfmt currently is NOT meant to be industry-grade and not throughly tested. This library is NOT meant to replace formatters like {fmt}.
zfmt doesn't support compile time format string checking yet.

zfmt supports basic integer, string, boolean and character printing, only supporting ASCII.
zfmt also supports custom formatters.

> **NOTE:** zfmt is very fresh THERE WILL BE BUGS

# Examples
*println implementation in zfmt*
```
#include <cstdio>
#include <string_view>
#include <utility>
#include <zfmt.hpp>

template <class... Args>
inline void println(std::string_view fmt, Args&&... args) {
    char storage[1024];
    zfmt::Buffer buff { storage, 1024 };
    zfmt::format(buff, fmt, std::forward<Args>(args)...);

    buff.append('\n');
    std::fwrite(buff.data, 1, buff.size, stdout);
}

int main() {
    println("Hello, {}", "world!"); // Hello, world!\n
}
```

*Custom format type in zfmt*
```
#include <cstdint>
#include <zfmt-detail.hpp>

struct Voxel3 {
    std::uint64_t x, y, z;
};

namespace zfmt {

template <>
struct Formatter<Voxel3> {
    static void write(FormatContext& ctx, Voxel3 value) {
        /* format_integer calls may be ambiguous, std::uint64_t & std::int64_t
         * are for reference used for both function overloads. a static_cast may
         * be required to pass in values. :( */
        ctx.buffer.append('(');
        detail::format_integer(ctx, value.x);
        ctx.buffer.append(", ");
        detail::format_integer(ctx, value.y);
        ctx.buffer.append(", ");
        detail::format_integer(ctx, value.z);
        ctx.buffer.append(')');
    }
};

}

int main() {
    Voxel3 block { 5, 10, 15 };
    println("{}", block); // (5, 10, 15)
}
```

## Requirements
*Developed and tested on Arch Linux*
- **OS:** Linux
- **Compiler:** GCC/Clang w/ C++20 support
- **Build System:** CMake
