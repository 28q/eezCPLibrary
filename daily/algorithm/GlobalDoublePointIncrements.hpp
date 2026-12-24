#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalDoublePointIncrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalDoublePointIncrements.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DoubleIncrementSchedule {
    std::int64_t moves;
    // At stage s, add counts[s][i] units to each i, then double every entry
    // unless this was the final (last) stage.
    std::vector<std::vector<std::uint32_t>> counts;
};
inline std::optional<DoubleIncrementSchedule> global_double_point_increments(
        std::span<const int> p,std::span<const int> q){
    if(p.size()!=q.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    unsigned mx=0;
    for(std::size_t i=0;i<p.size();++i){
        if(p[i]<0 || q[i]<p[i])return std::nullopt;
        mx=std::max(mx,unsigned(q[i]));
    }
    std::int64_t best=std::numeric_limits<std::int64_t>::max();unsigned depth=0;
    // A useful double must leave some positive unit doubled; otherwise skip it.
    for(unsigned d=0;d<std::max(1u,unsigned(std::bit_width(mx)));++d){
        std::int64_t c=d;const unsigned mask=(1u<<d)-1;
        bool ok=true;
        for(std::size_t i=0;i<p.size();++i){
            const unsigned x=unsigned(q[i])>>d;
            if(x<unsigned(p[i])){ok=false;break;}
            c+=x-unsigned(p[i]);c+=std::popcount(unsigned(q[i])&mask);
        }
        if(ok && c<best){best=c;depth=d;}
    }
    DoubleIncrementSchedule out{best,std::vector<std::vector<std::uint32_t>>(depth+1,std::vector<std::uint32_t>(p.size()))};
    for(std::size_t i=0;i<p.size();++i){
        out.counts[0][i]=(unsigned(q[i])>>depth)-unsigned(p[i]);
        for(unsigned s=1;s<=depth;++s)out.counts[s][i]=(unsigned(q[i])>>(depth-s))&1u;
    }
    return out;
}
}  // namespace eez::daily
