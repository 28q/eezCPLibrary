#include "../fast/string/AlignmentHammingProfile.hpp"
#include "../daily/string/PackedBinaryHamming.hpp"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using Clock=std::chrono::steady_clock;
static double med(std::vector<double> t) { std::sort(t.begin(),t.end());return t[t.size()/2]; }
static auto ms(Clock::time_point t) { return std::chrono::duration<double,std::milli>(Clock::now()-t).count(); }

static void bench(int n,int m,bool skew) {
    std::mt19937 rng(631613);
    std::string a(n,'0'),b(m,'0');
    for(auto* z:{&a,&b}) for(char& x:*z) if(rng()%(skew?24:2)==0) x='1';
    std::vector<double> x,y;
    eez::fast::AlignmentHammingStats stats;
    for(int i=0;i<5;++i) {
        std::vector<int> p,r;
        auto fast=[&]{auto s=Clock::now();
                      p=eez::fast::alignment_hamming_profile(a,b,&stats);x.push_back(ms(s));};
        auto mixed=[&]{
            auto start=Clock::now();
            const eez::daily::PackedBinaryHamming u(a),v(b);
            r.resize(n-m+1);
            for(int s=0;s<=n-m;++s) r[s]=int(u.distance(s,v,0,m));
            y.push_back(ms(start));
        };
        if(i&1) { fast();mixed(); } else { mixed();fast(); }
        if(p!=r) std::abort();
    }
    std::cout<<"binary n="<<n<<" m="<<m<<" skew="<<skew<<" packed daily "<<med(y)
             <<" ms vs fast "<<med(x)<<" ms "<<med(y)/med(x)<<"x sparse="<<stats.sparse_symbols
             <<" dense="<<stats.dense_symbols<<" direct="<<stats.direct<<" homogeneous="<<stats.homogeneous<<'\n';
}
int main() {
    for(auto [n,m]:std::vector<std::pair<int,int>>{{1024,64},{32768,1024},{32768,12000},{100000,30000}})
        for(bool s:{false,true}) bench(n,m,s);
}
