// Reproduce benchmarks/results/wide_prefix_sum_epyc.csv (external ACL at the revision below).
// git clone https://github.com/atcoder/ac-library.git /tmp/acl; git -C /tmp/acl checkout 864245a00b00dd008d1abfdc239618fdb7d139da
// g++ -std=c++20 -O3 -DNDEBUG -march=native -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp -o /tmp/bench64
// g++ -std=c++20 -O3 -DNDEBUG -march=native -DWIDE_PREFIX_BENCH_U32 -I. -I/tmp/acl benchmarks/wide_prefix_sum.cpp -o /tmp/bench32
// taskset -c 2 /tmp/bench64 250000 5; taskset -c 2 /tmp/bench32 250000 5
// Both implementations use identical traces. Alternating order; warm-up excluded.
// Select an available core on your own machine. The CSV reports buffer sizes, not RSS.
#include "fast/data-structure/WidePrefixSum.hpp"
#include <atcoder/fenwicktree>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#ifdef WIDE_PREFIX_BENCH_U32
using U=std::uint32_t;
#else
using U=std::uint64_t;
#endif
struct Op {int l,r; U v;};
struct ACL {
    atcoder::fenwick_tree<U> tree;
    explicit ACL(const std::vector<U>& a):tree(int(a.size())) {
        for (int i=0;i<int(a.size());++i) tree.add(i,a[i]);
    }
    void add(int i,U d){tree.add(i,d);}
    U sum(int l,int r){return tree.sum(l,r);}
    U prefix_sum(int r){return tree.sum(0,r);}
};
template<class T> std::pair<double,U> run(const std::vector<U>& a,const std::vector<Op>& ops) {
    T tree(a); // Construction excluded for both implementations.
    U checksum=0;
    using Clock=std::chrono::steady_clock;
    auto t0=Clock::now();
    for (const auto& q:ops) {
        if(q.r<0) tree.add(q.l,q.v);
        else if(q.l<0) checksum+=tree.prefix_sum(q.r);
        else checksum+=tree.sum(q.l,q.r);
    }
    // Keep point updates live even in the update-only test.
    auto t1=Clock::now();
    checksum+=tree.prefix_sum(int(a.size()));
    return {std::chrono::duration<double,std::nano>(t1-t0).count()/ops.size(),checksum};
}
int main(int argc,char**argv) {
    int Q=argc>1?std::atoi(argv[1]):200000, reps=argc>2?std::atoi(argv[2]):5;
    if(Q<=0||reps<=0) return 1;
    std::cout<<"N,pattern,updates_pct,wide_ns,ACL_ns,ratio_ACL_over_wide,wide_bytes,ACL_payload_bytes,checksum\n";
    using Wide=eez::fast::WidePrefixSum<U>;
    for(int n:{4096,200000,1000000}) {
        std::mt19937_64 gen(8749383+n); std::vector<U>a(n); for(auto&v:a) v=gen();
        for(auto pattern:{"uniform","prefix","short","hot"}) for(int pct:{0,10,50,90,100}) {
            std::mt19937_64 rng(112039+n+pct);
            std::vector<Op> ops; ops.reserve(Q);
            for(int k=0;k<Q;++k) {
                bool write=rng()%100<(unsigned)pct;
                int l=rng()%n,r=rng()%n; U v=static_cast<U>(rng());
                switch(pattern[0]){
                case 'h': l=n/3+l%256; r=n/3+r%256; break;
                case 's': r=std::min(n-1,l+int(rng()%16)); break;
                }
                if(write) {ops.push_back({l,-1,v}); continue;}
                if(pattern[0]=='p') { ops.push_back({-1,r+1,0}); continue;}
                if(l>r) std::swap(l,r);
                ops.push_back({l,r+1,0});
            }
            std::vector<double>w,f; U check=0;
            for(int i=-1;i<reps;++i){
                std::pair<double,U> wt,ft;
                if(i&1){ft=run<ACL>(a,ops);wt=run<Wide>(a,ops);}
                else {wt=run<Wide>(a,ops);ft=run<ACL>(a,ops);}
                if(wt.second!=ft.second){std::cerr<<"checksum mismatch\n";return 2;}
                if(i>=0){w.push_back(wt.first);f.push_back(ft.first);} check=wt.second;
            }
            std::sort(w.begin(),w.end()); std::sort(f.begin(),f.end());
            std::cout<<n<<','<<pattern<<','<<pct<<','<<std::fixed<<std::setprecision(2)<<w[reps/2]<<','<<f[reps/2]<<','<<f[reps/2]/w[reps/2]<<','<<Wide(n).storage_bytes()<<','<<std::size_t(n)*sizeof(U)<<','<<check<<std::endl;
        }
    }
}
