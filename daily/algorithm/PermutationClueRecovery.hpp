// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClueRecovery.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClueRecovery.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <vector>

namespace eez::daily::arrangement {

// Return p in [0,N), p[i+1]-p[i]==differences[i].
inline std::optional<std::vector<int>> permutation_from_adjacent_differences(const std::vector<int>& differences) {
    int n=detail::size(differences.size()+1);
    std::vector<std::int64_t> x(n);
    for(int i=1;i<n;++i) x[i]=x[i-1]+differences[i-1];
    auto lo=*std::min_element(x.begin(),x.end());
    std::vector<unsigned char> used(n);
    std::vector<int> p(n);
    for(int i=0;i<n;++i) {
        auto v=x[i]-lo;
        if(v>=n||used[std::size_t(v)]) return std::nullopt;
        used[std::size_t(v)]=1;
        p[i]=int(v);
    }
    return p;
}

struct MissingPrefixPermutation {
    std::vector<int> permutation; // weights p[i]+1
    int missing_index; // zero-based in the full prefix-sum array
    std::int64_t missing_sum;
};
inline std::optional<MissingPrefixPermutation> permutation_from_missing_prefix_sum(const std::vector<std::int64_t>& sums) {
    int n=detail::size(sums.size()+1);
    std::int64_t total=std::int64_t(n)*(n+1)/2, prev=0;
    std::vector<std::int64_t> d;
    d.reserve(n);
    for(auto s:sums) {
        if(s<=prev||s>total) return std::nullopt;
        d.push_back(s-prev); prev=s;
    }
    if(prev<total) {
        d.push_back(total-prev);
        std::vector<int> p; std::vector<unsigned char> seen(n+1);
        for(auto v:d) {
            if(v>n||seen[std::size_t(v)]) return std::nullopt;
            seen[std::size_t(v)]=1; p.push_back(int(v)-1);
        }
        return MissingPrefixPermutation{std::move(p),n-1,total};
    }
    std::vector<unsigned char> seen(n+1); int bad=-1;
    for(int i=0;i<n-1;++i) {
        auto v=d[i];
        if(v>n||seen[std::size_t(v)]) {
            if(bad!=-1) return std::nullopt;
            bad=i;
        } else seen[std::size_t(v)]=1;
    }
    if(bad<0) return std::nullopt;
    std::vector<int> missing;
    for(int x=1;x<=n;++x) if(!seen[x]) missing.push_back(x);
    if(missing.size()!=2||std::int64_t(missing[0])+missing[1]!=d[bad]) return std::nullopt;
    std::vector<int> p; prev=0; std::int64_t lost=0;
    for(int i=0;i<n-1;++i) {
        if(i==bad) {
            p.push_back(missing[0]-1);p.push_back(missing[1]-1);
            lost=prev+missing[0];
        } else p.push_back(int(d[i])-1);
        prev+=d[i];
    }
    return MissingPrefixPermutation{std::move(p),bad,lost};
}

// floor((i+1)/(p[i]+1)) == b[i].
inline std::optional<std::vector<int>> permutation_from_floor_quotients(const std::vector<int>& b) {
    int n=detail::size(b.size());
    std::vector<std::pair<int,int>> intervals(n), by_l(n);
    for(int i=0;i<n;++i) {
        if(b[i]<0||b[i]>i+1) return std::nullopt;
        int l=(i+1)/(b[i]+1)+1, r=b[i]?(i+1)/b[i]:n;
        if(l>r||l>n) return std::nullopt;
        intervals[i]={l,r}; by_l[i]={l,i};
    }
    std::sort(by_l.begin(),by_l.end());
    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int,int>>, std::greater<>> pending;
    std::vector<int> p(n); int j=0;
    for(int v=1;v<=n;++v) {
        while(j<n&&by_l[j].first<=v) {
            int i=by_l[j++].second;
            pending.emplace(intervals[i].second,i);
        }
        if(pending.empty()||pending.top().first<v) return std::nullopt;
        p[pending.top().second]=v-1; pending.pop();
    }
    return p;
}

struct PrefixExtremaPermutation {
    std::vector<int> permutation;
    std::uint32_t count; // modulo the supplied positive modulus
};
inline std::optional<PrefixExtremaPermutation> permutation_from_prefix_extrema(
        const std::vector<int>& low,const std::vector<int>& high,std::uint32_t mod=1000000007) {
    if(low.size()!=high.size()||mod==0) throw std::invalid_argument("prefix extrema shape/modulus");
    int n=detail::size(low.size());
    std::set<int> unused;
    for(int i=0;i<n;++i) unused.insert(i);
    std::vector<int> p; p.reserve(n); std::uint32_t count=1%mod;
    for(int i=0;i<n;++i) {
        int lo=low[i], hi=high[i], v=-1;
        if(lo<0||hi>=n||lo>hi) return std::nullopt;
        if(!i) {if(lo!=hi) return std::nullopt; v=lo;}
        else {
            if(lo>low[i-1]||hi<high[i-1]||(lo<low[i-1]&&hi>high[i-1])) return std::nullopt;
            if(lo<low[i-1]) v=lo;
            else if(hi>high[i-1]) v=hi;
        }
        if(v<0) {
            int ways=hi-lo+1-i;
            if(ways<=0) return std::nullopt;
            auto it=unused.lower_bound(lo);
            if(it==unused.end()||*it>hi) return std::nullopt;
            v=*it;
            count=std::uint32_t(std::uint64_t(count)*std::uint32_t(ways)%mod);
        }
        if(!unused.erase(v)) return std::nullopt;
        p.push_back(v);
    }
    return PrefixExtremaPermutation{std::move(p),count};
}

// b[i] = max(p[i],p[i+1]) for p a permutation of [0,N).
inline std::optional<std::vector<int>> permutation_from_adjacent_maxima(const std::vector<int>& b) {
    int n=detail::size(b.size()+1);
    std::vector<int> cap(n,n-1), first(n,-1), last(n,-1), count(n), p(n,-1);
    for(int i=0;i<n-1;++i) {
        int x=b[i]; if(x<0||x>=n) return std::nullopt;
        cap[i]=std::min(cap[i],x); cap[i+1]=std::min(cap[i+1],x);
        if(first[x]<0) first[x]=i;
        last[x]=i; if(++count[x]>2) return std::nullopt;
    }
    for(int x=0;x<n;++x) if(count[x]) {
        int at=-1;
        for(int i:{first[x],first[x]+1}) if(i>=last[x]&&i<=first[x]+1&&cap[i]==x) {at=i;break;}
        if(at<0||p[at]!=-1) return std::nullopt;
        p[at]=x;
    }
    std::vector<std::pair<int,int>> free;
    for(int i=0;i<n;++i) if(p[i]<0) free.emplace_back(cap[i],i);
    std::sort(free.begin(),free.end()); int j=0;
    for(int x=0;x<n;++x) if(!count[x]) {
        if(j==int(free.size())||free[j].first<x) return std::nullopt;
        p[free[j++].second]=x;
    }
    return p;
}

// Fixed absolute differences between adjacent positions, exact for N<=18.
inline std::optional<std::vector<int>> permutation_from_absolute_adjacent_gaps(const std::vector<int>& gaps) {
    const int n=detail::size(gaps.size()+1);
    if(n>18) throw std::length_error("absolute gaps N>18");
    for(int d:gaps) if(d<=0||d>=n) return std::nullopt;
    const unsigned end=1U<<n;
    std::vector<signed char> parent(std::size_t(end)*n,-2);
    for(int v=0;v<n;++v) parent[std::size_t(1U<<v)*n+v]=-1;
    for(unsigned mask=1;mask+1<end;++mask) {
        int d=gaps[std::popcount(mask)-1];
        for(int v=0;v<n;++v) if(parent[std::size_t(mask)*n+v]!=-2) {
            for(int x:{v-d,v+d}) if(x>=0&&x<n&&!(mask>>x&1U))
                parent[std::size_t(mask|(1U<<x))*n+x]=static_cast<signed char>(v);
        }
    }
    for(int v=0;v<n;++v) if(parent[std::size_t(end-1)*n+v]!=-2) {
        unsigned mask=end-1; std::vector<int> p(n);
        for(int i=n-1;i>=0;--i) {
            p[i]=v; int prev=parent[std::size_t(mask)*n+v];
            mask^=1U<<v; v=prev;
        }
        return p;
    }
    return std::nullopt;
}

// N even, min(first half)=a and max(second half)=b.
inline std::optional<std::vector<int>> permutation_from_half_extrema(int n,int a,int b) {
    if(n<0||n>100000000) throw std::length_error("half extrema N");
    if(n%2||n<2||a<0||a>=n||b<0||b>=n||a==b) return std::nullopt;
    std::vector<int> l{a},r{b},flex; int m=n/2;
    for(int x=0;x<n;++x) if(x!=a&&x!=b) {
        bool L=x>a,R=x<b;
        if(!L&&!R) return std::nullopt;
        if(L&&R) flex.push_back(x);
        else if(L) l.push_back(x);
        else r.push_back(x);
    }
    if(int(l.size())>m||int(r.size())>m) return std::nullopt;
    for(int x:flex) if(int(l.size())<m) l.push_back(x); else r.push_back(x);
    l.insert(l.end(),r.begin(),r.end());
    return l;
}

// p[i]+p[N-1-i] == sums[i], p in [0,N), N=2*sums.size()<=18.
inline std::optional<std::vector<int>> permutation_from_mirror_pair_sums(const std::vector<int>& sums) {
    if(sums.size()>9) throw std::length_error("mirror sums N>18");
    int n=int(sums.size())*2,m=n/2;
    unsigned end=1U<<n;
    std::vector<std::pair<signed char,signed char>> parent(end,{-1,-1});
    parent[0]={-2,-2};
    for(unsigned mask=0;mask+1<end;++mask) if(parent[mask].first!=-1) {
        int i=std::popcount(mask)/2;
        if(i>=m) continue;
        for(int a=0;a<n;++a) if(!(mask>>a&1U)) {
            std::int64_t b=std::int64_t(sums[i])-a;
            if(b>a&&b<n&&!(mask>>unsigned(b)&1U)) {
                unsigned next=mask|(1U<<a)|(1U<<unsigned(b));
                parent[next]={static_cast<signed char>(a),static_cast<signed char>(b)};
            }
        }
    }
    if(parent[end-1].first==-1) return std::nullopt;
    std::vector<int> p(n); unsigned mask=end-1;
    for(int i=m-1;i>=0;--i) {
        auto [a,b]=parent[mask]; p[i]=a;p[n-1-i]=b;
        mask^=(1U<<a)|(1U<<b);
    }
    return p;
}

// signs[i]=+1 for p[i]<p[i+1], -1 for p[i]>p[i+1]; repeated ranks allowed.
struct MinimumAlphabetOrder { std::vector<int> ranks; int alphabet_size; };
inline MinimumAlphabetOrder minimum_alphabet_comparison_order(const std::vector<int>& signs) {
    int n=detail::size(signs.size()+1);
    std::vector<int> p(n),back(n);
    for(int i=0;i<n-1;++i) {
        if(signs[i]!=1&&signs[i]!=-1) throw std::invalid_argument("comparison sign");
        if(signs[i]==1) p[i+1]=p[i]+1;
    }
    int mx=0;
    for(int i=n-1;i>=0;--i) {
        if(i+1<n&&signs[i]==-1) back[i]=back[i+1]+1;
        p[i]=std::max(p[i],back[i]);mx=std::max(mx,p[i]);
    }
    return {std::move(p),mx+1};
}
} // namespace eez::daily::arrangement
