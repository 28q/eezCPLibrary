#include "../daily/string/LongestBudgetAlignment.hpp"
#include <array>
#include <cassert>
#include <random>
#include <string>
#include <vector>
using namespace eez::daily;
using U=std::uint64_t;
using Z=std::size_t;
constexpr U top=std::numeric_limits<U>::max();

template<class Score>
LongestBudgetAlignment oracle(Z n,Z m,U budget,Score score) {
    LongestBudgetAlignment best;
    for (Z a=0;a<n;++a) for (Z b=0;b<m;++b) {
        U sum=0;
        for (Z k=0;k<std::min(n-a,m-b);++k) {
            const U w=score(a+k,b+k);
            if (w>top-sum) break;
            sum+=w;
            if (sum>budget) break;
            if (k+1>best.length) best={a,b,k+1,sum};
        }
    }
    return best;
}
void same(LongestBudgetAlignment a,LongestBudgetAlignment b) {
    assert(a.first==b.first && a.second==b.second && a.length==b.length && a.cost==b.cost);
}
int main() {
    std::mt19937 rng(9244);
    for (int t=0;t<6800;++t) {
        const Z n=rng()%20,m=rng()%21;
        const U budget=t%3==0?top: t%3==1?top/2:rng()%42;
        std::vector<U> w(n*m);
        for (auto& v:w) {
            const std::array<U,7> choices={0,1,7,19,top-4,top/2,top};
            v=choices[rng()%choices.size()];
        }
        auto score=[&](Z i,Z j){return w[i*m+j];};
        same(longest_budget_alignment(n,m,budget,score),oracle(n,m,budget,score));
        std::vector<int> a(n),b(m);
        for (auto& x:a) x=int(rng()%6)-3;
        for (auto& x:b) x=int(rng()%6)-3;
        same(longest_mismatch_alignment(a,b,budget),oracle(n,m,budget,[&](Z i,Z j){return a[i]!=b[j];}));
    }
    try { longest_budget_alignment(1,1,0,[](Z,Z){return -1;}); assert(false); }
    catch (const std::invalid_argument&) {}
    const auto wide=longest_budget_alignment(2,2,top,[](Z i,Z j){return i==j?top:0;});
    assert(wide.first==0 && wide.second==0 && wide.length==1 && wide.cost==top);
    const auto stress=longest_mismatch_alignment(std::string(22000,'a'),std::string(1300,'a'),0);
    assert(stress.length==1300 && stress.first==0 && stress.second==0 && stress.cost==0);
}
