#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum_large_array"
#include "../../daily/data-structure/SparseAffineRangeSum.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using M=eez::daily::ModInt<998244353>;
    std::uint64_t n,q;
    if(!(std::cin>>n>>q))return 0;
    eez::daily::SparseAffineRangeSum<M> s(n);
    while(q--){
        int type;std::uint64_t l,r;std::cin>>type>>l>>r;
        if(type==0){M a,b;std::cin>>a>>b;s.apply(l,r,a,b);}
        else std::cout<<s.sum(l,r)<<'\n';
    }
}
