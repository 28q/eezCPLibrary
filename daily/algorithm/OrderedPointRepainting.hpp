#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPointRepainting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPointRepainting.hpp.html
#include <cstddef>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Each supplied color must be used once, in chronological order.
inline std::optional<std::vector<std::size_t>> ordered_point_repainting(
        std::span<const int> p, std::span<const int> q, std::span<const int> colors) {
    if (p.size() != q.size()) return std::nullopt;
    std::map<int,std::vector<std::size_t>> missing;
    std::map<int,std::size_t> representative;
    std::size_t todo=0;
    for (std::size_t i=0; i<p.size(); ++i) {
        representative[q[i]]=i;
        if (p[i]!=q[i]) { missing[q[i]].push_back(i); ++todo; }
    }
    std::vector<std::size_t> at(colors.size());
    std::optional<std::size_t> anchor;
    for (std::size_t j=colors.size(); j--;) {
        const int c=colors[j];
        auto it=missing.find(c);
        if (it!=missing.end() && !it->second.empty()) {
            anchor=it->second.back(); it->second.pop_back(); --todo;
        } else if (auto f=representative.find(c); f!=representative.end()) {
            anchor=f->second;
        }
        if (!anchor) return std::nullopt;
        at[j]=*anchor;
    }
    return todo?std::nullopt:std::optional{at};
}
}  // namespace eez::daily
