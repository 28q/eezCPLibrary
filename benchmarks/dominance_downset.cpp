#include "../fast/optimization/DominanceDownset.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <vector>
using S=eez::fast::DominanceDownset;
using P=S::Point;
using R=S::Requirement;
using I=S::I;
using C=std::chrono::steady_clock;

static std::optional<I> dense(const std::vector<P>& p){
    constexpr I impossible=std::numeric_limits<I>::min()/4;
    struct Row {I x;int y;I weight;R code;};
    std::vector<I> ys;
    ys.reserve(p.size());
    for(auto a:p)ys.push_back(a.y);
    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    const int m=static_cast<int>(ys.size());
    std::vector<Row> rows;
    rows.reserve(p.size());
    for(auto a:p)rows.push_back({a.x,1+int(std::lower_bound(ys.begin(),ys.end(),a.y)-ys.begin()),a.weight,a.rule});
    std::sort(rows.begin(),rows.end(),[](Row a,Row b){return std::pair{a.x,a.y}<std::pair{b.x,b.y};});
    std::vector<I> dp(std::size_t(m)+1);
    for(std::size_t l=0;l<rows.size();){
        std::size_t r=l;
        int lo=0,hi=m;
        while(r<rows.size()&&rows[r].x==rows[l].x){
            if(rows[r].code==R::include)lo=std::max(lo,rows[r].y);
            if(rows[r].code==R::exclude)hi=std::min(hi,rows[r].y-1);
            ++r;
        }
        if(lo>hi)return std::nullopt;
        std::size_t z=l;
        I reward=0;
        for(int y=0;y<=m;++y){
            while(z<r&&rows[z].y==y)reward+=rows[z++].weight;
            dp[y]=lo<=y&&y<=hi&&dp[y]!=impossible?dp[y]+reward:impossible;
        }
        for(int y=m;y--;)dp[y]=std::max(dp[y],dp[y+1]);
        l=r;
    }
    return dp[0]==impossible?std::nullopt:std::optional{dp[0]};
}
static void verify(const std::vector<P>& p,const S::Result& r){
    std::vector<bool> used(p.size());
    I s=0;
    for(int i:r.included){assert(!used[i]);used[i]=true;s+=p[i].weight;}
    assert(s==r.weight);
    for(std::size_t i=1;i<r.staircase.size();++i){
        assert(r.staircase[i-1].x<r.staircase[i].x);
        assert(r.staircase[i-1].max_y>=r.staircase[i].max_y);
    }
    for(std::size_t i=0;i<p.size();i++){
        auto z=std::lower_bound(r.staircase.begin(),r.staircase.end(),p[i].x,
                                 [](const auto& a,I b){return a.x<b;});
        assert(z!=r.staircase.end()&&z->x==p[i].x);
        assert(used[i]==(z->max_y&&p[i].y<=*z->max_y));
        if(p[i].rule==R::include)assert(used[i]);
        if(p[i].rule==R::exclude)assert(!used[i]);
    }
}
int main(){
    std::mt19937_64 rng(16988972);
    for(auto[n,x,y,mode]:{std::tuple{14000,14000,14000,0},{10000,10000,10000,1},
                          {24000,900,360,2},{90000,300,300,3},{64,64,64,4}}){
        std::vector<P> p;
        for(int j=0;j<n;j++){
            const I a=mode==0||mode==1?j:I(rng()%x);
            const I b=mode==0?I((j*7381u)%unsigned(y)):I(rng()%y);
            R rule=R::free;
            if(mode==1&&j%29==0)rule=a+b<n?R::include:R::exclude;
            p.push_back({a,b,I(rng()%2001)-1000,rule});
        }
        std::shuffle(p.begin(),p.end(),rng);
        const auto expected=dense(p);
        assert(expected);
        std::array<std::vector<double>,2> time;
        for(int j=0;j<5;j++)for(int k=0;k<2;k++){
            const int method=(j+k)%2;
            const auto start=C::now();
            if(method==0){
                const auto out=dense(p);
                const auto end=C::now();
                assert(out==expected);
                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());
            }else{
                const auto out=S::solve(p);
                const auto end=C::now();
                assert(out&&out->weight==*expected);
                verify(p,*out);
                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());
            }
        }
        for(auto& a:time)std::sort(a.begin(),a.end());
        std::cout<<"mode "<<mode<<" n "<<n<<" dense/segment-tree "
                 <<time[0][2]<<"/"<<time[1][2]<<"ms\n"<<std::flush;
    }
}
