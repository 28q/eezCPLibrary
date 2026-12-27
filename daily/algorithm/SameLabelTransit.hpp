#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLabelTransit.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLabelTransit.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
namespace eez::daily {
inline std::vector<int> same_label_transit(std::span<const int> labels, int s, int goal) {
    using namespace transport_detail;
    int n = size(labels.size());
    check(0 <= s && s < n && 0 <= goal && goal < n);
    std::map<int, std::vector<int>> groups;
    for (int i = 0; i < n; ++i)
        groups[labels[i]].push_back(i);
    std::vector<int> par(n, -1), queue{s};
    par[s] = s;
    for (std::size_t i = 0; i < queue.size() && par[goal] < 0; ++i) {
        int u = queue[i];
        auto visit = [&](int v) {
            if (v >= 0 && v < n && par[v] < 0) {
                par[v] = u;
                queue.push_back(v);
            }
        };
        if (u)
            visit(u - 1);
        if (u < n - 1)
            visit(u + 1);
        auto it = groups.find(labels[u]);
        if (it != groups.end()) {
            for (int v : it->second)
                visit(v);
            groups.erase(it);
        }
    }
    std::vector<int> out{goal};
    while (out.back() != s)
        out.push_back(par[out.back()]);
    std::reverse(out.begin(), out.end());
    return out;
}
} // namespace eez::daily
