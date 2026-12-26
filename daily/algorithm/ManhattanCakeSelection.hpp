#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanCakeSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanCakeSelection.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> maximum_three_attribute_norm(std::span<const std::array<std::int64_t,3>> values,std::size_t k){
    if(k>values.size())return std::nullopt;
    if(!k)return 0;
    std::uint64_t magnitude=0;
    for(const auto& row:values)for(auto v:row){
        auto m=v<0?std::uint64_t(-(v+1))+1:std::uint64_t(v);
        if(m>std::uint64_t(std::numeric_limits<std::int64_t>::max())-magnitude)throw std::overflow_error("attribute magnitudes");
        magnitude+=m;
    }
    std::int64_t ans=0;std::vector<std::int64_t> s(values.size());
    for(unsigned bits=0;bits<8;++bits){
        for(std::size_t i=0;i<values.size();++i){
            s[i]=0;for(unsigned j=0;j<3;++j){const std::int64_t v=values[i][j];s[i]+=(bits>>j&1U)?v:-v;}
        }
        std::sort(s.begin(),s.end(),std::greater<>{});
        auto sum=std::accumulate(s.begin(),s.begin()+k,std::int64_t{0});ans=std::max(ans,sum);
    }
    return static_cast<std::uint64_t>(ans);
}
inline std::optional<std::uint64_t> maximum_three_attribute_norm(std::span<const std::array<std::int32_t,3>> values,std::size_t k){
    std::vector<std::array<std::int64_t,3>> wide;wide.reserve(values.size());
    for(auto v:values)wide.push_back({v[0],v[1],v[2]});
    return maximum_three_attribute_norm(wide,k);
}
} // namespace eez::daily
