#include "../daily/data-structure/SmallAlphabetRangeLIS.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

int capped_strict(std::span<const int> a,int sigma) {
    std::array<int,32> tails;
    int n=0;
    for (auto x:a) {
        auto p=std::lower_bound(tails.begin(),tails.begin()+n,x);
        *p=x;
        if (p==tails.begin()+n && ++n==sigma) break;
    }
    return n;
}

int main() {
    using eez::daily::LisOrder;
    using eez::daily::SmallAlphabetRangeLIS;
    using Clock=std::chrono::steady_clock;
    using Ms=std::chrono::duration<double,std::milli>;
    constexpr int n=120000,operations=2400;
    struct Step { int i,l,r,x; };
    std::cout<<"sigma,mode,width,matrix_mib,build_ms,index_ms,direct_ms,capped_strict_ms,checksum\n";
    for(int sigma:{4,8,16,32}) for(auto mode:{LisOrder::strict,LisOrder::nondecreasing}) {
        for(bool wide:{false,true}) {
            std::mt19937 rng(320117);
            std::vector<int> values(n);
            for(auto& x:values) x=static_cast<int>(rng()%sigma);
            std::vector<Step> steps;
            for(int t=0;t<operations;++t) {
                const int w=wide?7500+static_cast<int>(rng()%52501):1+static_cast<int>(rng()%48);
                const int l=static_cast<int>(rng()%(n-w+1));
                steps.push_back({t%5==0?static_cast<int>(rng()%n):-1,l,l+w,static_cast<int>(rng()%sigma)});
            }
            auto start=Clock::now();
            SmallAlphabetRangeLIS ds(values,sigma,mode);
            const double build=Ms(Clock::now()-start).count();
            auto fast_direct_values=values;
            std::uint64_t index=0,direct=0;
            start=Clock::now();
            for(const auto& [i,l,r,x]:steps) {
                if(i>=0) ds.set(i,x);
                else index+=ds.query(l,r);
            }
            const double a=Ms(Clock::now()-start).count();
            start=Clock::now();
            for(const auto& [i,l,r,x]:steps) {
                if(i>=0) values[i]=x;
                else direct+=eez::daily::lis_length(std::span<const int>(values).subspan(l,r-l),mode);
            }
            const double b=Ms(Clock::now()-start).count();
            if(index!=direct) throw std::runtime_error("timed checksums differ");
            double capped=-1;
            if (mode==LisOrder::strict) {
                std::uint64_t checked=0;
                start=Clock::now();
                for(const auto& [i,l,r,x]:steps) {
                    if(i>=0) fast_direct_values[i]=x;
                    else checked+=capped_strict(std::span<const int>(fast_direct_values).subspan(l,r-l),sigma);
                }
                capped=Ms(Clock::now()-start).count();
                if(index!=checked) throw std::runtime_error("early-stop checksum differs");
            }
            std::cout<<sigma<<','<<(mode==LisOrder::strict?"strict":"weak")<<','<<(wide?"wide":"short")
                <<','<<std::fixed<<std::setprecision(3)
                <<ds.matrix_entries()*sizeof(int)/1048576.0<<','<<build<<','<<a<<','<<b<<','<<capped<<','<<index<<'\n';
        }
    }
}
