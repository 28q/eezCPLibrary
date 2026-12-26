#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickTriangleProfiles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StickTriangleProfiles.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct StickAngleCounts{std::uint64_t acute=0,right=0,obtuse=0,invalid=0;};
inline StickAngleCounts stick_triangle_profiles(std::span<const std::uint32_t> lengths){
    using U=std::uint64_t;if(lengths.size()>3000000)throw std::length_error("output domain");std::vector<std::uint32_t> a(lengths.begin(),lengths.end());std::sort(a.begin(),a.end());if(!a.empty()&&a.front()==0)throw std::invalid_argument("positive sides");
    auto n=a.size();auto sq=[](U v){return v*v;};StickAngleCounts out;
    for(std::size_t i=0;i<n;++i){std::size_t right=0,obtuse=0,invalid=0;
        for(std::size_t j=i+1;j<n;++j){auto gap=[&](std::size_t k){return sq(a[k])-sq(a[j]);};right=std::max(right,j+1);while(right<n&&gap(right)<sq(a[i]))++right;
            obtuse=std::max(obtuse,right);while(obtuse<n&&gap(obtuse)==sq(a[i]))++obtuse;
            invalid=std::max(invalid,obtuse);while(invalid<n&&a[invalid]<U(a[i])+a[j])++invalid;
            out.acute+=right-j-1;out.right+=obtuse-right;out.obtuse+=invalid-obtuse;out.invalid+=n-invalid;}}
    return out;
}
} // namespace eez::daily
