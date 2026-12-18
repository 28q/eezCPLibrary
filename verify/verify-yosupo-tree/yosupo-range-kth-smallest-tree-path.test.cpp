#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"
#include "../../daily/tree/TreePathOrderStatistics.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<int> values(n);
    for (int& a:values) std::cin>>a;
    std::vector<std::pair<int,int>> chain;
    for (int i=1;i<n;++i) chain.emplace_back(i-1,i);
    eez::daily::TreePathOrderStatistics paths(values,chain);
    while (q--) {
        int l,r,k; std::cin>>l>>r>>k;
        std::cout<<*paths.kth(l,r-1,k)<<'\n';
    }
}
