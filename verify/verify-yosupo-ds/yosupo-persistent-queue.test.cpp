#define PROBLEM "https://judge.yosupo.jp/problem/persistent_queue"
#include "../../daily/data-structure/PersistentFoldDeque.hpp"

#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin>>q)) return 0;
    auto sum=[](long long a,long long b){return a+b;};
    eez::daily::PersistentFoldDeque d(0LL,sum,q);
    std::vector<int> versions(q+1);
    for(int i=1;i<=q;++i) {
        int type,t;
        std::cin>>type>>t;
        int v=versions[t+1];
        if(!type) {
            long long x;
            std::cin>>x;
            versions[i]=d.push_back(v,x);
        } else {
            std::cout<<d.front(v)<<'\n';
            versions[i]=d.pop_front(v);
        }
    }
}
