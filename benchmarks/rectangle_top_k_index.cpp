#include "../fast/data-structure/RectangleTopKIndex.hpp"
#include "../fast/data-structure/OfflineRectangleOrderStatistics.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <tuple>
#include <utility>
#include <vector>
using S=eez::fast::RectangleTopKIndex;
using Off=eez::fast::OfflineRectangleOrderStatistics;
using I=S::I;
using P=S::Point;
using C=std::chrono::steady_clock;
struct Q {S::Box box;std::size_t k;};
using Output=std::vector<std::vector<S::Hit>>;

static bool before(const std::vector<P>& p,int a,int b){
    if(p[a].weight!=p[b].weight)return p[a].weight>p[b].weight;
    return a<b;
}
static Output scan(const std::vector<P>& p,const std::vector<Q>& queries){
    std::vector<int> a(p.size()),b;
    std::iota(a.begin(),a.end(),0);b=a;
    std::sort(a.begin(),a.end(),[&](int i,int j){return p[i].x<p[j].x;});
    std::sort(b.begin(),b.end(),[&](int i,int j){return p[i].y<p[j].y;});
    Output out;
    out.reserve(queries.size());
    std::vector<int> found;
    for(auto q:queries){
        const auto [x0,x1,y0,y1]=q.box;
        auto xl=std::lower_bound(a.begin(),a.end(),x0,[&](int i,I x){return p[i].x<x;});
        auto xr=std::upper_bound(a.begin(),a.end(),x1,[&](I x,int i){return x<p[i].x;});
        auto yl=std::lower_bound(b.begin(),b.end(),y0,[&](int i,I y){return p[i].y<y;});
        auto yr=std::upper_bound(b.begin(),b.end(),y1,[&](I y,int i){return y<p[i].y;});
        found.clear();
        int winner=-1;
        const auto consider=[&](int i){
            if(q.k==1){
                if(winner<0||before(p,i,winner))winner=i;
            }else found.push_back(i);
        };
        if(xr-xl<yr-yl){
            for(;xl!=xr;++xl)if(y0<=p[*xl].y&&p[*xl].y<=y1)consider(*xl);
        }else{
            for(;yl!=yr;++yl)if(x0<=p[*yl].x&&p[*yl].x<=x1)consider(*yl);
        }
        if(q.k==1){
            auto& dst=out.emplace_back();
            if(winner>=0)dst.push_back({winner,p[winner]});
            continue;
        }
        const auto less=[&](int a,int b){return before(p,a,b);};
        if(found.size()>q.k){
            std::nth_element(found.begin(),found.begin()+q.k,found.end(),less);
            found.resize(q.k);
        }
        std::sort(found.begin(),found.end(),less);
        auto& dst=out.emplace_back();
        dst.reserve(found.size());
        for(int i:found)dst.push_back({i,p[i]});
    }
    return out;
}
static Output offline(const std::vector<P>& p,const std::vector<Q>& queries){
    std::vector<int> order(p.size());
    std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int a,int b){return before(p,a,b);});
    std::vector<Off::Point> pts(p.size());
    for(std::size_t j=0;j<order.size();++j){
        int i=order[j];pts[i]={p[i].x,p[i].y,I(j),1};
    }
    std::vector<Off::Query> qs;
    for(auto q:queries)for(std::size_t k=1;k<=q.k;k++)
        qs.push_back({q.box.xl,q.box.xr+1,q.box.yl,q.box.yr+1,I(k)});
    auto got=Off::solve(pts,qs);
    Output out;
    out.reserve(queries.size());
    std::size_t i=0;
    for(auto q:queries){
        auto& v=out.emplace_back();
        for(std::size_t k=0;k<q.k;k++,i++)if(got[i]){
            int j=order[got[i]->kth];
            v.push_back({j,p[j]});
        }
    }
    return out;
}
static Output online(const std::vector<P>& p,const std::vector<Q>& queries){
    const S index(p);
    Output out;
    out.reserve(queries.size());
    for(auto q:queries){
        if(q.k==1){
            auto z=index.best(q.box);
            auto& v=out.emplace_back();
            if(z)v.push_back(*z);
        }else out.push_back(index.top_k(q.box,q.k));
    }
    return out;
}

int main(){
    std::mt19937_64 rng(7716387);
    for(auto[n,q,k,mode]:{std::tuple{65000,7800,1,0},{48000,4200,8,1},
                            {65000,18000,5,2},{36000,6,3,3},{15000,800,256,4}}){
        std::vector<P> points;
        for(int i=0;i<n;i++)
            points.push_back({I(rng()%200001)-100000,I(rng()%200001)-100000,I(rng()%2001)-1000});
        std::vector<Q> queries;
        for(int i=0;i<q;i++){
            const I x=I(rng()%100000)-90000,y=I(rng()%100000)-90000;
            const I dx=mode==2?31:80000+I(rng()%9000);
            const I dy=mode==2?31:80000+I(rng()%9000);
            queries.push_back({{x,x+dx,y,y+dy},std::size_t(k)});
        }
        const auto expected=scan(points,queries);
        const int methods=mode==4?2:3;
        std::array<std::vector<double>,3> times;
        for(int run=0;run<5;run++)for(int j=0;j<methods;j++){
            const int m=(run+j)%methods;
            const auto start=C::now();
            auto got=m==0?scan(points,queries):m==1?online(points,queries):offline(points,queries);
            const auto finish=C::now();
            assert(got==expected);
            times[m].push_back(std::chrono::duration<double,std::milli>(finish-start).count());
        }
        for(auto& a:times)std::sort(a.begin(),a.end());
        std::cout<<"mode="<<mode<<" n="<<n<<" q="<<q<<" k="<<k<<" scan/index/offline "
                 <<times[0][2]<<"/"<<times[1][2]<<"/";
        if(methods==3)std::cout<<times[2][2];else std::cout<<"n/a";
        std::cout<<"ms\n"<<std::flush;
    }
}
