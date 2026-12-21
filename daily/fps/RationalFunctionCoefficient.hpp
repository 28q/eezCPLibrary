#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalFunctionCoefficient.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/RationalFunctionCoefficient.hpp.html
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// [x^n] P(x)/Q(x), where Q(0) is a unit in the coefficient ring.
template<class T,class Convolution,class Inverse>
T rational_function_coefficient(std::vector<T> p,std::vector<T> q,std::uint64_t n,
                                  const T& zero,Convolution conv,Inverse inv) {
    const auto trim=[&](auto& a){ while(!a.empty()&&a.back()==zero) a.pop_back(); };
    const auto extract=[&](const auto& a,std::size_t parity){
        std::vector<T> b;
        b.reserve(a.size()/2+(parity==0&&a.size()%2));
        for(std::size_t i=parity;i<a.size();) {
            b.push_back(a[i]);
            if(a.size()-i<=2) break;
            i+=2;
        }
        trim(b);return b;
    };
    trim(p);trim(q);
    if(q.empty()||q[0]==zero) throw std::invalid_argument("nonunit denominator constant");
    while(n&&!p.empty()) {
        auto reflected=q;
        for(std::size_t i=1;i<reflected.size();) {
            reflected[i]=zero-reflected[i];
            if(reflected.size()-i<=2) break;
            i+=2;
        }
        p=extract(conv(p,reflected),n&1);
        q=extract(conv(q,reflected),0);
        n>>=1;
    }
    return p.empty() ? zero : p[0]*inv(q[0]);
}

} // namespace eez::daily
