#define PROBLEM "https://judge.yosupo.jp/problem/euclidean_mst"
#include "../../fast/geometry/Delaunay2.hpp"
#include <iostream>
int main(){std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;using DT=eez::fast::Delaunay2;std::vector<DT::Point>a(n);for(auto& x:a)std::cin>>x.x>>x.y;for(auto e:DT::build(a).mst)std::cout<<e.u<<' '<<e.v<<'\n';}
