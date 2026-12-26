#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscardConsecutiveResidues.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscardConsecutiveResidues.hpp.html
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
inline std::uint64_t minimum_residue_discard_remainder(std::span<const std::uint32_t> cards,std::uint32_t m){
    if(!m)throw std::invalid_argument("positive modulus");
    if(cards.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("card count");
    std::vector<std::uint32_t>a(cards.begin(),cards.end());if(a.empty())return 0;std::sort(a.begin(),a.end());if(a.back()>=m)throw std::out_of_range("residue");
    std::vector<std::uint64_t> sums(1);std::uint64_t total=0;for(std::size_t i=0;i<a.size();++i){if(i && a[i]-a[i-1]>1)sums.push_back(0);sums.back()+=a[i];total+=a[i];}
    auto best=*std::max_element(sums.begin(),sums.end());if(sums.size()>1 && a.front()==0 && a.back()==m-1)best=std::max(best,sums.back()+sums.front());
    return total-best;
}
} // namespace eez::daily
