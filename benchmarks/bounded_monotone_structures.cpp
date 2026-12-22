#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main(int argc,char** argv) {
    using I=__int128_t;
    using V=std::vector<std::int64_t>;
    if (argc!=5) return 1;
    const int n=std::stoi(argv[1]),m=std::stoi(argv[2]),mode=std::stoi(argv[3]);
    if (n<=0||m<=0||n>2'000'000||m>2'000'000||mode<0||mode>3) return 2;
    const auto seed=std::stoull(argv[4]);
    std::mt19937_64 rng(seed);
    const auto make=[&](int size,int block){
        V v(size,mode==3?INT64_MAX-900'000'000:-378198);
        if(mode<2){
            for(int i=1;i<size;++i)
                v[i]=v[i-1]+int(rng()%11)+(i&1?150:mode==0?1:148);
        }else{
            for(int i=1;i<size;){
                const int len=block/2+int(rng()%unsigned(block));
                const int slope=int(rng()%401);
                for(int j=0;j<len&&i<size;++j,++i)v[i]=v[i-1]+slope;
            }
        }
        return v;
    };
    const auto a=make(n,1703),b=make(m,1829);
    const auto start=std::chrono::steady_clock::now();
    const auto out=eez::fast::bounded_monotone_min_plus(a,b);
    const auto done=std::chrono::steady_clock::now();
    for(int t=0;t<=240;++t){
        const int k=int(std::int64_t(t)*(n+m-2)/240);
        I v=I(1)<<110;
        for(int i=std::max(0,k+1-m);i<std::min(k+1,n);++i)v=std::min(v,I(a[i])+b[k-i]);
        if(out[k]!=v)return 3;
    }
    std::uint64_t check=0;
    for(I v:out)check=check*199999997+std::uint64_t(v);
    std::cout<<n<<','<<m<<','<<mode<<','<<seed<<','
             <<std::chrono::duration<double>(done-start).count()<<','<<check<<'\n';
}
