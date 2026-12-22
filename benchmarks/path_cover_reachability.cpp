#include "../fast/graph/PathCoverReachability.hpp"
#include "../daily/graph/DAGReachability.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <string_view>
#include <utility>
#include <vector>
#include <sys/resource.h>
using F=eez::fast::PathCoverReachability;
using D=eez::daily::DAGReachability;
using Edge=std::pair<int,int>;
using Clock=std::chrono::steady_clock;
struct Fixture {
    int n;
    std::vector<Edge> e;
    std::vector<std::vector<int>> cover;
    std::vector<Edge> q;
};
static Fixture make(int n,int k,bool balanced,int q) {
    std::mt19937 rng(173923);
    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
    std::shuffle(order.begin(),order.end(),rng);
    Fixture d{n,{},std::vector<std::vector<int>>(k),{}};
    for(int i=0;i<n;++i) {
        const int r=i<k ? i : balanced ? i%k : int(rng()%2 ? rng()%k : 0);
        auto& p=d.cover[r];
        if(!p.empty()) d.e.emplace_back(p.back(),order[i]);
        p.push_back(order[i]);
        if(i+1<n) for(int j=0;j<3;++j) {
            const int f=std::min(n-i-1,7*k);
            d.e.emplace_back(order[i],order[i+1+rng()%f]);
        }
    }
    std::shuffle(d.e.begin(),d.e.end(),rng);
    for(int i=0;i<q;++i) d.q.emplace_back(rng()%n,rng()%n);
    return d;
}
static std::uint64_t checksum(const auto& s,const Fixture& d) {
    std::uint64_t x=0;
    for(auto [a,b]:d.q) x=x*1099511628211ULL+s.reachable(a,b);
    for(int i=0;i<d.n;++i) x=x*1099511628211ULL+s.reachable_count(i);
    return x;
}
static double ms(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double,std::milli>(b-a).count();
}
static double median(std::vector<double> t) {
    std::sort(t.begin(),t.end());return t[t.size()/2];
}
static void bench(int n,int k,bool bal,int q) {
    const auto d=make(n,k,bal,q);
    {
        F f(n,d.e,d.cover);
        D g(n,d.e);
        for(auto [a,b]:d.q) if(f.reachable(a,b)!=g.reachable(a,b)) std::abort();
        for(int i=0;i<n;++i) if(f.reachable_count(i)!=g.reachable_count(i)) std::abort();
        auto a=f.reduction_edges(),b=g.reduction_edges();
        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
        if(a!=b) std::abort();
    }
    std::vector<double> bb,qb,tb,bf,qf,tf;
    std::uint64_t a=0,b=0;
    for(int trial=0;trial<5;++trial) {
        auto chain=[&]{
            auto s=Clock::now();const F f(n,d.e,d.cover);const auto built=Clock::now();
            a=checksum(f,d);const auto solved=Clock::now();
            bf.push_back(ms(s,built));qf.push_back(ms(built,solved));tf.push_back(ms(s,solved));
        };
        auto dense=[&]{
            auto s=Clock::now();const D g(n,d.e);const auto built=Clock::now();
            b=checksum(g,d);const auto solved=Clock::now();
            bb.push_back(ms(s,built));qb.push_back(ms(built,solved));tb.push_back(ms(s,solved));
        };
        if(trial&1) { chain();dense(); } else { dense();chain(); }
        if(a!=b) std::abort();
    }
    std::cout<<"n="<<n<<" k="<<k<<" m="<<d.e.size()<<" q="<<q<<" balanced="<<bal
        <<" preproc "<<median(bb)<<" -> "<<median(bf)<<", query "<<median(qb)<<" -> "<<median(qf)
        <<" total "<<median(tb)<<" -> "<<median(tf)<<" ms, "<<median(tb)/median(tf)
        <<"x checksum "<<a<<'\n';
}
int main(int argc,char** argv) {
    if(argc==3) {
        bool wide=std::string_view(argv[1])=="wide";
        int n=wide?2400:18000, k=wide?300:8;
        const auto d=make(n,k,true,50000);
        std::uint64_t a=0;
        if(std::string_view(argv[2])=="fast") { const F f(n,d.e,d.cover);a=checksum(f,d); }
        else { const D f(n,d.e);a=checksum(f,d); }
        rusage ru{};getrusage(RUSAGE_SELF,&ru);
        std::cout<<argv[1]<<' '<<argv[2]<<" max RSS "<<ru.ru_maxrss<<" KiB check "<<a<<'\n';
        return 0;
    }
    bench(32,2,true,20);
    bench(2400,8,true,50000);
    bench(18000,8,true,50000);
    bench(18000,8,false,50000);
    bench(2400,300,true,50000);
}
