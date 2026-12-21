#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixFunctionReconstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunctionReconstruction.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Lexicographically smallest symbol sequence in [0, alphabet_size).
inline std::optional<std::vector<unsigned>>
reconstruct_prefix_function(std::span<const std::size_t> pi, unsigned alphabet_size = 64) {
    if (alphabet_size > 64) throw std::invalid_argument("at most 64 symbols");
    std::vector<unsigned> out(pi.size());
    std::vector<std::uint64_t> outgoing(pi.size());
    for (std::size_t i = 0; i < pi.size(); ++i) {
        if (pi[i] > i) return std::nullopt;
        const auto k = i ? pi[i - 1] : 0;
        if (!pi[i]) {
            out[i] = i ? unsigned(std::countr_one(outgoing[k])) : 0;
            if (out[i] >= alphabet_size) return std::nullopt;
        } else {
            out[i] = out[pi[i] - 1];
        }
        auto q = k;
        while (q && out[q] != out[i]) q = pi[q - 1];
        if (i && out[q] == out[i]) ++q;
        if (q != pi[i]) return std::nullopt;
        outgoing[i] = (i ? outgoing[k] : 0) | (std::uint64_t{1} << out[i]);
    }
    return out;
}

} // namespace eez::daily
