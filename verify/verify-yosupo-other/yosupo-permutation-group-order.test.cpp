#define PROBLEM "https://judge.yosupo.jp/problem/permutation_group_order"
#include "../../fast/math/PermutationGroup.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n,k;if(!(std::cin>>n>>k))return 0;
 eez::fast::PermutationGroup p(n);
 for(int i=0;i<k;++i){std::vector<int> q(n);for(int& j:q)std::cin>>j;p.insert(q);}std::cout<<p.order_mod(998244353)<<'\n';
}
