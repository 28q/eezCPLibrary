#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"
#include "../../daily/data-structure/SegmentTree.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct F{long long a,b;};
int main(){
    std::cin.tie(nullptr)->sync_with_stdio(false);
    auto then=[](F l,F r){return F{r.a*l.a%mod,(r.a*l.b+r.b)%mod};};
    int n,q;std::cin>>n>>q;
    std::vector<F> a(n);for(auto& [b,c]:a)std::cin>>b>>c;
    eez::daily::SegmentTree tree(std::move(a),F{1,0},then);
    for(;q--;){
        int t,l;std::cin>>t>>l;
        if(t==0){F f;std::cin>>f.a>>f.b;tree.set(l,f);}
        else{int r;long long x;std::cin>>r>>x;const auto f=tree.fold(l,r);std::cout<<(f.a*x+f.b)%mod<<'\n';}
    }
}
