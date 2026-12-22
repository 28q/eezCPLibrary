#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using V = std::vector<std::int64_t>;
using I = __int128_t;
std::pair<V,V> input(int n, int m, int mode, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    const auto fill = [&](int len, int kind, std::int64_t base) {
        V z;
        z.reserve(len);
        for (int v=0; int(z.size())<len; ++v) {
            int f;
            if (kind==0) f=v<3000?17:v<7000?12:v<12000?8:v<20000?5:2;
            else if (kind==1) f=1+rng()%7;
            else if (kind==2) f=v<2300?22:v<5100?6:v<9000?11:v<11000?2:v<15400?4:1;
            else if (kind==3) f=v<2100?20:v<5000?0:v<8000?10:v<9500?4:v<11000?0:2;
            else f=v<1500?37:v<2500?24:v<8000?12:v<10000?4:2;
            for (int t=0;t<f && int(z.size())<len;++t) z.push_back(base+v);
        }
        return z;
    };
    switch (mode) {
        case 0: return {fill(n,0,-136020),fill(m,1,-170)};
        case 1: return {fill(n,1,-136020),fill(m,1,-170)};
        case 2: return {fill(n,1,-136020),fill(m,2,-170)};
        case 3: return {fill(n,3,INT64_MIN+1000),fill(m,1,INT64_MIN+2000)};
        case 4: return {fill(n,0,-136020),fill(m,4,-170)};
        case 5: return {fill(n,4,-136020),fill(m,0,-170)};
        case 6: return {fill(n,3,INT64_MAX-3'000'000),fill(m,0,INT64_MAX-2'000'000)};
        default: throw std::invalid_argument("unlisted benchmark fixture");
    }
}
}

int main(int argc, char** argv) {
    if (argc!=5) return 1;
    const int n=std::stoi(argv[1]),m=std::stoi(argv[2]),mode=std::stoi(argv[3]);
    const auto seed=std::stoull(argv[4]);
    if (n<=0 || m<=0 || n>2'000'000 || m>2'000'000 || mode<0 || mode>6) return 2;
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
