#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_point_get"
#include "../../daily/data-structure/DualSegmentTree.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct F{long long a,b;};
int main(){
    std::cin.tie(nullptr)->sync_with_stdio(false);
    auto map=[](F f,long long x){return (f.a*x+f.b)%mod;};
    auto compose=[](F f,F g){return F{f.a*g.a%mod,(f.a*g.b+f.b)%mod};};
    int n,q;std::cin>>n>>q;
    std::vector<long long> a(n);for(auto& x:a)std::cin>>x;
    auto tree=eez::daily::make_dual_segment_tree<F>(std::move(a),map,compose);
    for(;q--;){
        int t,l;std::cin>>t>>l;
        if(t==0){int r;F f;std::cin>>r>>f.a>>f.b;tree.apply(l,r,f);}
        else std::cout<<tree.get(l)<<'\n';
    }
}
