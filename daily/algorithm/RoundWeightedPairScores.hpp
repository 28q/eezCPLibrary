#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundWeightedPairScores.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundWeightedPairScores.hpp.html
#include <algorithm>
#include <array>
#include <bit>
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
struct RoundPairPlan{std::uint64_t score=0;std::vector<std::pair<std::size_t,std::size_t>> rounds;};
inline RoundPairPlan round_weighted_pair_scores(std::span<const std::uint32_t> a){
    using U=std::uint64_t;using M=std::uint32_t;if(a.size()>18||a.size()%2)throw std::invalid_argument("even size at most 18");for(auto x:a)if(!x)throw std::invalid_argument("positive values");
    M n=M(a.size()),end=M(1)<<n;std::vector<std::vector<M>> g(n,std::vector<M>(n));for(M i=0;i<n;++i)for(M j=i+1;j<n;++j)g[i][j]=std::gcd(a[i],a[j]);
    std::vector<U> dp(end);std::vector<std::pair<std::uint8_t,std::uint8_t>> last(end);
    for(M mask=0;mask<end;++mask){auto used=M(std::popcount(mask));if(used%2)continue;U round=used/2+1;
        for(M x=(end-1)^mask;x;x&=x-1){M i=M(std::countr_zero(x));for(M y=x&(x-1);y;y&=y-1){M j=M(std::countr_zero(y)),next=mask|(M(1)<<i)|(M(1)<<j);U val=dp[mask]+round*g[i][j];if(val>dp[next]){dp[next]=val;last[next]={std::uint8_t(i),std::uint8_t(j)};}}}}
    RoundPairPlan out;out.score=dp.back();for(M mask=end-1;mask;){auto [i,j]=last[mask];out.rounds.emplace_back(i,j);mask^=(M(1)<<i)|(M(1)<<j);}std::reverse(out.rounds.begin(),out.rounds.end());return out;
}
} // namespace eez::daily
