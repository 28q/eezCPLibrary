---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sequence_interleaving.cpp
    title: tests/daily_sequence_interleaving.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/SequenceInterleaving.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/SequenceInterleaving.hpp
  bundledCode: "#line 2 \"daily/string/SequenceInterleaving.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SequenceInterleaving.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SequenceInterleaving {\n    std::uint64_t embeddings=0;\n\
    \    bool overflow=false;\n    std::optional<std::size_t> min_switches;\n    std::vector<unsigned\
    \ char> source;\n};\n\nnamespace sequence_interleaving_detail {\nusing Z=std::size_t;\n\
    using U=std::uint64_t;\ninline constexpr auto inf=std::numeric_limits<Z>::max();\n\
    inline constexpr auto max_count=std::numeric_limits<U>::max();\n\nstruct Cell\
    \ {\n    U count=0;\n    bool overflow=false;\n    std::array<Z,2> switches{inf,inf};\n\
    };\n\ntemplate<class A,class B,class T>\nSequenceInterleaving solve(const A& a,const\
    \ B& b,const T& target,bool reconstruct) {\n    const Z n=a.size(),m=b.size();\n\
    \    using Parent=std::array<unsigned char,2>;\n    std::vector<Parent> prev;\n\
    \    if (m==inf) throw std::length_error(\"interleaving row too large\");\n  \
    \  if (reconstruct) {\n        if (n==inf || n+1>prev.max_size()/(m+1))\n    \
    \        throw std::length_error(\"interleaving traceback table too large\");\n\
    \        prev.resize((n+1)*(m+1));\n    }\n    std::vector<Cell> row(m+1);\n \
    \   for (Z i=0;;++i) {\n        for (Z j=0;j<=m;++j) {\n            if (!i &&\
    \ !j) {row[0].count=1;continue;}\n            Cell now;\n            auto append=[&](const\
    \ Cell& old,unsigned lane,bool first) {\n                if (old.overflow || old.count>max_count-now.count)\
    \ {\n                    now.count=max_count; now.overflow=true;\n           \
    \     } else now.count+=old.count;\n                if (first) {now.switches[lane]=0;return;}\n\
    \                for (unsigned char p=0;p<2;++p) if (old.switches[p]!=inf) {\n\
    \                    const auto candidate=old.switches[p]+(p!=lane);\n       \
    \             if (candidate<now.switches[lane]) {\n                        now.switches[lane]=candidate;\n\
    \                        if (reconstruct) prev[i*(m+1)+j][lane]=p;\n         \
    \           }\n                }\n            };\n            if (i && a[i-1]==target[i+j-1])\
    \ append(row[j],0,i==1 && !j);\n            if (j && b[j-1]==target[i+j-1]) append(row[j-1],1,j==1\
    \ && !i);\n            row[j]=now;\n        }\n        if (i==n) break;\n    }\n\
    \    const auto end=row[m];\n    SequenceInterleaving result;\n    result.embeddings=end.count;\
    \ result.overflow=end.overflow;\n    if (!end.count) return result;\n    if (!n\
    \ && !m) {result.min_switches=0;return result;}\n    unsigned char lane=end.switches[0]<=end.switches[1]?0:1;\n\
    \    result.min_switches=end.switches[lane];\n    if (reconstruct) {\n       \
    \ result.source.reserve(n+m);\n        for (Z i=n,j=m;i||j;) {\n            result.source.push_back(lane);\n\
    \            const auto p=prev[i*(m+1)+j][lane];\n            if (lane==0) --i;\
    \ else --j;\n            lane=p;\n        }\n        std::reverse(result.source.begin(),result.source.end());\n\
    \    }\n    return result;\n}\n} // namespace sequence_interleaving_detail\n\n\
    template<class A,class B,class T>\nSequenceInterleaving sequence_interleaving(const\
    \ A& a,const B& b,const T& target,\n                                         \
    \  bool reconstruct=true) {\n    const std::size_t n=a.size(),m=b.size(),total=target.size();\n\
    \    if (n>total || m!=total-n) return {};\n    if (n>=m) return sequence_interleaving_detail::solve(a,b,target,reconstruct);\n\
    \    auto out=sequence_interleaving_detail::solve(b,a,target,reconstruct);\n \
    \   for (auto& v:out.source) v^=1;\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SequenceInterleaving.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/SequenceInterleaving.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SequenceInterleaving {\n    std::uint64_t embeddings=0;\n\
    \    bool overflow=false;\n    std::optional<std::size_t> min_switches;\n    std::vector<unsigned\
    \ char> source;\n};\n\nnamespace sequence_interleaving_detail {\nusing Z=std::size_t;\n\
    using U=std::uint64_t;\ninline constexpr auto inf=std::numeric_limits<Z>::max();\n\
    inline constexpr auto max_count=std::numeric_limits<U>::max();\n\nstruct Cell\
    \ {\n    U count=0;\n    bool overflow=false;\n    std::array<Z,2> switches{inf,inf};\n\
    };\n\ntemplate<class A,class B,class T>\nSequenceInterleaving solve(const A& a,const\
    \ B& b,const T& target,bool reconstruct) {\n    const Z n=a.size(),m=b.size();\n\
    \    using Parent=std::array<unsigned char,2>;\n    std::vector<Parent> prev;\n\
    \    if (m==inf) throw std::length_error(\"interleaving row too large\");\n  \
    \  if (reconstruct) {\n        if (n==inf || n+1>prev.max_size()/(m+1))\n    \
    \        throw std::length_error(\"interleaving traceback table too large\");\n\
    \        prev.resize((n+1)*(m+1));\n    }\n    std::vector<Cell> row(m+1);\n \
    \   for (Z i=0;;++i) {\n        for (Z j=0;j<=m;++j) {\n            if (!i &&\
    \ !j) {row[0].count=1;continue;}\n            Cell now;\n            auto append=[&](const\
    \ Cell& old,unsigned lane,bool first) {\n                if (old.overflow || old.count>max_count-now.count)\
    \ {\n                    now.count=max_count; now.overflow=true;\n           \
    \     } else now.count+=old.count;\n                if (first) {now.switches[lane]=0;return;}\n\
    \                for (unsigned char p=0;p<2;++p) if (old.switches[p]!=inf) {\n\
    \                    const auto candidate=old.switches[p]+(p!=lane);\n       \
    \             if (candidate<now.switches[lane]) {\n                        now.switches[lane]=candidate;\n\
    \                        if (reconstruct) prev[i*(m+1)+j][lane]=p;\n         \
    \           }\n                }\n            };\n            if (i && a[i-1]==target[i+j-1])\
    \ append(row[j],0,i==1 && !j);\n            if (j && b[j-1]==target[i+j-1]) append(row[j-1],1,j==1\
    \ && !i);\n            row[j]=now;\n        }\n        if (i==n) break;\n    }\n\
    \    const auto end=row[m];\n    SequenceInterleaving result;\n    result.embeddings=end.count;\
    \ result.overflow=end.overflow;\n    if (!end.count) return result;\n    if (!n\
    \ && !m) {result.min_switches=0;return result;}\n    unsigned char lane=end.switches[0]<=end.switches[1]?0:1;\n\
    \    result.min_switches=end.switches[lane];\n    if (reconstruct) {\n       \
    \ result.source.reserve(n+m);\n        for (Z i=n,j=m;i||j;) {\n            result.source.push_back(lane);\n\
    \            const auto p=prev[i*(m+1)+j][lane];\n            if (lane==0) --i;\
    \ else --j;\n            lane=p;\n        }\n        std::reverse(result.source.begin(),result.source.end());\n\
    \    }\n    return result;\n}\n} // namespace sequence_interleaving_detail\n\n\
    template<class A,class B,class T>\nSequenceInterleaving sequence_interleaving(const\
    \ A& a,const B& b,const T& target,\n                                         \
    \  bool reconstruct=true) {\n    const std::size_t n=a.size(),m=b.size(),total=target.size();\n\
    \    if (n>total || m!=total-n) return {};\n    if (n>=m) return sequence_interleaving_detail::solve(a,b,target,reconstruct);\n\
    \    auto out=sequence_interleaving_detail::solve(b,a,target,reconstruct);\n \
    \   for (auto& v:out.source) v^=1;\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/SequenceInterleaving.hpp
  requiredBy:
  - tests/daily_sequence_interleaving.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/SequenceInterleaving.hpp
