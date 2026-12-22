#include "../fast/geometry/DynamicManhattanClosestPair.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>
using P=eez::fast::DynamicManhattanPoint;
using Method=eez::fast::DynamicManhattanMethod;
using Best=eez::fast::DynamicManhattanPair;
using W=__int128_t;
using A=std::vector<std::optional<Best>>;
using eez::fast::dynamic_manhattan_closest_pair;
constexpr auto mx=std::numeric_limits<std::int64_t>::max(),mn=std::numeric_limits<std::int64_t>::min();

static W mag(W x){return x>=0?x:-x;}
static A brute(int q,const std::vector<P>& p,bool colors) {
    A r(q);
    for(int t=0;t<q;++t) for(int i=0;i<static_cast<int>(p.size());++i) {
        const auto a=p[i];
        if(a.begin>t || t>=a.end) continue;
        for(int j=i+1;j<static_cast<int>(p.size());++j) {
            const auto b=p[j];
            if(b.begin>t || t>=b.end || (colors && a.color==b.color)) continue;
            // L1 distance is L-infinity after an exact 45-degree rotation and scale.
            const W d1=(W(a.x)+a.y)-(W(b.x)+b.y),d2=(W(a.x)-a.y)-(W(b.x)-b.y);
            const W score=std::max(mag(d1),mag(d2))+W(a.offset)+b.offset;
            if(!r[t] || score<r[t]->score) r[t]=Best{score,i,j};
        }
    }
    return r;
}
static void check(int q,const std::vector<P>& p) {
    for(bool colors:{false,true}) {
        const A want=brute(q,p,colors);
        for(Method m:{Method::Automatic,Method::StaticSweep,Method::Rollback}) {
            const auto got=dynamic_manhattan_closest_pair(q,p,colors,m);
            assert(got.answers==want);
            if(m!=Method::Automatic) assert(m==got.method);
        }
    }
}
template<class F> static void invalid(F run) {
    bool yes=false;try{run();}catch(const std::invalid_argument&){yes=true;}assert(yes);
}
int main() {
    check(0,{{mn,mx,mx,mn,0,0}});
    check(4,{});check(4,{{3,2,0,1,0,4}});
    check(5,{{mx,mx,mx,mx,1,5},{mn,mn,mx,mn,2,3},{0,0,0,0,5,5}});
    check(5,{{0,0,mn,0,0,4},{0,0,mn,1,2,5},{0,0,mn,2,0,5}});
    check(6,{{1,2,0,4,0,6},{1,2,0,4,0,6},{1,2,0,8,1,4},{1,2,0,3,2,5},{1,2,0,4,4,6}});
    const std::vector<P> max_score{{mn,mn,mx,0,0,1},{mx,mx,mx,1,0,1}};
    assert(dynamic_manhattan_closest_pair(1,max_score,true).answers[0]->score==3*(W{1}<<64)-4);
    const std::vector<P> min_score{{mx,mn,mn,0,0,1},{mx,mn,mn,1,0,1}};
    assert(dynamic_manhattan_closest_pair(1,min_score,true).answers[0]->score==-(W{1}<<64));
    invalid([]{dynamic_manhattan_closest_pair(-1,{});});
    invalid([]{dynamic_manhattan_closest_pair(1,std::vector<P>{{0,0,0,0,-1,0}});});
    invalid([]{dynamic_manhattan_closest_pair(1,std::vector<P>{{0,0,0,0,1,0}});});
    invalid([]{dynamic_manhattan_closest_pair(1,std::vector<P>{{0,0,0,0,1,2}});});
    invalid([]{dynamic_manhattan_closest_pair(1,{},false,static_cast<Method>(13));});
    std::mt19937_64 r(64134419);
    for(int rep=0;rep<1300;++rep) {
        const int q=1+int(r()%33),n=int(r()%23);
        std::vector<P> p;
        const auto extreme=[&]()->std::int64_t {
            if(rep%3==0 && r()%3==0) return r()%2?mx:mn;
            return static_cast<std::int64_t>(r()%17)-8;
        };
        for(int i=0;i<n;++i) {
            int l=int(r()%(q+1)),h=int(r()%(q+1));
            if(l>h)std::swap(l,h);
            p.push_back({extreme(),extreme(),extreme(),rep%5?extreme():0,l,h});
        }
        check(q,p);
    }
    // A perfectly stable set is solved once, even when T is much larger than N.
    std::vector<P> same;
    for(int i=0;i<500;++i) same.push_back({2*i,0,0,i%2,0,140000});
    const auto stable=dynamic_manhattan_closest_pair(140000,same,true);
    assert(stable.method==Method::StaticSweep);
    for(const auto& ans:stable.answers) assert((ans==Best{2,0,1}));
    // Many changes with high overlap select the rollback branch.
    std::vector<P> dense;
    for(int i=0;i<2000;++i) {
        const int l=i%1000;
        dense.push_back({i%64,i%189,i%5,i%4,l,1500+l/2});
    }
    const auto automatic=dynamic_manhattan_closest_pair(2000,dense,true);
    assert(automatic.method==Method::Rollback);
    assert(automatic.answers==dynamic_manhattan_closest_pair(2000,dense,true,Method::StaticSweep).answers);
}
