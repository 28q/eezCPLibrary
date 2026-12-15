#define PROBLEM "https://judge.yosupo.jp/problem/multivariate_convolution_cyclic"
#include "../../fast/convolution/Torus.hpp"
#include <iostream>
#include <vector>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 uint32_t p;int k;std::cin>>p>>k;
 std::vector<int>d(k);int n=1;for(int& x:d){std::cin>>x;n*=x;}
 std::vector<uint32_t>a(n),b(n);for(auto& x:a)std::cin>>x;for(auto& x:b)std::cin>>x;
 eez::fast::Torus t(p,d);auto c=t.multiply(a,b);
 for(int i=0;i<n;++i)std::cout<<c[i]<<(i+1==n?'\n':' ');
}
