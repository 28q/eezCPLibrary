---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_forward_jump_sequence.cpp
    title: tests/daily_forward_jump_sequence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/ForwardJumpSequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ForwardJumpSequence.hpp
  bundledCode: "#line 2 \"daily/data-structure/ForwardJumpSequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ForwardJumpSequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T,class Op>\nclass ForwardJumpSequence\
    \ {\n    using Index = std::size_t;\n    struct Shortcut {\n        Index destination,last,steps;\n\
    \        T aggregate;\n    };\n\npublic:\n    struct Walk {\n        Index destination,steps;\n\
    \        std::optional<Index> last_source;\n        T aggregate;\n    };\n\n \
    \   ForwardJumpSequence(std::vector<Index> next,std::vector<T> label,Op op,T identity,\n\
    \                        Index block_size = 0)\n        : next_(std::move(next)),label_(std::move(label)),op_(std::move(op)),\n\
    \          identity_(std::move(identity)),width_(block_size ? block_size : default_width(size()))\
    \ {\n        if (label_.size() != size()) throw std::invalid_argument(\"ForwardJumpSequence\
    \ labels size\");\n        for (Index i = 0; i < size(); ++i) validate_edge(i,next_[i]);\n\
    \        jump_.resize(size(),Shortcut{0,0,0,identity_});\n        for (Index start\
    \ = 0; start < size();) {\n            const Index stop = start+std::min(size()-start,width_);\n\
    \            rebuild(start,stop);\n            start = stop;\n        }\n    }\n\
    \n    Index size() const { return next_.size(); }\n    Index next(Index i) const\
    \ { return next_.at(i); }\n    decltype(auto) label(Index i) const { return label_.at(i);\
    \ }\n\n    void set(Index i,Index j,T value) {\n        validate_edge(i,j);\n\
    \        next_[i] = j;\n        label_[i] = std::move(value);\n        rebuild_block(i);\n\
    \    }\n\n    void set_next(Index i,Index j) {\n        validate_edge(i,j);\n\
    \        if (next_[i] == j) return;\n        next_[i] = j;\n        rebuild_block(i);\n\
    \    }\n\n    void set_label(Index i,T value) {\n        label_.at(i) = std::move(value);\n\
    \        rebuild_block(i);\n    }\n\n    Walk walk(Index start,std::uint64_t steps)\
    \ const {\n        validate_start(start);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (steps && answer.destination != size()) {\n            const auto&\
    \ q = jump_[answer.destination];\n            if (q.steps <= steps) {\n      \
    \          steps -= q.steps;\n                append(answer,q);\n            }\
    \ else {\n                // Once a full shortcut is too long, the walk ends in\
    \ this block.\n                for (std::uint64_t j = 0; j < steps; ++j) step(answer);\n\
    \                break;\n            }\n        }\n        return answer;\n  \
    \  }\n\n    Walk exit(Index start,Index limit) const {\n        validate_start(start);\n\
    \        validate_start(limit);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination < limit) {\n            const auto i = answer.destination;\n\
    \            if (block_end(i) <= limit) append(answer,jump_[i]);\n           \
    \ else step(answer);\n        }\n        return answer;\n    }\n\n    template<class\
    \ Pred>\n    Walk max_prefix(Index start,Pred accept) const {\n        validate_start(start);\n\
    \        if (!std::invoke(accept,identity_)) throw std::invalid_argument(\"ForwardJumpSequence\
    \ predicate identity\");\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination != size()) {\n            const auto i = answer.destination;\n\
    \            const auto& q = jump_[i];\n            T next = std::invoke(op_,answer.aggregate,q.aggregate);\n\
    \            if (std::invoke(accept,next)) {\n                answer.aggregate\
    \ = std::move(next);\n                answer.destination = q.destination;\n  \
    \              answer.steps += q.steps;\n                answer.last_source =\
    \ q.last;\n            } else {\n                const auto stop = block_end(i);\n\
    \                while (answer.destination < stop) {\n                    const\
    \ auto source = answer.destination;\n                    next = std::invoke(op_,answer.aggregate,label_[source]);\n\
    \                    if (!std::invoke(accept,next)) return answer;\n         \
    \           answer.aggregate = std::move(next);\n                    answer.destination\
    \ = next_[source];\n                    ++answer.steps;\n                    answer.last_source\
    \ = source;\n                }\n            }\n        }\n        return answer;\n\
    \    }\n\nprivate:\n    std::vector<Index> next_;\n    std::vector<T> label_;\n\
    \    Op op_;\n    T identity_;\n    Index width_;\n    std::vector<Shortcut> jump_;\n\
    \n    static Index default_width(Index n) {\n        Index s = 1;\n        while\
    \ (s < n/s) ++s;\n        return s;\n    }\n\n    Index block_end(Index i) const\
    \ {\n        const Index start = i-i%width_;\n        return start+std::min(size()-start,width_);\n\
    \    }\n\n    void validate_edge(Index i,Index j) const {\n        if (i >= size()\
    \ || j <= i || j > size()) throw std::out_of_range(\"ForwardJumpSequence edge\"\
    );\n    }\n\n    void validate_start(Index i) const {\n        if (i > size())\
    \ throw std::out_of_range(\"ForwardJumpSequence position\");\n    }\n\n    void\
    \ rebuild(Index start,Index stop) {\n        for (Index i = stop; i != start;)\
    \ {\n            --i;\n            const Index j = next_[i];\n            if (j\
    \ >= stop) jump_[i] = {j,i,1,label_[i]};\n            else {\n               \
    \ const auto& q = jump_[j];\n                jump_[i] = {q.destination,q.last,q.steps+1,std::invoke(op_,label_[i],q.aggregate)};\n\
    \            }\n        }\n    }\n\n    void rebuild_block(Index i) { rebuild(i-i%width_,block_end(i));\
    \ }\n\n    void step(Walk& out) const {\n        const Index i = out.destination;\n\
    \        out.aggregate = std::invoke(op_,out.aggregate,label_[i]);\n        out.destination\
    \ = next_[i];\n        ++out.steps;\n        out.last_source = i;\n    }\n\n \
    \   void append(Walk& out,const Shortcut& q) const {\n        out.aggregate =\
    \ std::invoke(op_,out.aggregate,q.aggregate);\n        out.destination = q.destination;\n\
    \        out.steps += q.steps;\n        out.last_source = q.last;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ForwardJumpSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/ForwardJumpSequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T,class Op>\nclass ForwardJumpSequence\
    \ {\n    using Index = std::size_t;\n    struct Shortcut {\n        Index destination,last,steps;\n\
    \        T aggregate;\n    };\n\npublic:\n    struct Walk {\n        Index destination,steps;\n\
    \        std::optional<Index> last_source;\n        T aggregate;\n    };\n\n \
    \   ForwardJumpSequence(std::vector<Index> next,std::vector<T> label,Op op,T identity,\n\
    \                        Index block_size = 0)\n        : next_(std::move(next)),label_(std::move(label)),op_(std::move(op)),\n\
    \          identity_(std::move(identity)),width_(block_size ? block_size : default_width(size()))\
    \ {\n        if (label_.size() != size()) throw std::invalid_argument(\"ForwardJumpSequence\
    \ labels size\");\n        for (Index i = 0; i < size(); ++i) validate_edge(i,next_[i]);\n\
    \        jump_.resize(size(),Shortcut{0,0,0,identity_});\n        for (Index start\
    \ = 0; start < size();) {\n            const Index stop = start+std::min(size()-start,width_);\n\
    \            rebuild(start,stop);\n            start = stop;\n        }\n    }\n\
    \n    Index size() const { return next_.size(); }\n    Index next(Index i) const\
    \ { return next_.at(i); }\n    decltype(auto) label(Index i) const { return label_.at(i);\
    \ }\n\n    void set(Index i,Index j,T value) {\n        validate_edge(i,j);\n\
    \        next_[i] = j;\n        label_[i] = std::move(value);\n        rebuild_block(i);\n\
    \    }\n\n    void set_next(Index i,Index j) {\n        validate_edge(i,j);\n\
    \        if (next_[i] == j) return;\n        next_[i] = j;\n        rebuild_block(i);\n\
    \    }\n\n    void set_label(Index i,T value) {\n        label_.at(i) = std::move(value);\n\
    \        rebuild_block(i);\n    }\n\n    Walk walk(Index start,std::uint64_t steps)\
    \ const {\n        validate_start(start);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (steps && answer.destination != size()) {\n            const auto&\
    \ q = jump_[answer.destination];\n            if (q.steps <= steps) {\n      \
    \          steps -= q.steps;\n                append(answer,q);\n            }\
    \ else {\n                // Once a full shortcut is too long, the walk ends in\
    \ this block.\n                for (std::uint64_t j = 0; j < steps; ++j) step(answer);\n\
    \                break;\n            }\n        }\n        return answer;\n  \
    \  }\n\n    Walk exit(Index start,Index limit) const {\n        validate_start(start);\n\
    \        validate_start(limit);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination < limit) {\n            const auto i = answer.destination;\n\
    \            if (block_end(i) <= limit) append(answer,jump_[i]);\n           \
    \ else step(answer);\n        }\n        return answer;\n    }\n\n    template<class\
    \ Pred>\n    Walk max_prefix(Index start,Pred accept) const {\n        validate_start(start);\n\
    \        if (!std::invoke(accept,identity_)) throw std::invalid_argument(\"ForwardJumpSequence\
    \ predicate identity\");\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination != size()) {\n            const auto i = answer.destination;\n\
    \            const auto& q = jump_[i];\n            T next = std::invoke(op_,answer.aggregate,q.aggregate);\n\
    \            if (std::invoke(accept,next)) {\n                answer.aggregate\
    \ = std::move(next);\n                answer.destination = q.destination;\n  \
    \              answer.steps += q.steps;\n                answer.last_source =\
    \ q.last;\n            } else {\n                const auto stop = block_end(i);\n\
    \                while (answer.destination < stop) {\n                    const\
    \ auto source = answer.destination;\n                    next = std::invoke(op_,answer.aggregate,label_[source]);\n\
    \                    if (!std::invoke(accept,next)) return answer;\n         \
    \           answer.aggregate = std::move(next);\n                    answer.destination\
    \ = next_[source];\n                    ++answer.steps;\n                    answer.last_source\
    \ = source;\n                }\n            }\n        }\n        return answer;\n\
    \    }\n\nprivate:\n    std::vector<Index> next_;\n    std::vector<T> label_;\n\
    \    Op op_;\n    T identity_;\n    Index width_;\n    std::vector<Shortcut> jump_;\n\
    \n    static Index default_width(Index n) {\n        Index s = 1;\n        while\
    \ (s < n/s) ++s;\n        return s;\n    }\n\n    Index block_end(Index i) const\
    \ {\n        const Index start = i-i%width_;\n        return start+std::min(size()-start,width_);\n\
    \    }\n\n    void validate_edge(Index i,Index j) const {\n        if (i >= size()\
    \ || j <= i || j > size()) throw std::out_of_range(\"ForwardJumpSequence edge\"\
    );\n    }\n\n    void validate_start(Index i) const {\n        if (i > size())\
    \ throw std::out_of_range(\"ForwardJumpSequence position\");\n    }\n\n    void\
    \ rebuild(Index start,Index stop) {\n        for (Index i = stop; i != start;)\
    \ {\n            --i;\n            const Index j = next_[i];\n            if (j\
    \ >= stop) jump_[i] = {j,i,1,label_[i]};\n            else {\n               \
    \ const auto& q = jump_[j];\n                jump_[i] = {q.destination,q.last,q.steps+1,std::invoke(op_,label_[i],q.aggregate)};\n\
    \            }\n        }\n    }\n\n    void rebuild_block(Index i) { rebuild(i-i%width_,block_end(i));\
    \ }\n\n    void step(Walk& out) const {\n        const Index i = out.destination;\n\
    \        out.aggregate = std::invoke(op_,out.aggregate,label_[i]);\n        out.destination\
    \ = next_[i];\n        ++out.steps;\n        out.last_source = i;\n    }\n\n \
    \   void append(Walk& out,const Shortcut& q) const {\n        out.aggregate =\
    \ std::invoke(op_,out.aggregate,q.aggregate);\n        out.destination = q.destination;\n\
    \        out.steps += q.steps;\n        out.last_source = q.last;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/ForwardJumpSequence.hpp
  requiredBy:
  - tests/daily_forward_jump_sequence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/ForwardJumpSequence.hpp
