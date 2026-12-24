#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OptionalBackspaceKeys.hpp
// https://28q.github.io/eezCPLibrary/daily/string/OptionalBackspaceKeys.hpp.html
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace eez::daily {

// Press each key once, either typing its own byte ('T') or backspacing ('B').
// A backspace on an empty buffer is legal. Returns a minimum-backspace script.
inline std::optional<std::string> optional_backspace_keys(std::string_view p, std::string_view q) {
    std::string ops(p.size(),'T');
    auto i = p.size(), j = q.size();
    while (j) {
        if (!i) return std::nullopt;
        if (p[i-1] == q[j-1]) { --i; --j; }
        else {
            if (i < 2) return std::nullopt;
            ops[i-1] = 'B';
            i -= 2;
        }
    }
    if (i % 2) ops[0] = 'B';
    for (std::size_t end=i; end>=2; end-=2) ops[end-1] = 'B';
    return ops;
}
} // namespace eez::daily
