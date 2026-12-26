#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalBagSubstitutions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalBagSubstitutions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class GlobalBagSubstitutions{
    using W=std::uint32_t;using U=std::uint64_t;std::map<W,W> f_;U sum_=0;
public:
    explicit GlobalBagSubstitutions(std::span<const W> a){if(a.size()>std::numeric_limits<W>::max())throw std::length_error("size");for(auto x:a){++f_[x];sum_+=x;}}
    U sum()const{return sum_;}
    W count(W x)const{auto it=f_.find(x);return it==f_.end()?0:it->second;}
    U replace_all(W x,W y){if(x==y)return sum_;auto it=f_.find(x);if(it==f_.end())return sum_;W k=it->second;f_[y]+=k;f_.erase(it);sum_=sum_-U(x)*k+U(y)*k;return sum_;}
};
} // namespace eez::daily
