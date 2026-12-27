#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPackCollector.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPackCollector.hpp.html
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<long double> distinct_pack_collector(unsigned types,unsigned per_pack){
    if(per_pack>types||types>250)throw std::invalid_argument("0 <= pack <= types <= 250");
    if(!types)return 0.L;
    if(!per_pack)return std::nullopt;
    std::vector<std::vector<long double>> comb(types+1,std::vector<long double>(types+1));comb[0][0]=1;
    for(unsigned n=1;n<=types;++n){comb[n][0]=1;for(unsigned j=1;j<=n;++j)comb[n][j]=comb[n-1][j]+comb[n-1][j-1];}
    std::vector<long double> e(types+1);for(auto i=types;i-->0;){long double num=comb[types][per_pack],den=0;
        for(unsigned j=1;j<=std::min(types-i,per_pack);++j){auto w=comb[types-i][j]*comb[i][per_pack-j];num+=w*e[i+j];den+=w;}e[i]=num/den;}return e[0];
}
} // namespace eez::daily
