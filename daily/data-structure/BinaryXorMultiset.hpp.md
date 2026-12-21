---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_coverage_and_multisets.cpp
    title: tests/daily_coverage_and_multisets.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BinaryXorMultiset.hpp
  bundledCode: "#line 2 \"daily/data-structure/BinaryXorMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<unsigned\
    \ Width = 64>\nclass BinaryXorMultiset {\n    static_assert(1 <= Width && Width\
    \ <= 64);\n    using Key = std::uint64_t;\n    using Count = std::uint64_t;\n\
    \    struct Node { std::size_t child[2]{}; Count count=0; };\n    std::vector<Node>\
    \ nodes_{2}; // zero is missing, one is the root\n    std::size_t free_ = 0;\n\
    \    static constexpr Key max_key = std::numeric_limits<Key>::max() >> (64-Width);\n\
    \n    static unsigned bit(Key x,int i) { return (x>>i)&1; }\n    static void check(Key\
    \ x) {\n        if (x>max_key) throw std::out_of_range(\"key exceeds binary trie\
    \ width\");\n    }\n\n    std::size_t allocate() {\n        if (free_) {\n   \
    \         auto i=free_;\n            free_=nodes_[i].child[0];\n            nodes_[i]=Node{};\n\
    \            return i;\n        }\n        nodes_.emplace_back();\n        return\
    \ nodes_.size()-1;\n    }\n\n    bool remove(std::size_t i,Key x,int b) { // known\
    \ to exist\n        if (b>=0) {\n            auto k=bit(x,b);\n            if\
    \ (remove(nodes_[i].child[k],x,b-1)) nodes_[i].child[k]=0;\n        }\n      \
    \  if (--nodes_[i].count || i==1) return false;\n        nodes_[i].child[0]=free_;\n\
    \        free_=i;\n        return true;\n    }\n\n    std::optional<Key> best(Key\
    \ x,bool maximize) const {\n        check(x);\n        if (!size()) return std::nullopt;\n\
    \        Key answer=0;\n        std::size_t i=1;\n        for (int b=Width-1;b>=0;--b)\
    \ {\n            auto k=bit(x,b)^unsigned(maximize);\n            if (!nodes_[nodes_[i].child[k]].count)\
    \ k^=1;\n            answer|=Key(k)<<b;\n            i=nodes_[i].child[k];\n \
    \       }\n        return answer;\n    }\n\npublic:\n    Count size() const {\
    \ return nodes_[1].count; }\n    std::size_t storage_nodes() const { return nodes_.size()-1;\
    \ }\n    Count count(Key x) const {\n        check(x);\n        std::size_t i=1;\n\
    \        for (int b=Width-1;b>=0 && i;--b) i=nodes_[i].child[bit(x,b)];\n    \
    \    return nodes_[i].count;\n    }\n\n    void insert(Key x) {\n        check(x);\n\
    \        if (size()==std::numeric_limits<Count>::max()) throw std::overflow_error(\"\
    too many trie keys\");\n        // Build the path before adjusting counts. Ordinary\
    \ growth remains amortized.\n        std::size_t path[Width+1]{1};\n        std::size_t\
    \ i=1;\n        for (int b=Width-1;b>=0;--b) {\n            auto k=bit(x,b);\n\
    \            if (!nodes_[i].child[k]) nodes_[i].child[k]=allocate();\n       \
    \     i=nodes_[i].child[k];\n            path[Width-b]=i;\n        }\n       \
    \ for (auto v:path) ++nodes_[v].count;\n    }\n\n    bool erase_one(Key x) {\n\
    \        if (!count(x)) return false;\n        remove(1,x,Width-1);\n        return\
    \ true;\n    }\n\n    std::optional<Key> min_xor_key(Key x) const { return best(x,false);\
    \ }\n    std::optional<Key> max_xor_key(Key x) const { return best(x,true); }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BinaryXorMultiset.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<unsigned\
    \ Width = 64>\nclass BinaryXorMultiset {\n    static_assert(1 <= Width && Width\
    \ <= 64);\n    using Key = std::uint64_t;\n    using Count = std::uint64_t;\n\
    \    struct Node { std::size_t child[2]{}; Count count=0; };\n    std::vector<Node>\
    \ nodes_{2}; // zero is missing, one is the root\n    std::size_t free_ = 0;\n\
    \    static constexpr Key max_key = std::numeric_limits<Key>::max() >> (64-Width);\n\
    \n    static unsigned bit(Key x,int i) { return (x>>i)&1; }\n    static void check(Key\
    \ x) {\n        if (x>max_key) throw std::out_of_range(\"key exceeds binary trie\
    \ width\");\n    }\n\n    std::size_t allocate() {\n        if (free_) {\n   \
    \         auto i=free_;\n            free_=nodes_[i].child[0];\n            nodes_[i]=Node{};\n\
    \            return i;\n        }\n        nodes_.emplace_back();\n        return\
    \ nodes_.size()-1;\n    }\n\n    bool remove(std::size_t i,Key x,int b) { // known\
    \ to exist\n        if (b>=0) {\n            auto k=bit(x,b);\n            if\
    \ (remove(nodes_[i].child[k],x,b-1)) nodes_[i].child[k]=0;\n        }\n      \
    \  if (--nodes_[i].count || i==1) return false;\n        nodes_[i].child[0]=free_;\n\
    \        free_=i;\n        return true;\n    }\n\n    std::optional<Key> best(Key\
    \ x,bool maximize) const {\n        check(x);\n        if (!size()) return std::nullopt;\n\
    \        Key answer=0;\n        std::size_t i=1;\n        for (int b=Width-1;b>=0;--b)\
    \ {\n            auto k=bit(x,b)^unsigned(maximize);\n            if (!nodes_[nodes_[i].child[k]].count)\
    \ k^=1;\n            answer|=Key(k)<<b;\n            i=nodes_[i].child[k];\n \
    \       }\n        return answer;\n    }\n\npublic:\n    Count size() const {\
    \ return nodes_[1].count; }\n    std::size_t storage_nodes() const { return nodes_.size()-1;\
    \ }\n    Count count(Key x) const {\n        check(x);\n        std::size_t i=1;\n\
    \        for (int b=Width-1;b>=0 && i;--b) i=nodes_[i].child[bit(x,b)];\n    \
    \    return nodes_[i].count;\n    }\n\n    void insert(Key x) {\n        check(x);\n\
    \        if (size()==std::numeric_limits<Count>::max()) throw std::overflow_error(\"\
    too many trie keys\");\n        // Build the path before adjusting counts. Ordinary\
    \ growth remains amortized.\n        std::size_t path[Width+1]{1};\n        std::size_t\
    \ i=1;\n        for (int b=Width-1;b>=0;--b) {\n            auto k=bit(x,b);\n\
    \            if (!nodes_[i].child[k]) nodes_[i].child[k]=allocate();\n       \
    \     i=nodes_[i].child[k];\n            path[Width-b]=i;\n        }\n       \
    \ for (auto v:path) ++nodes_[v].count;\n    }\n\n    bool erase_one(Key x) {\n\
    \        if (!count(x)) return false;\n        remove(1,x,Width-1);\n        return\
    \ true;\n    }\n\n    std::optional<Key> min_xor_key(Key x) const { return best(x,false);\
    \ }\n    std::optional<Key> max_xor_key(Key x) const { return best(x,true); }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/BinaryXorMultiset.hpp
  requiredBy:
  - tests/daily_coverage_and_multisets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-mutable-set-xor-min.test.cpp
