#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairXorOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairXorOrder.hpp.html
#include <algorithm>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Order statistics on XORs of unordered pairs of distinct input positions.
template<std::unsigned_integral UInt=std::uint64_t>
requires (!std::same_as<UInt,bool> && std::numeric_limits<UInt>::digits<=64)
class PairXorOrder {
    using I=std::size_t;
public:
    using Count=std::uint64_t;
    struct Witness {
        UInt xor_value;
        I first,second;
        bool operator==(const Witness&) const=default;
    };
private:
    struct Node {
        UInt first=0,bit=0;
        I l=0,r=0,left=0,right=0;
    };
    struct Pair { I a,b; };
    struct Selection { UInt value=0; Count rank=0; std::vector<Pair> groups; };
    std::vector<std::pair<UInt,I>> sorted_;
    std::vector<Node> nodes_{Node{}};
    I root_=0;

    static Count unordered_pairs(Count n) { return n?n*(n-1)/2:0; }
    I build(I l,I r) {
        auto first=sorted_[l].first;
        auto bit=std::bit_floor(static_cast<UInt>(first^sorted_[r-1].first));
        const I p=nodes_.size();
        nodes_.push_back({first,bit,l,r,0,0});
        if (bit) {
            auto it=std::partition_point(sorted_.begin()+l,sorted_.begin()+r,[&](auto v) { return !(v.first&bit); });
            const auto mid=static_cast<I>(it-sorted_.begin());
            const auto a=build(l,mid),b=build(mid,r);
            nodes_[p].left=a;
            nodes_[p].right=b;
        }
        return p;
    }
    Count count(I a) const { return nodes_[a].r-nodes_[a].l; }
    Count mass(Pair p) const {
        return p.a==p.b?unordered_pairs(count(p.a)):count(p.a)*count(p.b);
    }
    std::pair<I,I> split(I a,UInt bit) const {
        const auto& n=nodes_[a];
        if (n.bit==bit) return {n.left,n.right};
        return n.first&bit?std::pair{I{0},a}:std::pair{a,I{0}};
    }
    template<class Emit>
    void expand(const std::vector<Pair>& a,UInt bit,bool one,Emit emit) const {
        for (const auto p:a) {
            const auto [a0,a1]=split(p.a,bit);
            const auto [b0,b1]=split(p.b,bit);
            auto send=[&](I x,I y) {
                if (x && y && (x!=y || count(x)>1)) emit(Pair{x,y});
            };
            if (!one) { send(a0,b0); send(a1,b1); }
            else { send(a0,b1); if (p.a!=p.b) send(a1,b0); }
        }
    }
    Count zeros(const std::vector<Pair>& groups,UInt bit) const {
        Count sum=0;
        expand(groups,bit,false,[&](Pair p){sum+=mass(p);});
        return sum;
    }
    void proceed(std::vector<Pair>& groups,std::vector<Pair>& next,UInt bit,bool one) const {
        next.clear();
        expand(groups,bit,one,[&](Pair p){next.push_back(p);});
        groups.swap(next);
    }
    Selection select(Count k) const {
        Selection out{0,k,{{root_,root_}}};
        std::vector<Pair> next;
        for (auto bit=nodes_[root_].bit;bit;bit=static_cast<UInt>(bit>>1)) {
            const auto z=zeros(out.groups,bit);
            const bool one=out.rank>=z;
            if (one) { out.value|=bit; out.rank-=z; }
            proceed(out.groups,next,bit,one);
        }
        return out;
    }
public:
    explicit PairXorOrder(std::span<const UInt> values) {
        if (values.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("pair XOR array size");
        sorted_.reserve(values.size());
        for (I i=0;i<values.size();++i) sorted_.emplace_back(values[i],i);
        std::sort(sorted_.begin(),sorted_.end());
        if (!sorted_.empty()) root_=build(0,sorted_.size());
    }
    Count size() const { return unordered_pairs(sorted_.size()); }
    Count count_below(UInt x) const {
        if (!x || !size()) return 0;
        const auto top=nodes_[root_].bit;
        if (std::bit_floor(x)>top) return size();
        std::vector<Pair> groups{{root_,root_}},next;
        Count ans=0;
        for (auto bit=top;bit && !groups.empty();bit=static_cast<UInt>(bit>>1)) {
            const bool one=(x&bit)!=0;
            if (one) ans+=zeros(groups,bit);
            proceed(groups,next,bit,one);
        }
        return ans;
    }
    Count count_at_most(UInt x) const {
        return x==std::numeric_limits<UInt>::max()?size():count_below(static_cast<UInt>(x+1));
    }
    Count count_between(UInt l,UInt r) const { return l<=r?count_at_most(r)-count_below(l):0; }
    std::optional<UInt> kth(Count k) const {
        if (k>=size()) return std::nullopt;
        return select(k).value;
    }
    // Ties: operand values lexicographically, then original IDs in the
    // corresponding operand order (ascending IDs for equal operands).
    std::optional<Witness> kth_pair(Count k) const {
        if (k>=size()) return std::nullopt;
        auto out=select(k);
        k=out.rank;
        for (const auto p:out.groups) {
            const auto m=mass(p);
            if (k>=m) { k-=m; continue; }
            const auto a=nodes_[p.a].l,b=nodes_[p.b].l;
            if (p.a!=p.b) {
                const auto right=count(p.b);
                return Witness{out.value,sorted_[a+k/right].second,sorted_[b+k%right].second};
            }
            const auto n=count(p.a);
            auto before=[&](Count i) { return m-unordered_pairs(n-i); };
            Count l=0,r=n-1;
            while (r-l>1) {
                const auto i=l+(r-l)/2;
                if (before(i)<=k) l=i; else r=i;
            }
            return Witness{out.value,sorted_[a+l].second,sorted_[a+l+1+k-before(l)].second};
        }
        return std::nullopt;
    }
};

} // namespace eez::daily
