#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_matrix"
#include "../../fast/linear-algebra/CyclicBlocks.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n;std::uint64_t k;if(!(std::cin>>n>>k))return 1;
 using Mint=eez::daily::ntt998::mint;using D=eez::fast::CyclicBlocks<Mint>;
 D::Matrix a(n,D::Vector(n));for(auto& row:a)for(auto& x:row){int v;std::cin>>v;x=Mint(v);}
 D d(a);auto p=d.power(k);for(auto& row:p){for(int j=0;j<n;++j)std::cout<<row[j].val()<<(j==n-1?'\n':' ');}
}
