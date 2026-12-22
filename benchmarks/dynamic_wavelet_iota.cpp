#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
using U=std::uint64_t;
using Clock=std::chrono::steady_clock;
double cpu_ms(){
    timespec t{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t))throw std::runtime_error("CPU clock unavailable");
    return double(t.tv_sec)*1000+double(t.tv_nsec)*1e-6;
}
template<class T>
std::vector<T> materialized(int n){
    std::vector<T> a(static_cast<std::size_t>(n));
    for(int i=0;i<n;++i)a[i]=T(i);
    return a;
}

template<class T,int Width>
void probe(std::string_view name,int n,int repeats){
    if(const char* filter=std::getenv("EEZ_WM_IOTA_FILTER");filter&&std::string_view(filter).find(name)==std::string_view::npos)return;
    const auto initial=materialized<T>(n);
    const int rounds=std::getenv("EEZ_WM_IOTA_ROUNDS")?std::stoi(std::getenv("EEZ_WM_IOTA_ROUNDS")):7;
    for(int rep=0;rep<rounds;++rep)for(int off=0;off<3;++off){
        const int mode=(rep+off)%3;
        std::vector<eez::DynamicWaveletMatrix<T,Width>> all(static_cast<std::size_t>(repeats));
        const auto c=cpu_ms();const auto t=Clock::now();
        for(auto& w:all){
            if(mode==0)w.build(materialized<T>(n));
            else if(mode==1)w.build(initial);
            else w.build_iota(n);
        }
        const auto stop=Clock::now();const auto cpu=(cpu_ms()-c)/repeats;
        const auto wall=std::chrono::duration<double,std::milli>(stop-t).count()/repeats;
        U digest=0;
        for(const auto& w:all){
            if(w.size()!=n)throw std::logic_error("length mismatch");
            for(int i=0;i<16&&n;++i){
                const int p=int((U(i)*U(n-1))/15);
                const T x=w.access(p);
                const auto s=w.select(T(p),0);
                const T k=w.kth_smallest(0,n,p);
                const int cnt=w.rank(T(p),p,n);
                if(x!=T(p)||s!=p||k!=T(p)||cnt!=1)throw std::logic_error("query mismatch");
                digest=digest*1729382256910270467ULL+U(x)+U(k)+U(s)+U(cnt);
            }
        }
        std::cout<<name<<" n="<<n<<" rep="<<rep<<" mode="<<mode
                 <<" cpu="<<cpu<<" wall="<<wall<<" digest="<<digest<<"\n";
    }
}
}
int main(){
    volatile int tiny_length=2;
    probe<unsigned,1>("W1-tiny",tiny_length,128);
    probe<int,31>("W31-small",63,64);
    probe<std::uint64_t,64>("W64-small",65,48);
    probe<int,31>("W31-medium",7777,5);
    probe<int,31>("W31-180k",180013,1);
    probe<std::uint64_t,64>("W64-180k",180013,1);
    probe<int,31>("W31-prepow",262143,1);
    probe<int,31>("W31-pow",262144,1);
    probe<int,31>("W31-postpow",262145,1);
    probe<int,31>("W31-1M",1000003,1);
    probe<std::uint64_t,64>("W64-1M",1000003,1);
}
