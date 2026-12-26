#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableGroupMaxima.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableGroupMaxima.hpp.html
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
class MovableGroupMaxima{
    using V=std::int32_t;using Member=std::pair<std::size_t,V>;std::vector<Member> people_;std::vector<std::multiset<V>> groups_;std::multiset<V> reps_;
    void unlist(std::size_t g){if(!groups_[g].empty())reps_.erase(reps_.find(*groups_[g].rbegin()));}
    void list(std::size_t g){if(!groups_[g].empty())reps_.insert(*groups_[g].rbegin());}
public:
    MovableGroupMaxima(std::size_t groups,std::span<const Member> members):people_(members.begin(),members.end()),groups_(groups){
        for(auto [g,v]:people_){if(g>=groups)throw std::out_of_range("group");groups_[g].insert(v);}for(std::size_t g=0;g<groups;++g)list(g);}
    std::optional<V> floor()const{if(reps_.empty())return std::nullopt;return *reps_.begin();}
    std::optional<V> move(std::size_t person,std::size_t to){if(person>=people_.size()||to>=groups_.size())throw std::out_of_range("member or group");auto&[from,v]=people_[person];
        if(from!=to){unlist(from);unlist(to);groups_[from].erase(groups_[from].find(v));groups_[to].insert(v);list(from);list(to);from=to;}return floor();}
};
} // namespace eez::daily