layout: document
title: "\u70B9\u5909\u66F4\u3064\u304D\u524D\u9032\u30B8\u30E3\u30F3\u30D7\u306E\u533A\
  \u9593\u96C6\u7D04"
---

位置 $0,\ldots,N-1$ に、それぞれ現在位置より後ろへのジャンプ先と、ジャンプに付いた値が与えられる。
ジャンプ先や値を一点ずつ置き換えながら、指定回数の移動先、ある境界を初めて越える位置、
または集約が条件を満たす限り進んだときの位置を求める。
どの照会でも、途中で使った値をジャンプ順で集約できる。

位置 $N$ は列外の終点。各ジャンプは右方向にしか進まない。

## API

- `ForwardJumpSequence(next,label,op,identity,block_size=0)`：ジャンプ先・値の列、結合演算と単位元から構築。ブロック幅 $0$ は自動。
- `size()`、 `next(i)`、 `label(i)`：列長、第 $i$ 位置のジャンプ先と値。
- `set(i,j,value)`、 `set_next(i,j)`、 `set_label(i,value)`：両方、一方ずつの点置換。
- `walk(start,steps)`：最大で指定回数ジャンプする。列外に着いた時点で止まる。
- `exit(start,limit)`：位置が `limit` 以上になるまでジャンプする。飛び越した場合は実際の到達位置を返す。
- `max_prefix(start,accept)`：集約値が `accept` を満たす最長のジャンプ列。単位元は受理し、ジャンプ列の接頭辞で真から偽になった後は真に戻らない判定を渡す。
- 返り値 `Walk` の `destination` は到達位置、 `steps` は実際の回数、 `last_source` は最後に出発した位置。
  `aggregate` は各ジャンプ元のラベルの集約。到達位置のラベルは、その位置から出発していなければ含めない。

$0\le i<j\le N$ の前進ジャンプが必要。開始位置 $N$ や回数 $0$ の照会もできる。
ジャンプなしなら最後の出発位置は `nullopt`、集約は単位元。
結合演算には結合律が必要だが、可換でなくてよい。

## 計算量

ブロック幅を $S$ とする。既定では $\sqrt N$ 程度。
集約の値コピー・結合・判定を $O(1)$ とする。

- 構築 $O(N)$、領域 $O(N)$。各位置にジャンプ先・ラベル・ブロック外へのショートカットを一つずつ保持する。1位置あたり添字型4個と値型2個のほか、構造体のアラインメント分を使う。
- 一点置換 $O(S)$。ジャンプ先やラベルの参照 $O(1)$。
- 照会 $O(S+N/S)$。

ブロック内を後ろから走査すると、各位置から初めてブロック外へ出るまでの情報を合成できる。
照会では完全に使えるブロック内のジャンプ列をまとめて進み、
回数・境界・判定が途中で切れる最後のブロックだけ一歩ずつ調べる。

## Verify

[Codeforces 13E - Holes](https://codeforces.com/contest/13/problem/E)
は、 `exit(i,N)` の最後の出発位置と回数だけを使う場合。
