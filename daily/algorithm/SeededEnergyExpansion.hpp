#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededEnergyExpansion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededEnergyExpansion.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// The seed is occupied initially and has no energy effect. Absorbing a neighbor
// applies its signed energy, and the new balance must never become negative.
inline std::optional<std::vector<std::size_t>> seeded_energy_expansion(
        std::span<const int> p,std::size_t seed,std::size_t left,std::size_t right,
        int initial,std::size_t cell_budget=8'000'000){
    if(initial<0 || left>seed || seed>=right || right>p.size())return std::nullopt;
    if(right-left>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("interval too long");
    const auto a=seed-left,b=right-1-seed;
    if((a+1)>cell_budget/(b+1))throw std::length_error("energy DP budget");
    std::vector<std::int64_t> x(a+1),y(b+1);
    for(std::size_t i=1;i<=a;++i)x[i]=x[i-1]+p[seed-i];
    for(std::size_t j=1;j<=b;++j)y[j]=y[j-1]+p[seed+j];
    std::vector<unsigned char> pred((a+1)*(b+1));pred[0]=3;
    for(std::size_t i=0;i<=a;++i)for(std::size_t j=0;j<=b;++j){
        const auto k=i*(b+1)+j;
        if(k==0 || std::int64_t(initial)+x[i]+y[j]<0)continue;
        if(i && pred[k-(b+1)])pred[k]=1;
        else if(j && pred[k-1])pred[k]=2;
    }
    if(!pred.back())return std::nullopt;
    std::vector<std::size_t> ans(a+b);
    for(std::size_t i=a,j=b;i+j;){
        if(pred[i*(b+1)+j]==1){ans[i+j-1]=seed-i;--i;}
        else{ans[i+j-1]=seed+j;--j;}
    }
    return ans;
}
}  // namespace eez::daily
