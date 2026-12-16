#define PROBLEM "https://judge.yosupo.jp/problem/counting_spanning_tree_directed"
#define DIRECTED
#include "../../fast/graph/ForestPartition.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;
 using Z=eez::daily::ntt998::mint;using D=eez::fast::ForestPartition<Z>;
 std::vector<D::Edge> e;auto mode=D::Mode::undirected;
#ifdef DIRECTED
 int r;std::cin>>r;mode=D::Mode::directed;
 auto map=[&](int v){return v==r?n-1:v==n-1?r:v;};
#endif
 for(int i=0;i<m;++i){int a,b;std::cin>>a>>b;
#ifdef DIRECTED
 e.push_back({map(b),map(a),Z(1)});
#else
 e.push_back({a,b,Z(1)});
#endif
 }
 D d(n-1,e,mode,0);std::cout<<d.total().val()<<'\n';}
