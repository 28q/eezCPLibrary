#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

// Compile this unchanged driver against either header version for an A/B run:
// g++ -std=c++20 -O2 -I<checkout> bounded_monotone_paper.cpp -o bench
// bench 200000 199997 irregular 278351 [paper|default]
// bench 16384 16384 jump 278351 default
int main(int argc,char** argv) {
    using S=std::int64_t;using I=__int128_t;using V=std::vector<S>;
    const int n=argc>1?std::atoi(argv[1]):4096,m=argc>2?std::atoi(argv[2]):n;
    const std::string shape=argc>3?argv[3]:"irregular",route=argc>5?argv[5]:"paper";
    if(n<=0||m<=0||n>100000000||m>100000000 ||
       (shape!="irregular"&&shape!="jump"&&shape!="terminal") ||
       (route!="paper"&&route!="default")) return 2;
    std::mt19937_64 rng(argc>4?std::strtoull(argv[4],nullptr,10):278351);
    const auto generate=[&](int len,int t) {
        V v(len);
        if(shape=="irregular") {
            for(int i=1;i<len;++i) {
                const S r=S(rng()%((t%4)+3));
                const S inc=t==3?(i%7==2?4:0)+(i%19<8?r:0):((i/23)%2?1+r:2+r);
                v[i]=v[i-1]+inc;
            }
            if(v.back()) {const S hi=v.back();for(S& x:v)x=S(I(x)*n/hi);}
        } else for(int i=0;i<len;++i) {
            v[i]=2*S(i)+S(rng()%3);
            if(shape=="jump"?i>=7*len/8:i==len-1)v[i]+=len;
        }
        return v;
    };
    V a=generate(n,3),b=generate(m,6);
    const auto offset=std::numeric_limits<S>::max()-b.back();
    for(S& x:a)x+=std::numeric_limits<S>::min();
    for(S& x:b)x+=offset;
    const std::clock_t cpu=std::clock();const auto wall=std::chrono::steady_clock::now();
    const auto c=route=="paper"?eez::fast::bounded_monotone_min_plus_paper(a,b)
                               :eez::fast::bounded_monotone_min_plus(a,b);
    const auto ns=std::chrono::duration<double>(std::chrono::steady_clock::now()-wall).count();
    const double seconds=double(std::clock()-cpu)/CLOCKS_PER_SEC;
    for(int t=0;t<137;++t) {
        const int k=t<97?int(rng()%c.size()):int((std::int64_t(t)-97)*(n+m-2)/39);
        I want=I(1)<<100;
        for(int i=std::max(0,k+1-m);i<=std::min(n-1,k);++i)
            want=std::min(want,I(a[i])+b[k-i]);
        if(c[k]!=want)return 3;
    }
    for(int t=0;t<32;++t) {
        const I threshold=c[rng()%c.size()]-int(rng()%2);
        int j=m-1,last=-1;
        for(int i=0;i<n&&j>=0;++i) {
            while(j>=0 && I(a[i])+b[j]>threshold)--j;
            if(j>=0)last=std::max(last,i+j);
        }
        if(last!=int(std::upper_bound(c.begin(),c.end(),threshold)-c.begin())-1)return 4;
    }
    std::uint64_t hash=0;for(I z:c)hash=hash*1000000007ULL+std::uint64_t(z)+std::uint64_t(__uint128_t(z)>>64);
    std::cout<<route<<" "<<shape<<" "<<n<<"x"<<m<<" cpu="<<seconds<<" wall="<<ns<<" hash="<<hash<<" checks=137+32\n";
}
