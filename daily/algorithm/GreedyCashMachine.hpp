#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCashMachine.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCashMachine.hpp.html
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
class GreedyCashMachine{
    using U=std::uint64_t;std::vector<U> den_,stock_;
public:
    explicit GreedyCashMachine(std::vector<U> denominations):den_(std::move(denominations)),stock_(den_.size()){
        for(std::size_t i=0;i<den_.size();++i)if(!den_[i]||(i&&den_[i-1]>=den_[i]))throw std::invalid_argument("increasing positive denominations");}
    const std::vector<U>& stock()const{return stock_;}
    void deposit(std::span<const U> n){if(n.size()!=den_.size())throw std::invalid_argument("stock width");
        for(std::size_t i=0;i<n.size();++i)if(n[i]>std::numeric_limits<U>::max()-stock_[i])throw std::overflow_error("stock");
        for(std::size_t i=0;i<n.size();++i)stock_[i]+=n[i];}
    std::optional<std::vector<U>> withdraw(U amount){std::vector<U> use(den_.size());for(auto i=use.size();i-->0;){use[i]=std::min(stock_[i],amount/den_[i]);amount-=use[i]*den_[i];}
        if(amount)return std::nullopt;
        for(std::size_t i=0;i<use.size();++i)stock_[i]-=use[i];
        return use;}
};
} // namespace eez::daily
