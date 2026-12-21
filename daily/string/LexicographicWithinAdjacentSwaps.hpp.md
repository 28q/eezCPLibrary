---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lexicographic_within_adjacent_swaps.cpp
    title: tests/daily_lexicographic_within_adjacent_swaps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LexicographicWithinAdjacentSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicWithinAdjacentSwaps.hpp
  bundledCode: "#line 2 \"daily/string/LexicographicWithinAdjacentSwaps.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/LexicographicWithinAdjacentSwaps.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LexicographicAdjacentSwapOrder {\n    std::vector<std::size_t> indices;\n\
    \    std::uint64_t swaps_used = 0;\n};\n\n// Lexicographically smallest order\
    \ reachable within the given unit-cost swap budget.\ntemplate<class Seq, class\
    \ Compare = std::less<>>\nLexicographicAdjacentSwapOrder\nlexicographic_within_adjacent_swaps(const\
    \ Seq& seq,std::uint64_t budget,Compare cmp={}) {\n    using Id=std::size_t;\n\
    \    using U=std::uint64_t;\n    const Id n=seq.size();\n    LexicographicAdjacentSwapOrder\
    \ out;\n    if (!n) return out;\n    const auto minimum=[&](Id a,Id b) {\n   \
    \     if (a==n) return b;\n        if (b==n) return a;\n        if (a>b) std::swap(a,b);\n\
    \        return cmp(seq[b],seq[a]) ? b : a;\n    };\n    struct Node { Id live,\
    \ min_id; };\n    std::vector<Node> tree;\n    Id base=1;\n    while (base<n)\
    \ {\n        if (base>std::numeric_limits<Id>::max()/2)\n            throw std::length_error(\"\
    lexicographic adjacent swap order too large\");\n        base*=2;\n    }\n   \
    \ if (base>tree.max_size()/2) throw std::length_error(\"lexicographic adjacent\
    \ swap order too large\");\n    tree.resize(2*base,{0,n});\n    for (Id i=0;i<n;++i)\
    \ tree[base+i]={1,i};\n    const auto pull=[&](Id v) {\n        const auto a=tree[2*v],b=tree[2*v+1];\n\
    \        tree[v]={a.live+b.live,minimum(a.min_id,b.min_id)};\n    };\n    for\
    \ (Id v=base;v-- >1;) pull(v);\n\n    out.indices.reserve(n);\n    for (Id live=n;live>0;--live)\
    \ {\n        Id want=budget>=live-1 ? live : static_cast<Id>(budget)+1;\n    \
    \    Id id=n,v=1;\n        while (want) {\n            if (want>=tree[v].live)\
    \ {\n                id=minimum(id,tree[v].min_id);\n                break;\n\
    \            }\n            const auto a=tree[2*v];\n            v*=2;\n     \
    \       if (want>=a.live) {\n                want-=a.live;\n                id=minimum(id,a.min_id);\n\
    \                ++v;\n            }\n        }\n        out.indices.push_back(id);\n\
    \        v=base+id;\n        tree[v]={0,n};\n        U rank=0;\n        while\
    \ (v>1) {\n            if (v&1) rank+=tree[v-1].live;\n            v/=2;\n   \
    \         pull(v);\n        }\n        out.swaps_used+=rank;\n        budget-=rank;\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicWithinAdjacentSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LexicographicWithinAdjacentSwaps.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LexicographicAdjacentSwapOrder {\n    std::vector<std::size_t> indices;\n\
    \    std::uint64_t swaps_used = 0;\n};\n\n// Lexicographically smallest order\
    \ reachable within the given unit-cost swap budget.\ntemplate<class Seq, class\
    \ Compare = std::less<>>\nLexicographicAdjacentSwapOrder\nlexicographic_within_adjacent_swaps(const\
    \ Seq& seq,std::uint64_t budget,Compare cmp={}) {\n    using Id=std::size_t;\n\
    \    using U=std::uint64_t;\n    const Id n=seq.size();\n    LexicographicAdjacentSwapOrder\
    \ out;\n    if (!n) return out;\n    const auto minimum=[&](Id a,Id b) {\n   \
    \     if (a==n) return b;\n        if (b==n) return a;\n        if (a>b) std::swap(a,b);\n\
    \        return cmp(seq[b],seq[a]) ? b : a;\n    };\n    struct Node { Id live,\
    \ min_id; };\n    std::vector<Node> tree;\n    Id base=1;\n    while (base<n)\
    \ {\n        if (base>std::numeric_limits<Id>::max()/2)\n            throw std::length_error(\"\
    lexicographic adjacent swap order too large\");\n        base*=2;\n    }\n   \
    \ if (base>tree.max_size()/2) throw std::length_error(\"lexicographic adjacent\
    \ swap order too large\");\n    tree.resize(2*base,{0,n});\n    for (Id i=0;i<n;++i)\
    \ tree[base+i]={1,i};\n    const auto pull=[&](Id v) {\n        const auto a=tree[2*v],b=tree[2*v+1];\n\
    \        tree[v]={a.live+b.live,minimum(a.min_id,b.min_id)};\n    };\n    for\
    \ (Id v=base;v-- >1;) pull(v);\n\n    out.indices.reserve(n);\n    for (Id live=n;live>0;--live)\
    \ {\n        Id want=budget>=live-1 ? live : static_cast<Id>(budget)+1;\n    \
    \    Id id=n,v=1;\n        while (want) {\n            if (want>=tree[v].live)\
    \ {\n                id=minimum(id,tree[v].min_id);\n                break;\n\
    \            }\n            const auto a=tree[2*v];\n            v*=2;\n     \
    \       if (want>=a.live) {\n                want-=a.live;\n                id=minimum(id,a.min_id);\n\
    \                ++v;\n            }\n        }\n        out.indices.push_back(id);\n\
    \        v=base+id;\n        tree[v]={0,n};\n        U rank=0;\n        while\
    \ (v>1) {\n            if (v&1) rank+=tree[v-1].live;\n            v/=2;\n   \
    \         pull(v);\n        }\n        out.swaps_used+=rank;\n        budget-=rank;\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LexicographicWithinAdjacentSwaps.hpp
  requiredBy:
  - tests/daily_lexicographic_within_adjacent_swaps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LexicographicWithinAdjacentSwaps.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u56DE\u6570\u3092\u5236\u9650\u3057\u305F\u8F9E\u66F8\
  \u9806\u6700\u5C0F\u5316"
