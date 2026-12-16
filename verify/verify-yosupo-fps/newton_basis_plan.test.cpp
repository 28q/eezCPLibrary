#define PROBLEM "https://judge.yosupo.jp/problem/conversion_from_monomial_basis_to_newton_basis"
#include <iostream>
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/NewtonBasisPlan.hpp"
int main(){
    using namespace eez::daily;
    using ntt998::mint;
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n;
    if(!(std::cin>>n)||n<0)return 1;
    std::vector<mint> a(n),nodes(n);
    for(auto* v:{&a,&nodes})for(auto& x:*v){int y;if(!(std::cin>>y))return 1;x=y;}
    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);
    const auto out=plan.to_newton(a);
    for(int i=0;i<n;++i){
        if(i)std::cout<<' ';
        std::cout<<out[i].val();
    }
    std::cout<<'\n';
}
