#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AbsorbingMarkovChain.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AbsorbingMarkovChain.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MarkovTransition { std::size_t to; long double weight; };
struct MarkovHittingResult {
    long double probability;
    bool almost_sure;
    std::optional<long double> conditional_steps;
};

// Stop immediately on any target. Empty/all-zero rows outside targets are traps.
inline std::vector<MarkovHittingResult> absorbing_markov_chain(
    const std::vector<std::vector<MarkovTransition>>& edges,std::span<const std::size_t> targets,
    long double pivot_tolerance=64*std::numeric_limits<long double>::epsilon()) {
    using I=std::size_t;
    using R=long double;
    if(!(pivot_tolerance>=0 && pivot_tolerance<1))
        throw std::invalid_argument("invalid Markov pivot tolerance");
    const auto n=edges.size();
    std::vector<bool> target(n),reach(n),bad(n);
    std::vector<std::vector<I>> rev(n);
    std::vector<I> queue;
    for(const auto x:targets) {
        if(x>=n) throw std::invalid_argument("invalid Markov target");
        if(!target[x]) { target[x]=true;reach[x]=true;queue.push_back(x); }
    }
    for(I i=0;i<n;++i) for(const auto [j,w]:edges[i]) {
        if(j>=n || !(w>=0) || !std::isfinite(w)) throw std::invalid_argument("invalid Markov transition");
        if(!target[i] && w>0 && i!=j) rev[j].push_back(i);
    }
    const auto propagate=[&](std::vector<bool>& mark) {
        for(I i=0;i<queue.size();++i)
            for(auto p:rev[queue[i]]) if(!mark[p]) { mark[p]=true;queue.push_back(p); }
    };
    propagate(reach);
    queue.clear();
    std::vector<I> active,id(n,n);
    for(I i=0;i<n;++i) {
        if(!reach[i]) { bad[i]=true;queue.push_back(i); }
        else if(!target[i]) { id[i]=active.size();active.push_back(i); }
    }
    propagate(bad);
    const auto m=active.size();
    std::vector<std::vector<R>> a(m,std::vector<R>(m,0));
    std::vector<R> rhs(m,0),wait(m,1);
    for(I i=0;i<m;++i) {
        const auto v=active[i];
        R scale=0,total=0;
        for(const auto [j,w]:edges[v]) if(j!=v) scale=std::max(scale,w);
        for(const auto [j,w]:edges[v]) if(j!=v) total+=w/scale;
        a[i][i]=1;
        for(const auto [j,w]:edges[v]) {
            const auto q=(w/scale)/total;
            if(!std::isfinite(q) || (w>0 && q==0)) throw std::overflow_error("Markov probability scale");
            if(j==v) wait[i]+=q;
            else if(target[j]) rhs[i]+=q;
            else if(id[j]!=n) a[i][id[j]]-=q;
        }
        if(!std::isfinite(wait[i])) throw std::overflow_error("Markov waiting time overflows");
    }

    std::vector<I> swaps(m);
    for(I k=0;k<m;++k) {
        auto p=k;
        for(I i=k+1;i<m;++i) if(std::abs(a[i][k])>std::abs(a[p][k])) p=i;
        if(!(std::abs(a[p][k])>pivot_tolerance)) throw std::domain_error("ill-conditioned Markov equations");
        a[k].swap(a[p]);
        swaps[k]=p;
        for(I i=k+1;i<m;++i) {
            const auto t=a[i][k]/a[k][k];
            a[i][k]=t;
            for(I j=k+1;j<m;++j) a[i][j]-=t*a[k][j];
        }
    }
    const auto solve=[&](std::vector<R> b) {
        for(I k=0;k<m;++k) std::swap(b[k],b[swaps[k]]);
        for(I i=0;i<m;++i) for(I j=0;j<i;++j) b[i]-=a[i][j]*b[j];
        for(auto i=m;i-- >0;) {
            for(auto j=i+1;j<m;++j) b[i]-=a[i][j]*b[j];
            b[i]/=a[i][i];
            if(!std::isfinite(b[i])) throw std::overflow_error("Markov solution overflows");
        }
        return b;
    };
    auto p=solve(std::move(rhs));
    for(I i=0;i<m;++i) {
        if(!bad[active[i]]) p[i]=1;
        else {
            if(!(p[i]>0)) throw std::domain_error("Markov probability lost to rounding");
            p[i]=std::min(R{1},p[i]);
        }
        wait[i]*=p[i];
    }
    const auto h=solve(std::move(wait));
    std::vector<MarkovHittingResult> out(n,{0,false,std::nullopt});
    for(I i=0;i<n;++i) if(target[i]) out[i]={1,true,0};
    for(I i=0;i<m;++i) {
        const auto conditional=h[i]/p[i];
        if(!std::isfinite(conditional) || conditional<1-pivot_tolerance)
            throw std::domain_error("unreliable Markov conditional time");
        out[active[i]]={p[i],!bad[active[i]],std::max(R{1},conditional)};
    }
    return out;
}
}  // namespace eez::daily
