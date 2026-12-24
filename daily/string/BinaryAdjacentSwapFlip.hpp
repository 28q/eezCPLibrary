#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryAdjacentSwapFlip.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BinaryAdjacentSwapFlip.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct BinaryAdjacentSwapFlipPlan {
    struct Slide { std::size_t from, to; }; // slide this one through neighboring zeroes
    std::uint64_t cost = 0;
    // Execute in this order: turn_off, slides in recorded order, turn_on.
    std::vector<std::size_t> turn_off, turn_on;
    std::vector<Slide> slides;
};

namespace binary_adjacent_swap_flip_detail {
using U = std::uint64_t;
using I = std::int64_t;
inline int delta(char p, char q) { return (p=='1')-(q=='1'); }
inline U mag(I x) { return x<0 ? U{0}-static_cast<U>(x) : static_cast<U>(x); }
inline void pay(U& sum, U units, U price) {
    if (price && units > (std::numeric_limits<U>::max()-sum)/price)
        throw std::overflow_error("optimal binary swap/flip cost exceeds uint64_t");
    sum += units*price;
}

struct Mass {
    U lo=0;
    unsigned hi=0; // at most 3: total slope mass never exceeds 2*A+2*B
    void add(U x) { const U old=lo; lo+=x; hi+=lo<old; }
    void sub(U x) { hi-=lo<x; lo-=x; } // precondition: total >= x
};
struct Slopes {
    std::deque<Mass> bucket{Mass{}};
    I first=0,last=0;
    explicit Slopes(U b) { bucket.front().add(b); bucket.front().add(b); }
    void insert(I c,U a) {
        // The previous c still has positive mass. The new c differs by at
        // most one: the active coordinates form a contiguous interval.
        if (c<first) { --first;bucket.emplace_front(); }
        if (c>last) { ++last;bucket.emplace_back(); }
        auto& m=bucket[static_cast<std::size_t>(c-first)];
        m.add(a);m.add(a);
    }
    template<bool Left> I trim(U amount) {
        for (;;) {
            auto& m=Left?bucket.front():bucket.back();
            I key=Left?first:last;
            if (m.hi || m.lo>amount) { m.sub(amount);return key; }
            amount-=m.lo;
            if constexpr (Left) { bucket.pop_front();++first; }
            else { bucket.pop_back();--last; }
            if (!amount)return key;
        }
    }
};

inline void slides(BinaryAdjacentSwapFlipPlan& h,std::string_view p,std::string_view q) {
    std::vector<std::size_t> from, to;
    std::size_t off=0,on=0;
    for (std::size_t i=0;i<p.size();++i) {
        if (off<h.turn_off.size() && h.turn_off[off]==i) ++off;
        else if (p[i]=='1') from.push_back(i);
        if (on<h.turn_on.size() && h.turn_on[on]==i) ++on;
        else if (q[i]=='1') to.push_back(i);
    }
    // Match surviving ones by rank, without crossing. Complete all left
    // movers from left to right, then all right movers from right to left.
    for (std::size_t j=0;j<from.size();++j)
        if (from[j]>to[j]) h.slides.push_back({from[j],to[j]});
    for (std::size_t j=from.size();j--;)
        if (from[j]<to[j]) h.slides.push_back({from[j],to[j]});
}

template<bool Witness>
std::optional<BinaryAdjacentSwapFlipPlan> solve(std::string_view p, std::string_view q,U a,U b) {
    const auto n=p.size();
    if (n!=q.size()) return std::nullopt;
    if (n>static_cast<U>(std::numeric_limits<I>::max()))
        throw std::length_error("binary string exceeds signed coordinate range");
    I imbalance=0;
    std::size_t mismatch=0;
    for (std::size_t i=0;i<n;++i) {
        if ((p[i]!='0' && p[i]!='1') || (q[i]!='0' && q[i]!='1')) return std::nullopt;
        imbalance+=delta(p[i],q[i]); mismatch+=p[i]!=q[i];
    }
    BinaryAdjacentSwapFlipPlan h;
    if (!mismatch) return h;
    if (a/2>=b) { // one swap can be replaced by two flips
        pay(h.cost,mismatch,b);
        if constexpr (Witness)
            for (std::size_t i=0;i<n;++i) if (p[i]!=q[i])
                (p[i]=='1' ? h.turn_off : h.turn_on).push_back(i);
        return h;
    }
    if (!a) {
        pay(h.cost,mag(imbalance),b);
        if constexpr (Witness) {
            for (std::size_t i=0;i<n && imbalance;++i) {
                if (imbalance>0 && delta(p[i],q[i])==1) { h.turn_off.push_back(i); --imbalance; }
                if (imbalance<0 && delta(p[i],q[i])==-1) { h.turn_on.push_back(i); ++imbalance; }
            }
            slides(h,p,q);
        }
        return h;
    }

    // c_i = prefix source-minus-target. Let y_i be the cumulative net
    // deletions. With endpoints y_-1=0,y_(n-1)=c_(n-1), minimize
    // a*sum_{i<n-1}|c_i-y_i| + b*sum_i|y_i-y_(i-1)|.
    std::vector<std::pair<I,I>> bounds; bounds.reserve(n-1);
    Slopes mass(b);
    I c=0;
    for (std::size_t i=0;i+1<n;++i) {
        c+=delta(p[i],q[i]);
        mass.insert(c,a);
        const auto low=mass.trim<true>(a), high=mass.trim<false>(a);
        bounds.emplace_back(low,high);
    }
    std::vector<I> z;
    if constexpr (Witness) z.resize(n);
    I y=imbalance; c=imbalance;
    for (std::size_t i=n;i--;) {
        const I prev=i ? std::clamp(y,bounds[i-1].first,bounds[i-1].second) : 0;
        pay(h.cost,mag(y-prev),b);
        pay(h.cost,mag(c-y),a); // final edge is zero
        if constexpr (Witness) z[i]=y-prev;
        y=prev; c-=delta(p[i],q[i]);
    }
    if constexpr (Witness) {
        // Sorted real and virtual supply/demand endpoints. n is virtual:
        // same ordering as the position where the sentinel is inserted.
        // Sum of virtual multiplicities <= mismatch since b>0 and flipping
        // all mismatches costs b*mismatch.
        std::vector<std::size_t> supply,demand;
        for (std::size_t i=0;i<n;++i) {
            const auto d=delta(p[i],q[i]);
            if (d>0) supply.push_back(i);
            if (d<0) demand.push_back(i);
            auto& virt=z[i]>0?demand:supply;
            virt.insert(virt.end(),static_cast<std::size_t>(mag(z[i])),n);
        }
        for (std::size_t j=0;j<supply.size();++j) {
            if (supply[j]!=n && demand[j]==n) h.turn_off.push_back(supply[j]);
            if (supply[j]==n && demand[j]!=n) h.turn_on.push_back(demand[j]);
        }
        slides(h,p,q);
    }
    return h;
}
} // namespace binary_adjacent_swap_flip_detail

inline std::optional<std::uint64_t> binary_adjacent_swap_flip_cost(
        std::string_view p,std::string_view q,std::uint64_t swap_price,std::uint64_t flip_price) {
    auto h=binary_adjacent_swap_flip_detail::solve<false>(p,q,swap_price,flip_price);
    if (!h) return std::nullopt;
    return h->cost;
}
inline std::optional<BinaryAdjacentSwapFlipPlan> binary_adjacent_swap_flip_plan(
        std::string_view p,std::string_view q,std::uint64_t swap_price,std::uint64_t flip_price) {
    return binary_adjacent_swap_flip_detail::solve<true>(p,q,swap_price,flip_price);
}
} // namespace eez::daily
