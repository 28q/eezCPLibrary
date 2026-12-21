---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_modulo_snapshots.cpp
    title: tests/daily_distinct_modulo_snapshots.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeXorBasis.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeXorBasis.hpp
  bundledCode: "#line 2 \"daily/data-structure/StaticRangeXorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Position-prioritized elimination; every suffix of an indexed\
    \ prefix\n// keeps a spanning basis by discarding pivots earlier than its left\
    \ end.\ntemplate<std::unsigned_integral UInt>\nrequires (!std::same_as<UInt,bool>)\n\
    class StaticRangeXorBasis {\n    static constexpr int B=std::numeric_limits<UInt>::digits;\n\
    \    struct State {\n        std::array<UInt,B> v{};\n        std::array<std::size_t,B>\
    \ pos{};\n        void insert(UInt x,std::size_t i) {\n            while (x) {\n\
    \                int j=std::bit_width(x)-1;\n                if (!v[j]) { v[j]=x;\
    \ pos[j]=i; return; }\n                if (pos[j]<i) { std::swap(v[j],x); std::swap(pos[j],i);\
    \ }\n                x^=v[j];\n            }\n        }\n    };\npublic:\n   \
    \ class Basis {\n        friend class StaticRangeXorBasis;\n        std::array<UInt,B>\
    \ v_{};\n    public:\n        int rank() const {\n            int k=0;\n     \
    \       for (UInt v:v_) k+=(v!=0);\n            return k;\n        }\n       \
    \ bool contains(UInt x) const {\n            while (x) {\n                int\
    \ j=std::bit_width(x)-1;\n                if (!v_[j]) return false;\n        \
    \        x^=v_[j];\n            }\n            return true;\n        }\n     \
    \   UInt maximum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])>seed) seed^=v_[j];\n            return seed;\n\
    \        }\n        UInt minimum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])<seed) seed^=v_[j];\n            return seed;\n\
    \        }\n    };\n\n    explicit StaticRangeXorBasis(std::vector<UInt> data,std::size_t\
    \ stride=16)\n        :a_(std::move(data)),stride_(stride) {\n        if (!stride_)\
    \ throw std::invalid_argument(\"StaticRangeXorBasis stride\");\n        checkpoints_.reserve(a_.size()/stride_+1);\n\
    \        checkpoints_.emplace_back();\n        State state;\n        for (std::size_t\
    \ i=0;i<a_.size();++i) {\n            state.insert(a_[i],i);\n            if ((i+1)%stride_==0)\
    \ checkpoints_.push_back(state);\n        }\n    }\n    Basis query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>a_.size()) throw std::out_of_range(\"\
    StaticRangeXorBasis range\");\n        if (l==r) return {};\n        auto k=r/stride_;\n\
    \        auto state=checkpoints_[k];\n        for (std::size_t i=k*stride_;i<r;++i)\
    \ state.insert(a_[i],i);\n        Basis result;\n        for (int j=0;j<B;++j)\n\
    \            if (state.pos[j]>=l) result.v_[j]=state.v[j];\n        return result;\n\
    \    }\nprivate:\n    std::vector<UInt> a_;\n    std::size_t stride_;\n    std::vector<State>\
    \ checkpoints_;\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeXorBasis.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Position-prioritized elimination; every suffix of an indexed\
    \ prefix\n// keeps a spanning basis by discarding pivots earlier than its left\
    \ end.\ntemplate<std::unsigned_integral UInt>\nrequires (!std::same_as<UInt,bool>)\n\
    class StaticRangeXorBasis {\n    static constexpr int B=std::numeric_limits<UInt>::digits;\n\
    \    struct State {\n        std::array<UInt,B> v{};\n        std::array<std::size_t,B>\
    \ pos{};\n        void insert(UInt x,std::size_t i) {\n            while (x) {\n\
    \                int j=std::bit_width(x)-1;\n                if (!v[j]) { v[j]=x;\
    \ pos[j]=i; return; }\n                if (pos[j]<i) { std::swap(v[j],x); std::swap(pos[j],i);\
    \ }\n                x^=v[j];\n            }\n        }\n    };\npublic:\n   \
    \ class Basis {\n        friend class StaticRangeXorBasis;\n        std::array<UInt,B>\
    \ v_{};\n    public:\n        int rank() const {\n            int k=0;\n     \
    \       for (UInt v:v_) k+=(v!=0);\n            return k;\n        }\n       \
    \ bool contains(UInt x) const {\n            while (x) {\n                int\
    \ j=std::bit_width(x)-1;\n                if (!v_[j]) return false;\n        \
    \        x^=v_[j];\n            }\n            return true;\n        }\n     \
    \   UInt maximum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])>seed) seed^=v_[j];\n            return seed;\n\
    \        }\n        UInt minimum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])<seed) seed^=v_[j];\n            return seed;\n\
    \        }\n    };\n\n    explicit StaticRangeXorBasis(std::vector<UInt> data,std::size_t\
    \ stride=16)\n        :a_(std::move(data)),stride_(stride) {\n        if (!stride_)\
    \ throw std::invalid_argument(\"StaticRangeXorBasis stride\");\n        checkpoints_.reserve(a_.size()/stride_+1);\n\
    \        checkpoints_.emplace_back();\n        State state;\n        for (std::size_t\
    \ i=0;i<a_.size();++i) {\n            state.insert(a_[i],i);\n            if ((i+1)%stride_==0)\
    \ checkpoints_.push_back(state);\n        }\n    }\n    Basis query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>a_.size()) throw std::out_of_range(\"\
    StaticRangeXorBasis range\");\n        if (l==r) return {};\n        auto k=r/stride_;\n\
    \        auto state=checkpoints_[k];\n        for (std::size_t i=k*stride_;i<r;++i)\
    \ state.insert(a_[i],i);\n        Basis result;\n        for (int j=0;j<B;++j)\n\
    \            if (state.pos[j]>=l) result.v_[j]=state.v[j];\n        return result;\n\
    \    }\nprivate:\n    std::vector<UInt> a_;\n    std::size_t stride_;\n    std::vector<State>\
    \ checkpoints_;\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/StaticRangeXorBasis.hpp
  requiredBy:
  - tests/daily_distinct_modulo_snapshots.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/StaticRangeXorBasis.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E\u90E8\u5206\u96C6\u5408 XOR \u57FA\u5E95"
