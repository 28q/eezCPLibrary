#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoxUnionSurfaceArea.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionSurfaceArea.hpp.html
#include "BoxUnionVolume.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

inline std::uint64_t box_union_surface_area(std::span<const AxisAlignedBox3> input) {
    using I=std::int64_t;
    using U=std::uint64_t;
    using Z=std::size_t;
    struct Box { std::array<I,3> lo,hi; };
    std::vector<Box> boxes;
    for (auto [xl,xr,yl,yr,zl,zr]:input) {
        if (xl>xr || yl>yr || zl>zr) throw std::invalid_argument("inverted surface box bounds");
        if (xl<xr && yl<yr && zl<zr) boxes.push_back({{xl,yl,zl},{xr,yr,zr}});
    }
    if (boxes.empty()) return 0;
    const auto n=boxes.size();
    auto sort_unique=[](auto& v) {
        std::sort(v.begin(),v.end());
        v.erase(std::unique(v.begin(),v.end()),v.end());
    };
    struct Event { I y; Z box; bool enter; };
    struct Node { std::array<Z,2> cover{}; std::array<U,2> len{}; U both=0; };
    U answer=0;
    for (Z x=0;x<3;++x) {
        const auto y=(x+1)%3,z=(x+2)%3;
        std::vector<I> planes,zs;
        std::vector<Event> edges;
        for (Z i=0;i<n;++i) {
            const auto b=boxes[i];
            planes.push_back(b.lo[x]); planes.push_back(b.hi[x]);
            zs.push_back(b.lo[z]); zs.push_back(b.hi[z]);
            edges.push_back({b.lo[y],i,true}); edges.push_back({b.hi[y],i,false});
        }
        sort_unique(planes); sort_unique(zs);
        std::sort(edges.begin(),edges.end(),[](Event a,Event b){return a.y<b.y;});
        std::vector<std::array<Z,2>> ends(n);
        for (Z i=0;i<n;++i)
            ends[i]={Z(std::lower_bound(zs.begin(),zs.end(),boxes[i].lo[z])-zs.begin()),
                     Z(std::lower_bound(zs.begin(),zs.end(),boxes[i].hi[z])-zs.begin())};
        std::vector<Node> tree;
        const auto intervals=zs.size()-1;
        if (intervals>tree.max_size()/4) throw std::length_error("surface coverage tree too large");
        tree.resize(4*intervals);
        std::vector<unsigned char> flags(n);
        auto update=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,unsigned mask,bool enter)->void {
            if (r<=a || b<=l) return;
            auto& q=tree[v];
            const bool leaf=r-l==1;
            if (a<=l && r<=b) {
                for (unsigned k=0;k<2;++k) if ((mask>>k)&1U) {
                    if (enter) ++q.cover[k]; else --q.cover[k];
                }
            } else {
                const auto m=l+(r-l)/2;
                self(self,2*v,l,m,a,b,mask,enter);
                self(self,2*v+1,m,r,a,b,mask,enter);
            }
            const auto width=U(zs[r])-U(zs[l]);
            for (unsigned k=0;k<2;++k)
                q.len[k]=q.cover[k]?width:leaf?0:tree[2*v].len[k]+tree[2*v+1].len[k];
            if (q.cover[0]) q.both=q.len[1];
            else if (q.cover[1]) q.both=q.len[0];
            else q.both=leaf?0:tree[2*v].both+tree[2*v+1].both;
        };
        for (const auto p:planes) {
            for (Z i=0;i<n;++i) {
                const auto b=boxes[i];
                flags[i]=unsigned(b.lo[x]<p && p<=b.hi[x])+2*unsigned(b.lo[x]<=p && p<b.hi[x]);
            }
            // Every event inserted in this pass is removed, so the tree starts and ends empty.
            I prev=edges.front().y;
            for (const auto e:edges) if (auto mask=flags[e.box]) {
                const auto& q=tree[1];
                const U diff=(q.len[0]-q.both)+(q.len[1]-q.both);
                const U height=U(e.y)-U(prev);
                if (diff && height>(std::numeric_limits<U>::max()-answer)/diff)
                    throw std::overflow_error("box union surface area exceeds uint64");
                answer+=height*diff;
                const auto [a,b]=ends[e.box];
                update(update,1,0,intervals,a,b,mask,e.enter);
                prev=e.y;
            }
        }
    }
    return answer;
}

} // namespace eez::daily
