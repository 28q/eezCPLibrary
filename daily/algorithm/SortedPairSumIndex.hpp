#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SortedPairSumIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedPairSumIndex.hpp.html
#include "detail/SignedPrefixSum.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class SortedPairSumIndex {
public:
    using Value=std::int64_t;
    using Count=std::uint64_t;
    struct Pair { Value sum; std::size_t first,second; bool operator==(const Pair&) const=default; };
private:
    std::vector<Value> original_,a_;
    std::vector<std::pair<Value,std::size_t>> b_;
    Count size_=0;
    Value min_=0,max_=0;

    Count count(Value x,bool strict) const {
        if (!size_ || x<min_ || (strict && x==min_)) return 0;
        if (x>max_ || (!strict && x==max_)) return size_;
        auto j=b_.size();
        Count ans=0;
        for (auto y:a_) {
            while (j) {
                const Value sum=y+b_[j-1].first;
                if (strict?sum<x:sum<=x) break;
                --j;
            }
            if (!j) break;
            ans+=j;
        }
        return ans;
    }
public:
    SortedPairSumIndex(std::span<const Value> a,std::span<const Value> b) {
        if (a.empty() || b.empty()) return;
        if (!std::in_range<Count>(a.size()) || b.size()>std::numeric_limits<Count>::max()/Count(a.size()))
            throw std::length_error("pair sum multiplicity");
        auto [al,ar]=std::minmax_element(a.begin(),a.end());
        auto [bl,br]=std::minmax_element(b.begin(),b.end());
        min_=signed_prefix_detail::checked_add(*al,*bl);
        max_=signed_prefix_detail::checked_add(*ar,*br);
        original_.assign(a.begin(),a.end());
        a_=original_;
        std::sort(a_.begin(),a_.end());
        b_.reserve(b.size());
        for (std::size_t j=0;j<b.size();++j) b_.emplace_back(b[j],j);
        std::sort(b_.begin(),b_.end());
        size_=Count(a.size())*Count(b.size());
    }
    Count size() const { return size_; }
    Count count_below(Value x) const { return count(x,true); }
    Count count_at_most(Value x) const { return count(x,false); }
    Count count_between(Value lo,Value hi) const {
        return lo>hi?0:count_at_most(hi)-count_below(lo);
    }
    std::optional<Value> kth(Count k) const {
        if (k>=size_) return std::nullopt;
        auto lo=min_,hi=max_;
        while (lo<hi) {
            const auto m=std::midpoint(lo,hi);
            if (count_at_most(m)>k) hi=m;
            else lo=m+1;
        }
        return lo;
    }
    // Lexicographic original-position order breaks equal-sum ties.
    std::optional<Pair> kth_pair(Count k) const {
        const auto x=kth(k);
        if (!x) return std::nullopt;
        k-=count_below(*x);
        for (std::size_t i=0;i<original_.size();++i) {
            const auto y=original_[i];
            auto lo=std::lower_bound(b_.begin(),b_.end(),*x,[&](const auto& p,Value v){return y+p.first<v;});
            if (lo==b_.end() || y+lo->first!=*x) continue;
            auto hi=std::upper_bound(lo,b_.end(),*x,[&](Value v,const auto& p){return v<y+p.first;});
            const auto block=hi-lo;
            if (k<static_cast<Count>(block))
                return Pair{*x,i,lo[static_cast<decltype(hi-lo)>(k)].second};
            k-=block;
        }
        return std::nullopt;
    }
};

} // namespace eez::daily
