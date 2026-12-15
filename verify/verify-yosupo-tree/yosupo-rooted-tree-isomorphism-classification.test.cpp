#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_isomorphism_classification"
#include "../../fast/tree/ForestTypes.hpp"
#include <iostream>
#include <map>
#include <vector>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int n;std::cin>>n;std::vector<int> p(n,-1),c(n),e(n);
 for(int i=1;i<n;++i)std::cin>>p[i];
 eez::fast::ForestTypes d(p,c,e,998244353);
 std::cout<<d.subtree_types()<<'\n';std::map<int,int> ids;
 for(int i=0;i<n;++i){auto id=ids.try_emplace(d.subtree(i).type,ids.size()).first->second;std::cout<<id<<(i+1==n?'\n':' ');}
}
