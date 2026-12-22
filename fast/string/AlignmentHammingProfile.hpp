#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/AlignmentHammingProfile.hpp
// https://28q.github.io/eezCPLibrary/fast/string/AlignmentHammingProfile.hpp.html
#if defined(__GNUC__) && !defined(__clang__) && defined(__AVX2__) && defined(__BMI__) && defined(__BMI2__) && defined(__LZCNT__) && defined(__POPCNT__)
#include <bits/stdc++.h>
#pragma GCC push_options
#include "../convolution/ntt998.hpp"
#pragma GCC pop_options
#else
#include "../../daily/convolution/ntt998.hpp"
#endif
#include <algorithm>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <vector>

namespace eez::fast {

struct AlignmentHammingStats {
    bool direct=false, homogeneous=false;
    int sparse_symbols=0, dense_symbols=0;
};

namespace alignment_hamming_detail {
#if defined(__GNUC__) && !defined(__clang__) && defined(__AVX2__) && defined(__BMI__) && defined(__BMI2__) && defined(__LZCNT__) && defined(__POPCNT__)
using Mint=eez::ntt998::mint;
inline void forward(std::vector<Mint>& v) { eez::ntt998::forward(v); }
inline void inverse(std::vector<Mint>& v) { eez::ntt998::inverse(v); }
inline constexpr int pair_factor=2;
#else
using Mint=eez::daily::ntt998::mint;
// Reuse the portable kernel's matching internal DIF/DIT ordering, avoiding a
// permutation pass. All calls here enforce its power-of-two length contract.
inline void forward(std::vector<Mint>& v) { eez::daily::ntt998::detail::transform<false>(v); }
inline void inverse(std::vector<Mint>& v) { eez::daily::ntt998::detail::transform<true>(v); }
inline constexpr int pair_factor=8;
#endif
template<std::integral T>
std::vector<int> solve(std::span<const T> t,std::span<const T> p,AlignmentHammingStats& stats) {
    if(t.size()>(1u<<23)) throw std::length_error("alignment Hamming text exceeds 2^23");
    if(p.size()>t.size()) return {};
    const int n=int(t.size()), m=int(p.size()), shifts=n-m+1;
    if(m==0) return std::vector<int>(shifts,0);
    std::vector<int> dist(shifts,m);
    if(std::int64_t(shifts)*m<=16LL*(n+m)) {
        stats.direct=true;
        for(int s=0;s<shifts;++s) {
            int d=0;
            for(int j=0;j<m;++j) d+=t[s+j]!=p[j];
            dist[s]=d;
        }
        return dist;
    }
    if(std::all_of(p.begin()+1,p.end(),[c=p[0]](T x){return c==x;})) {
        stats.homogeneous=true;
        int d=0;
        for(int j=0;j<m;++j) d+=t[j]!=p[0];
        dist[0]=d;
        for(int s=1;s<shifts;++s)
            dist[s]=d+=(t[s+m-1]!=p[0])-(t[s-1]!=p[0]);
        return dist;
    }

    const int count=n+m;
    auto symbol=[&](int i){return i<n?t[i]:p[i-n];};
    std::vector<int> order(count);
    const auto [tmin,tmax]=std::minmax_element(t.begin(),t.end());
    const auto [pmin,pmax]=std::minmax_element(p.begin(),p.end());
    const T base=std::min(*pmin,*tmin), top=std::max(*pmax,*tmax);
    const auto key=[&](T x){ return std::uint64_t(x)-std::uint64_t(base); };
    if(key(top)<=std::uint64_t(std::max(256,2*count))) {
        std::vector<int> start(std::size_t(key(top))+2);
        for(int i=0;i<count;++i) ++start[std::size_t(key(symbol(i)))+1];
        std::partial_sum(start.begin(),start.end(),start.begin());
        for(int i=0;i<count;++i) order[start[std::size_t(key(symbol(i)))]++]=i;
    } else {
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int a,int b) {
            const T x=symbol(a), y=symbol(b);
            return x!=y?x<y:a<b;
        });
    }
    // At output indices [m-1,n), cyclic convolution of length q>=n
    // equals linear convolution: indices i+q exceed the last term n+m-2.
    const int q=int(std::bit_ceil(unsigned(n)));
    const auto cap=std::int64_t(pair_factor)*q*int(std::bit_width(unsigned(q))-1);
    std::vector<Mint> x,y,acc;
    for(int first=0,last;first<count;first=last) {
        const T c=symbol(order[first]);
        last=first+1;
        while(last<count && symbol(order[last])==c) ++last;
        const int split=int(std::lower_bound(order.begin()+first,order.begin()+last,n)-order.begin());
        if(split==first || split==last) continue;
        int lo=first, hi=first;
        auto band=[&](int j) {
            while(lo<split && order[lo]<j) ++lo;
            if(hi<lo) hi=lo;
            while(hi<split && order[hi]<j+shifts) ++hi;
        };
        std::int64_t work=0;
        for(int k=split;k<last && work<=cap;++k) {
            band(order[k]-n); work+=hi-lo;
        }
        if(work<=cap) {
            ++stats.sparse_symbols;
            lo=hi=first;
            for(int k=split;k<last;++k) {
                const int j=order[k]-n;
                band(j);
                for(int u=lo;u<hi;++u) --dist[order[u]-j];
            }
        } else {
            ++stats.dense_symbols;
            x.assign(q,Mint{}); y.assign(q,Mint{});
            for(int u=first;u<split;++u) x[order[u]]=1;
            for(int k=split;k<last;++k) y[m-1-(order[k]-n)]=1;
            forward(x); forward(y);
            if(acc.empty()) acc.resize(q);
            for(int i=0;i<q;++i) acc[i]+=x[i]*y[i];
        }
    }
    if(!acc.empty()) {
        inverse(acc);
        for(int s=0;s<shifts;++s) dist[s]-=int(acc[s+m-1].val());
    }
    return dist;
}
} // namespace alignment_hamming_detail

template<class T,std::size_t E,class U,std::size_t F>
requires std::integral<T> && std::same_as<std::remove_cv_t<T>,std::remove_cv_t<U>> &&
         (!std::is_volatile_v<T> && !std::is_volatile_v<U> && sizeof(T)<=sizeof(std::uint64_t))
std::vector<int> alignment_hamming_profile(std::span<T,E> text,std::span<U,F> pattern,
                                          AlignmentHammingStats* stats=nullptr) {
    AlignmentHammingStats tmp;
    auto out=alignment_hamming_detail::solve<std::remove_cv_t<T>>(text,pattern,tmp);
    if(stats) *stats=tmp;
    return out;
}
template<std::integral T> requires (!std::same_as<T,bool> && sizeof(T)<=sizeof(std::uint64_t))
std::vector<int> alignment_hamming_profile(const std::vector<T>& text,const std::vector<T>& pattern,
                                          AlignmentHammingStats* stats=nullptr) {
    return alignment_hamming_profile(std::span{text},std::span{pattern},stats);
}
inline std::vector<int> alignment_hamming_profile(std::string_view text,std::string_view pattern,
                                                  AlignmentHammingStats* stats=nullptr) {
    return alignment_hamming_profile(std::span{text},std::span{pattern},stats);
}
} // namespace eez::fast
