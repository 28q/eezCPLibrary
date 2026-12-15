#define PROBLEM "https://judge.yosupo.jp/problem/factorization_of_polynomials"
#include "../../fast/fps/PrimePolynomial.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,p;if(!(std::cin>>n>>p))return 0;
 std::vector<int> a(n+1);for(int& x:a)std::cin>>x;eez::fast::PrimePolynomial f(p);auto z=f.factor(a,923371,128);if(!z)return 2;
 std::cout<<z->size()<<'\n';for(const auto& x:*z){std::cout<<x.multiplicity<<' '<<x.factor.size()-1;for(int c:x.factor)std::cout<<' '<<c;std::cout<<'\n';}
}
