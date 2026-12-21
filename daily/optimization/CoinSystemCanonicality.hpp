#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/CoinSystemCanonicality.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/CoinSystemCanonicality.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CoinGreedyCounterexample {
    std::uint64_t amount;
    std::vector<std::uint64_t> greedy,better;
};

// Descending denominations ending in 1. Pearson's complete candidate family.
inline std::optional<CoinGreedyCounterexample> coin_greedy_counterexample(
    std::span<const std::uint64_t> coins) {
    using U=std::uint64_t;
    if(coins.empty() || coins.back()!=1 || coins.front()>(U{1}<<63))
        throw std::invalid_argument("invalid denomination range");
    for(std::size_t i=1;i<coins.size();++i)
        if(coins[i-1]<=coins[i]) throw std::invalid_argument("denominations must strictly decrease");
    std::vector<U> g(coins.size()),w(coins.size());
    const auto greedy=[&](U x,std::vector<U>& out) {
        U count=0;
        for(std::size_t k=0;k<coins.size();++k) {
            out[k]=x/coins[k]; x%=coins[k]; count+=out[k];
        }
        return count;
    };
    for(std::size_t i=1;i<coins.size();++i) {
        greedy(coins[i-1]-1,g);
        U prefix_value=0,prefix_count=0;
        for(std::size_t j=i;j<coins.size();++j) {
            prefix_value+=g[j]*coins[j];
            prefix_count+=g[j];
            const auto v=prefix_value+coins[j];
            if(greedy(v,w)>prefix_count+1) {
                ++g[j];
                for(auto k=j+1;k<coins.size();++k) g[k]=0;
                return CoinGreedyCounterexample{v,std::move(w),std::move(g)};
            }
        }
    }
    return std::nullopt;
}
}  // namespace eez::daily
