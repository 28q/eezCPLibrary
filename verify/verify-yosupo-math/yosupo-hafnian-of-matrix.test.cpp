#define PROBLEM "https://judge.yosupo.jp/problem/hafnian_of_matrix"
#include "../../fast/linear-algebra/HafnianMinors.hpp"
#include "../../fast/math/modint998.hpp"
#include <vector>
#include <iostream>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n;if(!(std::cin>>n))return 0;
 std::vector a(n,std::vector<modint998>(n));
 for(auto& row:a)for(auto& x:row){int y;std::cin>>y;x=y;}
 std::cout<<eez::fast::hafnian(a).val()<<'\n';
}
