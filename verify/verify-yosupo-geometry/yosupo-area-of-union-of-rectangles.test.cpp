#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"
#include "../../fast/geometry/RectangleCoverage.hpp"
#include <iostream>
int main(){using namespace eez::fast::coverage;std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;std::vector<Rectangle> r(n);for(auto& x:r)std::cin>>x.xl>>x.yl>>x.xr>>x.yr;std::cout<<static_cast<unsigned long long>(analyze(r).at_least[0].area)<<'\n';}
