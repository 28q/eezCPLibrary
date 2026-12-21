#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ShortestAbsentSubstring.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ShortestAbsentSubstring.hpp.html
#include "SuffixTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

// Among the shortest absent words, take the smallest in unsigned-byte order.
inline std::optional<std::string> shortest_absent_substring(std::string_view text,
                                                            std::string_view alphabet) {
    std::array<bool, 256> present{};
    std::vector<unsigned char> letters;
    for (unsigned char c : alphabet) present[c] = true;
    for (unsigned c = 0; c < 256; ++c) if (present[c]) letters.push_back(static_cast<unsigned char>(c));
    if (letters.empty()) return std::nullopt;
    if (letters.size() == 1) {
        std::size_t longest = 0, run = 0;
        for (unsigned char c : text) {
            run = c == letters.front() ? run + 1 : 0;
            longest = std::max(longest, run);
        }
        if (longest == std::numeric_limits<std::size_t>::max()) throw std::length_error("absent word too long");
        return std::string(longest + 1, static_cast<char>(letters.front()));
    }
    const SuffixTree tree(text);
    const auto nodes = tree.nodes();
    struct Path { int node; std::size_t parent; unsigned char byte; };
    std::vector<Path> q{{0, 0, 0}};
    for (std::size_t i = 0; i < q.size(); ++i) {
        const int v = q[i].node;
        const auto [l, r] = tree.edge(v);
        const auto lacking = [&](unsigned char c) {
            std::string s(1, static_cast<char>(c));
            for (std::size_t j = i; j; j = q[j].parent) s.push_back(static_cast<char>(q[j].byte));
            std::reverse(s.begin(), s.end());
            return s;
        };
        if (r - l > 1) {
            const auto required = static_cast<unsigned char>(text[l + 1]);
            return lacking(letters[letters.front() == required]);
        }
        const auto& children = nodes[v].children;
        std::size_t j = 0;
        const auto next = [&](int u) { return static_cast<unsigned char>(text[nodes[u].edge_begin]); };
        for (auto c : letters) {
            while (j < children.size() && next(children[j]) < c) ++j;
            if (j == children.size() || next(children[j]) != c) return lacking(c);
            q.push_back({children[j++], i, c});
        }
    }
    return std::nullopt;
}

} // namespace eez::daily
