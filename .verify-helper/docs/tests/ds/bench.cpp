#include <chrono>
#include <iostream>
#include <random>
template<class D> void run(bool,bool) {
    const int n=200000;
    constexpr bool rank = requires(D d) { d.kth(0,1,0); };
    constexpr bool rotate = requires(D d) { d.rotate(0,1,2); };
    const int q=rotate?4000:100000;
    std::mt19937 rng(123);
    std::vector<long long> a(n);
    for(auto& x:a) x=rng()%(1<<20);
    struct Query { int l,r,i,x; };
    std::vector<Query> plan(q);
    for(auto& p:plan) {
        int l=rng()%n,r=rng()%n;
        if(l>r) std::swap(l,r);
        p={l,r+1,int(rng()%n),int(rng()%(1<<20))};
    }
    using Clock=std::chrono::steady_clock;
    auto start=Clock::now();
    D d(a);
    auto ready=Clock::now();
    long long ans=0;
    int t=0;
    for(auto [l,r,i,x]:plan) {
        if constexpr(rotate) {
            if(t%2) d.reverse(l,r);
            else ans+=d.kth(l,r,(r-l)/2);
        } else if constexpr(rank) {
            if constexpr(requires {d.erase(i);}) {
                if(t%4==0) d.insert(i,x);
                else if(t%4==2) d.erase(i);
                else ans+=d.kth(l,r,(r-l)/2);
            } else ans+=d.kth(l,r,(r-l)/2);
        } else if constexpr(requires {d.reverse(l,r);}) {
            if(t%2) d.reverse(l,r);
            else ans+=d.sum(l,r);
        } else {
            if(t%2) d.add(i,x);
            else ans+=d.sum(l,r);
        }
        ++t;
    }
    auto end=Clock::now();
    std::cerr<<std::chrono::duration<double,std::milli>(ready-start).count()<<" ms build, "
             <<std::chrono::duration<double,std::nano>(end-ready).count()/q<<" ns/op, checksum "<<ans<<"\n";
}
