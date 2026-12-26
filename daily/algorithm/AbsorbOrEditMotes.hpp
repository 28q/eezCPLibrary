#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbOrEditMotes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbOrEditMotes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::size_t mote_edit_count(std::uint32_t initial,std::span<const std::uint32_t> motes){
    if(!initial)throw std::invalid_argument("positive initial mote");
    std::vector<std::uint32_t> a(motes.begin(),motes.end());for(auto x:a)if(!x)throw std::invalid_argument("positive mote");
    if(initial==1 || a.empty())return a.size();
    std::sort(a.begin(),a.end());const std::uint64_t cap=std::uint64_t(a.back())+1;std::uint64_t size=initial;
    std::size_t added=0,best=a.size();
    for(std::size_t i=0;i<a.size();++i){
        // Saturating comparison: avoid overflow when the input container is very large.
        if(a.size()-i<best && added<best-(a.size()-i))best=added+(a.size()-i);
        while(size<=a[i]){size=std::min(cap,2*size-1);++added;}
        size=std::min(cap,size+a[i]);
    }return std::min(best,added);
}
} // namespace eez::daily
