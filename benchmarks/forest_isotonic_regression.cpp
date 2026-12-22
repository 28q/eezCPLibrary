#include "../fast/optimization/ForestIsotonicRegression.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>
using S=eez::fast::ForestIsotonicRegression;
using I=std::int64_t;
using V=S::Vertex;
using T=S::Observation;
using Time=std::chrono::steady_clock;
constexpr I inf=std::numeric_limits<I>::max()/4;

static std::optional<I> dense(const std::vector<V>& v,const std::vector<T>& obs){
    const auto n=v.size();
    std::vector<I> shift(n),levels,lower(n),upper(n);
    for(std::size_t i=0;i<n;i++){
        if(v[i].parent>=0)shift[i]=shift[v[i].parent]+v[i].gap;
        lower[i]=v[i].lower-shift[i];upper[i]=v[i].upper-shift[i];
        levels.push_back(lower[i]);levels.push_back(upper[i]);
    }
    std::vector<std::vector<T>> events(n);
    for(auto t:obs){
        t.target-=shift[t.vertex];
        levels.push_back(t.target);
        events[t.vertex].push_back(t);
    }
    std::sort(levels.begin(),levels.end());
    levels.erase(std::unique(levels.begin(),levels.end()),levels.end());
    const auto d=levels.size();
    std::vector<std::vector<I>> row(n);
    I cost=0;
    for(std::size_t i=n;i--;){
        auto& here=row[i];
        if(here.empty())here.resize(d);
        for(std::size_t j=0;j<d;j++){
            if(levels[j]<lower[i]||levels[j]>upper[i])here[j]=inf;
            else if(here[j]<inf)for(const auto t:events[i]){
                const I err=levels[j]-t.target;
                here[j]+=err<0?(-err)*I(t.below):err*I(t.above);
            }
        }
        const auto p=v[i].parent;
        if(p<0)cost=std::min(inf,cost+*std::min_element(here.begin(),here.end()));
        else{
            auto& dst=row[p];
            if(dst.empty())dst.resize(d);
            I suffix=inf;
            for(std::size_t j=d;j--;){
                suffix=std::min(suffix,here[j]);
                dst[j]=std::min(inf,dst[j]+suffix);
            }
        }
        std::vector<I>().swap(here);
    }
    return cost==inf?std::nullopt:std::optional{cost};
}
static I evaluate(const std::vector<V>& v,const std::vector<T>& obs,const std::vector<I>& y){
    I total=0;
    for(std::size_t i=0;i<v.size();i++){
        assert(v[i].lower<=y[i]&&y[i]<=v[i].upper);
        if(v[i].parent>=0)assert(y[i]>=y[v[i].parent]+v[i].gap);
    }
    for(auto t:obs){
        const I d=y[t.vertex]-t.target;
        total+=d<0?(-d)*I(t.below):d*I(t.above);
    }
    return total;
}
int main(){
    std::mt19937_64 rng(19652345);
    for(auto[n,mode]:{std::pair{7500,0},{4200,1},{40000,2},{24,3}}){
        std::vector<V> v(n);
        std::vector<T> t;
        for(int i=0;i<n;i++){
            const int p=i==0?-1:mode==0?(i-1)/3:mode==1?i-1:(i-1)/2;
            const I gap=mode>=2?0:I(rng()%9)-4;
            v[i]={p,gap,-100000,100000};
            const I x=mode==2?11:I(rng()%160000)-80000;
            t.push_back({i,x,1+rng()%100,1+rng()%100});
            if(mode==0)t.push_back({i,-x,1+rng()%40,1+rng()%40});
        }
        std::array<std::vector<double>,2> ms;
        const auto expect=dense(v,t);
        assert(expect);
        for(int j=0;j<5;j++)for(int d=0;d<2;d++){
            const int algorithm=(j+d)%2;
            const auto start=Time::now();
            if(algorithm==0){
                const auto got=dense(v,t);
                const auto stop=Time::now();
                assert(got==expect);
                ms[0].push_back(std::chrono::duration<double,std::milli>(stop-start).count());
            }else{
                const auto got=S::solve(v,t);
                const auto stop=Time::now();
                assert(got&&got->cost==S::Cost(*expect)&&evaluate(v,t,got->labels)==*expect);
                ms[1].push_back(std::chrono::duration<double,std::milli>(stop-start).count());
            }
        }
        for(auto& a:ms)std::sort(a.begin(),a.end());
        std::cout<<"mode="<<mode<<" vertices="<<n<<" terms="<<t.size()
                 <<" dense/heap "<<ms[0][2]<<"/"<<ms[1][2]<<"ms\n"<<std::flush;
    }
}
