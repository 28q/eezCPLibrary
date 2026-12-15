#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"
#include "../../fast/data-structure/InversionTable.hpp"
#include <iostream>
#include <vector>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,q;std::cin>>n>>q;std::vector<int> a(n);for(auto& x:a)std::cin>>x;std::vector<long long>w(n,1);eez::fast::InversionTable<long long> d(a,w,w,512);while(q--){int l,r;std::cin>>l>>r;std::cout<<d.query(l,r)<<'\n';}}
