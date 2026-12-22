#include "../fast/geometry/EuclideanColorSeparation.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
using S=eez::fast::EuclideanColorSeparation;
using D=eez::fast::Delaunay2;
using C=S::Color;
using P=S::Point;
using Pair=S::Pair;
using Clock=std::chrono::steady_clock;

static std::optional<Pair> scan(const std::vector<D::Edge>& mst,const std::vector<C>& colors) {
    for(auto e:mst)if(colors[e.u]!=colors[e.v])return Pair{e.squared,e.u,e.v};
    return std::nullopt;
}
static void put(std::vector<C>& c,std::map<C,int>& counts,int i,C x){
    if(c[i]==x)return;
    const auto q=counts.find(c[i]);
    if(--q->second==0)counts.erase(q);
    ++counts[x];c[i]=x;
}
static double med(std::vector<double>& t){
    std::sort(t.begin(),t.end());
    return t[t.size()/2];
}

int main(){
    std::mt19937_64 rng(92917285);
    for(auto[n,q,mode]:{std::tuple{33000,9000,0},{25000,18000,1},{35000,10000,2},{36000,4,3}}){
        std::vector<P> points;
        std::vector<C> col;
        std::vector<std::pair<int,C>> changes;
        for(int i=0;i<n;i++){
            P p{int(rng()%2000001)-1000000,int(rng()%2000001)-1000000};
            C c=static_cast<C>(rng()%17);
            if(mode==0){
                if(i<n-512)p={100000000*(i%6)+i/6,int(rng()%25000)};
                else{
                    int j=i-(n-512);
                    p={900000*(j%64),100000000+9000000*(j/64)};
                }
                c=i<n-512?i%6:0;
            }else if(mode==2){p={123,456};c=i==n-1?1:0;}
            points.push_back(p);col.push_back(c);
        }
        for(int i=0;i<q;i++){
            int p=int(rng()%n);
            if(mode==0)p=n-1-int(rng()%512);
            if(mode==2)p=n-1-int(rng()%256);
            changes.emplace_back(p,static_cast<C>(rng()%17));
        }
        std::array<std::vector<double>,2> ms,online;
        std::vector<std::optional<Pair>> expected;
        for(int k=0;k<5;k++)for(int j=0;j<2;j++){
            const int algorithm=(k+j)%2;
            std::vector<std::optional<Pair>> result;
            result.reserve(q);
            const auto begin=Clock::now();
            Clock::time_point ready,end;
            if(algorithm==0){
                auto mst=D::build(points).mst;
                auto c=col;
                std::map<C,int> counts;
                for(auto x:c)++counts[x];
                ready=Clock::now();
                for(auto[i,x]:changes){
                    if(!result.empty()&&c[i]==x){result.push_back(result.back());continue;}
                    put(c,counts,i,x);
                    result.push_back(counts.size()==1?std::nullopt:scan(mst,c));
                }
                end=Clock::now();
            }else{
                S idx(points,col);
                ready=Clock::now();
                for(auto [i,x]:changes){idx.recolor(i,x);result.push_back(idx.closest_different());}
                end=Clock::now();
            }
            if(expected.empty())expected=result;else assert(result==expected);
            ms[algorithm].push_back(std::chrono::duration<double,std::milli>(end-begin).count());
            online[algorithm].push_back(std::chrono::duration<double,std::milli>(end-ready).count());
        }
        std::cout<<"mode="<<mode<<" n="<<n<<" q="<<q<<" total scan/index "
                 <<med(ms[0])<<"/"<<med(ms[1])<<" online "<<med(online[0])<<"/"<<med(online[1])
                 <<"ms\n"<<std::flush;
    }

    // Exact arbitrary cuts, independent of current colors.
    {
        constexpr int n=22000,q=6000;
        std::vector<P> points;
        std::vector<std::vector<int>> cuts(q);
        for(int i=0;i<n;i++)
            points.push_back({int(rng()%500001)-250000,int(rng()%500001)-250000});
        for(auto& s:cuts)for(int k=0;k<16;k++)s.push_back(int(rng()%n));
        std::array<std::vector<double>,2> ms,online;
        std::vector<std::optional<Pair>> expected;
        for(int k=0;k<5;k++)for(int j=0;j<2;j++){
            const int algorithm=(k+j)%2;
            std::vector<std::optional<Pair>> result;
            result.reserve(q);
            const auto begin=Clock::now();
            Clock::time_point ready,end;
            if(algorithm==0){
                auto mst=D::build(points).mst;
                std::vector<bool> mark(n);
                ready=Clock::now();
                for(auto& s:cuts){
                    for(auto i:s)mark[i]=true;
                    std::optional<Pair> a;
                    for(auto e:mst)if(mark[e.u]!=mark[e.v]){a=Pair{e.squared,e.u,e.v};break;}
                    result.push_back(a);
                    for(auto i:s)mark[i]=false;
                }
                end=Clock::now();
            }else{
                S idx(points);
                ready=Clock::now();
                for(auto& s:cuts)result.push_back(idx.closest_cut(s));
                end=Clock::now();
            }
            if(expected.empty())expected=result;else assert(result==expected);
            ms[algorithm].push_back(std::chrono::duration<double,std::milli>(end-begin).count());
            online[algorithm].push_back(std::chrono::duration<double,std::milli>(end-ready).count());
        }
        std::cout<<"cuts n="<<n<<" q="<<q<<" total scan/index "
                 <<med(ms[0])<<"/"<<med(ms[1])<<" online "<<med(online[0])<<"/"<<med(online[1])
                 <<"ms\n"<<std::flush;
    }
}