---

非負整数列と区間 $[l,r)$ が与えられる。
区間内の位置を任意個選んだとき、選んだ値の XOR で作れる集合を求める。

## API

- `StaticRangeXorBasis<UInt>(a,stride=16)`：固定配列を受け取ります。型は `bool` 以外の符号なし整数型で、`stride` は正。
- `query(l,r)`：区間 $[l,r)$ の基底を値で返します。空区間ならランク $0$（作れる XOR は $0$ のみ）。
- 基底の `rank()`、`contains(x)`：次元、$x$ が作れるか。
- 基底の `maximum(seed=0)` / `minimum(seed=0)`：部分集合の XOR をさらに `seed` と XOR した値の最大・最小。
  `contains(x)` は種を混ぜる前の部分集合 XOR の集合に対する判定です。

空集合の XOR は $0$。連続部分列や要素一つだけを選ぶクエリではない。
作れる異なる値の総数は、次元を $k$ とすると $2^k$。
更新や、選択した添字の復元には対応しない。

## 計算量

$W$ を整数のビット幅、$S$ を `stride` とする。
構築 $O(NW)$、非空区間からの基底取得 $O(W(1+(r\bmod S)))$、基底の各操作 $O(W)$。
空区間では基底を返すだけで入力配列を調べません。
領域は $O(N+W(1+N/S))$ ワード。
左端以降の生成元を優先する基底を $S$ ごとに保存する。
