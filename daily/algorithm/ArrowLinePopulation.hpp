#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowLinePopulation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowLinePopulation.hpp.html
#include "detail/TransportTree.hpp"
#include <string_view>

namespace eez::daily {
struct ArrowPopulationResult{std::vector<std::uint64_t> at;std::uint64_t left_out=0,right_out=0;};
inline ArrowPopulationResult arrow_line_population(std::string_view directions,const std::vector<std::uint64_t>& population,std::uint64_t k){
    using namespace transport_detail;check(directions.size()==population.size());int n=size(population.size());
    ArrowPopulationResult a{std::vector<U>(n),0,0};
    for(int l=0;l<n;){int r=l;char dir=directions[l];check(dir=='L'||dir=='R');
        while(r+1<n&&directions[r+1]==dir)++r;
        for(int i=l;i<=r;++i){int dest=-1;bool right=dir=='R';U steps=right?U(r-i):U(i-l);
            if(k<=steps)dest=right?i+static_cast<int>(k):i-static_cast<int>(k);
            else if(right&&r+1<n)dest=r+static_cast<int>((k-steps)&1);
            else if(!right&&l>0)dest=l-static_cast<int>((k-steps)&1);
            if(dest>=0)a.at[dest]=add(a.at[dest],population[i]);
            else if(right)a.right_out=add(a.right_out,population[i]);else a.left_out=add(a.left_out,population[i]);}
        l=r+1;
    }
    return a;
}
} // namespace eez::daily
