#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreePacketEvacuation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreePacketEvacuation.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct TreePacketSchedule {
    std::uint64_t rounds;
    // For stock[v] packets at v!=root, assigned arrival rounds are first[v]+j.
    std::vector<std::uint64_t> first;
};
inline TreePacketSchedule tree_packet_evacuation(std::span<const int> parent,
        std::span<const std::uint64_t> stock) {
    using namespace transport_detail;
    Tree t(parent);check(stock.size()==parent.size());
    std::vector<int> branch(t.n);
    std::vector<U> last(t.n); TreePacketSchedule ans{0,std::vector<U>(t.n)};
    for(int v:t.order)if(v!=t.root) {
        branch[v]=parent[v]==t.root?v:branch[parent[v]];
        if(!stock[v])continue;
        auto& end=last[branch[v]];
        ans.first[v]=std::max(U(t.depth[v]),add(end,1));
        end=add(ans.first[v],stock[v]-1);
        ans.rounds=std::max(end,ans.rounds);
    }
    return ans;
}
}
