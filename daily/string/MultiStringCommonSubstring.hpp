#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MultiStringCommonSubstring.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MultiStringCommonSubstring.hpp.html
#include "SuffixIndex.hpp"
#include <cstddef>
#include <deque>
#include <limits>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

struct SharedSubstring {
    int word = 0, start = 0, length = 0;
};

// Counts input word IDs, not the number of occurrences within one word.
template<class Words>
SharedSubstring longest_shared_substring(const Words& words, int at_least) {
    constexpr auto max = std::size_t(std::numeric_limits<int>::max() - 1);
    if (at_least <= 0 || std::size_t(at_least) > words.size()) throw std::out_of_range("word threshold");
    if (words.size() > max - 255) throw std::length_error("too many words");
    const int q = static_cast<int>(words.size());
    std::size_t total = words.size();
    int nonempty = 0;
    SharedSubstring best;
    for (int i = 0; i < q; ++i) {
        const std::string_view s = words[i];
        if (s.size() > max - total) throw std::length_error("combined text too large");
        total += s.size();
        if (!s.empty()) ++nonempty;
        if (at_least == 1 && s.size() > std::size_t(best.length))
            best = {i, 0, static_cast<int>(s.size())};
    }
    if (at_least == 1 || nonempty < at_least) return best;

    std::vector<int> data, owner, starts;
    data.reserve(total);
    owner.reserve(total);
    starts.reserve(q);
    for (int id = 0; id < q; ++id) {
        starts.push_back(static_cast<int>(data.size()));
        for (unsigned char c : std::string_view(words[id])) {
            data.push_back(q + c);
            owner.push_back(id);
        }
        data.push_back(id);
        owner.push_back(-1);
    }
    const SuffixIndex index{std::span(data)};
    const auto sa = index.suffix_array(), adj = index.adjacent_lcp();

    std::vector<int> seen(q);
    int present = 0;
    std::deque<int> minima;
    // Separator suffixes form exactly the first q ranks.
    for (int l = q, r = q; r < index.size(); ++r) {
        if (l < r) {
            const int edge = r - 1;
            while (!minima.empty() && adj[minima.back()] >= adj[edge]) minima.pop_back();
            minima.push_back(edge);
        }
        if (++seen[owner[sa[r]]] == 1) ++present;
        while (present >= at_least) {
            const int len = adj[minima.front()];
            if (len > best.length) {
                const int p = sa[l], id = owner[p];
                best = {id, p - starts[id], len};
            }
            if (--seen[owner[sa[l++]]] == 0) --present;
            if (!minima.empty() && minima.front() < l) minima.pop_front();
        }
    }
    return best;
}

} // namespace eez::daily
