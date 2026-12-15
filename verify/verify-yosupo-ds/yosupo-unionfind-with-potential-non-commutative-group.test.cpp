#define PROBLEM "https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group"
#include "../../daily/data-structure/RollbackPotentialDSU.hpp"

#include <array>
#include <iostream>

using Matrix=std::array<long long,4>;
constexpr long long mod=998244353;
static Matrix mul(const Matrix& a,const Matrix& b) {
    return {(a[0]*b[0]+a[1]*b[2])%mod,(a[0]*b[1]+a[1]*b[3])%mod,
            (a[2]*b[0]+a[3]*b[2])%mod,(a[2]*b[1]+a[3]*b[3])%mod};
}
static Matrix inv(const Matrix& a) {
    return {a[3],(mod-a[1])%mod,(mod-a[2])%mod,a[0]};
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    const Matrix id{1,0,0,1};
    eez::daily::RollbackPotentialDSU d(n,id,mul,inv);
    while (q--) {
        int type,u,v;
        std::cin>>type>>u>>v;
        if(type==0) {
            Matrix x;
            for(auto& a:x) std::cin>>a;
            auto t=d.snapshot();
            bool accepted=d.impose(u,v,x);
            if(!accepted) d.rollback(t);
            std::cout<<int(accepted)<<'\n';
        } else {
            auto x=d.relation(u,v);
            if(!x) std::cout<<"-1\n";
            else for(int i=0;i<4;++i) std::cout<<(*x)[i]<<(i==3?'\n':' ');
        }
    }
}
