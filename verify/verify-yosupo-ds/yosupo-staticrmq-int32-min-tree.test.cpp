#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include "../../fast/data-structure/Int32MinTree.hpp"
#include <iostream>
#include <vector>
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,q;std::cin>>n>>q;
    std::vector<int> a(n);
    for(int& x:a)std::cin>>x;
    eez::fast::Int32MinTree tree(a);
    while(q--){int l,r;std::cin>>l>>r;std::cout<<tree.prod(l,r)<<'\n';}
}
