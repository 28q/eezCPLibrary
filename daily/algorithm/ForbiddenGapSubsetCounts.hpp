#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenGapSubsetCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenGapSubsetCounts.hpp.html
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t forbidden_gap_subset_count(std::span<const std::int32_t> a,std::uint32_t k){
    if(a.size()>63)throw std::length_error("exact count up to 63 items");
    using U=std::uint64_t;using S=std::int64_t;std::map<S,std::map<S,unsigned>> g;for(S x:a){auto r=k?(x%S(k)+k)%k:0;++g[r][x];}
    U product=1;for(auto const&[r,vals]:g){U nt=1,t=0;std::optional<S> prev;for(auto [x,f]:vals){if(!k){product*=f+1;continue;}
        auto any=nt+t,allow=prev&&x-*prev==k?nt:any;nt=any;t=allow*((U(1)<<f)-1);prev=x;}if(k)product*=nt+t;}return product-1;
}
} // namespace eez::daily
