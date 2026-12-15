#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_polynomial"
#include "../../fast/graph/HypergraphPotts.hpp"
#include <iostream>
struct R {
 int x=0;static constexpr int mod=998244353;
 R()=default; R(int v):x(v<0?v+mod:v%mod){}
 R& operator+=(R y){x+=y.x;if(x>=mod)x-=mod;return *this;}
 R& operator-=(R y){x-=y.x;if(x<0)x+=mod;return *this;}
 R operator*(R y)const{return R(int(1LL*x*y.x%mod));}
 bool operator==(const R&)const=default;
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n,m;if(!(std::cin>>n>>m))return 0;
 std::vector<std::pair<std::size_t,R>> e;for(int i=0,u,v;i<m;++i){std::cin>>u>>v;e.emplace_back((std::size_t(1)<<u)|(std::size_t(1)<<v),R(-1));}
 auto a=eez::fast::HypergraphPotts<R>(n,e).polynomial();
 for(size_t i=0;i<a.size();++i){if(i)std::cout<<' ';std::cout<<a[i].x;}std::cout<<'\n';
}
