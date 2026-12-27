#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoOtherListedDivisors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoOtherListedDivisors.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> no_other_listed_divisors(std::span<const std::uint32_t> a){
    std::uint32_t v=0;for(auto x:a){if(!x||x>1000000)throw std::invalid_argument("values 1..1000000");v=std::max(v,x);}
    std::vector<unsigned char> f(v+1),bad(v+1);for(auto x:a)if(f[x]<2)++f[x];
    for(std::uint32_t d=1;d<=v;++d)if(f[d]&&!bad[d])for(auto j=d+d;j<=v;j+=d)bad[j]=1;
    std::vector<std::size_t> out;for(std::size_t i=0;i<a.size();++i)if(!bad[a[i]]&&f[a[i]]==1)out.push_back(i);return out;
}
} // namespace eez::daily
