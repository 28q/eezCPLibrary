#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneBinaryTreeRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneBinaryTreeRoutes.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"

namespace eez::daily {
inline std::uint64_t monotone_binary_tree_routes(const std::vector<int>&parent,const std::vector<int>&edge_to_parent){
    using namespace transport_detail;check(parent.size()==edge_to_parent.size());if(parent.empty())return 0;Tree t(parent);UnionFind zero(t.n),one(t.n);
    for(int v:t.order)if(parent[v]>=0){int c=edge_to_parent[v];check(c==0||c==1);(c?one:zero).merge(v,parent[v]);}
    U total=0;for(int v=0;v<t.n;++v){U a=zero.size(v)-1,b=one.size(v)-1;total+=a+b+a*b;}return total;
}
} // namespace eez::daily
