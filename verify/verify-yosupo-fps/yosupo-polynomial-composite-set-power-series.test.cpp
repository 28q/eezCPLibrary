#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_composite_set_power_series"
#include "../../fast/convolution/SetPartitions.hpp"
#include <iostream>
#include <vector>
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
 namespace sp=eez::fast::set_partitions;
 auto read=[](int c){std::vector<R> v(c);for(auto& x:v){int raw;std::cin>>raw;x=R(raw);}return v;};
 int n=0,m=0;
 std::cin>>m>>n;auto p=read(m);auto a=sp::compose(read(1<<n),p);
 for(size_t i=0;i<a.size();++i){if(i)std::cout<<' ';std::cout<<a[i].x;}std::cout<<'\n';
}
