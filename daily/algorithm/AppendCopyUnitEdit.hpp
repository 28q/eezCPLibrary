#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppendCopyUnitEdit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AppendCopyUnitEdit.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
struct AppendCopyEditAnswer{std::int64_t moves;std::size_t source;int value_when_copied;};
// One appended copy is compulsory; all other moves +/-1 at one position.
inline std::optional<AppendCopyEditAnswer> append_copy_unit_edit(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(!n || q.empty() || q.size()-1!=n)return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    auto dist=[](int a,int b){return a>b?std::int64_t(a)-b:std::int64_t(b)-a;};
    std::int64_t sum=1,extra=std::numeric_limits<std::int64_t>::max();std::size_t id=0;int value=0;
    for(std::size_t i=0;i<n;++i){
        sum+=dist(p[i],q[i]);
        const auto x=std::clamp(q.back(),std::min(p[i],q[i]),std::max(p[i],q[i]));
        if(auto c=dist(x,q.back());c<extra){extra=c;id=i;value=x;}
    }
    // n<=INT_MAX; even 1+(n+1)*UINT32_MAX fits int64_t for 32-bit int.
    return AppendCopyEditAnswer{sum+extra,id,value};
}
}  // namespace eez::daily
