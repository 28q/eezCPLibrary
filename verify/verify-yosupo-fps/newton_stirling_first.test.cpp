#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind"
#include <iostream>
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/NewtonBasisPlan.hpp"
int main(){
    using namespace eez::daily;
    using ntt998::mint;
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n;
    if(!(std::cin>>n) || n<0)return 1;
    std::vector<mint> nodes(n+1),a(n+1);a[n]=1;
    for(int i=0;i<=n;++i)nodes[i]=i;
    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);
    const auto b=plan.to_monomial(a);
    for(int i=0;i<=n;++i)std::cout<<b[i].val()<<(i==n?'\n':' ');
}
