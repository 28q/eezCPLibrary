#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StarSwapPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StarSwapPlan.hpp.html
#include "../graph/EulerTrailCover.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct StarSwapPlan {
    int hub;
    std::size_t wrong_leaves = 0, external_color_components = 0;
    std::vector<int> leaves; // swap(hub, leaves[j]) in this order
    std::size_t count() const { return leaves.size(); }
};

// The exact minimum for swapping through one fixed hub, including equal values.
template<class Seq>
std::optional<StarSwapPlan> star_swap_plan(const Seq& p, const Seq& q, int hub = 0) {
    if (p.size() != q.size()) return std::nullopt;
    if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many star vertices");
    const int n = static_cast<int>(p.size());
    if (hub < 0 || (n ? hub >= n : hub != 0)) throw std::out_of_range("star hub");
    StarSwapPlan out{hub,0,0,{}};
    if (!n) return out;

    std::map<typename Seq::value_type,int> ids;
    std::vector<int> balance, leaf;
    std::vector<std::pair<int,int>> arcs;
    auto id = [&](const auto& value) {
        auto [it,fresh] = ids.try_emplace(value,0);
        if (fresh) {
            if (balance.size() == static_cast<std::size_t>(std::numeric_limits<int>::max()))
                throw std::length_error("too many distinct values");
            it->second = static_cast<int>(balance.size()); balance.push_back(0);
        }
        return it->second;
    };
    auto arc = [&](int i) {
        const int a = id(q[i]), b = id(p[i]);
        arcs.emplace_back(a,b); leaf.push_back(i);
        ++balance[a]; --balance[b];
    };
    // If the hub currently holds q[i], visiting i fixes that leaf and leaves
    // p[i] at the hub: this is a directed transition q[i] -> p[i].
    arc(hub);  // artificial arc 0 closes the circuit through the hub's color
    for (int i=0; i<n; ++i) if (i != hub && p[i] != q[i]) arc(i);
    if (std::any_of(balance.begin(),balance.end(),[](int x){return x!=0;}))
        return std::nullopt;
    out.wrong_leaves = arcs.size()-1;
    auto trails = minimum_euler_trail_cover(static_cast<int>(ids.size()),arcs,EulerGraph::directed);
    for (const auto& tr : trails) {
        const auto& e=tr.edges;
        auto at = std::find(e.begin(),e.end(),std::size_t{0});
        if (at != e.end()) {
            // Start immediately after the artificial arc; never swap the hub with itself.
            for (auto it=at+1; it!=e.end(); ++it) out.leaves.push_back(leaf[*it]);
            for (auto it=e.begin(); it!=at; ++it) out.leaves.push_back(leaf[*it]);
        } else {
            // Temporarily park the hub at the first leaf and recover it last.
            for (auto j:e) out.leaves.push_back(leaf[j]);
            out.leaves.push_back(leaf[e.front()]);
            ++out.external_color_components;
        }
    }
    return out;
}

} // namespace eez::daily
