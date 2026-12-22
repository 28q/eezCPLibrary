#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {
using V = std::vector<std::int64_t>;
using I = __int128_t;

std::pair<V,V> input(int n, int m, int which, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    const auto periodic = [&](int len, int p, int slope, int phase) {
        V a(len), base(p);
        for (auto& v : base) v = std::int64_t(rng()%371);
        for (int i=0; i<len; ++i) a[i] = -17820LL + std::int64_t(slope)*i + base[(i+phase)%p];
        return a;
    };
    if (which == 0) return {periodic(n,419,601,0),periodic(m,443,601,32)};
    if (which == 1) return {periodic(n,391,601,0),periodic(m,493,601,19)};
    if (which == 2) return {periodic(n,461,601,0),periodic(m,467,662,17)};
    if (which == 3) return {periodic(n,n,601,0),periodic(m,43,662,13)};
    if (which == 4) return {periodic(n,43,601,12),periodic(m,m,662,0)};
    if (which == 5) {
        auto a=periodic(n,419,601,0),b=periodic(m,443,601,32);
        ++a.back();++b.back();
        return {std::move(a),std::move(b)};
    }
    if (which == 6) return {periodic(n,n,601,0),periodic(m,m,601,0)};
    if (which == 7) return {periodic(n,17,601,0),periodic(m,17,601,0)};
    return {periodic(n,1409,601,23),periodic(m,1451,601,29)};
}
}

int main(int argc,char** argv) {
    if (argc!=5) return 1;
    const int n=std::stoi(argv[1]),m=std::stoi(argv[2]),mode=std::stoi(argv[3]);
    const auto seed=std::stoull(argv[4]);
    if(n<=0 || m<=0 || n>2'000'000 || m>2'000'000 || mode<0 || mode>8)return 2;
    const auto [a,b]=input(n,m,mode,seed);
    const auto start=std::chrono::steady_clock::now();
    const auto c=eez::fast::bounded_monotone_min_plus(a,b);
    const auto stop=std::chrono::steady_clock::now();
    for (int t=0;t<=240;++t) {
        const int k=int(std::int64_t(t)*(n+m-2)/240);
        I best=I(1)<<100;
        for (int i=std::max(0,k+1-m);i<std::min(n,k+1);++i) best=std::min(best,I(a[i])+b[k-i]);
        if (c[k]!=best) return 3;
    }
    std::uint64_t digest=0;
    for (I v:c) digest=digest*199999997+std::uint64_t(v);
    std::cout<<n<<','<<m<<','<<mode<<','<<seed<<','
             <<std::chrono::duration<double>(stop-start).count()<<','<<digest<<'\n';
}
