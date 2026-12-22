#include "../fast/geometry/OrthogonalSegmentMatching.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
using S=eez::fast::OrthogonalSegmentMatching;
using I=S::I64;using H=S::Horizontal;using V=S::Vertical;
static std::vector<std::pair<int,int>> report(const std::vector<H>& h,const std::vector<V>& v){
    std::vector<std::tuple<I,int,int>> events;
    for(int i=0;i<int(h.size());++i){events.emplace_back(h[i].l,0,i);events.emplace_back(h[i].r,2,i);}
    for(int j=0;j<int(v.size());++j)events.emplace_back(v[j].x,1,j);
    std::sort(events.begin(),events.end());
    std::set<std::pair<I,int>> active;
    std::vector<std::pair<int,int>> edges;
    for(auto [x,type,i]:events){
        if(type==0)active.emplace(h[i].y,i);
        else if(type==2)active.erase({h[i].y,i});
        else for(auto it=active.lower_bound({v[i].b,-1});it!=active.end() && it->first<=v[i].t;++it)
            edges.emplace_back(it->second,i);
    }
    return edges;
}
int main(){
    std::mt19937_64 gen(594318);
    for(auto [n,mode]:std::vector<std::pair<int,int>>{{2500,0},{3600,1},{12000,2},{5000,3},{8000,4}}){
        std::vector<H> h;std::vector<V> v;
        for(int i=0;i<n;++i){
            if(mode==4){h.push_back(i<n-1?H{i,i+1,0}:H{0,0,0});v.push_back({i,0,0});continue;}
            I x=gen()%(2*n),y=gen()%(2*n),len=mode==0?3*n:mode==1?n+n/2:mode==2?20:250;
            h.push_back({x,x+len,i});v.push_back({i,y-len/2,y+len/2});
        }
        auto edges=report(h,v);
        const int want=int(eez::daily::bipartite_matching(n,n,edges).edge_ids.size());
        std::vector<double> elapsed[3];
        for(int i=0;i<5;++i)for(int j=0;j<3;++j){
            int mode=(i+j)%3,r=0;
            auto start=std::chrono::steady_clock::now();
            if(mode==0){auto es=report(h,v);r=int(eez::daily::bipartite_matching(n,n,es).edge_ids.size());}
            else if(mode==1){auto x=S::solve(h,v);r=x.size;if(x.horizontal_cover.size()+x.vertical_cover.size()!=std::size_t(r))std::abort();}
            else{auto x=S::solve(h,v,{0,12000000});r=x.size;if(x.horizontal_cover.size()+x.vertical_cover.size()!=std::size_t(r))std::abort();}
            elapsed[mode].push_back(std::chrono::duration<double,std::milli>(
                std::chrono::steady_clock::now()-start).count());
            if(r!=want)std::abort();
        }
        for(auto& x:elapsed)std::sort(x.begin(),x.end());
        std::cout<<"N/side="<<n<<" edges="<<edges.size()<<" explicit="<<elapsed[0][2]<<" ms auto="<<elapsed[1][2]
                 <<" ms implicit="<<elapsed[2][2]<<" ms"<<std::endl;
    }
}
