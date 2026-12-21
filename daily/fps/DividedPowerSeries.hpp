#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DividedPowerSeries.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/DividedPowerSeries.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

namespace divided_power_detail {
template<class T,class Step>
std::vector<T> rows(std::size_t n,const T& zero,const T& one,Step step) {
    std::vector<T> b(n,zero),choose(n,zero);
    if(n)choose[0]=one;
    for(std::size_t i=0;i<n;++i){
        step(i,choose,b);
        if(i+1<n)for(std::size_t j=i+1;j>0;--j)choose[j]=choose[j]+choose[j-1];
    }
    return b;
}
}

// Coefficients refer to the divided-power basis x^[n], not the ordinary x^n.
template<class T>
std::vector<T> divided_power_product(std::span<const T> a,std::span<const T> b,
    std::size_t n,const T& zero,const T& one) {
    return divided_power_detail::rows<T>(n,zero,one,[&](auto i,const auto& c,auto& out){
        const auto lo=i>=b.size()?i-b.size()+1:0;
        const auto hi=std::min(a.size(),i+1);
        for(auto j=lo;j<hi;++j)out[i]=out[i]+c[j]*a[j]*b[i-j];
    });
}

template<class T,class Inverse>
std::vector<T> divided_power_inverse(std::span<const T> a,std::size_t n,
    const T& zero,const T& one,Inverse inv) {
    if(!n)return {};
    if(a.empty())throw std::invalid_argument("divided-power inverse needs a unit constant");
    const T unit=inv(a[0]);
    return divided_power_detail::rows<T>(n,zero,one,[&](auto i,const auto& c,auto& ans){
        if(!i){ans[0]=unit;return;}
        T x=zero;
        for(std::size_t j=1;j<std::min(a.size(),i+1);++j)x=x+c[j]*a[j]*ans[i-j];
        ans[i]=(zero-x)*unit;
    });
}

template<class T>
std::vector<T> divided_power_exp(std::span<const T> a,std::size_t n,
    const T& zero,const T& one) {
    if(!n)return {};
    if(!a.empty()&&!(a[0]==zero))throw std::invalid_argument("divided-power exp needs zero constant");
    std::vector<T> ans(n,zero);
    ans[0]=one;
    divided_power_detail::rows<T>(n-1,zero,one,[&](auto i,const auto& c,auto&){
        for(std::size_t j=0;a.size()>1&&j<std::min(a.size()-1,i+1);++j)
            ans[i+1]=ans[i+1]+c[j]*a[j+1]*ans[i-j];
    });
    return ans;
}

} // namespace eez::daily
