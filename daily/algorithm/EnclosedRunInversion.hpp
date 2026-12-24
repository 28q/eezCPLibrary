#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnclosedRunInversion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EnclosedRunInversion.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
// Complement an entire maximal binary run only if it has neighbors on both sides.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> enclosed_run_inversion(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(q.size()!=n)return std::nullopt;
    for(std::size_t i=0;i<n;++i)if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1))return std::nullopt;
    if(n && (p.front()!=q.front() || p.back()!=q.back()))return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t open=n;
    for(std::size_t i=1;i<n;++i){
        const bool a=p[i]!=p[i-1], b=q[i]!=q[i-1];
        if(b){if(!a || open!=n)return std::nullopt;}
        else if(a){
            if(open==n)open=i;
            else{out.emplace_back(open,i);open=n;}
        }
    }
    return open==n?std::optional{out}:std::nullopt;
}
}  // namespace eez::daily