layout: document
title: "2\u5217\u306E\u9806\u5E8F\u4FDD\u5B58\u30DE\u30FC\u30B8\u3068\u76EE\u6A19\u5217\
  \u4E00\u81F4\u306E\u500B\u6570\u30FB\u6700\u5C0F\u5207\u66FF\u56DE\u6570"
---

## 問題

2つの元の列と目標列に対して、各元の列の順序を保ったまま全要素を混ぜて目標列を作る方法の個数と、元の列を切り替える最小回数を求める。

## API

- `sequence_interleaving(a,b,target,reconstruct=true)`：各列は `size()` と添字アクセスを持ち、要素を `==` で比較する。
- `embeddings` は各位置をどちらの元の列から取るかの方法数。同じ値でも選ぶ元の列が違えば別の方法。個数が `UINT64_MAX` を超えると `embeddings=UINT64_MAX`、`overflow=true`。ちょうど上限の個数は `overflow=false`。
- `min_switches` は隣接位置で元の列が変わった回数の最小値。目標長が元の2列の長さの和と異なるか、要素順を保って構成できなければ `nullopt`（方法数も0）。すべて空なら1通り、切り替え0回。
- `source` は最小回数の構成例。 `source[j]=0` は第1列、1は第2列から順に取る。 `reconstruct=false` や構成不能時は空列を返す。最小切り替え回数が同じ構成の選び方は未規定。

~~~cpp
#include "daily/string/SequenceInterleaving.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto r=eez::daily::sequence_interleaving("aa"sv,"aa"sv,"aaaa"sv);
    assert(r.embeddings==6 && r.min_switches==1 && r.source.size()==4);
}
~~~

## 計算量

元の列長を $N,M$ とする。両方が非空の場合、時間 $O(NM)$、領域は復元なしで $O(\min(N,M))$、復元ありで $O(NM)$。片方だけが空なら長い側に対して線形時間で、復元なしの領域は定数、復元ありは線形。両方空なら時間・領域とも定数。

元の2列から使った長さと、最後に使った元の列を状態にして、取り方の個数と最小の切り替え回数を集計する。