documentation_of: daily/data-structure/BinaryXorMultiset.hpp
layout: document
title: "\u52D5\u7684 XOR \u6700\u5C0F\u30FB\u6700\u5927\uFF08\u591A\u91CD\u96C6\u5408\
  \uFF09"
---

非負整数キーの追加・削除と照会値 $x$ が与えられる。
現在の集合に含まれるキー $k$ のうち、$k\mathbin{\oplus}x$ を最小または最大にするものを求める。

## API

- `BinaryXorMultiset<Width> s`：空から開始。キー・照会値は `uint64_t` の下位 $W=\texttt{Width}$ ビットに収まること。$1\le W\le64$、既定は $64$。
  幅を超える引数は空集合への照会でも `std::out_of_range`。
- `insert(k)`、`erase_one(k)`、`count(k)`：1個挿入、1個削除、個数。未登録の削除は `false`。
- `min_xor_key(x)` / `max_xor_key(x)`：対応する**元のキー**を返す。XOR 値が必要なら戻り値と $x$ の XOR を取る。空集合では `nullopt`。
- `size()`：重複を含む要素数。総数が `UINT64_MAX` のときの挿入は `std::overflow_error`。
  `storage_nodes()`：根と再利用待ちを含むノード数。空でも根の 1 個があります。

## 計算量

$W$ ビットのキーによる照会と削除は最悪 $O(W)$、挿入はノード配列の再確保を含めて償却 $O(W)$。`size` と `storage_nodes` は $O(1)$。
削除で不要になった枝を再利用するため、過去に処理した操作の総数ではなく、同時に存在した異なるキーの最大数 $P$ に対し領域 $O(PW)$。$P=0$ のときは定数領域。
過去の版を参照する必要がある場合は `PersistentXorTrie` を使います。
