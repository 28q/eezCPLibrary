#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalletAndTillExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WalletAndTillExchange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t,std::uint32_t>> wallet_till_exchange(std::span<const std::pair<std::uint32_t,std::uint32_t>> wallet,std::span<const std::uint32_t> till,std::uint32_t price,std::uint32_t budget=2000000){
    using L=std::uint64_t;using U=std::uint32_t;L sum=0;for(auto [v,c]:wallet){if(!v)throw std::invalid_argument("wallet denomination");auto value=L(v)*c;if(value>budget-sum)throw std::length_error("wallet DP budget");sum+=value;}
    for(auto v:till)if(!v)throw std::invalid_argument("till denomination");
    if(price>sum)return std::nullopt;
    constexpr L inf=std::numeric_limits<L>::max()/4;
    if(sum>=std::vector<L>().max_size())throw std::length_error("wallet array");
    std::vector<L> paid(std::size_t(sum)+1,inf),back(std::size_t(sum-price)+1,inf);paid[0]=0;back[0]=0;
    for(auto [v,c]:wallet)for(L size=1;c;size*=2){
        auto batch=std::min<L>(size,c);c-=U(batch);L delta=batch*v;
        for(L x=sum;x>=delta;--x)paid[x]=std::min(paid[x],paid[x-delta]+batch);
    }
    for(auto v:till)for(L x=v;x<back.size();++x)back[x]=std::min(back[x],back[x-v]+1);
    std::optional<std::pair<L,U>> best;
    for(L x=price;x<=sum;++x)if(paid[x]<inf && back[x-price]<inf){auto p=std::pair{paid[x]+back[x-price],U(x)};if(!best||p<*best)best=p;}
    return best;
}
} // namespace eez::daily
