#define PROBLEM "https://judge.yosupo.jp/problem/persistent_range_affine_range_sum"
#include "../../daily/data-structure/PersistentRangeFold.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <iostream>

using Mint=eez::daily::ntt998::mint;
struct Affine { Mint scale,offset; };
static Mint sum(Mint a,Mint b) { return a+b; }
static Mint map(Affine a,Mint x,int len) { return a.scale*x+a.offset*Mint(len); }
static Affine compose(Affine a,Affine b) {
    return {a.scale*b.scale,a.scale*b.offset+a.offset};
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<Mint> initial(n);
    for(auto& x:initial) {
        int a;
        std::cin>>a;
        x=Mint(a);
    }
    eez::daily::PersistentRangeFold<Mint,Affine,decltype(&sum),decltype(&map),decltype(&compose)>
        tree(initial,Mint{},sum,map,compose);
    std::vector<std::size_t> versions(q+1);
    for(int i=1;i<=q;++i) {
        int type,k,l,r;
        std::cin>>type>>k;
        if(type==0) {
            int b,c;
            std::cin>>l>>r>>b>>c;
            versions[i]=tree.apply(versions[k+1],l,r,{Mint(b),Mint(c)});
        } else if(type==1) {
            int s;
            std::cin>>s>>l>>r;
            versions[i]=tree.splice(versions[k+1],versions[s+1],l,r);
        } else {
            std::cin>>l>>r;
            std::cout<<tree.fold(versions[k+1],l,r).val()<<'\n';
        }
    }
}
