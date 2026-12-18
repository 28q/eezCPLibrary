#define PROBLEM "https://judge.yosupo.jp/problem/double_ended_priority_queue"
#include "../../daily/data-structure/MinMaxHeap.hpp"
#include <iostream>
#include <utility>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,q;
    if(!(std::cin>>n>>q))return 0;
    std::vector<int> a(n);
    for(auto& x:a)std::cin>>x;
    eez::daily::MinMaxHeap<int> h(std::move(a));
    while(q--){
        int t;std::cin>>t;
        if(t==0){int x;std::cin>>x;h.push(x);}
        else if(t==1)std::cout<<h.pop_min()<<'\n';
        else std::cout<<h.pop_max()<<'\n';
    }
}
