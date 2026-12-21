#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ApproximateDictionary.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ApproximateDictionary.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class ApproximateDictionary {
    struct Node {
        std::vector<std::pair<unsigned char, std::size_t>> children;
        std::vector<std::size_t> words;
    };
    std::vector<Node> nodes_{1};
public:
    struct Hit { std::size_t id, distance; };
    explicit ApproximateDictionary(std::span<const std::string_view> words) {
        std::vector<std::size_t> ids(words.size()), path{0};
        std::iota(ids.begin(), ids.end(), std::size_t{0});
        std::sort(ids.begin(), ids.end(), [&](auto x, auto y) {
            return words[x] == words[y] ? x < y : words[x] < words[y];
        });
        std::string_view previous;
        for (auto i : ids) {
            const auto w = words[i];
            std::size_t l = 0;
            while (l < w.size() && l < previous.size() && w[l] == previous[l]) ++l;
            path.resize(l + 1);
            for (; l < w.size(); ++l) {
                const auto child = nodes_.size();
                nodes_[path.back()].children.emplace_back(static_cast<unsigned char>(w[l]), child);
                nodes_.emplace_back();
                path.push_back(child);
            }
            nodes_[path.back()].words.push_back(i);
            previous = w;
        }
    }
    template<class Visit>
    void for_each_within(std::string_view pattern, std::size_t limit, Visit visit) const {
        using I = std::size_t;
        struct Frame { I node, depth, lo, next = 0; std::vector<I> row; };
        constexpr auto max = std::numeric_limits<I>::max();
        const I m = pattern.size(), cap = limit == max ? max : limit + 1;
        if (m == max) throw std::length_error("approximate dictionary pattern too long");
        const auto inc = [&](I v, bool a) { return a && v != cap ? v + 1 : v; };
        std::vector<Frame> stack;
        std::vector<I> base(std::min(limit, m) + 1);
        std::iota(base.begin(), base.end(), I{0});
        stack.push_back({0, 0, 0, 0, std::move(base)});
        const auto emit = [&](const Frame& frame) {
            if (m - frame.lo >= frame.row.size() || frame.row[m - frame.lo] > limit) return;
            for (auto id : nodes_[frame.node].words) visit(Hit{id, frame.row[m - frame.lo]});
        };
        emit(stack.back());
        while (!stack.empty()) {
            auto& a = stack.back();
            const auto& children = nodes_[a.node].children;
            if (a.next == children.size()) { stack.pop_back(); continue; }
            const auto [x, v] = children[a.next++];
            const I d = a.depth + 1, lo = d > limit ? d - limit : 0;
            if (lo > m) continue;
            const I hi = d >= m || limit >= m - d ? m : d + limit;
            std::vector<I> row(hi - lo + 1, cap);
            const auto prev = [&](I j) {
                return j >= a.lo && j - a.lo < a.row.size() ? a.row[j - a.lo] : cap;
            };
            bool live = false;
            for (I j = lo; j <= hi; ++j) {
                I score = j ? std::min(inc(prev(j), true),
                                       inc(prev(j - 1), x != static_cast<unsigned char>(pattern[j - 1])))
                            : d;
                if (j > lo) score = std::min(score, inc(row[j - lo - 1], true));
                row[j - lo] = score;
                live |= score <= limit;
            }
            if (!live) continue;
            stack.push_back({v, d, lo, 0, std::move(row)});
            emit(stack.back());
        }
    }

    std::vector<Hit> within(std::string_view pattern, std::size_t limit) const {
        std::vector<Hit> result;
        for_each_within(pattern, limit, [&](Hit hit) { result.push_back(hit); });
        return result;
    }
};

} // namespace eez::daily
