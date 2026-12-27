#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumIncrementProduct.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumIncrementProduct.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IncrementProductResult{std::uint32_t product=1;std::vector<std::uint64_t> values;};
inline IncrementProductResult maximum_increment_product(std::span<const std::uint32_t>a,std::uint32_t k){
    if(a.empty()){if(k)throw std::invalid_argument("no value to increase");return {};}
    std::vector<std::size_t> ids(a.size());std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return a[i]!=a[j]?a[i]<a[j]:i<j;});
    using U=std::uint64_t;U level=a[ids.front()],left=k;std::size_t count=1;
    while(count<a.size()){auto delta=U(a[ids[count]])-level;if(delta>left/count)break;left-=delta*count;level+=delta;++count;}
    level+=left/count;auto extra=left%count;IncrementProductResult out{1,{a.begin(),a.end()}};for(std::size_t j=0;j<count;++j)out.values[ids[j]]=level+(j<extra);
    constexpr U p=1000000007;for(auto x:out.values)out.product=std::uint32_t(out.product*(x%p)%p);return out;
}
} // namespace eez::daily
