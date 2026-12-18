#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"
#include "../../daily/data-structure/PersistentDistinctRange.hpp"
#include <iostream>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,q;
    if(!(std::cin>>n>>q))return 0;
    std::vector<int>a(n);for(auto& x:a)std::cin>>x;
    const eez::daily::PersistentDistinctRange table(a);
    while(q--){std::size_t l,r;std::cin>>l>>r;std::cout<<table.count(l,r)<<'\n';}
}
