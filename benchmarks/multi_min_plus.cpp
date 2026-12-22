#include "../fast/convolution/MultiMinPlus.hpp"
#include <chrono>
#include <iostream>
#include <string>

using namespace eez::fast;
using F = std::vector<std::vector<long long>>;
using M = MultiMinPlusMode;
using Clock = std::chrono::steady_clock;

static void run(const std::string& label, const F& f) {
    std::cout << label << " n=" << f.size() << " B=" << f[0].size()-1;
    std::vector<long long> want;
    for (auto m : {M::Naive,M::Deterministic,M::Randomized,M::Auto}) {
        std::vector<double> times;
        for (int i=0; i<3; ++i) {
            auto t = Clock::now();
            auto got = multi_min_plus(f,m,123+i);
            times.push_back(std::chrono::duration<double,std::milli>(Clock::now()-t).count());
            if (want.empty()) want=got;
            if (want!=got) throw std::runtime_error("benchmark mismatch");
        }
        std::sort(times.begin(),times.end());
        std::cout << " " << times[1] << std::flush;
    }
    std::cout << "\n";
}

int main() {
    std::mt19937 rng(20261222);
    std::cout << "milliseconds (median of 3): Naive Deterministic Randomized Auto\n";
    for (auto [n,b] : {std::pair{64,8}, {2048,8}, {384,32}, {200,80}}) {
        F f(n,std::vector<long long>(b+1));
        for (auto& a:f) for (auto& x:a) x=int(rng()%20001)-10000;
        run("dense",f);
    }
    F f(768,std::vector<long long>(17));
    for (auto& a:f) {
        long long step=-10;
        for (int i=1; i<=16; ++i) { step+=rng()%4; a[i]=a[i-1]+step; }
    }
    run("convex",f);
    for (auto& a:f) {
        std::fill(a.begin(),a.end(),multi_min_plus_inf);
        a[0]=0;
        a[1+rng()%16]=int(rng()%100);
    }
    run("two-choice",f);
    for (int i=0; i<192; ++i) for (auto& x:f[i]) x=int(rng()%201)-100;
    run("mixed",f);
}
