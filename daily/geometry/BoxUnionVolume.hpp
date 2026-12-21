#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoxUnionVolume.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

struct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};

inline std::uint64_t box_union_volume(std::span<const AxisAlignedBox3> boxes){
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Event{I x;bool enter;std::size_t box;};
    std::vector<I> z;
    std::vector<Event> ex,ey;
    for(std::size_t i=0;i<boxes.size();++i){
        auto b=boxes[i];
        if(b.xl>b.xr||b.yl>b.yr||b.zl>b.zr)throw std::invalid_argument("reversed box bounds");
        if(b.xl==b.xr||b.yl==b.yr||b.zl==b.zr)continue;
        ex.push_back({b.xl,true,i});ex.push_back({b.xr,false,i});
        ey.push_back({b.yl,true,i});ey.push_back({b.yr,false,i});
        z.push_back(b.zl);z.push_back(b.zr);
    }
    if(ex.empty())return 0;
    const auto order=[](Event a,Event b){return std::tie(a.x,a.enter,a.box)<std::tie(b.x,b.enter,b.box);};
    std::sort(ex.begin(),ex.end(),order);std::sort(ey.begin(),ey.end(),order);
    std::sort(z.begin(),z.end());z.erase(std::unique(z.begin(),z.end()),z.end());
    const auto n=z.size()-1;
    if(n>std::vector<U>{}.max_size()/4)throw std::length_error("box coordinates too large");
    struct Run{std::size_t l,r;};
    std::vector<Run> zs(boxes.size());
    for(std::size_t i=0;i<boxes.size();++i){
        zs[i]={static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zl)-z.begin()),
               static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zr)-z.begin())};
    }
    std::vector<std::size_t> covers(4*n);
    std::vector<U> width(4*n);
    const auto mark=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,
                        std::size_t ql,std::size_t qr,bool enter)->void{
        if(qr<=l||r<=ql)return;
        if(ql<=l&&r<=qr){if(enter)++covers[v];else --covers[v];}
        else{
            auto m=l+(r-l)/2;
            self(self,2*v,l,m,ql,qr,enter);self(self,2*v+1,m,r,ql,qr,enter);
        }
        if(covers[v])width[v]=U(z[r])-U(z[l]);
        else width[v]=r-l==1?0:width[2*v]+width[2*v+1];
    };
    const auto add_product=[](U& sum,U a,U b){
        if(a&&b>(std::numeric_limits<U>::max()-sum)/a)
            throw std::overflow_error("box union volume");
        sum+=a*b;
    };
    std::vector<bool> active(boxes.size());
    const auto section=[&]{
        std::fill(covers.begin(),covers.end(),0);
        std::fill(width.begin(),width.end(),0);
        U area=0;
        I prev=ey.front().x;
        for(auto e:ey)if(active[e.box]){
            add_product(area,width[1],U(e.x)-U(prev));
            auto [l,r]=zs[e.box];
            mark(mark,1,0,n,l,r,e.enter);
            prev=e.x;
        }
        return area;
    };
    U volume=0;
    for(std::size_t i=0;i<ex.size();){
        auto x=ex[i].x;
        do{auto e=ex[i++];active[e.box]=e.enter;}while(i<ex.size()&&ex[i].x==x);
        if(i<ex.size())add_product(volume,section(),U(ex[i].x)-U(x));
    }
    return volume;
}

} // namespace eez::daily
