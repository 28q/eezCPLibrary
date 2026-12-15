#define PROBLEM "https://judge.yosupo.jp/problem/counting_eulerian_circuits"
#include "../../fast/graph/EulerCompletion.hpp"
#include <iostream>
struct K{
 int x;static constexpr int m=998244353;explicit K(int s):x(s<0?s+m:s%m){}
 K operator+(K y)const{return K(x+y.x);}K operator-(K y)const{return K(x-y.x);}
 K operator*(K y)const{return K(int(1LL*x*y.x%m));}bool operator==(const K&)const=default;
 K inv()const{K r(1),a=*this;for(int k=m-2;k;k>>=1){if(k&1)r=r*a;a=a*a;}return r;}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<std::pair<int,int>> e(m);for(auto& [u,v]:e)std::cin>>u>>v;
 int s=e[0].first;eez::fast::EulerCompletion<K> f(n,e,s,s);std::cout<<f.prefix({0}).x<<'\n';
}
