#include "../fast/data-structure/OfflineRectangleOrderStatistics.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::OfflineRectangleOrderStatistics;
using I=S::I64;using W=S::Wide;
using Ps=std::vector<S::Point>;using Qs=std::vector<S::Query>;
using Rs=std::vector<std::optional<S::Result>>;
static Rs direct_sort(const Ps& p,const Qs& qs){
    Rs o;
    for(auto q:qs){
        std::vector<std::pair<I,I>> a;
        if(q.k>0)for(auto x:p)
            if(x.multiplicity>0 && q.l<=x.x && x.x<q.r && q.b<=x.y && x.y<q.t)
                a.emplace_back(x.score,x.multiplicity);
        std::sort(a.begin(),a.end());
        W score=0;I left=q.k;
        std::optional<S::Result> r;
        for(auto [v,m]:a){
            if(m>=left){r=S::Result{v,score+W(v)*left};break;}
            score+=W(v)*m;left-=m;
        }
        o.push_back(r);
    }
    return o;
}
static void check(const Ps& p,const Qs& q){
    assert(S::solve(p,q)==direct_sort(p,q));
}
int main(){
    std::mt19937_64 gen(358717);
    int calls=0;
    for(int t=0;t<3000;++t){
        Ps p(gen()%46);Qs q(gen()%55);
        auto coordinate=[&]()->I{
            if(t%7==0 && gen()%4==0)return gen()%2?INT64_MIN:INT64_MAX;
            return I(gen()%39)-18;
        };
        for(auto& z:p)z={coordinate(),coordinate(),coordinate(),I(gen()%61)};
        for(auto& a:q){
            a={coordinate(),coordinate(),coordinate(),coordinate(),I(gen()%3200)-6};
            if(t%3){if(a.l>a.r)std::swap(a.l,a.r);if(a.b>a.t)std::swap(a.b,a.t);}
        }
        calls+=q.size();check(p,q);
    }
    for(int t=0;t<130;++t){
        Ps p(650+gen()%1550);Qs q(61+gen()%100);
        int d=t%3==0?4:955;
        for(auto& z:p)
            z={I(gen()%1500)-750,I(gen()%1500)-750,I(gen()%d)-d/2,1+I(gen()%13)};
        if(t%4==0){p[0]={INT64_MIN,INT64_MIN,INT64_MIN,1};
            p[1]={INT64_MAX-1,INT64_MAX-1,INT64_MAX,2};}
        for(int i=0;i<int(q.size());++i){
            I l=I(gen()%1500)-750,b=I(gen()%1500)-750,lw=1+I(gen()%2149),bw=1+I(gen()%2149);
            if(i%7==0)q[i]={INT64_MIN,INT64_MAX,INT64_MIN,INT64_MAX,I(gen()%28000)};
            else q[i]={l,l+lw,b,b+bw,1+I(gen()%9000)};
        }
        calls+=q.size();check(p,q);
    }
    {
        const I M=INT64_MAX, L=INT64_MIN;
        Ps p(1113);
        for(int i=0;i<int(p.size());++i)p[i]={i-556,i-556,i%2?M:L,1};
        p[0].multiplicity=M-1113+1;
        Qs q(30);
        for(int i=0;i<int(q.size());++i)q[i]={L,M,L,M,i%3==0?M:i%3==1?M-900:1};
        q.push_back({-500,M,L,M,M});q.push_back({L,M,-510,M,12});
        check(p,q);
        auto z=S::solve(p,q);assert(z[0] && z[0]->sum<W(0) && z[0]->kth==M);
        p[0].score=M;p[1].score=L;
        check(p,q);
        z=S::solve(p,q);assert(z[0] && z[0]->sum>W(0));
        // Both x cuts inside point range, with a heavy negative prefix before l.
        p[0].score=L;p[0].x=L;p[0].y=0;
        q.resize(30);
        for(int i=0;i<int(q.size());++i)q[i]={-50,555,-500,501,1000+i};
        check(p,q);
    }
    {
        Ps p(2100);Qs q;
        for(int i=0;i<int(p.size());++i)p[i]={i,i/11,i%9-4,1+i%5};
        for(int j=0;j<49;++j){
            q.push_back({0,2100,j,j+2,16}); // y-selective; x covers every point
            q.push_back({10*j,10*j+8,0,2100,10}); // x-selective
            q.push_back({0,2100,0,2100,678+j}); // batched alongside both
        }
        check(p,q);calls+=q.size();
    }
    bool bad=false;
    try{(void)S::solve(Ps{ {0,0,0,-1} },Qs{});}catch(const std::invalid_argument&){bad=true;}
    assert(bad);bad=false;
    try{(void)S::solve(Ps{ {0,0,0,INT64_MAX}, {1,1,0,1} },Qs{});}
        catch(const std::overflow_error&){bad=true;}
    assert(bad);
    std::cout<<calls<<" rectangle answers matched full sort, including batched branches and signed extrema\n";
}
