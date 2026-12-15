#define PROBLEM "https://judge.yosupo.jp/problem/convex_layers"
#include "../../fast/geometry/ActiveHull.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;
 std::vector<eez::fast::ActiveHull::Point> p(n);for(auto& [x,y]:p)std::cin>>x>>y;
 for(auto x:eez::fast::convex_layers(p))std::cout<<x<<'\n';
}
