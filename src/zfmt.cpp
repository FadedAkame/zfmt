#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <system_error>

#include "zfmt.hpp"

namespace zfmt {

void Buffer::append(char val) {
    if (size >= capacity)
        return;
    data[size++] = val;
}

void Buffer::append(std::string_view val) {
    for (char c : val) {
        if (size >= capacity)
            break;

        data[size++] = c;
    }
}

void Buffer::reset() {
    size = 0;
}

}

namespace zfmt::detail {

void vformat(FormatContext& ctx) {
    std::size_t start_pos = 0;
    std::size_t arg_pos = 0;
    for (std::size_t i = 0; i < ctx.fmt.length(); ++i) {
        if (ctx.fmt[i] == '{' && ctx.fmt[i + 1] == '}') {
            ctx.buffer.append(ctx.fmt.substr(start_pos, i));
            start_pos = i + 2;
            ctx.vargs[arg_pos].format(ctx.vargs[arg_pos].value, ctx);
        }
    }

    ctx.buffer.append(ctx.fmt.substr(start_pos));
}

void format_integer(FormatContext& ctx, std::int64_t value) {
    char tmp[32];

    auto [ptr, ec] = std::to_chars(tmp, tmp + sizeof(tmp), value);

    if (ec == std::errc { })
        ctx.buffer.append(std::string_view(tmp, static_cast<std::size_t>(ptr - tmp)));
}
void format_integer(FormatContext& ctx, std::uint64_t value) {
    char tmp[32];

    auto [ptr, ec] = std::to_chars(tmp, tmp + sizeof(tmp), value);

    if (ec == std::errc { })
        ctx.buffer.append(std::string_view(tmp, static_cast<std::size_t>(ptr - tmp)));
}

}
