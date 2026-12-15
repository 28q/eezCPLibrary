#define PROBLEM "https://judge.yosupo.jp/problem/count_points_in_triangle"
#include "../../fast/geometry/PolygonWeights.hpp"
#include <iostream>
int main(){
 using X=eez::fast::PolygonWeights;std::cin.tie(nullptr)->sync_with_stdio(false);int n,m,q;if(!(std::cin>>n))return 0;
 std::vector<X::Point>a(n);for(auto& p:a)std::cin>>p.x>>p.y;std::cin>>m;std::vector<X::Sample>b(m);
 for(auto& x:b){std::cin>>x.p.x>>x.p.y;x.weight=1;}
 X f(a,b);std::cin>>q;for(int i,j,k;q--;){std::cin>>i>>j>>k;std::cout<<static_cast<long long>(f.triangle(i,j,k).inside)<<'\n';}
}
