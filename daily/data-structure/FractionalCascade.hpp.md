---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ordered_query_structures.cpp
    title: tests/daily_ordered_query_structures.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/FractionalCascade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FractionalCascade.hpp
  bundledCode: "#line 2 \"daily/data-structure/FractionalCascade.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FractionalCascade.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key, class Less = std::less<Key>>\nclass FractionalCascade {\n    using S =\
    \ std::size_t;\n    struct Entry { Key key; S rank, down; };\n    std::vector<std::vector<Entry>>\
    \ levels_;\n    std::vector<S> sizes_;\n    [[no_unique_address]] Less less_;\n\
    \n    bool before(const Key& a, const Key& key, bool upper) const {\n        return\
    \ upper ? !less_(key, a) : less_(a, key);\n    }\n    std::vector<S> query(S l,\
    \ S r, const Key& key, bool upper) const {\n        if (l > r || r > levels_.size())\
    \ throw std::out_of_range(\"FractionalCascade catalogs\");\n        std::vector<S>\
    \ result;\n        if (l == r) return result;\n        result.reserve(r - l);\n\
    \        const auto& start = levels_[l];\n        S p = static_cast<S>(std::partition_point(start.begin(),\
    \ start.end(),\n            [&](const Entry& e) { return before(e.key, key, upper);\
    \ }) - start.begin());\n        for (S i = l; i < r; ++i) {\n            const\
    \ auto& here = levels_[i];\n            result.push_back(p == here.size() ? sizes_[i]\
    \ : here[p].rank);\n            if (i == r - 1) break;\n            const auto&\
    \ next = levels_[i+1];\n            p = p == here.size() ? next.size() : here[p].down;\n\
    \            // Every second entry of next is in here, so at most one is missed.\n\
    \            if (p && !before(next[p-1].key, key, upper)) --p;\n        }\n  \
    \      return result;\n    }\n\npublic:\n    explicit FractionalCascade(const\
    \ std::vector<std::vector<Key>>& catalogs, Less less = {})\n        : levels_(catalogs.size()),\
    \ sizes_(catalogs.size()), less_(std::move(less)) {\n        const std::vector<Entry>\
    \ empty;\n        for (S i = catalogs.size(); i-- > 0;) {\n            const auto&\
    \ own = catalogs[i];\n            if (!std::is_sorted(own.begin(), own.end(),\
    \ less_))\n                throw std::invalid_argument(\"FractionalCascade unsorted\
    \ catalogs\");\n            const auto& next = i + 1 == catalogs.size() ? empty\
    \ : levels_[i+1];\n            auto& a = levels_[i];\n            sizes_[i] =\
    \ own.size();\n            if (next.size()/2 > a.max_size() || own.size() > a.max_size()\
    \ - next.size()/2)\n                throw std::length_error(\"FractionalCascade\
    \ size\");\n            a.reserve(own.size() + next.size()/2);\n            S\
    \ j = 0, k = 0, rank = 0, down = 0;\n            while (j < own.size() || k <\
    \ next.size()/2) {\n                const bool use_own = j < own.size() &&\n \
    \                   (k == next.size()/2 || !less_(next[k*2+1].key, own[j]));\n\
    \                const auto& key = use_own ? own[j++] : next[k++*2+1].key;\n \
    \               while (rank < own.size() && less_(own[rank], key)) ++rank;\n \
    \               while (down < next.size() && less_(next[down].key, key)) ++down;\n\
    \                a.push_back({key, rank, down});\n            }\n        }\n \
    \   }\n    S catalogs() const { return levels_.size(); }\n    std::vector<S> lower_bounds(S\
    \ l, S r, const Key& key) const { return query(l,r,key,false); }\n    std::vector<S>\
    \ upper_bounds(S l, S r, const Key& key) const { return query(l,r,key,true); }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FractionalCascade.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FractionalCascade.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key, class Less = std::less<Key>>\nclass FractionalCascade {\n    using S =\
    \ std::size_t;\n    struct Entry { Key key; S rank, down; };\n    std::vector<std::vector<Entry>>\
    \ levels_;\n    std::vector<S> sizes_;\n    [[no_unique_address]] Less less_;\n\
    \n    bool before(const Key& a, const Key& key, bool upper) const {\n        return\
    \ upper ? !less_(key, a) : less_(a, key);\n    }\n    std::vector<S> query(S l,\
    \ S r, const Key& key, bool upper) const {\n        if (l > r || r > levels_.size())\
    \ throw std::out_of_range(\"FractionalCascade catalogs\");\n        std::vector<S>\
    \ result;\n        if (l == r) return result;\n        result.reserve(r - l);\n\
    \        const auto& start = levels_[l];\n        S p = static_cast<S>(std::partition_point(start.begin(),\
    \ start.end(),\n            [&](const Entry& e) { return before(e.key, key, upper);\
    \ }) - start.begin());\n        for (S i = l; i < r; ++i) {\n            const\
    \ auto& here = levels_[i];\n            result.push_back(p == here.size() ? sizes_[i]\
    \ : here[p].rank);\n            if (i == r - 1) break;\n            const auto&\
    \ next = levels_[i+1];\n            p = p == here.size() ? next.size() : here[p].down;\n\
    \            // Every second entry of next is in here, so at most one is missed.\n\
    \            if (p && !before(next[p-1].key, key, upper)) --p;\n        }\n  \
    \      return result;\n    }\n\npublic:\n    explicit FractionalCascade(const\
    \ std::vector<std::vector<Key>>& catalogs, Less less = {})\n        : levels_(catalogs.size()),\
    \ sizes_(catalogs.size()), less_(std::move(less)) {\n        const std::vector<Entry>\
    \ empty;\n        for (S i = catalogs.size(); i-- > 0;) {\n            const auto&\
    \ own = catalogs[i];\n            if (!std::is_sorted(own.begin(), own.end(),\
    \ less_))\n                throw std::invalid_argument(\"FractionalCascade unsorted\
    \ catalogs\");\n            const auto& next = i + 1 == catalogs.size() ? empty\
    \ : levels_[i+1];\n            auto& a = levels_[i];\n            sizes_[i] =\
    \ own.size();\n            if (next.size()/2 > a.max_size() || own.size() > a.max_size()\
    \ - next.size()/2)\n                throw std::length_error(\"FractionalCascade\
    \ size\");\n            a.reserve(own.size() + next.size()/2);\n            S\
    \ j = 0, k = 0, rank = 0, down = 0;\n            while (j < own.size() || k <\
    \ next.size()/2) {\n                const bool use_own = j < own.size() &&\n \
    \                   (k == next.size()/2 || !less_(next[k*2+1].key, own[j]));\n\
    \                const auto& key = use_own ? own[j++] : next[k++*2+1].key;\n \
    \               while (rank < own.size() && less_(own[rank], key)) ++rank;\n \
    \               while (down < next.size() && less_(next[down].key, key)) ++down;\n\
    \                a.push_back({key, rank, down});\n            }\n        }\n \
    \   }\n    S catalogs() const { return levels_.size(); }\n    std::vector<S> lower_bounds(S\
    \ l, S r, const Key& key) const { return query(l,r,key,false); }\n    std::vector<S>\
    \ upper_bounds(S l, S r, const Key& key) const { return query(l,r,key,true); }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/FractionalCascade.hpp
  requiredBy:
  - tests/daily_ordered_query_structures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/FractionalCascade.hpp
