#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedContainerYard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedContainerYard.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <map>
#include <utility>
namespace eez::daily {
// Retrieve 0,1,... in order. Only the blocker atop the current requested stack may be relocated.
inline std::optional<std::vector<std::pair<int, int>>>
restricted_container_yard(const std::vector<std::vector<int>> &piles, int height,
                          std::size_t max_states = 100000) {
    using namespace transport_detail;
    check(height >= 0 && max_states > 0);
    int k = size(piles.size());
    if (k > 16)
        throw std::length_error("yard: at most 16 stacks");
    int n = 0;
    for (auto &v : piles) {
        check(v.size() <= std::size_t(height));
        if (v.size() > 16 || n > 16 - int(v.size()))
            throw std::length_error("yard: at most 16 containers");
        n += int(v.size());
    }
    std::vector<bool> seen_id(n);
    for (auto &v : piles)
        for (int x : v) {
            check(x >= 0 && x < n && !seen_id[x]);
            seen_id[x] = true;
        }
    using State = std::vector<std::vector<int>>;
    auto drain = [&](State &s, int &want) {
        while (want < n) {
            bool found = false;
            for (auto &v : s)
                if (!v.empty() && v.back() == want) {
                    v.pop_back();
                    ++want;
                    found = true;
                    break;
                }
            if (!found)
                break;
        }
    };
    struct Node {
        State s;
        int next, from, to;
        std::size_t prev;
    };
    State initial = piles;
    int first = 0;
    drain(initial, first);
    std::vector<Node> queue{{initial, first, -1, -1, 0}};
    std::map<State, bool> seen{{initial, true}};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const int want = queue[i].next;
        if (want == n) {
            std::vector<std::pair<int, int>> ans;
            for (auto j = i; j; j = queue[j].prev)
                ans.emplace_back(queue[j].from, queue[j].to);
            std::reverse(ans.begin(), ans.end());
            return ans;
        }
        const State s = queue[i].s;
        int src = 0;
        while (std::find(s[src].begin(), s[src].end(), want) == s[src].end())
            ++src;
        for (int dest = 0; dest < k; ++dest)
            if (src != dest && s[dest].size() < std::size_t(height)) {
                State y = s;
                y[dest].push_back(y[src].back());
                y[src].pop_back();
                int at = want;
                drain(y, at);
                if (!seen.count(y)) {
                    if (queue.size() == max_states)
                        throw std::length_error("yard search state limit");
                    seen.emplace(y, true);
                    queue.push_back({std::move(y), at, src, dest, i});
                }
            }
    }
    return std::nullopt;
}
} // namespace eez::daily
