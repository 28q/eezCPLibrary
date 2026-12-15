#define PROBLEM "https://judge.yosupo.jp/problem/range_linear_add_range_min"
#include "../../fast/data-structure/RangeLinearMin.hpp"
#include <iostream>
void put(__int128_t x){if(x<0){std::cout<<'-';x=-x;}char b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\n';}
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n,q;if(!(std::cin>>n>>q))return 0;std::vector<long long> a(n);for(auto& x:a)std::cin>>x;
 eez::fast::RangeLinearMin h(a);
 for(int t,l,r;q--;){std::cin>>t>>l>>r;if(t==0){long long a,b;std::cin>>a>>b;h.add(l,r,a,b);}else put(h.minimum(l,r)->value);}
}
