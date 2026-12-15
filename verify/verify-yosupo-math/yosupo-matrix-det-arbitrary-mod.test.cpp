#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod"
#include "../../fast/linear-algebra/CongruenceSystem.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n;long long m;if(!(std::cin>>n>>m))return 0;
 std::vector<std::vector<long long>> a(n,std::vector<long long>(n));
 for(auto& row:a)for(auto& x:row)std::cin>>x;
 std::cout<<eez::fast::CongruenceSystem(n,m,a).determinant()<<'\n';
}
