#define PROBLEM "https://judge.yosupo.jp/problem/adjugate_matrix"
#include "../../fast/linear-algebra/MinorIndex.hpp"
#include <iostream>
struct K{
 int x;static constexpr int m=998244353; explicit K(int s):x(s<0?s+m:s%m){}
 K operator+(K y)const{return K(x+y.x);}K operator-(K y)const{return K(x-y.x);}
 K operator*(K y)const{return K(int(1LL*x*y.x%m));}
 bool operator==(const K&)const=default;
 K inv()const{K r(1),a=*this;for(int k=m-2;k;k>>=1){if(k&1)r=r*a;a=a*a;}return r;}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n;if(!(std::cin>>n))return 0;
 eez::fast::MinorIndex<K>::Matrix a(n,std::vector<K>(n,K(0)));
 for(auto& r:a)for(auto& x:r){int z;std::cin>>z;x=K(z);}
 eez::fast::MinorIndex<K> s(n,std::move(a));
 for(int i=0;i<n;++i){for(int j=0;j<n;++j){if(j)std::cout<<' ';std::cout<<s.adjugate(i,j).x;}std::cout<<'\n';}
}
