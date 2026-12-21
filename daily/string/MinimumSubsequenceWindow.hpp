#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumSubsequenceWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumSubsequenceWindow.hpp.html
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class MinimumSubsequenceWindow {
    std::array<std::vector<std::size_t>, 256> positions_;
    std::size_t m_;
public:
    using Interval = std::pair<std::size_t, std::size_t>;
    explicit MinimumSubsequenceWindow(std::string_view pattern) : m_(pattern.size()) {
        for (std::size_t i = m_; i > 0; --i)
            positions_[static_cast<unsigned char>(pattern[i - 1])].push_back(i - 1);
    }
    // Shortest containing window, ties by smallest left endpoint; half-open.
    std::optional<Interval> query(std::string_view text) const {
        if (!m_) return Interval{0, 0};
        if (text.size() < m_) return std::nullopt;
        constexpr auto missing = std::numeric_limits<std::size_t>::max();
        std::vector<std::size_t> start(m_, missing);
        std::optional<Interval> best;
        for (std::size_t i = 0; i < text.size(); ++i) {
            for (const auto j : positions_[static_cast<unsigned char>(text[i])]) {
                if (j && start[j - 1] == missing) continue;
                start[j] = j ? start[j - 1] : i;
                if (j + 1 != m_) continue;
                const auto l = start[j], r = i + 1;
                if (r - l == m_) return Interval{l, r};
                if (!best || r - l < best->second - best->first ||
                    (r - l == best->second - best->first && l < best->first))
                    best = {l, r};
            }
        }
        return best;
    }
};

} // namespace eez::daily
