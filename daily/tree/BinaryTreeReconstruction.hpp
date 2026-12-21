#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/BinaryTreeReconstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/BinaryTreeReconstruction.hpp.html
#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

enum class BinaryTreeOrder { preorder, postorder };

struct BinaryTreeShape {
    int root = -1;
    std::vector<int> left, right;  // All indices are positions in inorder.
};

template<class T,class Compare=std::less<T>>
std::optional<BinaryTreeShape> reconstruct_binary_tree(
    std::span<const T> inorder, std::span<const T> order,
    BinaryTreeOrder kind=BinaryTreeOrder::preorder, Compare comp={}) {
    using Size=std::size_t;
    if (inorder.size()!=order.size()) return std::nullopt;
    if (inorder.size()>static_cast<Size>(std::numeric_limits<int>::max()))
        throw std::length_error("too many tree vertices");
    const int n=static_cast<int>(inorder.size());
    std::map<T,int,Compare> index(comp);
    for (int i=0; i<n; ++i) if (!index.emplace(inorder[i],i).second) return std::nullopt;
    BinaryTreeShape out{-1,std::vector<int>(n,-1),std::vector<int>(n,-1)};
    if (!n) return out;
    struct Frame { int l,r,parent; bool right; };
    std::vector<Frame> stack{{0,n,-1,false}};
    const bool pre=kind==BinaryTreeOrder::preorder;
    int used=0;
    while (!stack.empty()) {
        const auto [l,r,p,right]=stack.back();
        stack.pop_back();
        const auto it=index.find(order[pre ? used : n-1-used]);
        ++used;
        if (it==index.end() || it->second<l || it->second>=r) return std::nullopt;
        const int v=it->second;
        if (p==-1) out.root=v;
        else (right ? out.right : out.left)[p]=v;
        const auto left=[&] { if (l<v) stack.push_back({l,v,v,false}); };
        const auto right_subtree=[&] { if (v+1<r) stack.push_back({v+1,r,v,true}); };
        if (pre) { right_subtree(); left(); }
        else { left(); right_subtree(); }
    }
    return out;
}
}  // namespace eez::daily
