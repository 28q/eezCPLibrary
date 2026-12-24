// Example: c++ -std=c++20 -O2 benchmarks/binary_adjacent_swap_flip.cpp && ./a.out
#include "../daily/string/BinaryAdjacentSwapFlip.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

void run(const char* name,const std::string& p,const std::string& q,std::uint64_t a,std::uint64_t b) {
    using namespace eez::daily;
    using clock=std::chrono::steady_clock;
    std::vector<double> tc,tp;
    std::size_t blocks=0;std::uint64_t cost=0;
    for(int rep=0;rep<7;++rep) {
        auto start=clock::now();
        auto c=binary_adjacent_swap_flip_cost(p,q,a,b).value();
        auto mid=clock::now();
        auto h=binary_adjacent_swap_flip_plan(p,q,a,b).value();
        auto end=clock::now();
        if(c!=h.cost)throw std::logic_error("cost/plan mismatch");
        tc.push_back(std::chrono::duration<double,std::milli>(mid-start).count());
        tp.push_back(std::chrono::duration<double,std::milli>(end-mid).count());
        blocks=h.turn_off.size()+h.slides.size()+h.turn_on.size();cost=c;
    }
    std::sort(tc.begin(),tc.end());std::sort(tp.begin(),tp.end());
    std::cout << name << ": cost=" << cost << ", blocks=" << blocks
              << ", cost_ms=" << tc[3] << ", plan_ms=" << tp[3] << '\n';
}
int main() {
    constexpr std::size_t n=200000;
    std::string p(n,'0'),q=p;
    std::mt19937_64 rng(3583);
    for(std::size_t i=0;i<n;++i) {
        if(rng()&1U)p[i]='1';
        if(rng()&1U)q[i]='1';
    }
    std::cout << std::fixed << std::setprecision(2);
    run("random",p,q,13,27);
    const std::string zeros(n/2,'0'),ones(n/2,'1');
    run("long dense crossing",ones+zeros,zeros+ones,1,std::numeric_limits<std::uint64_t>::max());
    run("mixed partial crossing",ones+zeros,zeros+ones,1,50);
}
