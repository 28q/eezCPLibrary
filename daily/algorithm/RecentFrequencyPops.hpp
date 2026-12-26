#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecentFrequencyPops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RecentFrequencyPops.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class RecentFrequencyPops{
    using V=std::int32_t;std::map<V,std::size_t> f_;std::vector<std::vector<V>> layer_;std::size_t n_=0;
public:
    std::size_t size()const{return n_;}
    std::size_t peak_frequency()const{return layer_.size();}
    void push(V x){auto k=++f_[x];if(k>layer_.size())layer_.emplace_back();layer_[k-1].push_back(x);++n_;}
    std::optional<V> pop(){if(layer_.empty())return std::nullopt;auto x=layer_.back().back();layer_.back().pop_back();if(layer_.back().empty())layer_.pop_back();
        auto i=f_.find(x);if(!--i->second)f_.erase(i);--n_;return x;}
};
} // namespace eez::daily
