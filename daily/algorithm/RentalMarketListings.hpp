#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalMarketListings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RentalMarketListings.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
class RentalMarketListings{
    using V=std::uint32_t;using P=std::pair<V,V>;
    std::map<P,V> price_;std::map<V,std::set<P>> free_;std::set<std::tuple<V,V,V>> out_;
public:
    explicit RentalMarketListings(std::span<const std::array<V,3>> entries){for(auto [s,m,p]:entries){if(!price_.emplace(P{s,m},p).second)throw std::invalid_argument("duplicate shop/movie");free_[m].emplace(p,s);}}
    bool rent(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return false;auto p=it->second;if(!free_.at(m).erase({p,s}))return false;out_.emplace(p,s,m);return true;}
    bool drop(V s,V m){auto it=price_.find({s,m});if(it==price_.end())return false;auto p=it->second;if(!out_.erase({p,s,m}))return false;free_.at(m).emplace(p,s);return true;}
    std::vector<V> available(V m,std::size_t k=5)const{std::vector<V>x;auto it=free_.find(m);if(it!=free_.end())for(auto [p,s]:it->second){if(x.size()==k)break;x.push_back(s);}return x;}
    std::vector<P> rented(std::size_t k=5)const{std::vector<P>x;for(auto [p,s,m]:out_){if(x.size()==k)break;x.emplace_back(s,m);}return x;}
};
} // namespace eez::daily
