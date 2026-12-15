#define PROBLEM "https://judge.yosupo.jp/problem/common_interval_decomposition_tree"
#include "../../fast/tree/CommonIntervalIndex.hpp"
#include <iostream>
#include <vector>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n;if(!(std::cin>>n))return 0;
 std::vector<std::vector<int>> a(1,std::vector<int>(n));for(auto&v:a.front())std::cin>>v;
 const eez::fast::CommonIntervalIndex d(a);
 std::cout<<d.nodes().size()<<'\n';
 for(const auto& x:d.nodes())std::cout<<x.parent<<' '<<x.l<<' '<<x.r-1<<' '<<(x.linear?"linear":"prime")<<'\n';
}
