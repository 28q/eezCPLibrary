#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL2.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL2.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IsotonicL2Block { std::size_t begin,end; long double value; };
struct IsotonicL2Result {
    std::vector<long double> values;
    std::vector<IsotonicL2Block> blocks;
};

// Weighted least squares subject to monotonicity.
inline IsotonicL2Result isotonic_l2(std::span<const long double> values,
    std::span<const long double> weights={},bool nondecreasing=true) {
    if(!weights.empty() && weights.size()!=values.size())
        throw std::invalid_argument("isotonic weight count mismatch");
    long double scale=weights.empty()?1:0;
    for(const auto w:weights) {
        if(!(w>0) || !std::isfinite(w)) throw std::invalid_argument("isotonic weights must be positive and finite");
        scale=std::max(scale,w);
    }
    struct Block { std::size_t begin,end;long double average,weight; };
    std::vector<Block> stack;
    for(std::size_t i=0;i<values.size();++i) {
        if(!std::isfinite(values[i])) throw std::invalid_argument("nonfinite isotonic sample");
        const auto w=weights.empty()?1:weights[i]/scale;
        if(w==0) throw std::underflow_error("isotonic weight ratio underflows");
        stack.push_back({i,i+1,values[i],w});
        while(stack.size()>1) {
            const auto b=stack.back();
            auto& a=stack[stack.size()-2];
            if(nondecreasing?a.average<b.average:a.average>b.average) break;
            const auto sum=a.weight+b.weight;
            a.average=std::lerp(a.average,b.average,b.weight/sum);
            a.weight=sum;
            a.end=b.end;
            stack.pop_back();
        }
    }
    IsotonicL2Result result;
    result.values.resize(values.size());result.blocks.reserve(stack.size());
    for(const auto& b:stack) {
        result.blocks.push_back({b.begin,b.end,b.average});
        for(auto j=b.begin;j<b.end;++j) result.values[j]=b.average;
    }
    return result;
}
}  // namespace eez::daily
