#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonorthogonalBagSelections.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonorthogonalBagSelections.hpp.html
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::uint32_t nonorthogonal_bag_selections(std::span<const std::pair<std::int64_t,std::int64_t>> v){
    using S=std::int64_t;using P=std::pair<S,S>;constexpr S m=1000000007;auto norm=[](S x,S y)->P{auto g=std::gcd(x,y);x/=g;y/=g;if(x<0||(x==0&&y<0)){x=-x;y=-y;}return {x,y};};
    std::map<P,S> powers;S zero=0;for(auto [x,y]:v){if(x==std::numeric_limits<S>::min()||y==std::numeric_limits<S>::min())throw std::out_of_range("absolute component");if(x==0&&y==0){zero=(zero+1)%m;continue;}auto [it,newly]=powers.emplace(norm(x,y),1);it->second=it->second*2%m;}
    S ways=1;while(!powers.empty()){auto [p,a]=*powers.begin();powers.erase(powers.begin());auto it=powers.find(norm(-p.second,p.first));S b=1;if(it!=powers.end()){b=it->second;powers.erase(it);}ways=ways*((a+b-1+m)%m)%m;}
    return std::uint32_t((ways+zero+m-1)%m);
}
} // namespace eez::daily
