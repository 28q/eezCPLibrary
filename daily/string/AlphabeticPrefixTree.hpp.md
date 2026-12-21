---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_alphabetic_prefix_tree.cpp
    title: tests/daily_alphabetic_prefix_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp
  bundledCode: "#line 2 \"daily/string/AlphabeticPrefixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass AlphabeticPrefixTree {\n\
    public:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass AlphabeticPrefixTree {\n\
    public:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/AlphabeticPrefixTree.hpp
  requiredBy:
  - tests/daily_alphabetic_prefix_tree.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AlphabeticPrefixTree.hpp
layout: document
title: "\u8A18\u53F7\u9806\u3092\u4FDD\u3064\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\u9032\
  \u63A5\u982D\u8F9E\u6728"
---

## 問題

記号順に並んだ非負重みに対して、符号語の辞書順が記号順と一致する二進接頭辞符号を作る。
重みと符号長の積の総和を最小にする。

## API

- `eez::daily::AlphabeticPrefixTree(weights)`：`span<const uint64_t>` の重みを渡す。重み0も葉として残す。最適費用が符号なし64ビットを超えると `std::overflow_error`。木のノード数が配列の上限を超える場合は `std::length_error`。
- `cost()` は最小費用、`depths()` は各記号の符号長。`nodes()` の最初の $N$ 個が入力順の葉。各ノードは `left,right,parent`、存在しない番号は `npos`。葉・記号・ノードはいずれも0始まり。
- `root()` は根の番号。空列では `root()==npos`、費用は0で、空ビット列も復号できない。1記号では根が葉で、空の符号語だけが記号0に復号される。
- `code(i)`：記号 $i$ の0/1列。番号不正なら `out_of_range`。`decode_code(bits)`：ちょうど1語を復号し、途中・余剰・不正なビットを含むと `nullopt`。ビットは1バイトずつ指定する。

~~~cpp
#include "daily/string/AlphabeticPrefixTree.hpp"
#include <cassert>
int main() {
    const std::uint64_t weights[]{10,20,30,40};
    const eez::daily::AlphabeticPrefixTree tree(weights);
    assert(tree.cost()==190 && tree.decode_code(tree.code(2))==2);
}
~~~

## 計算量

Garsia–Wachs 法の結合段階で最適な葉の深さを求め、元の記号順でその深さを実現する木に組み直す。
記号数 $N$ に対して構築時間 $O(N^2)$、領域 $O(N)$。1語に必要なビット数を $L$ とすると、符号化・復号は $O(L)$。その件数が $0$ の場合は定数時間。

参考：[Garsia–Wachs の原論文](https://doi.org/10.1137/0206045)。

## 検証問題

- [AtCoder Educational DP Contest N: Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)（隣り合う区間の合体費用）
