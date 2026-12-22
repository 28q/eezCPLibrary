#include "../fast/data-structure/RectangleTopKIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using S=eez::fast::RectangleTopKIndex;
using P=S::Point;
using B=S::Box;
using I=S::I;
using Hit=S::Hit;

static std::size_t checked=0,outputs=0;
static void check(const std::vector<P>& p,const S& index,B q,std::size_t k,std::size_t stop,bool asc){
    std::vector<Hit> expect;
    for(std::size_t i=0;i<p.size();++i){
        const auto x=p[i];
        if(q.xl<=x.x&&x.x<=q.xr&&q.yl<=x.y&&x.y<=q.yr)expect.push_back({int(i),x});
    }
    std::sort(expect.begin(),expect.end(),[&](const auto& a,const auto& b){
        if(a.point.weight==b.point.weight)return a.index<b.index;
        return asc?a.point.weight<b.point.weight:a.point.weight>b.point.weight;
    });
    assert(index.count(q)==expect.size());
    assert(index.best(q)==(expect.empty()?std::nullopt:std::optional{expect.front()}));
    if(expect.size()>k)expect.resize(k);
    assert(index.top_k(q,k)==expect);
    outputs+=expect.size();
    std::vector<Hit> early;
    const auto emitted=index.top_each(q,k,[&](Hit z){
        early.push_back(z);
        return early.size()<stop;
    });
    if(expect.size()>stop)expect.resize(stop);
    assert(early==expect&&emitted==expect.size());
    ++checked;
}

int main(){
    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();
    for(auto pref:{S::Preference::largest,S::Preference::smallest}){
        const bool asc=pref==S::Preference::smallest;
        check({},S({},pref),{L,R,L,R},0,1,asc);
        std::vector<P> p{{L,L,R},{R,R,L},{L,L,R},{L,R,L},{R,L,R},{0,0,0},{0,0,0}};
        const S initial(p,pref);
        for(I a:{L,I(0),R})for(I b:{L,I(0),R})
            for(I c:{L,I(0),R})for(I d:{L,I(0),R})if(a<=b&&c<=d)
                check(p,initial,{a,b,c,d},R,1,asc);
    }

    std::mt19937_64 gen(394548298);
    for(int z=0;z<1700;z++){
        const int n=int(gen()%215);
        std::vector<P> p;
        for(int i=0;i<n;i++){
            const I x=z%17==0?gen()%2?L:R:I(gen()%801)-400;
            const I y=z%13==0?gen()%2?L:R:z%7==0?0:z%5==0?I(gen()%3)-1:I(gen()%801)-400;
            const I w=z%3==0?I(gen()%5)-2:z%9==4?gen()%2?L:R:I(gen()%2000001)-1000000;
            p.push_back({x,y,w});
        }
        for(auto pref:{S::Preference::largest,S::Preference::smallest}){
            const bool asc=pref==S::Preference::smallest;
            const S index(p,pref);
            for(int j=0;j<35;j++){
                I a=I(gen()%901)-450,b=I(gen()%901)-450,c=I(gen()%901)-450,d=I(gen()%901)-450;
                if(a>b)std::swap(a,b);
                if(c>d)std::swap(c,d);
                if(j%7==0){a=L;d=R;}
                if(j%11==0){b=R;c=L;}
                if(j%13==0)c=d;
                const auto k=j%9==0?std::size_t(R):j%5==0?0:gen()%51;
                check(p,index,{a,b,c,d},k,1+gen()%9,asc);
            }
        }
    }
    {
        constexpr int n=60000;
        std::vector<P> p;
        p.reserve(n);
        for(int i=0;i<n;++i)p.push_back({i%1777,i%1999,-(i%147)});
        const S index(p);
        check(p,index,{0,1776,0,1998},40000,1,false);
        check(p,index,{L,R,511,1998},R,20,false);
        check(p,index,{168,1234,155,925},1000,13,false);
        bool bad=false;
        try {index.count({1,0,L,R});} catch(const std::invalid_argument&){bad=true;}
        assert(bad);
        std::size_t calls=0;
        assert(index.top_each({L,R,L,R},0,[&](auto){++calls;return true;})==0&&calls==0);
    }
    std::cout<<checked<<" independent boxes and "<<outputs<<" ordered payload/ID checks\n";
}
