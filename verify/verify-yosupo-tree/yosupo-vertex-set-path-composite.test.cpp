#define PROBLEM "https://judge.yosupo.jp/problem/vertex_set_path_composite"
#include "../../daily/tree/HeavyLightDecomposition.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <iostream>

using Mint=eez::daily::ntt998::mint;
struct Affine { Mint scale=1,offset=0; };
static Affine then(Affine a,Affine b) {
    return {b.scale*a.scale,b.scale*a.offset+b.offset};
}
struct Entry { Affine forward,backward; };
static Entry combine(Entry a,Entry b) {
    return {then(a.forward,b.forward),then(b.backward,a.backward)};
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    auto affine=[] {
        int a,b;
        std::cin>>a>>b;
        return Affine{Mint(a),Mint(b)};
    };
    std::vector<Affine> a(n);
    for(auto& f:a) f=affine();
    std::vector<std::pair<int,int>> edges(n-1);
    for(auto& [u,v]:edges) std::cin>>u>>v;
    eez::daily::HeavyLightDecomposition h(n,edges);
    int base=1;
    while(base<n) base*=2;
    std::vector<Entry> tree(2*base);
    for(int v=0;v<n;++v) tree[base+h.position(v)]={a[v],a[v]};
    for(int i=base-1;i;--i) tree[i]=combine(tree[2*i],tree[2*i+1]);
    auto query=[&](int l,int r) {
        Entry left{},right{};
        for(l+=base,r+=base;l<r;l/=2,r/=2) {
            if(l%2) left=combine(left,tree[l++]);
            if(r%2) right=combine(tree[--r],right);
        }
        return combine(left,right);
    };
    while(q--) {
        int type,u;
        std::cin>>type>>u;
        if(type==0) {
            auto f=affine();
            int i=base+h.position(u);
            tree[i]={f,f};
            while(i/=2) tree[i]=combine(tree[2*i],tree[2*i+1]);
        } else {
            int v,x;
            std::cin>>v>>x;
            Affine f;
            h.for_each_path(u,v,[&](eez::daily::HeavyLightDecomposition::Segment s){
                auto piece=query(s.l,s.r);
                f=then(f,s.reversed?piece.backward:piece.forward);
            });
            std::cout<<(f.scale*Mint(x)+f.offset).val()<<'\n';
        }
    }
}