layout: document
title: "\u8907\u6570\u306E\u6574\u5217\u6E08\u307F\u5217\u3067\u540C\u3058\u5024\u3092\
  \u4E8C\u5206\u63A2\u7D22"
---

同じ順序で整列済みの複数の列と、照会キーが与えられる。指定した連続範囲の列それぞれで、同じキーの下限・上限の位置を求める。

## API

- `FractionalCascade(catalogs,less)`：各列は同じ狭義弱順序で整列済みであること。未整列なら `std::invalid_argument`。
  重複・空列は可。`less` は const 呼び出し可能な比較器とする。キーをコピーして保持するので、構築後に元の列を保持する必要はない。
- `lower_bounds(l,r,key)`：列 $l,\ldots,r-1$ ごとに、比較順で `key` より前にない最初の添字。
- `upper_bounds(l,r,key)`：同じ列範囲で、`key` より後にある最初の添字。
- `catalogs()`：列数。回答はどちらも列ごとの $0$ 始まりの添字で、該当位置がなければその列の長さ。
  $l,r$ は個々の要素ではなく列の番号です。$[l,r)$ が空なら空配列。逆順や範囲外は `std::out_of_range`。

## 計算量

列の総長 $N$、列数 $C$ として前計算・領域 $O(N+C)$。
$K>0$ 個の連続する列を照会する時間は $O(\log S+K)$（$S\le1$ なら $O(K)$）。$S$ は最初の照会列の補助列（後続列からサンプリングした値を含む）の長さで $S\le N$。$K=0$ は定数時間。比較と値のコピーは各 $O(1)$ とする。
