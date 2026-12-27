#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UpgradeCookieFarms.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UpgradeCookieFarms.hpp.html
#include <cstddef>
#include <stdexcept>

namespace eez::daily {
struct CookieFarmPlan{long double time;std::size_t farms;};
inline CookieFarmPlan upgrade_cookie_farms(long double cost,long double increase,long double target,long double rate=2,std::size_t limit=2000000){
    if(!(cost>0&&cost<=1e9L&&increase>=0&&increase<=1e9L&&target>=0&&target<=1e9L&&rate>0&&rate<=1e9L))throw std::invalid_argument("finite farm parameters");
    std::size_t n=0;long double elapsed=0;while(cost<target*(increase/(rate+increase))){if(n==limit)throw std::length_error("purchase cap");elapsed+=cost/rate;rate+=increase;++n;}return {elapsed+target/rate,n};
}
} // namespace eez::daily
