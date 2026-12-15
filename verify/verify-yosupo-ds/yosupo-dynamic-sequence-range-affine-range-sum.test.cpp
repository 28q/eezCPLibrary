#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum"
#include "../../daily/data-structure/DynamicSequenceFold.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <iostream>

using Mint=eez::daily::ntt998::mint;
struct Affine { Mint scale,shift; };
static Mint add(Mint a,Mint b) {return a+b;}
static Mint map(Affine a,Mint value,int len) {return a.scale*value+a.shift*Mint(len);}
static Affine compose(Affine a,Affine b) {
    return {a.scale*b.scale,a.scale*b.shift+a.shift};
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<Mint> initial(n);
    for(auto& a:initial) {
        int x;
        std::cin>>x;
        a=Mint(x);
    }
    eez::daily::DynamicSequenceFold<Mint,Affine,decltype(&add),decltype(&map),decltype(&compose)>
        seq(initial,Mint{},add,map,compose);
    while(q--) {
        int type,l,r;
        std::cin>>type>>l;
        if(type==1) { seq.erase(l); continue; }
        std::cin>>r;
        if(type==0) seq.insert(l,Mint(r));
        else if(type==2) seq.reverse(l,r);
        else if(type==3) {
            int b,c;
            std::cin>>b>>c;
            seq.apply(l,r,{Mint(b),Mint(c)});
        } else std::cout<<seq.fold(l,r).val()<<'\n';
    }
}
