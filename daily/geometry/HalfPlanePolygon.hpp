#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/HalfPlanePolygon.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/HalfPlanePolygon.hpp.html
#include <algorithm>
#include <cstdint>
#include <deque>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct HalfPlaneBound {std::int64_t a,b,c;}; // ax+by <= c
struct HalfPlaneBox {std::int64_t xl,xr,yl,yr;};
struct HalfPlaneVertex {
    std::int64_t x,y,denominator;
    friend bool operator==(const HalfPlaneVertex&,const HalfPlaneVertex&)=default;
};

// Exact intersection of closed half-planes clipped to a box. Lower dimensions return empty.
inline std::vector<HalfPlaneVertex> half_plane_polygon(
    HalfPlaneBox box,std::span<const HalfPlaneBound> inequalities){
    using I=std::int64_t;
    const auto valid=[](I x){return -1'000'000<=x&&x<=1'000'000;};
    if(!valid(box.xl)||!valid(box.xr)||!valid(box.yl)||!valid(box.yr)||
       box.xl>=box.xr||box.yl>=box.yr)throw std::invalid_argument("invalid half-plane box");
    std::vector<HalfPlaneBound> h{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}};
    for(auto v:inequalities){
        if(!valid(v.a)||!valid(v.b)||!valid(v.c)||(!v.a&&!v.b))
            throw std::invalid_argument("invalid half-plane");
        h.push_back(v);
    }
    const auto half=[](HalfPlaneBound v){return v.b<0||(!v.b&&v.a<0);};
    const auto det=[](HalfPlaneBound x,HalfPlaneBound y){return x.a*y.b-x.b*y.a;};
    std::sort(h.begin(),h.end(),[&](auto x,auto y){
        if(half(x)!=half(y))return half(x)<half(y);
        auto d=det(x,y);
        if(d)return d>0;
        return x.c*std::gcd(y.a,y.b)<y.c*std::gcd(x.a,x.b);
    });
    const auto intersection=[&](HalfPlaneBound x,HalfPlaneBound y){
        auto d=det(x,y),a=x.c*y.b-x.b*y.c,b=x.a*y.c-x.c*y.a;
        if(d<0){d=-d;a=-a;b=-b;}
        return HalfPlaneVertex{a,b,d};
    };
    const auto outside=[&](HalfPlaneBound a,HalfPlaneBound b,HalfPlaneBound c){
        auto p=intersection(a,b);
        return c.a*p.x+c.b*p.y>c.c*p.denominator;
    };
    std::deque<HalfPlaneBound> q;
    bool have_prev=false;
    HalfPlaneBound prev{};
    for(auto a:h){
        if(have_prev&&half(prev)==half(a)&&det(prev,a)==0)continue;
        prev=a;have_prev=true;
        while(q.size()>1&&outside(q[q.size()-2],q.back(),a))q.pop_back();
        while(q.size()>1&&outside(q[0],q[1],a))q.pop_front();
        if(!q.empty()&&det(q.back(),a)==0)return {};
        q.push_back(a);
    }
    while(q.size()>2&&outside(q[q.size()-2],q.back(),q.front()))q.pop_back();
    while(q.size()>2&&outside(q[0],q[1],q.back()))q.pop_front();
    if(q.size()<3||det(q.back(),q.front())==0)return {};
    std::vector<HalfPlaneVertex> p;
    for(std::size_t i=0;i<q.size();++i){
        auto a=intersection(q[i],q[(i+1)%q.size()]);
        auto g=std::gcd(std::gcd(a.x,a.y),a.denominator);
        a.x/=g;a.y/=g;a.denominator/=g;
        if(p.empty()||p.back()!=a)p.push_back(a);
    }
    if(p.size()>1&&p.front()==p.back())p.pop_back();
    if(p.size()<3)return {};
    return p;
}

} // namespace eez::daily
