#include <algorithm>
#include <iostream>
#include <string>
#include "../../daily/dp/CausalMongeDP.hpp"
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n;
    long long c;
    if(!(std::cin>>n>>c)||n<=0)return 1;
    using W=__int128_t;
    std::vector<long long> h(n);
    for(auto& x:h)if(!(std::cin>>x)||x < -1000000000000LL||x>1000000000000LL)return 1;
    if(!std::is_sorted(h.begin(),h.end()))return 1;
    const auto a=eez::daily::causal_monge_dp(n,W(0),[&](std::size_t i,std::size_t j){
        const W d=W(h[j])-h[i];return d*d+c;
    },[](std::size_t,const W& x){return x;});
    W x=a.values.back();
    const bool neg=x<0;
    if(neg)x=-x;
    std::string s;
    do{s+=char('0'+x%10);x/=10;}while(x);
    if(neg)s+='-';
    std::reverse(s.begin(),s.end());std::cout<<s<<'\n';
}
