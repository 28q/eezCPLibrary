---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/stable_partition_rounds.cpp
    title: tests/stable_partition_rounds.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StablePartitionRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/StablePartitionRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\nnamespace eez::daily\
    \ {\n// Distinct labeled tokens: one round of stable k-way bucketing.\nclass StablePartitionRounds\
    \ {\n    using S=std::size_t;\n    std::vector<S> group_; // original ID -> monotone\
    \ target run\n    S runs_;\n    StablePartitionRounds(std::vector<S> g,S r) :\
    \ group_(std::move(g)),runs_(r) {}\npublic:\n    // q[j] is the original 0-based\
    \ ID of target token j.\n    static std::optional<StablePartitionRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();\n        std::vector<S> g(n,n);\n\
    \        S r=0;\n        for (S j=0;j<n;++j) {\n            const S x=q[j];\n\
    \            if (x>=n || g[x]!=n) return std::nullopt;\n            if (!j ||\
    \ q[j-1]>x) ++r;\n            g[x]=r-1;\n        }\n        return StablePartitionRounds(std::move(g),r);\n\
    \    }\n    // Duplicate or mismatched keys are invalid; this does not solve the\n\
    \    // unlabeled duplicate-valued version of the problem.\n    template<class\
    \ Seq,class Compare=std::less<>>\n    static std::optional<StablePartitionRounds>\
    \ from_sequences(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S\
    \ n=p.size();\n        if (q.size()!=n) return std::nullopt;\n        std::map<typename\
    \ Seq::value_type,S,Compare> id(cmp);\n        S i=0;\n        for (const auto&\
    \ x : p) if (!id.try_emplace(x,i++).second) return std::nullopt;\n        std::vector<S>\
    \ target; target.reserve(n);\n        for (const auto& x : q) {\n            auto\
    \ it=id.find(x); if (it==id.end()) return std::nullopt;\n            target.push_back(it->second);\n\
    \        }\n        return from_permutation(target);\n    }\n    S rising_runs()\
    \ const { return runs_; }\n    const std::vector<S>& run_of_source() const { return\
    \ group_; }\n    // At k=0 or 1, only the zero-round identity is possible.\n \
    \   std::optional<S> min_rounds(S k=2) const {\n        if (runs_<=1) return 0;\n\
    \        if (k<2) return std::nullopt;\n        S r=0;\n        for (S x=runs_-1;x;x/=k)\
    \ ++r;\n        return r;\n    }\n    // Minimum POSITIVE k that suffices in at\
    \ most d rounds.\n    std::optional<S> min_buckets(S d) const {\n        if (runs_<=1)\
    \ return 1;\n        if (d==0) return std::nullopt;\n        S lo=2,hi=runs_;\n\
    \        while (lo<hi) {\n            const S k=lo+(hi-lo)/2;\n            if\
    \ (*min_rounds(k)<=d) hi=k; else lo=k+1;\n        }\n        return lo;\n    }\n\
    \    class Plan {\n        friend class StablePartitionRounds;\n        std::vector<S>\
    \ g_, power_; // least-significant digit first\n        S runs_,k_;\n        Plan(const\
    \ StablePartitionRounds& t,S k) : g_(t.group_),runs_(t.runs_),k_(k) {\n      \
    \      if (runs_<=1) return;\n            for (S p=1;;) {\n                power_.push_back(p);\n\
    \                if (p>(runs_-1)/k) break;\n                p*=k;\n          \
    \  }\n        }\n    public:\n        S rounds() const { return power_.size();\
    \ }\n        // An original ID always refers to the same token.\n        S bucket(S\
    \ original_id,S round) const {\n            return (g_.at(original_id)/power_.at(round))%k_;\n\
    \        }\n        std::vector<S> order_after(S completed) const {\n        \
    \    if (completed>rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            if (g_.empty()) return {};\n            const S mod=completed==rounds()?runs_:power_[completed];\n\
    \            std::vector<S> next(mod),out(g_.size());\n            for (S x:g_)\
    \ ++next[x%mod];\n            S sum=0;\n            for (auto& count:next) {const\
    \ S old=count;count=sum;sum+=old;}\n            for (S i=0;i<g_.size();++i) out[next[g_[i]%mod]++]=i;\n\
    \            return out;\n        }\n        // Colors indexed by position immediately\
    \ before this round.\n        std::vector<S> labels(S round) const {\n       \
    \     if (round>=rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            auto a=order_after(round);\n            for (auto& i:a) i=bucket(i,round);\n\
    \            return a;\n        }\n    };\n    std::optional<Plan> plan(S k=2)\
    \ const {\n        if (!min_rounds(k)) return std::nullopt;\n        return Plan(*this,k);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StablePartitionRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StablePartitionRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\nnamespace eez::daily\
    \ {\n// Distinct labeled tokens: one round of stable k-way bucketing.\nclass StablePartitionRounds\
    \ {\n    using S=std::size_t;\n    std::vector<S> group_; // original ID -> monotone\
    \ target run\n    S runs_;\n    StablePartitionRounds(std::vector<S> g,S r) :\
    \ group_(std::move(g)),runs_(r) {}\npublic:\n    // q[j] is the original 0-based\
    \ ID of target token j.\n    static std::optional<StablePartitionRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();\n        std::vector<S> g(n,n);\n\
    \        S r=0;\n        for (S j=0;j<n;++j) {\n            const S x=q[j];\n\
    \            if (x>=n || g[x]!=n) return std::nullopt;\n            if (!j ||\
    \ q[j-1]>x) ++r;\n            g[x]=r-1;\n        }\n        return StablePartitionRounds(std::move(g),r);\n\
    \    }\n    // Duplicate or mismatched keys are invalid; this does not solve the\n\
    \    // unlabeled duplicate-valued version of the problem.\n    template<class\
    \ Seq,class Compare=std::less<>>\n    static std::optional<StablePartitionRounds>\
    \ from_sequences(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S\
    \ n=p.size();\n        if (q.size()!=n) return std::nullopt;\n        std::map<typename\
    \ Seq::value_type,S,Compare> id(cmp);\n        S i=0;\n        for (const auto&\
    \ x : p) if (!id.try_emplace(x,i++).second) return std::nullopt;\n        std::vector<S>\
    \ target; target.reserve(n);\n        for (const auto& x : q) {\n            auto\
    \ it=id.find(x); if (it==id.end()) return std::nullopt;\n            target.push_back(it->second);\n\
    \        }\n        return from_permutation(target);\n    }\n    S rising_runs()\
    \ const { return runs_; }\n    const std::vector<S>& run_of_source() const { return\
    \ group_; }\n    // At k=0 or 1, only the zero-round identity is possible.\n \
    \   std::optional<S> min_rounds(S k=2) const {\n        if (runs_<=1) return 0;\n\
    \        if (k<2) return std::nullopt;\n        S r=0;\n        for (S x=runs_-1;x;x/=k)\
    \ ++r;\n        return r;\n    }\n    // Minimum POSITIVE k that suffices in at\
    \ most d rounds.\n    std::optional<S> min_buckets(S d) const {\n        if (runs_<=1)\
    \ return 1;\n        if (d==0) return std::nullopt;\n        S lo=2,hi=runs_;\n\
    \        while (lo<hi) {\n            const S k=lo+(hi-lo)/2;\n            if\
    \ (*min_rounds(k)<=d) hi=k; else lo=k+1;\n        }\n        return lo;\n    }\n\
    \    class Plan {\n        friend class StablePartitionRounds;\n        std::vector<S>\
    \ g_, power_; // least-significant digit first\n        S runs_,k_;\n        Plan(const\
    \ StablePartitionRounds& t,S k) : g_(t.group_),runs_(t.runs_),k_(k) {\n      \
    \      if (runs_<=1) return;\n            for (S p=1;;) {\n                power_.push_back(p);\n\
    \                if (p>(runs_-1)/k) break;\n                p*=k;\n          \
    \  }\n        }\n    public:\n        S rounds() const { return power_.size();\
    \ }\n        // An original ID always refers to the same token.\n        S bucket(S\
    \ original_id,S round) const {\n            return (g_.at(original_id)/power_.at(round))%k_;\n\
    \        }\n        std::vector<S> order_after(S completed) const {\n        \
    \    if (completed>rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            if (g_.empty()) return {};\n            const S mod=completed==rounds()?runs_:power_[completed];\n\
    \            std::vector<S> next(mod),out(g_.size());\n            for (S x:g_)\
    \ ++next[x%mod];\n            S sum=0;\n            for (auto& count:next) {const\
    \ S old=count;count=sum;sum+=old;}\n            for (S i=0;i<g_.size();++i) out[next[g_[i]%mod]++]=i;\n\
    \            return out;\n        }\n        // Colors indexed by position immediately\
    \ before this round.\n        std::vector<S> labels(S round) const {\n       \
    \     if (round>=rounds()) throw std::out_of_range(\"stable partition round\"\
    );\n            auto a=order_after(round);\n            for (auto& i:a) i=bucket(i,round);\n\
    \            return a;\n        }\n    };\n    std::optional<Plan> plan(S k=2)\
    \ const {\n        if (!min_rounds(k)) return std::nullopt;\n        return Plan(*this,k);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StablePartitionRounds.hpp
  requiredBy:
  - tests/stable_partition_rounds.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StablePartitionRounds.hpp
layout: document
title: "\u5B89\u5B9A k \u5206\u5272\u306B\u3088\u308B\u9806\u5217\u5909\u63DB\u306E\
  \u6700\u5C0F\u64CD\u4F5C\u56DE\u6570"
---

## 問題

相異なる $N$ 個の要素からなる列 $P$ と、その並べ替え $Q$ が与えられる。各操作で全要素を $k$ 群（番号 $0,\ldots,k-1$）に分け、**各群の内部の現在順序を保ったまま**、群番号の昇順に連結する。$P$ を $Q$ にする最小操作回数と各回の群割当を求める。$k=2$ なら安定二分割（逆リフルシャッフル）である。以後、各群を箱、各同時操作をラウンドとも呼ぶ。

例えば $P=[0,1,2,3,4]$, $Q=[3,0,4,1,2]$ には安定二分割が 2 回必要。現在位置順に次のラベルを使えば達成できる。

| 実行直前の列 | 各位置の箱番号 | 分割後の列 |
|---|---|---|
| $[0,1,2,3,4]$ | $[1,0,0,0,1]$ | $[1,2,3,0,4]$ |
| $[1,2,3,0,4]$ | $[1,1,0,0,0]$ | $[3,0,4,1,2]$ |

## 使用例

~~~cpp
#include "daily/algorithm/StablePartitionRounds.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using T = eez::daily::StablePartitionRounds;
    using V = std::vector<std::size_t>;
    V q{3,0,4,1,2}; // Q に並ぶ元の添字。P は [0,1,2,3,4]。
    auto t = T::from_permutation(q).value();
    assert(t.min_rounds(2) == 2 && t.min_buckets(1) == 3);
    auto w = t.plan(2).value();
    assert((w.labels(0) == V{1,0,0,0,1}));
    assert((w.order_after(1) == V{1,2,3,0,4}));
    assert((w.labels(1) == V{1,1,0,0,0})); // 第 2 回の「現在位置」順
    assert(w.order_after(w.rounds()) == q);
}
~~~

## API

名前空間は `eez::daily`。添字・ラウンドは 0 始まり。

- `StablePartitionRounds::from_permutation(q)`：$Q$ に現れる元の添字列から構築する。`q` は `vector<size_t>`、値が $[0,N)$ の順列でない場合は `nullopt`。
- `StablePartitionRounds::from_sequences(p,q[,cmp])`：任意の相異なるラベル（整数・文字など）を元の添字に引き直す。長さ・ラベル集合が違う場合や、同値なラベルが重複する場合は `nullopt`。同じ値の出現を自由に交換して最適化する問題には対応しない。
- `t.rising_runs()`：$Q$ に並ぶ元添字列を極大な連続増加区間に分けた本数 $R$。空列は 0。`run_of_source()` は各元添字に対応する区間番号を返す。
- `t.min_rounds(k=2)` / `t.plan(k=2)`：最小回数 / その圧縮手順。$k\le 1$ では、はじめから一致している場合だけ 0 回で可、それ以外は `nullopt`。
- `t.min_buckets(d)`：高々 $d$ 回で十分な最小の**正の**箱数。0 回で一致していなければ `nullopt`、既に一致していれば 1。
- `w.rounds()` / `w.bucket(original_id, round)`：手順の長さ / 指定された元の要素がその回に入る箱。ラベルは移動しても元 ID で引ける。
- `w.order_after(s)`：最初の $s$ 回を終えた列を元 ID で返す。直前の回から再生する必要はない。$0\le s\le$`w.rounds()`。
- `w.labels(round)`：指定したラウンドの**開始時の位置順**に箱番号を返す。手順の範囲外の元 ID・ラウンドには例外 `std::out_of_range`。

## 最適性

各要素が $d$ 回に受け取った箱番号の履歴を考える。安定分割を繰り返した結果は、履歴を**最後の箱番号から**辞書順に並べた順であり、同じ履歴の内部では元の順序のまま。従って、最終列は高々 $k^d$ 本の元添字の連続増加区間の連結となり、$R\le k^d$ が必要である。

逆に、$Q$ の各極大連続増加区間に先頭から $0,1,\ldots,R-1$ と番号を付ける。区間番号を $k$ 進表記し、各桁を**下位から順に**箱番号として使えば、安定な基数ソートによって区間番号順に並ぶ。区間内は元の順序がちょうど $Q$ の順序なので十分。$R\ge 2, k\ge 2$ の最小回数は $\lceil\log_k R\rceil$。実装は浮動小数点を使わず整数除算で求める。

## 計算量

$L$ を最小ラウンド数とする。既に一致する場合や空列では回数・箱数の判定は定数時間。対数は 1 以上とする。

| 操作 | 時間 | 内容 |
|---|---|---|
| `from_permutation` / `from_sequences` | $O(N)$ / $O(N\log N)$ | ラベル比較は定数時間とする |
| `min_rounds` / `min_buckets` | $O(L)$ / $O(\log^2 N)$ | 箱数は二分探索 |
| `plan` | $O(N+L)$ | 全 $NL$ 個のラベル表を持たず、元要素ごとの区間番号と桁の重みだけ保持 |
| `rounds`, `bucket` | $O(1)$ | 個別の問い合わせ |
| `order_after`, `labels` | $O(N)$ | 直前までの下位桁をキーに 1 回の計数ソート |

構築・各問い合わせの領域は $O(N)$ 以下。箱数 $k$ が $N$ より大きくても $k$ 個の配列は作らない。

## 検証

$N\le 6$, $0\le k\le 4$ で、各ラウンドの箱割当を全列挙する独立 BFS と全順列を比較。返したラベルを現在位置に適用して各途中順序と最終列も検証する。20 万要素の逆順、最大の size_t を箱数にした場合、不正な順列、空列も含む。
