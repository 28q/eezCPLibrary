#define PROBLEM "https://judge.yosupo.jp/problem/partition_function"
#define PARTITIONS
#include "../../fast/fps/EulerProduct.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 using Z=eez::daily::ntt998::mint;auto conv=[](const auto&x,const auto&y){return eez::daily::ntt998::convolution(x,y);};using D=eez::fast::EulerProduct<Z,decltype(conv)>;
 int n,t;std::cin>>n;std::vector<D::Factor> f;
#ifdef PARTITIONS
 t=n;for(int i=1;i<=t;++i)f.push_back({i,UINT64_MAX,Z(1)});int l=0;
#else
 std::cin>>t;std::vector<int>w(t+1);for(int i=0;i<n;++i){int x;std::cin>>x;if(x<=t)++w[x];}for(int i=1;i<=t;++i)if(w[i])f.push_back({i,1,Z(w[i])});int l=1;
#endif
 D d(t,std::move(f),conv);auto a=d.coefficients();for(int i=l;i<=t;++i)std::cout<<a[i].val()<<(i==t?'\n':' ');
}
