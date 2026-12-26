#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoreFrequencyClasses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoreFrequencyClasses.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class ScoreFrequencyClasses{
    using I=std::int64_t;std::vector<I> scores_;std::map<I,std::size_t> count_;
public:
    explicit ScoreFrequencyClasses(std::size_t n,I initial=0):scores_(n,initial){if(n)count_[initial]=n;}
    I score(std::size_t i)const{return scores_.at(i);}
    std::size_t frequency(I value)const{auto it=count_.find(value);return it==count_.end()?0:it->second;}
    std::size_t classes()const{return count_.size();}
    std::size_t change(std::size_t i,I delta){
        auto& old=scores_.at(i);if(!delta)return classes();
        if((delta>0 && old>std::numeric_limits<I>::max()-delta)||(delta<0 && old<std::numeric_limits<I>::min()-delta))throw std::overflow_error("score");
        I value=old+delta;++count_[value];auto it=count_.find(old);if(!--it->second)count_.erase(it);old=value;return classes();
    }
};
} // namespace eez::daily
