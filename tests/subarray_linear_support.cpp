#include "../fast/geometry/SubarrayLinearSupport.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using S=eez::fast::SubarrayLinearSupport;
using P=S::Point;
using W=S::Wide;
using I=std::int64_t;

static std::size_t checked=0;
static void check(const std::vector<P>& p,const S& a,const S& b,
                  std::size_t l,std::size_t r,P d){
    std::optional<S::Witness> lo,hi;
    for(std::size_t i=l;i<r;i++){
        const W w=W(p[i].x)*d.x+W(p[i].y)*d.y;
        if(!lo||w<lo->value)lo=S::Witness{w,i,p[i]};
        if(!hi||w>hi->value)hi=S::Witness{w,i,p[i]};
    }
    assert(a.maximum(l,r,d)==hi&&b.maximum(l,r,d)==hi);
    assert(a.minimum(l,r,d)==lo&&b.minimum(l,r,d)==lo);
    const auto x=a.width(l,r,d),y=b.width(l,r,d);
    assert(bool(x)==bool(lo)&&bool(y)==bool(lo));
    if(x)assert(x->low==lo&&x->high==hi&&y->low==lo&&y->high==hi&&x->value()==hi->value-lo->value);
    ++checked;
}

int main(){
    const std::vector<P> alphabet{{-1,-1},{-1,0},{-1,1},{0,0},{1,-1},{1,0},{1,1}};
    for(int mask=0;mask<2401;mask++){
        int z=mask;
        std::vector<P> p(4);
        for(auto& q:p){q=alphabet[z%7];z/=7;}
        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);
        for(int l=0;l<=4;l++)for(int r=l;r<=4;r++)
            for(int x=-2;x<=2;x++)for(int y=-2;y<=2;y++)check(p,a,b,l,r,{x,y});
    }
    std::mt19937_64 rng(10537477);
    constexpr I C=S::coordinate_limit, L=std::numeric_limits<I>::min(), R=std::numeric_limits<I>::max();
    for(int tc=0;tc<2300;tc++){
        std::vector<P> p(rng()%156);
        auto coord=[&]()->I{return tc%6==0?I(rng()%65)-32:tc%6==1?I(rng()%7)-3:
                                     tc%6==2?(I(rng()%3)-1)*C:I(rng()%2000000)-1000000;};
        for(auto& q:p)q={coord(),tc%6==0?2*q.x:coord()};
        if(tc%6==0)for(auto& q:p)q.y=2*q.x;
        S a(p,S::Catalogs::cascaded,tc%2?0:12),b(p,S::Catalogs::binary_search,0);
        for(int j=0;j<49;j++){
            std::size_t l=rng()%(p.size()+1),r=rng()%(p.size()+1);
            if(l>r)std::swap(l,r);
            P d=j%8==0?P{R,L}:j%8==1?P{L,L}:j%8==2?P{L,0}:P{I(rng()%51)-25,I(rng()%51)-25};
            if(j%8==3&&p.size()>3){
                auto u=p[rng()%p.size()],v=p[rng()%p.size()];
                d={-u.y+v.y,u.x-v.x};
            }
            check(p,a,b,l,r,d);
        }
    }
    {
        std::vector<P> p{{C,C},{-C,-C},{-C,C},{C,-C},{-C,-C}};
        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);
        for(auto d:{P{L,L},P{L,R},P{R,L},P{R,R},P{L,0},P{0,L},P{0,0},P{L+1,L},P{L,L+1},P{R-1,R},P{R,R-1}})check(p,a,b,0,p.size(),d);
        bool range=false,coord=false;
        try{a.maximum(2,1,{0,0});}catch(const std::out_of_range&){range=true;}
        try{S bad(std::vector<P>{{std::numeric_limits<I>::min(),0}});}
        catch(const std::invalid_argument&){coord=true;}
        assert(range&&coord);
    }
    {
        // Non-collinear query and exact edge normal can share the same angular bucket.
        std::vector<P> p;
        for(int i=0;i<97;i++)p.push_back({i%9,9-(i%9)});
        p[11]={4,4}; p[16]={-9,-2}; p[73]={1,0};
        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);
        for(std::size_t k=0;k<24;k++)
            for(auto d:{P{R,R},P{R-1,R},P{R,R-1},P{L,L},P{L+1,L},P{L,L+1}})
                check(p,a,b,k,p.size()-k,d);
    }
    std::cout<<checked<<" exact maximum/minimum/width queries with stable witnesses\n";
}
