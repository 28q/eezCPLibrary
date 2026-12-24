#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/TandemPrefixDeletionPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/string/TandemPrefixDeletionPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>
#include "ZAlgorithm.hpp"

namespace eez::daily {

struct TandemPrefixPlan { std::vector<std::size_t> shortest, longest; };
// Erase the first copy of any nonempty XX prefix. Cannot erase the last byte.
inline std::optional<TandemPrefixPlan> tandem_prefix_deletion_plan(
        std::string_view p, std::string_view q, std::size_t max_length=8192) {
    if (!p.ends_with(q) || (q.empty() && !p.empty())) return std::nullopt;
    if (p==q) return TandemPrefixPlan{};
    if (p.size()>max_length) throw std::length_error("tandem prefix length limit");
    const auto end=p.size()-q.size(), inf=p.size();
    std::vector<std::size_t> lo(end+1,inf), hi(end+1), a(end+1), b(end+1);
    lo[end]=0;
    for(auto i=end;i--;) {
        const auto s=p.substr(i);
        const auto z=z_algorithm(s);
        for(std::size_t d=1;d<=std::min(end-i,s.size()/2);++d) {
            if(z[d]<d || lo[i+d]==inf) continue;
            if(1+lo[i+d]<lo[i]) { lo[i]=1+lo[i+d]; a[i]=d; }
            if(1+hi[i+d]>hi[i]) { hi[i]=1+hi[i+d]; b[i]=d; }
        }
    }
    if(lo[0]==inf) return std::nullopt;
    TandemPrefixPlan out;
    for(std::size_t i=0;i<end;i+=a[i]) out.shortest.push_back(a[i]);
    for(std::size_t i=0;i<end;i+=b[i]) out.longest.push_back(b[i]);
    return out;
}
} // namespace eez::daily
