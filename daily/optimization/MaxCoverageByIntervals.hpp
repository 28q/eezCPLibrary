#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaxCoverageByIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MaxCoverageByIntervals.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct IntervalCoverageChoice {
    std::uint64_t weight;
    std::vector<std::size_t> indices;
};

inline IntervalCoverageChoice max_coverage_by_intervals(
    std::span<const std::uint64_t> weights,
    std::span<const std::pair<std::size_t,std::size_t>> intervals, std::size_t k) {
    using U=std::uint64_t;
    struct Interval { std::size_t l,r,id; };
    std::vector<Interval> a;
    for (std::size_t i=0;i<intervals.size();++i) {
        const auto [l,r]=intervals[i];
        if (l>r || r>weights.size()) throw std::out_of_range("coverage interval");
        if (l<r) a.push_back({l,r,i});
    }
    std::sort(a.begin(),a.end(),[](auto x,auto y) {
        if (x.l!=y.l) return x.l<y.l;
        if (x.r!=y.r) return x.r>y.r;
        return x.id<y.id;
    });
    std::size_t n=0;
    for (auto x:a) if (!n || x.r>a[n-1].r) a[n++]=x;
    a.resize(n);
    k=std::min(k,n);
    if (!k) return {0,{}};
    std::vector<U> p{0};
    for (auto v:weights) {
        if (v>std::numeric_limits<U>::max()-p.back()) throw std::overflow_error("coverage weight");
        p.push_back(p.back()+v);
    }
    std::vector<std::vector<std::size_t>> parent(k,std::vector<std::size_t>(n,n));
    std::vector<std::optional<U>> dp(n),next(n);
    U best=0;
    std::size_t layer=0,last=n;
    for (std::size_t i=0;i<n;++i) {
        dp[i]=p[a[i].r]-p[a[i].l];
        if (*dp[i]>best) {best=*dp[i];last=i;}
    }
    for (std::size_t t=1;t<k;++t) {
        std::deque<std::size_t> overlap;
        std::size_t split=0,disjoint=n;
        const auto slack=[&](std::size_t j) {return p[a[j].r]-*dp[j];};
        for (std::size_t i=0;i<n;++i) {
            if (i && dp[i-1]) {
                while (!overlap.empty() && slack(overlap.back())>slack(i-1)) overlap.pop_back();
                overlap.push_back(i-1);
            }
            while (split<i && a[split].r<=a[i].l) {
                if (dp[split] && (disjoint==n || *dp[disjoint]<*dp[split])) disjoint=split;
                ++split;
            }
            while (!overlap.empty() && overlap.front()<split) overlap.pop_front();
            next[i]=std::nullopt;
            if (disjoint!=n) {
                next[i]=*dp[disjoint]+(p[a[i].r]-p[a[i].l]);
                parent[t][i]=disjoint;
            }
            if (!overlap.empty()) {
                auto j=overlap.front();
                auto value=p[a[i].r]-slack(j);
                if (!next[i] || *next[i]<value) { next[i]=value;parent[t][i]=j; }
            }
            if (next[i] && *next[i]>best) {best=*next[i];layer=t;last=i;}
        }
        dp.swap(next);
    }
    IntervalCoverageChoice result{best,{}};
    while (last!=n) {
        result.indices.push_back(a[last].id);
        last=parent[layer][last];
        if (layer) --layer;
    }
    std::reverse(result.indices.begin(),result.indices.end());
    return result;
}

} // namespace eez::daily
