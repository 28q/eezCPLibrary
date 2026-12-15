#define PROBLEM "https://judge.yosupo.jp/problem/counting_c4"
#include "../../fast/graph/ShortCycles.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
#include <cstdint>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
#ifdef TRI
 using F=eez::daily::ntt998::mint;
#else
 using F=std::uint64_t;
#endif
 std::vector<F> a(n,F(1)),b(m,F(1));
#ifdef TRI
 for(auto& x:a){int v;std::cin>>v;x=v;}
#endif
 std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;
 eez::fast::ShortCycles<F> f(n,e);
#ifdef TRI
 std::cout<<f.triangles(a,b).total.val()<<'\n';
#else
 auto z=f.quadrangles(a,b);for(int i=0;i<m;++i){if(i)std::cout<<' ';std::cout<<static_cast<unsigned long long>(z.edge[i]);}std::cout<<'\n';
#endif
}
