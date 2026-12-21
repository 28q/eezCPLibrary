#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PermutationKthRoot.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Returns any q satisfying q^k=p, where p uses zero-based images.
inline std::optional<std::vector<std::size_t>> permutation_kth_root(
    std::span<const std::size_t> p,std::uint64_t k) {
    using I=std::size_t;
    using U=std::uint64_t;
    static_assert(std::numeric_limits<I>::digits<=64);
    if(p.size()==std::numeric_limits<I>::max()) throw std::length_error("permutation too large");
    const auto n=p.size();
    std::vector<bool> seen(n,false);
    for(const auto i:p) {
        if(i>=n || seen[i]) throw std::invalid_argument("invalid permutation image");
        seen[i]=true;
    }
    if(!k) {
        for(I i=0;i<n;++i) if(p[i]!=i) return std::nullopt;
        return std::vector<I>(p.begin(),p.end());
    }
    if(k==1) return std::vector<I>(p.begin(),p.end());
    seen.assign(n,false);
    std::vector<std::vector<I>> heads(n+1);
    for(I i=0;i<n;++i) if(!seen[i]) {
        I v=i,len=0;
        do { seen[v]=true;++len;v=p[v]; } while(v!=i);
        heads[len].push_back(i);
    }
    std::vector<I> q(n),cycle;
    for(I len=1;len<=n;++len) {
        const auto& group=heads[len];
        if(group.empty()) continue;
        U core=k;
        for(auto g=std::gcd(core,U(len));g>1;g=std::gcd(core,U(len))) core/=g;
        const auto need=k/core;
        if(need>group.size() || group.size()%need) return std::nullopt;
        const auto width=static_cast<I>(need),step=static_cast<I>(core%len);
        cycle.resize(width*len);
        for(I i=0;i<group.size();i+=width) {
            for(I j=0;j<width;++j) {
                I row=0,v=group[i+j];
                for(I t=0;t<len;++t) {
                    cycle[row*width+j]=v;
                    v=p[v];
                    row=row>=len-step?row-(len-step):row+step;
                }
            }
            for(I j=0;j+1<cycle.size();++j) q[cycle[j]]=cycle[j+1];
            q[cycle.back()]=cycle[0];
        }
    }
    return q;
}
}  // namespace eez::daily
