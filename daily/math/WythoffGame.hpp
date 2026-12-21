#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/WythoffGame.hpp
// https://28q.github.io/eezCPLibrary/daily/math/WythoffGame.hpp.html
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {
namespace wythoff_detail {
// A_k=floor(phi*k); for x>=k, x<=A_k iff x*(x-k)<=k*k.
template<class Z>
bool at_least(const Z& k,const Z& x) { return x<k || x*(x-k)<=k*k; }

template<class Z>
Z lower_point(const Z& k) {
    Z l=k,r=k+k;
    while(l<r) {
        const Z mid=l+(r-l+Z{1})/Z{2};
        if(at_least(k,mid)) l=mid;
        else r=mid-Z{1};
    }
    return l;
}

template<class Z,class Test>
Z first_true(const Z& limit,Test test) {
    Z l{0},r=limit;
    while(l<r) {
        const Z mid=l+(r-l)/Z{2};
        if(test(mid)) r=mid;
        else l=mid+Z{1};
    }
    return l;
}
}  // namespace wythoff_detail

// Returns one move to a cold position, preserving the input pile order.
template<class Z>
std::optional<std::pair<Z,Z>> wythoff_winning_move(Z a,Z b) {
    using namespace wythoff_detail;
    if(a<Z{0} || b<Z{0}) throw std::invalid_argument("negative Wythoff heap");
    const auto swapped=b<a;
    if(swapped) std::swap(a,b);
    const Z d=b-a;
    Z x=a,y=b;
    if(at_least(d,a)) {
        const Z next=a+Z{1};
        if(!at_least(d,next)) return std::nullopt;
        const Z k=first_true(a,[&](const Z& i){return at_least(i,a);});
        const Z k_next=a+Z{1};
        if(!at_least(k,k_next)) y=a+k;
        else {
            const Z j=first_true(a,[&](const Z& i) {
                const Z rest=a-i;
                return at_least(i,rest);
            });
            y=a-j;
        }
    } else {
        x=lower_point(d);
        y=x+d;
    }
    if(swapped) std::swap(x,y);
    return std::pair<Z,Z>{x,y};
}
}  // namespace eez::daily
