#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"
#include "../../daily/data-structure/LazySegmentTree.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct F{long long a,b;};
struct S{long long value,len;};
int main(){
    std::cin.tie(nullptr)->sync_with_stdio(false);
    auto op=[](S x,S y){return S{(x.value+y.value)%mod,x.len+y.len};};
    auto map=[](F f,S s){return S{(f.a*s.value+f.b*s.len)%mod,s.len};};
    auto compose=[](F f,F g){return F{f.a*g.a%mod,(f.a*g.b+f.b)%mod};};
    int n,q;std::cin>>n>>q;
    std::vector<S> a(n);for(auto& s:a){std::cin>>s.value;s.len=1;}
    auto tree=eez::daily::make_lazy_segment_tree<F>(std::move(a),S{0,0},op,map,compose);
    for(;q--;){
        int t,l,r;std::cin>>t>>l>>r;
        if(t==0){F f;std::cin>>f.a>>f.b;tree.apply(l,r,f);}
        else std::cout<<tree.fold(l,r).value<<'\n';
    }
}
