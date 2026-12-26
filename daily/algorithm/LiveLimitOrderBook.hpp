#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LiveLimitOrderBook.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LiveLimitOrderBook.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <iterator>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class LiveLimitOrderBook{
    using W=std::uint32_t;using U=std::uint64_t;std::map<W,U> buys_,sells_;U total_=0;
public:
    enum class Side{buy,sell};
    U outstanding()const{return total_;}
    std::optional<W> best_bid()const{if(buys_.empty())return std::nullopt;return buys_.rbegin()->first;}
    std::optional<W> best_ask()const{if(sells_.empty())return std::nullopt;return sells_.begin()->first;}
    U submit(Side side,W price,U amount){
        if(amount>std::numeric_limits<U>::max()-total_)throw std::overflow_error("order volume");
        U left=amount;
        auto consume=[&](auto&book,auto it){auto k=std::min(left,it->second);left-=k;total_-=k;it->second-=k;if(!it->second)book.erase(it);};
        if(side==Side::buy){while(left&&!sells_.empty()&&sells_.begin()->first<=price)consume(sells_,sells_.begin());if(left)buys_[price]+=left;}
        else{while(left&&!buys_.empty()&&buys_.rbegin()->first>=price)consume(buys_,std::prev(buys_.end()));if(left)sells_[price]+=left;}total_+=left;return amount-left;
    }
};
} // namespace eez::daily
