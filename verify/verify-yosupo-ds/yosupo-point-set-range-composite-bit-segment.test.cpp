#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite"
#include "../../fast/data-structure/BitSegmentTree.hpp"
#include <iostream>
#include <vector>
struct Affine{unsigned a,b;};
constexpr unsigned P=998244353;
Affine concat(Affine f,Affine g){
    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};
}
Affine identity(){return {1,0};}
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,q;std::cin>>n>>q;
    std::vector<Affine> a(n);
    for(auto& f:a)std::cin>>f.a>>f.b;
    eez::fast::BitSegmentTree<Affine,concat,identity> tree(a);
    while(q--){
        int t,l;unsigned r,x;std::cin>>t>>l>>r>>x;
        if(!t)tree.set(l,{r,x});
        else{const auto f=tree.prod(l,static_cast<int>(r));std::cout<<(1ull*x*f.a+f.b)%P<<'\n';}
    }
}
