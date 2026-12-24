#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::transport_detail {
using U = std::uint64_t;
inline U add(U a,U b) {
    if (b>std::numeric_limits<U>::max()-a) throw std::overflow_error("transport total");
    return a+b;
}
inline int size(std::size_t n) {
    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error("transport size");
    return static_cast<int>(n);
}
inline void check(bool ok) { if (!ok) throw std::invalid_argument("invalid transport input"); }
inline void bits(std::span<const int> a) { for(int x:a) check(x==0 || x==1); }
struct Tree {
    int root=-1,n;
    std::vector<std::vector<int>> child;
    std::vector<int> order,depth;
    explicit Tree(std::span<const int> p):n(size(p.size())),child(n),depth(n) {
        for(int v=0;v<n;++v) {
            if(p[v]==-1) {check(root==-1);root=v;}
            else {check(0<=p[v] && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}
        }
        check(root>=0); order.push_back(root);
        for(std::size_t i=0;i<order.size();++i) for(int u:child[order[i]]) {
            depth[u]=depth[order[i]]+1; order.push_back(u);
        }
        check(order.size()==p.size());
    }
};
}
