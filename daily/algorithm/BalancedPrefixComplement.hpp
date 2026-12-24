#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPrefixComplement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPrefixComplement.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Complement a prefix only when it currently has equally many zeroes and ones.
inline std::optional<std::vector<std::size_t>> balanced_prefix_complement(
        std::span<const int> p, std::span<const int> q) {
    if(p.size()!=q.size()) return std::nullopt;
    std::size_t ones=0;
    for(std::size_t i=0;i<p.size();++i){
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;
        ones+=p[i];
    }
    int parity=0;std::vector<std::size_t> lengths;
    for(std::size_t i=p.size();i--;){
        if((p[i]^parity)!=q[i]){
            if(ones!=i+1-ones)return std::nullopt;
            lengths.push_back(i+1);parity^=1;
        }
        ones-=p[i];
    }
    return lengths;
}
}  // namespace eez::daily
