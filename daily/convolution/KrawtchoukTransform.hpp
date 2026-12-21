#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/KrawtchoukTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/KrawtchoukTransform.hpp.html
#include <cstddef>
#include <span>
#include <vector>

namespace eez::daily {

// Walsh transform of f(mask)=by_weight[popcount(mask)] on d=size-1 bits.
// The result is indexed by the Hamming weight of the frequency.
template<class T>
std::vector<T> krawtchouk_transform(std::span<const T> by_weight) {
    if(by_weight.empty()) return {};
    const auto n=by_weight.size();
    std::vector<T> out(n,T{0}),row(n,T{0});
    row[0]=T{1};
    for(std::size_t i=1;i<n;++i)
        for(auto j=i;j>0;--j) row[j]=row[j]+row[j-1]; // (1+z)^d
    for(std::size_t i=0;i<n;++i) {
        for(std::size_t j=0;j<n;++j) out[i]=out[i]+row[j]*by_weight[j];
        if(i+1==n) break;
        // P_{i+1}*(1+z)=P_i*(1-z).
        auto old=row[0];
        for(std::size_t j=1;j<n;++j) {
            const auto next=row[j];
            row[j]=row[j]-old-row[j-1];
            old=next;
        }
    }
    return out;
}
}  // namespace eez::daily
