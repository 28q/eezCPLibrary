#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleJumpBinaryTraffic.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleJumpBinaryTraffic.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DoubleJumpRun{std::size_t zero_rank;std::size_t jumps;};
// Directed triple rewrite 110 -> 011 (not the reverse).
inline std::optional<std::vector<DoubleJumpRun>> double_jump_binary_traffic(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(n!=q.size())return std::nullopt;
    std::vector<std::size_t> a,b;
    for(std::size_t i=0;i<n;++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
        if(!p[i])a.push_back(i);
        if(!q[i])b.push_back(i);
    }
    if(a.size()!=b.size())return std::nullopt;
    std::vector<DoubleJumpRun> out;
    for(std::size_t j=0;j<a.size();++j){
        if(a[j]<b[j] || (a[j]-b[j])%2)return std::nullopt;
        if(a[j]!=b[j])out.push_back({j,(a[j]-b[j])/2});
    }
    return out;
}
}  // namespace eez::daily
