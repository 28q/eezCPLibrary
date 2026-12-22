#include "../fast/geometry/OrthogonalSegmentNearest.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <vector>

using S=eez::fast::OrthogonalSegmentNearest;
using W=__int128_t;
using I=std::int64_t;
static W metric(S::Point a,S::Point b,S::Metric m) {
    auto x=W(a.x)-b.x,y=W(a.y)-b.y;
    if(x<0)x=-x;
    if(y<0)y=-y;
    return m==S::Metric::manhattan?x+y:std::max(x,y);
}
struct Ref { W score; std::size_t id; };

static Ref brute(const std::vector<S::Segment>&s,S::Point p,S::Metric m,bool enumerate) {
    Ref best{W(1)<<124,s.size()};
    auto add=[&](W v,std::size_t i){
        if(v<best.score)best={v,i};
    };
    for(std::size_t i=0;i<s.size();++i){
        auto[a,b,w]=s[i];const auto x0=std::min(a.x,b.x),x1=std::max(a.x,b.x);
        const auto y0=std::min(a.y,b.y),y1=std::max(a.y,b.y);
        if(enumerate) {
            for(I x=x0;x<=x1;++x) for(I y=y0;y<=y1;++y) add(metric(p,{x,y},m)+w,i);
        } else {
            const W dx=p.x<x0?W(x0)-p.x:p.x>x1?W(p.x)-x1:0;
            const W dy=p.y<y0?W(y0)-p.y:p.y>y1?W(p.y)-y1:0;
            add((m==S::Metric::manhattan?dx+dy:std::max(dx,dy))+w,i);
        }
    }
    return best;
}
static void check(const std::vector<S::Segment>&s,const std::vector<S::Point>&p,
                  S::Metric m,bool grid) {
    const auto a=S::solve(s,p,m,{S::Backend::direct}),
               b=S::solve(s,p,m,{S::Backend::sweep}),
               c=S::solve(s,p,m,{S::Backend::box_tree}),
               d=S::solve(s,p,m,{S::Backend::automatic,0,7}),e=S::solve(s,p,m);
    assert(a.at==b.at&&a.at==c.at&&a.at==d.at&&a.at==e.at);
    for(std::size_t i=0;i<p.size();++i){
        const auto want=brute(s,p[i],m,grid);
        if(s.empty()){assert(!a.at[i]);continue;}
        assert(a.at[i]);
        const auto got=*a.at[i];
        assert(got.segment==want.id&&got.score==want.score);
        auto [x,y]=got.point;
        auto [first,last,w]=s[got.segment];
        assert(std::min(first.x,last.x)<=x&&x<=std::max(first.x,last.x));
        assert(std::min(first.y,last.y)<=y&&y<=std::max(first.y,last.y));
        assert(metric(p[i],got.point,m)+w==got.score);
    }
}
int main(){
    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();
    for(const auto&s:std::vector<std::vector<S::Segment>>{
        {}, {{{0,0},{0,0},0}}, {{{0,-3},{0,5},0},{{-9,2},{9,2},-3}},
        {{{L,R},{R,R},L},{{R,L},{R,R},R},{{L,L},{L,L},R}},
        {{{R,R},{R,R},R},{{R,R},{R,R},R}}
    }) for(auto m:{S::Metric::manhattan,S::Metric::chebyshev})check(s,{{0,0},{L,L},{R,R}},m,false);

    std::mt19937_64 rnd(417289111);
    std::size_t cases=0;
    for(int k=0;k<3900;++k){
        std::vector<S::Segment>s;std::vector<S::Point>q;
        int n=rnd()%29,m=rnd()%25;
        auto coord=[&]()->I{
            if(k%11==0&&rnd()%5==0)return rnd()%2?L:R;
            return I(rnd()%23)-11;
        };
        for(int j=0;j<n;++j){
            const I a=coord(),b=coord(),x=coord(),w=coord();
            if(rnd()%2)s.push_back({{a,x},{b,x},w});
            else s.push_back({{x,a},{x,b},w});
        }
        for(int j=0;j<m;++j)q.push_back({coord(),coord()});
        for(auto mode:{S::Metric::manhattan,S::Metric::chebyshev})check(s,q,mode,k%11!=0);
        cases+=2*q.size();
    }
    {
        // Force a switch partway through the query sequence.
        std::vector<S::Segment>s;
        std::vector<S::Point>q;
        for(int i=0;i<128;i++){s.push_back({{i,i},{i+1,i},0});q.push_back({i,i});}
        auto a=S::solve(s,q,S::Metric::manhattan,{S::Backend::automatic,0,181});
        auto b=S::solve(s,q,S::Metric::manhattan,{S::Backend::direct});
        assert(a.at==b.at&&a.tree_queries>0&&a.sweep_queries>0&&a.tree_queries+a.sweep_queries==128);
    }
    {
        // Full default budget selection: ordinary short boxes are tree-friendly.
        std::vector<S::Segment>s;
        std::vector<S::Point>q;
        for(int i=0;i<2048;i++)s.push_back({{i,i},{i+1,i},0});
        for(int i=0;i<1024;i++)q.push_back({i*2,i*2});
        auto a=S::solve(s,q);
        auto b=S::solve(s,q,S::Metric::manhattan,{S::Backend::sweep});
        assert(a.at==b.at&&a.tree_queries==q.size()&&a.sweep_queries==0);
        // On stacked long strips the defaults leave most queries to the sweep.
        for(int i=0;i<2048;i++){
            const I x=I(rnd()%300000)-150000;
            s[i]={{x-500000,2*i},{x+500000,2*i},0};
        }
        q.resize(1536);
        for(auto& p:q)p={0,I(2*(rnd()%s.size())+1)};
        a=S::solve(s,q,S::Metric::chebyshev);
        b=S::solve(s,q,S::Metric::chebyshev,{S::Backend::direct});
        assert(a.at==b.at&&a.sweep_queries>q.size()/2);
    }
    {
        std::vector<S::Point>q{{0,0}};
        bool bad=false;
        try { S::solve(std::vector<S::Segment>{{{0,0},{1,1}}},q); }
        catch(const std::invalid_argument&){bad=true;}
        assert(bad);
    }
    std::cout<<cases+30<<" independent signed metric/witness queries plus 2,560 default-route checks\n";
}
