#define PROBLEM "https://judge.yosupo.jp/problem/queue_operate_all_composite"
#include "../../daily/data-structure/SlidingFoldQueue.hpp"
#include <iostream>
constexpr long long mod=998244353;
struct F{long long a,b;};
int main(){
    std::cin.tie(nullptr)->sync_with_stdio(false);
    auto then=[](F l,F r){return F{r.a*l.a%mod,(r.a*l.b+r.b)%mod};};
    int q;std::cin>>q;
    eez::daily::SlidingFoldQueue queue(F{1,0},then);
    for(;q--;){
        int t;std::cin>>t;
        if(t==0){F f;std::cin>>f.a>>f.b;queue.push(f);}
        else if(t==1)queue.pop();
        else{long long x;std::cin>>x;auto f=queue.fold();std::cout<<(f.a*x+f.b)%mod<<'\n';}
    }
}
