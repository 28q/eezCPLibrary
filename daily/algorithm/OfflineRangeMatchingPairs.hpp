#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeMatchingPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeMatchingPairs.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct RangeMatchingPairQuery { std::size_t a_l,a_r,b_l,b_r; };

// Sum wa[i]*wb[j] over cross pairs with comparator-equivalent keys.
// Vacant weight spans denote unit weights. Product order is A then B.
template<class Key,class Ring=std::uint64_t,class Less=std::less<Key>>
std::vector<Ring> offline_range_matching_pairs(
    std::span<const Key> a,std::span<const Key> b,std::span<const RangeMatchingPairQuery> queries,
    std::span<const Ring> wa={},std::span<const Ring> wb={},Less less=Less{}) {
    using I=std::size_t;
    const auto n=a.size(),m=b.size();
    if (n>std::numeric_limits<std::uint32_t>::max() || m>std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("range matching array length");
    if ((!wa.empty() && wa.size()!=n) || (!wb.empty() && wb.size()!=m))
        throw std::invalid_argument("range matching weight lengths");
    for (const auto& q:queries)
        if (q.a_l>q.a_r || q.a_r>n || q.b_l>q.b_r || q.b_r>m) throw std::out_of_range("range matching interval");
    std::vector<Ring> result(queries.size());
    if (queries.empty() || !n || !m) return result;

    struct Corner { I a,b,bucket,query; bool plus; };
    std::vector<Corner> corners;
    if (queries.size()>corners.max_size()/4) throw std::length_error("range matching corner count");
    corners.reserve(4*queries.size());
    const long double guess=std::sqrt(static_cast<long double>(n)*m/(4.0L*queries.size()));
    const auto block=static_cast<I>(std::min<long double>(n,std::max<long double>(1,guess)));
    auto add=[&](I x,I y,I query,bool plus) {
        if (x && y) corners.push_back({x,y,x/block,query,plus});
    };
    for (I i=0;i<queries.size();++i) {
        const auto [l,r,u,v]=queries[i];
        if (l==r || u==v) continue;
        add(r,v,i,true); add(l,u,i,true);
        add(l,v,i,false); add(r,u,i,false);
    }
    if (corners.empty()) return result;
    std::sort(corners.begin(),corners.end(),[](const auto& x,const auto& y) {
        if (x.bucket!=y.bucket) return x.bucket<y.bucket;
        return x.bucket%2?x.b>y.b:x.b<y.b;
    });
    std::vector<Key> keys;
    if (n>keys.max_size() || m>keys.max_size()-n) throw std::length_error("range matching key count");
    keys.reserve(n+m);
    keys.insert(keys.end(),a.begin(),a.end());
    keys.insert(keys.end(),b.begin(),b.end());
    std::sort(keys.begin(),keys.end(),less);
    keys.erase(std::unique(keys.begin(),keys.end(),[&](const auto& x,const auto& y) {
        return !less(x,y) && !less(y,x);
    }),keys.end());
    auto rank=[&](std::span<const Key> values) {
        std::vector<I> id;
        id.reserve(values.size());
        for (const auto& x:values) id.push_back(static_cast<I>(std::lower_bound(keys.begin(),keys.end(),x,less)-keys.begin()));
        return id;
    };
    const auto ra=rank(a),rb=rank(b);
    std::vector<Ring> fa(keys.size()),fb(keys.size());
    const Ring unit{1};
    Ring dot{};
    auto move_a=[&](I i,bool on) {
        auto key=ra[i];
        const auto& w=wa.empty()?unit:wa[i];
        if (on) { dot=dot+w*fb[key]; fa[key]=fa[key]+w; }
        else { dot=dot-w*fb[key]; fa[key]=fa[key]-w; }
    };
    auto move_b=[&](I i,bool on) {
        auto key=rb[i];
        const auto& w=wb.empty()?unit:wb[i];
        if (on) { dot=dot+fa[key]*w; fb[key]=fb[key]+w; }
        else { dot=dot-fa[key]*w; fb[key]=fb[key]-w; }
    };
    I x=0,y=0;
    for (const auto& c:corners) {
        while (x<c.a) move_a(x++,true);
        while (x>c.a) move_a(--x,false);
        while (y<c.b) move_b(y++,true);
        while (y>c.b) move_b(--y,false);
        auto& ans=result[c.query];
        ans=c.plus?ans+dot:ans-dot;
    }
    return result;
}

} // namespace eez::daily
