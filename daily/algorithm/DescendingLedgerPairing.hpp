#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingLedgerPairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingLedgerPairing.hpp.html
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::pair<std::uint32_t,std::uint32_t>>> descending_ledger_pairs(std::span<const std::uint32_t> values){
    using U=std::uint32_t;
    using Plan=std::vector<std::pair<U,U>>;
    if(std::find(values.begin(),values.end(),0)!=values.end()) throw std::invalid_argument("positive stones required");
    if(values.size()%2) return std::nullopt;
    if(values.empty()) return Plan{};
    std::vector<U> a(values.begin(),values.end()); std::sort(a.begin(),a.end());
    for(std::size_t i=0;i+1<a.size();++i){
        if(i && a[i]==a[i-1]) continue;
        std::multiset<U> bag(a.begin(),a.end()-1); bag.erase(bag.find(a[i]));
        Plan pairs{std::pair{a.back(),a[i]}}; U target=a.back();
        while(!bag.empty()){
            auto end=std::prev(bag.end()); U h=*end; bag.erase(end);
            if(h>=target) break;
            auto it=bag.find(target-h);
            if(it==bag.end()) break;
            pairs.emplace_back(h,*it); bag.erase(it); target=h;
        }
        if(pairs.size()==a.size()/2) return pairs;
    }
    return std::nullopt;
}
} // namespace eez::daily
