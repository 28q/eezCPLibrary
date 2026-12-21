#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicWithinAdjacentSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LexicographicWithinAdjacentSwaps.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct LexicographicAdjacentSwapOrder {
    std::vector<std::size_t> indices;
    std::uint64_t swaps_used = 0;
};

// Lexicographically smallest order reachable within the given unit-cost swap budget.
template<class Seq, class Compare = std::less<>>
LexicographicAdjacentSwapOrder
lexicographic_within_adjacent_swaps(const Seq& seq,std::uint64_t budget,Compare cmp={}) {
    using Id=std::size_t;
    using U=std::uint64_t;
    const Id n=seq.size();
    LexicographicAdjacentSwapOrder out;
    if (!n) return out;
    const auto minimum=[&](Id a,Id b) {
        if (a==n) return b;
        if (b==n) return a;
        if (a>b) std::swap(a,b);
        return cmp(seq[b],seq[a]) ? b : a;
    };
    struct Node { Id live, min_id; };
    std::vector<Node> tree;
    Id base=1;
    while (base<n) {
        if (base>std::numeric_limits<Id>::max()/2)
            throw std::length_error("lexicographic adjacent swap order too large");
        base*=2;
    }
    if (base>tree.max_size()/2) throw std::length_error("lexicographic adjacent swap order too large");
    tree.resize(2*base,{0,n});
    for (Id i=0;i<n;++i) tree[base+i]={1,i};
    const auto pull=[&](Id v) {
        const auto a=tree[2*v],b=tree[2*v+1];
        tree[v]={a.live+b.live,minimum(a.min_id,b.min_id)};
    };
    for (Id v=base;v-- >1;) pull(v);

    out.indices.reserve(n);
    for (Id live=n;live>0;--live) {
        Id want=budget>=live-1 ? live : static_cast<Id>(budget)+1;
        Id id=n,v=1;
        while (want) {
            if (want>=tree[v].live) {
                id=minimum(id,tree[v].min_id);
                break;
            }
            const auto a=tree[2*v];
            v*=2;
            if (want>=a.live) {
                want-=a.live;
                id=minimum(id,a.min_id);
                ++v;
            }
        }
        out.indices.push_back(id);
        v=base+id;
        tree[v]={0,n};
        U rank=0;
        while (v>1) {
            if (v&1) rank+=tree[v-1].live;
            v/=2;
            pull(v);
        }
        out.swaps_used+=rank;
        budget-=rank;
    }
    return out;
}

} // namespace eez::daily
