#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeCounts.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include "Manacher.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

inline std::vector<std::uint64_t> palindrome_range_counts(
    const Manacher& m,std::span<const std::pair<std::size_t,std::size_t>> queries) {
    using Z=std::size_t;
    using U=std::uint64_t;
    const auto n=m.odd().size();
    if (n>std::uint64_t{2147483647}) throw std::length_error("palindrome range count length");
    constexpr auto none=std::numeric_limits<Z>::max();
    std::vector<U> pref(n+1,0),out(queries.size());
    for (Z c=0;c<n;++c) pref[c+1]=pref[c]+m.odd()[c]+m.even()[c];
    for (Z i=0;i<queries.size();++i) {
        const auto [l,r]=queries[i];
        if (l>r || r>n) throw std::out_of_range("invalid palindrome range");
        out[i]=pref[r]-pref[l];
    }
    struct Event { Z center,next; };
    struct Moment {
        U count=0,sum=0;
        Moment& operator+=(Moment x) { count+=x.count; sum+=x.sum; return *this; }
        Moment operator-(Moment x) const { return {count-x.count,sum-x.sum}; }
    };
    auto sweep=[&](bool right) {
        std::vector<Z> head(n+1,none),asks(n+1,none),link(queries.size());
        std::vector<Event> events;
        events.reserve(2*n);
        auto event=[&](Z key,Z c) {
            events.push_back({c,head[key]});
            head[key]=events.size()-1;
        };
        for (Z c=0;c<n;++c) {
            if (!right) {
                event(c+1-m.odd()[c],c);
                event(c-m.even()[c],c);
            } else {
                event(n-(c+m.odd()[c]),c);
                event(n-(c+m.even()[c]),c);
            }
        }
        for (Z i=0;i<queries.size();++i) {
            const auto [l,r]=queries[i];
            const auto bucket=right?n-r:l;
            link[i]=asks[bucket];
            asks[bucket]=i;
        }
        FenwickTree<Moment> active(n);
        for (Z key=0;key<=n;++key) {
            // Strict inequality: equal reaches have zero clipping loss.
            for (Z i=asks[key];i!=none;i=link[i]) {
                const auto [l,r]=queries[i];
                const auto mid=l+(r-l)/2+(r-l)%2;
                const auto v=right?active.sum(mid,r):active.sum(l,mid);
                out[i]-=U(key)*v.count-v.sum;
            }
            for (Z e=head[key];e!=none;e=events[e].next) active.add(events[e].center,{1,U(key)});
        }
    };
    sweep(false); sweep(true);
    return out;
}

template<class Seq>
std::vector<std::uint64_t> palindrome_range_counts(
    const Seq& s,std::span<const std::pair<std::size_t,std::size_t>> queries) {
    if (s.size()>std::uint64_t{2147483647}) throw std::length_error("palindrome range count length");
    return palindrome_range_counts(Manacher(s),queries);
}

} // namespace eez::daily
