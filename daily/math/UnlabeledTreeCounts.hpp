#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/UnlabeledTreeCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/math/UnlabeledTreeCounts.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
template<class T>
struct UnlabeledTreeCounts { std::vector<T> rooted,unrooted; };

// Counts unlabeled, unordered, nonempty trees by size. Divisions are exact or in a field.
template<class T>
UnlabeledTreeCounts<T> unlabeled_tree_counts(std::size_t n) {
    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error("tree count table too large");
    const auto divide=[](const T& x,const T& d) {
        if(d==T{0}) throw std::domain_error("invalid tree count denominator");
        const T q=[&] {
            if constexpr(requires { d.inv(); }) return x*d.inv();
            else return x/d;
        }();
        if(!(q*d==x)) throw std::domain_error("tree count requires exact division");
        return q;
    };
    UnlabeledTreeCounts<T> out{std::vector<T>(n+1,T{0}),std::vector<T>(n+1,T{0})};
    if(!n) return out;
    auto& t=out.rooted;
    std::vector<T> b(n+1,T{0});
    t[1]=T{1};
    for(std::size_t i=1;i<=n;++i) {
        if(i>1) {
            T s{0};
            for(std::size_t k=1;k<i;++k) s=s+b[k]*t[i-k];
            t[i]=divide(s,static_cast<T>(i-1));
        }
        const auto w=static_cast<T>(i)*t[i];
        for(auto j=i;;j+=i) {
            b[j]=b[j]+w;
            if(n-j<i) break;
        }
    }
    for(std::size_t i=1;i<=n;++i) {
        auto count=t[i];
        for(std::size_t a=1;a<i-a;++a) count=count-t[a]*t[i-a];
        if(i%2==0) {
            const auto s=t[i/2];
            count=count-divide(s*(s-T{1}),T{2});
        }
        out.unrooted[i]=count;
    }
    return out;
}
}  // namespace eez::daily
