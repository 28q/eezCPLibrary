#include "../fast/geometry/EuclideanColorSeparation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>
using S=eez::fast::EuclideanColorSeparation;
using P=S::Point;
using C=S::Color;
using Pair=S::Pair;

template<class Eligible>
static std::optional<Pair> brute(const std::vector<P>& p,Eligible choose){
    std::optional<Pair> best;
    for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j)if(choose(i,j)){
        const std::int64_t x=std::int64_t(p[i].x)-p[j].x,y=std::int64_t(p[i].y)-p[j].y;
        Pair q{x*x+y*y,static_cast<int>(i),static_cast<int>(j)};
        if(!best||q<*best)best=q;
    }
    return best;
}

int main(){
    std::size_t cuts=0,recolors=0;
    for(const auto& p:std::vector<std::vector<P>>{
        {}, {{0,0}}, {{0,0},{0,0},{0,0},{0,0},{0,0}},
        {{-1,-1},{-1,1},{1,-1},{1,1},{0,0},{1,1},{-1,-1}},
        {{1,0},{1,-1},{1,2},{1,1},{1,-2},{1,2},{1,0}},
        {{0,-5},{3,-4},{4,-3},{5,0},{4,3},{3,4},{0,5},{-3,4},{-4,3},{-5,0},{-4,-3},{-3,-4}},
        {{-1000000000,-1000000000},{1000000000,1000000000},
         {-1000000000,1000000000},{1000000000,-1000000000}}
    }){
        std::vector<C> colors(p.size());
        S index(p);
        for(unsigned mask=0;mask<(1u<<p.size());++mask){
            std::vector<int> s;
            for(std::size_t j=0;j<p.size();j++){
                const bool in=mask>>j&1;
                if(in){s.push_back(static_cast<int>(j));if(j%2)s.push_back(static_cast<int>(j));}
                colors[j]=in?std::numeric_limits<C>::max():std::numeric_limits<C>::min();
                index.recolor(static_cast<int>(j),colors[j]);
            }
            const auto target=brute(p,[&](auto a,auto b){return bool(mask>>a&1)!=bool(mask>>b&1);});
            assert(index.closest_cut(s)==target&&index.closest_different()==target);
            ++cuts;++recolors;
        }
    }
    std::mt19937_64 rng(94253103);
    for(int k=0;k<2400;k++){
        const int n=int(rng()%62);
        std::vector<P> p(n);
        std::vector<C> c(n);
        for(int j=0;j<n;j++){
            const int r=k%7==0?1:k%7==1?2:k%7==2?5:71;
            p[j]={int(rng()%r)-r/2,int(rng()%r)-r/2};
            if(k%7==4)p[j].y=2*p[j].x;
            if(k%7==5)p[j]={rng()%2?1000000000:-1000000000,int(rng()%51)-25};
            c[j]=k%2?std::int64_t(rng()%9)-4:0;
        }
        S idx(p,c);
        const auto live=[&](auto a,auto b){return c[a]!=c[b];};
        assert(idx.closest_different()==brute(p,live));
        ++recolors;
        for(int m=0;m<40&&n;m++){
            const int id=int(rng()%n);
            c[id]=m%8==0?std::numeric_limits<C>::min():C(rng()%13)-6;
            idx.recolor(id,c[id]);
            assert(idx.closest_different()==brute(p,live));
            ++recolors;
            std::vector<int> s;
            std::vector<bool> member(n);
            const auto q=rng()%(2*n+1);
            for(std::size_t j=0;j<q;j++){
                const int a=int(rng()%n);
                s.push_back(a);
                member[a]=true;
            }
            const auto choose=[&](auto a,auto b){return member[a]!=member[b];};
            assert(idx.closest_cut(s)==brute(p,choose));
            ++cuts;
        }
    }
    {
        std::vector<P> p(110000,P{1,-2});
        p.push_back({1,-3});
        S idx(p);
        assert(!idx.closest_different());
        idx.recolor(109999,42);
        assert((idx.closest_different()==Pair{0,0,109999}));
        idx.recolor(0,42);
        assert((idx.closest_different()==Pair{0,0,1}));
        std::vector<int> subset{109999,110000,109999};
        assert((idx.closest_cut(subset)==Pair{0,0,109999}));
        subset.resize(p.size()-1);
        for(std::size_t i=0;i<subset.size();i++)subset[i]=static_cast<int>(i);
        assert((idx.closest_cut(subset)==Pair{1,0,110000}));
        bool bad=false;
        try{idx.closest_cut(std::vector<int>{0,-1});}catch(const std::out_of_range&){bad=true;}
        assert(bad);
        assert((idx.closest_cut(subset)==Pair{1,0,110000}));
    }
    std::cout<<recolors<<" exact recoloring states and "<<cuts<<" arbitrary cuts with lexicographic witnesses\n";
}