---

## 問題

列 $A$ と非負整数 $K$ に対して、隣接する2要素の交換を高々 $K$ 回行って得られる辞書順最小の列を求める。
選んだ列に対応する元の添字順と交換回数も求める。

## API

- `eez::daily::lexicographic_within_adjacent_swaps(a,k,cmp=std::less<>{})`：`size()` と添字アクセスを持つ列と `uint64_t` の予算を渡す。比較器は厳密弱順序を定める。比較器を変えるとその順序で最小化する。
- `indices` は値を取り出す順の元の0始まりの添字。比較器で同値な要素の相対順は維持する。
- `swaps_used` は返した添字順を実現する最小の交換回数。交換操作そのものは列挙しない。空入力なら費用0と空の添字列。予算0なら元の添字順を返す。

~~~cpp
#include "daily/string/LexicographicWithinAdjacentSwaps.hpp"
#include <cassert>
#include <string_view>
int main() {
    const auto v = eez::daily::lexicographic_within_adjacent_swaps(std::string_view("4321"), 4);
    assert((v.indices == std::vector<std::size_t>{3,1,0,2}));
    assert(v.swaps_used == 4);
}
~~~

## 計算量

予算が $k$ 残るとき、残存列の先頭 $k+1$ 個（足りなければ全部）から次の要素を選べる。
セグメント木で残存数と最小要素を持ち、辞書順が最小の要素を選んで先頭に移す費用を引く。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [LeetCode 1505: Minimum Possible Integer After at Most K Adjacent Swaps On Digits](https://leetcode.com/problems/minimum-possible-integer-after-at-most-k-adjacent-swaps-on-digits/)
