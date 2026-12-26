#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExchangeableNestLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExchangeableNestLabels.hpp.html
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class ExchangeableNests{
    std::vector<std::size_t> group_of_bird_,group_of_label_,label_of_group_;
public:
    explicit ExchangeableNests(std::size_t n):group_of_bird_(n){std::iota(group_of_bird_.begin(),group_of_bird_.end(),std::size_t{0});group_of_label_=group_of_bird_;label_of_group_=group_of_bird_;}
    std::size_t nest_of(std::size_t bird)const{return label_of_group_[group_of_bird_.at(bird)];}
    void move(std::size_t bird,std::size_t nest){auto g=group_of_label_.at(nest);group_of_bird_.at(bird)=g;}
    void swap_contents(std::size_t i,std::size_t j){auto& a=group_of_label_.at(i);auto& b=group_of_label_.at(j);std::swap(a,b);label_of_group_[a]=i;label_of_group_[b]=j;}
};
} // namespace eez::daily
