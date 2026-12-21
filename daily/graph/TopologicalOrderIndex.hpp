#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TopologicalOrderIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalOrderIndex.hpp.html
#include <bit>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TopologicalOrderCount {
    std::uint64_t value; // UINT64_MAX when excess == true.
    bool excess;
};

class TopologicalOrderIndex {
    using Mask=std::uint32_t;
    using Count=TopologicalOrderCount;
    int n_;
    Mask full_;
    std::vector<Mask> before_;
    std::vector<std::uint64_t> count_;
    std::vector<bool> excess_;

    static Count add(Count a,Count b) {
        constexpr auto cap=std::numeric_limits<std::uint64_t>::max();
        if (a.excess || b.excess || b.value>cap-a.value) return {cap,true};
        return {a.value+b.value,false};
    }
    Count at(Mask m) const { return {count_[m],excess_[m]}; }
    bool next(Mask m,int v) const { return (before_[v]&m)==before_[v]; }

public:
    TopologicalOrderIndex(int n,std::span<const std::pair<int,int>> edges):n_(n) {
        if (n<0 || n>22) throw std::invalid_argument("topological order index requires 0 <= n <= 22");
        full_=(Mask{1}<<n)-1;
        before_.assign(n,0);
        for (auto [u,v]:edges) {
            if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("topological edge");
            before_[v]|=Mask{1}<<u;
        }
        count_.assign(full_+1,0); excess_.assign(full_+1,false); count_[full_]=1;
        for (Mask m=full_;m-->0;) {
            Count sum{0,false};
            for (Mask todo=full_^m;todo;todo&=todo-1) {
                const int v=std::countr_zero(todo);
                if (next(m,v)) sum=add(sum,at(m|(Mask{1}<<v)));
            }
            count_[m]=sum.value; excess_[m]=sum.excess;
        }
    }
    Count count() const { return at(0); }
    std::optional<std::vector<int>> kth(std::uint64_t k) const {
        if (!excess_[0] && k>=count_[0]) return std::nullopt;
        std::vector<int> out;
        Mask m=0;
        while (m!=full_) {
            for (Mask todo=full_^m;todo;todo&=todo-1) {
                const int v=std::countr_zero(todo);
                if (!next(m,v)) continue;
                const Mask t=m|(Mask{1}<<v);
                if (excess_[t] || k<count_[t]) { m=t; out.push_back(v); break; }
                k-=count_[t];
            }
        }
        return out;
    }
    Count rank(std::span<const int> order) const {
        if (order.size()!=static_cast<std::size_t>(n_)) throw std::invalid_argument("wrong order length");
        Count rank{0,false};
        Mask m=0;
        for (int v:order) {
            if (v<0 || v>=n_) throw std::invalid_argument("vertex outside topological order");
            const Mask bit=Mask{1}<<v;
            if ((m&bit) || !next(m,v)) throw std::invalid_argument("not a topological order");
            for (Mask todo=(full_^m)&(bit-1);todo;todo&=todo-1) {
                const int u=std::countr_zero(todo);
                if (next(m,u)) rank=add(rank,at(m|(Mask{1}<<u)));
            }
            m|=bit;
        }
        return rank;
    }
};
}  // namespace eez::daily
