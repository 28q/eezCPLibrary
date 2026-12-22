#include "../fast/geometry/OrthogonalRectanglePartition.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
using S=eez::fast::OrthogonalRectanglePartition;
using I=S::I64;using P=S::Point;using Poly=std::vector<P>;
static Poly boundary(int mask,int w,int h) {
    std::map<P,P> next;
    auto cell=[&](int x,int y){return x>=0 && x<w && y>=0 && y<h && ((mask>>(x+w*y))&1);};
    for(int y=0;y<h;++y)for(int x=0;x<w;++x)if(cell(x,y)){
        if(!cell(x,y-1) && !next.emplace(P{x,y},P{x+1,y}).second)return {};
        if(!cell(x+1,y) && !next.emplace(P{x+1,y},P{x+1,y+1}).second)return {};
        if(!cell(x,y+1) && !next.emplace(P{x+1,y+1},P{x,y+1}).second)return {};
        if(!cell(x-1,y) && !next.emplace(P{x,y+1},P{x,y}).second)return {};
    }
    if(next.empty())return {};
    const P first=next.begin()->first;P here=first;std::size_t n=next.size();Poly out;
    do{
        auto i=next.find(here);if(i==next.end())return {};
        out.push_back(here);here=i->second;next.erase(i);
    }while(!(here==first));
    return out.size()==n?out:Poly{};
}
static int covered(const std::vector<S::Rectangle>& result,const std::vector<I>& xs,
                     const std::vector<I>& ys,int w,int h){
    auto find=[](const std::vector<I>& axis,I v){
        auto it=std::lower_bound(axis.begin(),axis.end(),v);
        assert(it!=axis.end() && *it==v);
        return int(it-axis.begin());
    };
    int mask=0;
    for(auto rec:result){
        int l=find(xs,rec.l),r=find(xs,rec.r),b=find(ys,rec.b),t=find(ys,rec.t);
        assert(0<=l && l<r && r<=w && 0<=b && b<t && t<=h);
        for(int y=b;y<t;++y)for(int x=l;x<r;++x){
            const int k=1<<(x+w*y);assert(!(mask&k));mask|=k;
        }
    }
    return mask;
}
int main(){
    constexpr int w=4,h=4,A=w*h;
    std::array<std::vector<int>,A> containing;
    for(int l=0;l<w;++l)for(int r=l+1;r<=w;++r)
    for(int b=0;b<h;++b)for(int t=b+1;t<=h;++t){
        int mask=0;
        for(int y=b;y<t;++y)for(int x=l;x<r;++x)mask|=1<<(x+w*y);
        for(int i=0;i<A;++i)if(mask>>i&1)containing[i].push_back(mask);
    }
    std::vector<int> optimum(1<<A);int checked=0;
    for(int m=1;m<(1<<A);++m){
        int i=std::countr_zero(unsigned(m)),want=A;
        for(int part:containing[i])if((part&m)==part)want=std::min(want,1+optimum[m^part]);
        optimum[m]=want;
        Poly p=boundary(m,w,h);if(p.empty())continue;
        if(m%2)std::reverse(p.begin(),p.end());
        if(m%3==0)std::rotate(p.begin(),p.begin()+m%p.size(),p.end());
        std::vector<I> x{0,1,2,3,4},y=x;
        if(m%11==0){
            x={INT64_MIN,-1000,-3,12,INT64_MAX};y={INT64_MIN,-12,3,1000,INT64_MAX};
            for(auto& u:p){u.x=x[u.x];u.y=y[u.y];}
        }
        S::Options opt;
        if(m%7==0){opt.max_direct_ray_pairs=0;opt.matching.max_explicit_edges=0;}
        auto rects=S::solve(p,opt);
        assert(int(rects.size())==want && covered(rects,x,y,w,h)==m);++checked;
    }
    assert(checked==9349);
    const I lo=INT64_MIN,hi=INT64_MAX;
    auto r=S::solve(Poly{ {lo,lo},{0,lo},{hi,lo},{hi,hi},{lo,hi},{lo,0} });
    assert(r==std::vector<S::Rectangle>({ {lo,lo,hi,hi} }));
    for(const Poly& p:std::vector<Poly>{
        {},
        {{0,0},{5,0},{5,5},{0,5},{0,0}}, // explicit repeated closing point
        {{0,0},{1,0},{3,0},{2,0},{2,3},{0,3}}, // backtracking on a side
        {{0,0},{5,0},{5,4},{2,4},{2,-2},{7,-2},{7,6},{0,6}}, // transversal self-intersection
        {{0,0},{2,0},{2,2},{0,2},{0,0},{-2,0},{-2,-2},{0,-2}}, // self-touch
        {{0,0},{3,0},{2,2},{0,2}}
    }){
        bool bad=false;try{(void)S::solve(p);}catch(const std::invalid_argument&){bad=true;}
        assert(bad);
    }
    std::cout<<checked<<" exact optimal grid partitions and covers, full i64 remaps and invalid topology controls passed\n";
}
