#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorPourPuzzle.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorPourPuzzle.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <map>
#include <utility>
namespace eez::daily {
// Tubes are bottom first. Always pour as much of the top run as fits.
inline std::optional<std::vector<std::pair<int, int>>>
color_pour_puzzle(const std::vector<std::vector<int>> &p, const std::vector<std::vector<int>> &q,
                  int capacity, std::size_t limit = 100000) {
    using namespace transport_detail;
    check(capacity >= 0 && p.size() == q.size() && limit > 0);
    int n = size(p.size());
    if (n > 16 || capacity > 16)
        throw std::length_error("color pour dimensions");
    std::vector<int> a, b;
    for (auto &v : p) {
        check(v.size() <= std::size_t(capacity));
        a.insert(a.end(), v.begin(), v.end());
    }
    for (auto &v : q) {
        check(v.size() <= std::size_t(capacity));
        b.insert(b.end(), v.begin(), v.end());
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    if (a != b)
        return std::nullopt;
    using M = std::pair<int, int>;
    using S = std::vector<std::vector<int>>;
    std::map<S, std::size_t> id;
    id[p] = 0;
    std::vector<S> states{p};
    std::vector<std::pair<std::size_t, M>> pred(1);
    for (std::size_t pos = 0; pos < states.size(); ++pos) {
        S s = states[pos];
        if (s == q) {
            std::vector<M> out;
            for (auto x = pos; x; x = pred[x].first)
                out.push_back(pred[x].second);
            std::reverse(out.begin(), out.end());
            return out;
        }
        for (int i = 0; i < n; ++i)
            if (!s[i].empty())
                for (int j = 0; j < n; ++j)
                    if (i != j && int(s[j].size()) < capacity &&
                        (s[j].empty() || s[j].back() == s[i].back())) {
                        S t = s;
                        int c = t[i].back();
                        while (int(t[j].size()) < capacity && !t[i].empty() && t[i].back() == c) {
                            t[j].push_back(c);
                            t[i].pop_back();
                        }
                        if (id.contains(t))
                            continue;
                        if (states.size() >= limit)
                            throw std::length_error("color pour state budget");
                        id[t] = states.size();
                        states.push_back(std::move(t));
                        pred.push_back({pos, {i, j}});
                    }
    }
    return std::nullopt;
}
} // namespace eez::daily
