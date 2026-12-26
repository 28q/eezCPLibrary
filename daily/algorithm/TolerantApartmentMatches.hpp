#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TolerantApartmentMatches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TolerantApartmentMatches.hpp.html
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
inline std::vector<std::pair<std::size_t,std::size_t>> tolerant_apartment_matches(std::span<const std::int64_t> wanted,std::span<const std::int64_t> offered,std::uint64_t d){
    using U=std::uint64_t;auto sorted=[](auto list){std::vector<std::pair<std::int64_t,std::size_t>> s;for(std::size_t i=0;i<list.size();++i)s.emplace_back(list[i],i);std::sort(s.begin(),s.end());return s;};
    auto a=sorted(wanted),b=sorted(offered);std::size_t i=0,j=0;std::vector<std::pair<std::size_t,std::size_t>> out;
    while(i<a.size()&&j<b.size()){auto x=a[i].first,y=b[j].first;if(x<y&&U(y)-U(x)>d)++i;else if(y<x&&U(x)-U(y)>d)++j;else{out.emplace_back(a[i].second,b[j].second);++i;++j;}}return out;
}
} // namespace eez::daily
