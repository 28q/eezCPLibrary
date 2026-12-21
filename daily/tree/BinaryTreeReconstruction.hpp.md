---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/BinaryTreeReconstruction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/BinaryTreeReconstruction.hpp
  bundledCode: "#line 2 \"daily/tree/BinaryTreeReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/BinaryTreeReconstruction.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class BinaryTreeOrder { preorder, postorder };\n\
    \nstruct BinaryTreeShape {\n    int root = -1;\n    std::vector<int> left, right;\
    \  // All indices are positions in inorder.\n};\n\ntemplate<class T,class Compare=std::less<T>>\n\
    std::optional<BinaryTreeShape> reconstruct_binary_tree(\n    std::span<const T>\
    \ inorder, std::span<const T> order,\n    BinaryTreeOrder kind=BinaryTreeOrder::preorder,\
    \ Compare comp={}) {\n    using Size=std::size_t;\n    if (inorder.size()!=order.size())\
    \ return std::nullopt;\n    if (inorder.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many tree vertices\");\n    const int n=static_cast<int>(inorder.size());\n\
    \    std::map<T,int,Compare> index(comp);\n    for (int i=0; i<n; ++i) if (!index.emplace(inorder[i],i).second)\
    \ return std::nullopt;\n    BinaryTreeShape out{-1,std::vector<int>(n,-1),std::vector<int>(n,-1)};\n\
    \    if (!n) return out;\n    struct Frame { int l,r,parent; bool right; };\n\
    \    std::vector<Frame> stack{{0,n,-1,false}};\n    const bool pre=kind==BinaryTreeOrder::preorder;\n\
    \    int used=0;\n    while (!stack.empty()) {\n        const auto [l,r,p,right]=stack.back();\n\
    \        stack.pop_back();\n        const auto it=index.find(order[pre ? used\
    \ : n-1-used]);\n        ++used;\n        if (it==index.end() || it->second<l\
    \ || it->second>=r) return std::nullopt;\n        const int v=it->second;\n  \
    \      if (p==-1) out.root=v;\n        else (right ? out.right : out.left)[p]=v;\n\
    \        const auto left=[&] { if (l<v) stack.push_back({l,v,v,false}); };\n \
    \       const auto right_subtree=[&] { if (v+1<r) stack.push_back({v+1,r,v,true});\
    \ };\n        if (pre) { right_subtree(); left(); }\n        else { left(); right_subtree();\
    \ }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/BinaryTreeReconstruction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/BinaryTreeReconstruction.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class BinaryTreeOrder { preorder, postorder };\n\
    \nstruct BinaryTreeShape {\n    int root = -1;\n    std::vector<int> left, right;\
    \  // All indices are positions in inorder.\n};\n\ntemplate<class T,class Compare=std::less<T>>\n\
    std::optional<BinaryTreeShape> reconstruct_binary_tree(\n    std::span<const T>\
    \ inorder, std::span<const T> order,\n    BinaryTreeOrder kind=BinaryTreeOrder::preorder,\
    \ Compare comp={}) {\n    using Size=std::size_t;\n    if (inorder.size()!=order.size())\
    \ return std::nullopt;\n    if (inorder.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many tree vertices\");\n    const int n=static_cast<int>(inorder.size());\n\
    \    std::map<T,int,Compare> index(comp);\n    for (int i=0; i<n; ++i) if (!index.emplace(inorder[i],i).second)\
    \ return std::nullopt;\n    BinaryTreeShape out{-1,std::vector<int>(n,-1),std::vector<int>(n,-1)};\n\
    \    if (!n) return out;\n    struct Frame { int l,r,parent; bool right; };\n\
    \    std::vector<Frame> stack{{0,n,-1,false}};\n    const bool pre=kind==BinaryTreeOrder::preorder;\n\
    \    int used=0;\n    while (!stack.empty()) {\n        const auto [l,r,p,right]=stack.back();\n\
    \        stack.pop_back();\n        const auto it=index.find(order[pre ? used\
    \ : n-1-used]);\n        ++used;\n        if (it==index.end() || it->second<l\
    \ || it->second>=r) return std::nullopt;\n        const int v=it->second;\n  \
    \      if (p==-1) out.root=v;\n        else (right ? out.right : out.left)[p]=v;\n\
    \        const auto left=[&] { if (l<v) stack.push_back({l,v,v,false}); };\n \
    \       const auto right_subtree=[&] { if (v+1<r) stack.push_back({v+1,r,v,true});\
    \ };\n        if (pre) { right_subtree(); left(); }\n        else { left(); right_subtree();\
    \ }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/BinaryTreeReconstruction.hpp
  requiredBy:
  - tests/daily_graph_witnesses.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/BinaryTreeReconstruction.hpp
layout: document
title: "\u8D70\u67FB\u9806\u304B\u3089\u4E8C\u5206\u6728\u3092\u5FA9\u5143"
---

相異なるラベルの中順走査と、前順走査または後順走査に対し、両方と一致する二分木の形を求める。

結果中の頂点番号は、元のラベルそのものではなく、中順列での $0$ 始まりの位置です。
比較は狭義弱順序で、比較上同値なラベルを同一と扱います。

## API

`reconstruct_binary_tree<T>(inorder, order, kind)` の結果は `optional<BinaryTreeShape>`。列長が異なる、同値ラベルが重複する、または異なるラベル集合、または走査順が両立しなければ `nullopt`。長さが一致していても `INT_MAX` を超えれば `std::length_error`。
両方が空の場合は成功し、根 `-1` と空の左右配列を持つ空木になります。
- `kind`：`BinaryTreeOrder::preorder`（既定）または `BinaryTreeOrder::postorder`。第 4 引数に比較関数を指定できます。
  入力は `span<const T>` です。`vector<T>` から暗黙変換して渡すときはテンプレート引数 `T` を明示します。
- `root, left[v], right[v]`: 根・左右の子の位置。子がなければ `-1`。

## 計算量

非空入力で時間 $O(N\log N)$、領域 $O(N)$。ラベルのコピーと比較は定数時間とする。空入力や長さが異なる入力では時間・領域とも定数。中順列の各区間を根で左右に分け、明示的スタックで処理する。

```cpp
#include "daily/tree/BinaryTreeReconstruction.hpp"
int main() {
    std::vector<int> in = {1,2,3}, pre = {2,1,3};
    auto t = eez::daily::reconstruct_binary_tree<int>(in,pre);
    return !(t && t->root==1 && t->left[1]==0 && t->right[1]==2);
}
```
