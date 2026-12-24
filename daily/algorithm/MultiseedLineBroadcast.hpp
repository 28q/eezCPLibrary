#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiseedLineBroadcast.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MultiseedLineBroadcast.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LineBroadcastRoot{std::size_t index,left_cells,right_cells;bool left_first;};
struct LineBroadcastAnswer{std::size_t rounds;std::vector<LineBroadcastRoot> seeds;};
// In one round, each previously active site may activate at most one neighbor.
// No initial seeds can be removed; holes in the target cannot be traversed.
inline std::optional<LineBroadcastAnswer> multiseed_line_broadcast(
        std::span<const int> p,std::span<const int> q){
    const auto n=p.size();if(n!=q.size())return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max())/2)throw std::length_error("sequence too long");
    struct Component{std::size_t l,r;std::vector<std::size_t> seeds;};
    std::vector<Component> comps;
    for(std::size_t i=0;i<n;++i){
        if((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||p[i]>q[i])return std::nullopt;
        if(!q[i])continue;
        if(!i || !q[i-1])comps.push_back({i,i+1,{}});
        comps.back().r=i+1;if(p[i])comps.back().seeds.push_back(i);
    }
    for(const auto& c:comps)if(c.seeds.empty())return std::nullopt;
    auto feasible=[&](std::size_t T,std::vector<LineBroadcastRoot>* output){
        const auto short_arm=T?T-1:0;
        auto left=[&](int side){return side==0?T:short_arm;};
        auto right=[&](int side){return side==1?T:short_arm;};
        for(const auto& c:comps){
            const auto& s=c.seeds;const auto z=s.size();
            std::vector<std::array<int,2>> par;
            if(output)par.resize(z);
            std::array<bool,2> can{left(0)>=s[0]-c.l,left(1)>=s[0]-c.l};
            for(std::size_t j=1;j<z;++j){
                std::array<bool,2> next{};
                for(int side:{0,1})for(int old:{0,1}){
                    if(can[old] && right(old)+left(side)>=s[j]-s[j-1]-1){
                        next[side]=true;if(output)par[j][side]=old;break;
                    }
                }
                can=next;
            }
            int last=-1;for(int a:{0,1})if(can[a] && right(a)>=c.r-1-s.back())last=a;
            if(last<0)return false;
            if(!output)continue;
            std::vector<int> side(z);side.back()=last;
            for(std::size_t j=z-1;j>0;--j)side[j-1]=par[j][side[j]];
            const auto k=output->size();
            for(std::size_t j=0;j<z;++j)output->push_back({s[j],0,0,side[j]==0});
            (*output)[k].left_cells=s[0]-c.l;(*output)[k+z-1].right_cells=c.r-1-s.back();
            for(std::size_t j=1;j<z;++j){
                const auto gap=s[j]-s[j-1]-1,a=std::min(gap,right(side[j-1]));
                (*output)[k+j-1].right_cells=a;(*output)[k+j].left_cells=gap-a;
            }
        }
        return true;
    };
    std::size_t lo=0,hi=n;
    while(lo<hi){const auto m=lo+(hi-lo)/2;if(feasible(m,nullptr))hi=m;else lo=m+1;}
    LineBroadcastAnswer a{lo,{}};(void)feasible(lo,&a.seeds);return a;
}
}  // namespace eez::daily
