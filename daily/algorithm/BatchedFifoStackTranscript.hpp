#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedFifoStackTranscript.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedFifoStackTranscript.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::array<std::uint64_t, 3>>>
batched_fifo_stack_transcript(std::span<const std::pair<bool, std::uint64_t>> q) {
    using U = std::uint64_t;
    U in = 0, out = 0;
    std::vector<std::array<U, 3>> z;
    for (std::size_t i = 0; i < q.size(); ++i) {
        auto [drop, k] = q[i];
        if (!k)
            continue;
        if (drop) {
            if (k > std::numeric_limits<U>::max() - in - out)
                throw std::overflow_error("stock");
            in += k;
            z.push_back({i, 0, k});
            continue;
        }
        if (k > out && k - out > in)
            return std::nullopt;
        auto t = std::min(k, out);
        if (t) {
            z.push_back({i, 2, t});
            out -= t;
            k -= t;
        }
        if (k) {
            z.push_back({i, 1, in});
            out = in - k;
            in = 0;
            z.push_back({i, 2, k});
        }
    }
    return z;
}
} // namespace eez::daily
