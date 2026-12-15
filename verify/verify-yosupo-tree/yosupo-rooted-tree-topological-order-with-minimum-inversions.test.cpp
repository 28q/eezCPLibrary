#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions"
#include "../../fast/optimization/SeriesParallelOrder.hpp"
#include <iostream>
using namespace eez::fast::series_order;
void put(__int128_t x){if(x<0){std::cout<<'-';x=-x;}char b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\n';}
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;
 std::vector<int> parent(n,-1);for(int i=1;i<n;++i)std::cin>>parent[i];
 std::vector<Inversion> z(n);for(auto& x:z)std::cin>>x.c;for(auto& x:z)std::cin>>x.d;
 auto ans=schedule_forest(std::move(z),parent,InversionRule{});
 put(ans.total->cost);for(int i=0;i<n;++i){if(i)std::cout<<' ';std::cout<<ans.order[i];}std::cout<<'\n';
}
