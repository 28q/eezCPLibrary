#include "../fast/string/AlignmentHammingProfile.hpp"
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
using namespace std::chrono;
template<class T> static std::vector<int> brute(const std::vector<T>& a,const std::vector<T>& b) {
    std::vector<int> d(a.size()-b.size()+1);
    for(std::size_t s=0;s<d.size();++s){
        int k=0;
        for(std::size_t j=0;j<b.size();++j)k+=a[s+j]!=b[j];
        d[s]=k;
    }
    return d;
}
template<class T> static void bench(const char* label,int n,int m,int sigma,int mode) {
    std::vector<T> a(n),b(m);
    std::mt19937_64 rng(562913);
    for(auto* v:{&a,&b}) for(auto& x:*v) {
        auto id=rng()%sigma;
        if(mode==1 && rng()%3) id=0;
        x=T(mode==2 ? id*776627903u : id);
    }
    std::uint64_t check=0;
    std::vector<double> oft,ref;
    eez::fast::AlignmentHammingStats st;
    for(int it=0;it<5;++it) {
        std::vector<int> f,r;
        auto time=[](auto&& fn){auto s=steady_clock::now();fn();return duration<double,std::milli>(steady_clock::now()-s).count();};
        auto fast=[&]{oft.push_back(time([&]{f=eez::fast::alignment_hamming_profile(a,b,&st);}));};
        auto slow=[&]{ref.push_back(time([&]{r=brute(a,b);}));};
        if(it%2) {fast();slow();} else {slow();fast();}
        if(f!=r) throw std::runtime_error("oracle mismatch");
        for(auto z:f)check+=z;
    }
    std::sort(oft.begin(),oft.end());std::sort(ref.begin(),ref.end());
    std::cout<<label<<" n="<<n<<" m="<<m<<" direct-ms="<<ref[2]<<" profile-ms="<<oft[2]
        <<" ratio="<<ref[2]/oft[2]<<" sparse="<<st.sparse_symbols<<" dense="<<st.dense_symbols
        <<" direct="<<st.direct<<" checksum="<<check<<'\n';
}
int main() {
    bench<unsigned char>("small",64,17,4,0);
    bench<unsigned char>("dna",32768,12000,4,0);
    bench<unsigned char>("mid alphabet",24000,6000,32,0);
    bench<std::int64_t>("sparse-wide",24000,9500,10000,2);
    bench<std::int64_t>("mixed-heavy",20480,7200,500,1);
    bench<unsigned char>("two shifts",12000,11999,4,0);
    bench<unsigned char>("homogeneous",24000,8000,1,0);
}
