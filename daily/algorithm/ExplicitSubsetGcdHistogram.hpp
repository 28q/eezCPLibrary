#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExplicitSubsetGcdHistogram.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExplicitSubsetGcdHistogram.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> explicit_subset_gcd_histogram(std::span<const std::uint32_t> a,std::uint32_t mod=1000000007,std::uint32_t dense_limit=2000000){
    using U=std::uint64_t;if(!mod)throw std::invalid_argument("positive modulus");if(a.empty())return {0};
    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max()||a.size()==std::numeric_limits<std::size_t>::max())throw std::length_error("dense table");
    std::vector<std::size_t> f(std::size_t(mx)+1);for(auto x:a){if(!x)throw std::invalid_argument("positive values");++f[x];}
    std::vector<std::uint32_t> pow2(a.size()+1),out(f.size());pow2[0]=1%mod;for(std::size_t i=1;i<pow2.size();++i)pow2[i]=std::uint32_t(U(pow2[i-1])*2%mod);
    for(U d=mx;d;--d){std::size_t count=0;U higher=0;for(U x=d;x<=mx;x+=d){count+=f[x];higher=(higher+out[x])%mod;}out[d]=std::uint32_t((U(pow2[count])+2*U(mod)-1-higher)%mod);}return out;
}
} // namespace eez::daily
