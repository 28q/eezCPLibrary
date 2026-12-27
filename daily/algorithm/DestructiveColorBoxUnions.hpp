#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestructiveColorBoxUnions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DestructiveColorBoxUnions.hpp.html
#include <cstddef>
#include <cstdint>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class DestructiveColorBoxes{
    std::vector<std::set<std::int64_t>> sets_;std::vector<std::size_t> mass_;
public:
    explicit DestructiveColorBoxes(std::span<const std::int64_t> colors):sets_(colors.size()),mass_(colors.size(),1){for(std::size_t i=0;i<colors.size();++i)sets_[i].insert(colors[i]);}
    std::size_t distinct(std::size_t box) const{return sets_.at(box).size();}
    std::size_t move_all(std::size_t from,std::size_t to){if(from>=sets_.size()||to>=sets_.size())throw std::out_of_range("box");
        if(from!=to){if(mass_[from]>mass_[to]){sets_[from].swap(sets_[to]);std::swap(mass_[from],mass_[to]);}
            sets_[to].insert(sets_[from].begin(),sets_[from].end());sets_[from].clear();mass_[to]+=mass_[from];mass_[from]=0;}return distinct(to);}
};
} // namespace eez::daily
