#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NextLowerExistingLevel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NextLowerExistingLevel.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t next_lower_equalization_steps(std::span<const std::int32_t> values){
    using U=std::uint64_t;std::map<std::int32_t,std::size_t> freq;for(auto x:values)++freq[x];U total=0,rank=0;
    for(const auto& it:freq){U count=it.second;if(count && rank>(std::numeric_limits<U>::max()-total)/count)throw std::overflow_error("steps");total+=rank*count;++rank;}
    return total;
}
} // namespace eez::daily
