#include "../daily/algorithm/PancakePrefixRearrangement.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

int main() {
    using namespace eez::daily::pancake_prefix_detail;
    using Clock = std::chrono::steady_clock;
    std::cout << "n direct_ms path_ms flips\n";
    for (int n : {512,2048,4096,8192,16384,32768,65536,200000}) {
        std::array<double,3> naive{}, tree{};
        std::size_t flips = 0;
        for (int rep=0; rep<3; ++rep) {
            std::mt19937 rng(20261224+n+rep);
            std::vector<int> target(n); std::iota(target.begin(),target.end(),0);
            std::shuffle(target.begin(),target.end(),rng);
            std::vector<int> a,b;
            auto time = [&](auto f) {
                const auto t = Clock::now(); f();
                return std::chrono::duration<double,std::milli>(Clock::now()-t).count();
            };
            auto A = [&]{ if(n<=65536) naive[rep]=time([&]{a=direct(target);}); };
            auto B = [&]{ tree[rep]=time([&]{b=path(target);}); };
            if(rep%2) {B(); A();} else {A(); B();}
            if(n<=65536 && a!=b) return 1;
            flips=b.size();
        }
        std::sort(tree.begin(),tree.end()); std::sort(naive.begin(),naive.end());
        std::cout<<n<<" ";
        if(n<=65536) std::cout<<naive[1]; else std::cout<<"-";
        std::cout<<" "<<tree[1]<<" "<<flips<<"\n";
    }
}
