#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirportGateDocking.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/AirportGateDocking.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// On arrival aircraft i needs an unused gate in [1,max_gate[i]]. Stop on the first failed docking.
inline std::vector<int> airport_gate_docking(int gates, std::span<const int> max_gate) {
    using namespace transport_detail;
    check(gates >= 0);
    for (int x : max_gate)
        check(x >= 0 && x <= gates);
    std::vector<int> rep(std::size_t(gates) + 1), lo(rep.size());
    std::vector<std::size_t> sz(rep.size(), 1);
    for (std::size_t i = 0; i < rep.size(); ++i)
        rep[i] = lo[i] = int(i);
    auto find = [&](int x) {
        while (rep[x] != x) {
            rep[x] = rep[rep[x]];
            x = rep[x];
        }
        return x;
    };
    std::vector<int> ans;
    for (int bound : max_gate) {
        int a = find(bound), gate = lo[a];
        if (gate == 0)
            break;
        ans.push_back(gate);
        int b = find(gate - 1), low = lo[b];
        if (sz[a] < sz[b])
            std::swap(a, b);
        rep[b] = a;
        sz[a] += sz[b];
        lo[a] = low;
    }
    return ans;
}
} // namespace eez::daily
