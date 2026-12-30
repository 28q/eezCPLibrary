---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/word_subsequences.cpp
    title: tests/word_subsequences.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
    title: verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/WordSubsequences.hpp
  bundledCode: "#line 2 \"fast/string/WordSubsequences.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Distinct nonempty subsequence\
    \ words accepted by a weighted deterministic\n// automaton. The representative\
    \ of each word is its greedy embedding.\ntemplate<class S>\nclass WordSubsequences\
    \ {\npublic:\n    using T = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n\
    \    using Count = __uint128_t;\n    struct Profile { Count count; T total; };\n\
    \    struct Step { int to; T weight; }; // -1 means no transition\nprivate:\n\
    \    static constexpr Count cap = Count(1)<<64;\n    struct Node {\n        std::uint64_t\
    \ count;\n        int left, right; // negative left encodes saturation; leaf right\
    \ is pos+1\n    };\n    S op_;\n    int n_, q_, sigma_;\n    std::vector<int>\
    \ letters_, root_;\n    std::vector<Step> step_;\n    std::vector<std::optional<T>>\
    \ final_;\n    std::vector<Node> tree_;\n    std::vector<T> sum_;\n\n    void\
    \ check(int pos,int q) const {\n        if (pos < 0 || pos > n_ || q < 0 || q\
    \ >= q_)\n            throw std::out_of_range(\"WordSubsequences: position or\
    \ state\");\n    }\n    int root(int pos,int q) const { return root_[pos*q_+q];\
    \ }\n    const Step& edge(int q,int a) const { return step_[q*sigma_+a]; }\n \
    \   int left(int v) const { return tree_[v].left < 0 ? ~tree_[v].left : tree_[v].left;\
    \ }\n    Count count(int v) const { return tree_[v].left < 0 ? cap : tree_[v].count;\
    \ }\n    int save(int a,int b,Count c,T value) {\n        int v = int(tree_.size());\n\
    \        tree_.push_back({std::uint64_t(c),c >= cap ? ~a : a,b});\n        sum_.push_back(std::move(value));\n\
    \        return v;\n    }\n    int update(int v,int l,int r,int x,int end,Count\
    \ c,const T& value) {\n        if (r-l == 1) return save(0,end,c,value);\n   \
    \     int m = l+(r-l)/2, a = left(v), b = tree_[v].right;\n        if (x < m)\
    \ a = update(a,l,m,x,end,c,value);\n        else b = update(b,m,r,x,end,c,value);\n\
    \        return save(a,b,count(a)+count(b),op_.add(sum_[a],sum_[b]));\n    }\n\
    \    // Return leaf of coordinate x, adding the number of words beginning\n  \
    \  // with a smaller letter to rank.\n    int locate(int v,int x,Count& rank)\
    \ const {\n        if (x == sigma_) {\n            rank = std::min(cap,rank+count(v));\n\
    \            return 0;\n        }\n        int l = 0, r = sigma_;\n        while\
    \ (r-l > 1) {\n            int m = l+(r-l)/2;\n            if (x < m) v = left(v),\
    \ r = m;\n            else {\n                rank = std::min(cap,rank+count(left(v)));\n\
    \                v = tree_[v].right;\n                l = m;\n            }\n\
    \        }\n        return v;\n    }\n    int code(int c) const {\n        return\
    \ int(std::lower_bound(letters_.begin(),letters_.end(),c)-letters_.begin());\n\
    \    }\n\npublic:\n    // limit separately bounds root slots and tree nodes (including\
    \ node 0).\n    // next(state,symbol) is evaluated once per state and distinct\
    \ symbol.\n    template<class Next>\n    WordSubsequences(const std::vector<int>&\
    \ text,const std::vector<std::optional<T>>& final,\n                     Next\
    \ next,std::size_t limit = 16'000'000,S op = {})\n        : op_(std::move(op))\
    \ {\n        if (final.empty()) throw std::invalid_argument(\"WordSubsequences:\
    \ no states\");\n        limit = std::min(limit,std::size_t(INT_MAX));\n     \
    \   if (text.size() >= limit || final.size() > limit/(text.size()+1))\n      \
    \      throw std::length_error(\"WordSubsequences: root slots\");\n        q_\
    \ = int(final.size());\n        n_ = int(text.size());\n        final_ = final;\n\
    \        letters_ = text;\n        std::sort(letters_.begin(),letters_.end());\n\
    \        letters_.erase(std::unique(letters_.begin(),letters_.end()),letters_.end());\n\
    \        sigma_ = int(letters_.size());\n        std::vector<int> encoded(n_),\
    \ freq(sigma_);\n        for (int i = 0; i < n_; ++i) ++freq[encoded[i] = code(text[i])];\n\
    \        std::vector<int> depth(sigma_,1);\n        for (int x = 0; x < sigma_;\
    \ ++x) {\n            int l = 0, r = sigma_;\n            while (r-l > 1) {\n\
    \                int m = l+(r-l)/2;\n                if (x < m) r = m;\n     \
    \           else l = m;\n                ++depth[x];\n            }\n        }\n\
    \        std::size_t nodes = 1;\n        step_.reserve(sigma_*q_);\n        for\
    \ (int q = 0; q < q_; ++q) for (int x = 0; x < sigma_; ++x) {\n            Step\
    \ e = next(q,letters_[x]);\n            if (e.to < -1 || e.to >= q_) throw std::out_of_range(\"\
    WordSubsequences: transition\");\n            if (e.to >= 0) {\n             \
    \   if (std::size_t(freq[x]) > (limit-nodes)/depth[x])\n                    throw\
    \ std::length_error(\"WordSubsequences: nodes\");\n                nodes += std::size_t(freq[x])*depth[x];\n\
    \            }\n            step_.push_back(std::move(e));\n        }\n      \
    \  tree_.reserve(nodes);\n        sum_.reserve(nodes);\n        root_.resize((n_+1)*q_);\n\
    \        save(0,0,0,op_.zero());\n        for (int i = n_; i-- > 0;) for (int\
    \ q = 0; q < q_; ++q) {\n            int v = root(i+1,q), x = encoded[i];\n  \
    \          const Step& e = edge(q,x);\n            if (e.to >= 0) {\n        \
    \        int u = root(i+1,e.to);\n                const auto& f = final_[e.to];\n\
    \                T tail = f ? op_.add(*f,sum_[u]) : T(sum_[u]);\n            \
    \    v = update(v,0,sigma_,x,i+1,count(u)+int(bool(f)),op_.mul(e.weight,tail));\n\
    \            }\n            root_[i*q_+q] = v;\n        }\n    }\n    Profile\
    \ all(int pos,int q) const {\n        check(pos,q);\n        int v = root(pos,q);\n\
    \        return {count(v),sum_[v]};\n    }\n    Profile prefix(int pos,int q,const\
    \ std::vector<int>& pattern) const {\n        check(pos,q);\n        if (pattern.empty())\
    \ return all(pos,q);\n        T factor = op_.one();\n        Count unused = 0;\n\
    \        for (int c : pattern) {\n            int x = code(c);\n            if\
    \ (x == sigma_ || letters_[x] != c) return {0,op_.zero()};\n            int v\
    \ = locate(root(pos,q),x,unused);\n            if (!v) return {0,op_.zero()};\n\
    \            const Step& e = edge(q,x);\n            factor = op_.mul(factor,e.weight);\n\
    \            q = e.to;\n            pos = tree_[v].right;\n        }\n       \
    \ auto p = all(pos,q);\n        if (final_[q]) {\n            p.count = std::min(cap,p.count+1);\n\
    \            p.total = op_.add(*final_[q],p.total);\n        }\n        p.total\
    \ = op_.mul(factor,p.total);\n        return p;\n    }\n    Count less(int pos,int\
    \ q,const std::vector<int>& pattern) const {\n        check(pos,q);\n        Count\
    \ rank = 0;\n        bool nonempty = false;\n        for (int c : pattern) {\n\
    \            if (nonempty && final_[q]) rank = std::min(cap,rank+1);\n       \
    \     int x = code(c), v = locate(root(pos,q),x,rank);\n            if (!v ||\
    \ letters_[x] != c) break;\n            q = edge(q,x).to;\n            pos = tree_[v].right;\n\
    \            nonempty = true;\n        }\n        return rank;\n    }\n    std::optional<std::vector<int>>\
    \ kth(int pos,int q,std::uint64_t k) const {\n        check(pos,q);\n        Count\
    \ rank = k;\n        int v = root(pos,q);\n        if (count(v) <= rank) return\
    \ std::nullopt;\n        std::vector<int> indices;\n        for (;;) {\n     \
    \       int l = 0, r = sigma_;\n            while (r-l > 1) {\n              \
    \  int m = l+(r-l)/2;\n                Count a = count(left(v));\n           \
    \     if (rank < a) v = left(v), r = m;\n                else rank -= a, v = tree_[v].right,\
    \ l = m;\n            }\n            q = edge(q,l).to;\n            pos = tree_[v].right;\n\
    \            indices.push_back(pos-1);\n            if (final_[q]) {\n       \
    \         if (!rank) return indices;\n                --rank;\n            }\n\
    \            v = root(pos,q);\n        }\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/WordSubsequences.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Distinct nonempty subsequence\
    \ words accepted by a weighted deterministic\n// automaton. The representative\
    \ of each word is its greedy embedding.\ntemplate<class S>\nclass WordSubsequences\
    \ {\npublic:\n    using T = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n\
    \    using Count = __uint128_t;\n    struct Profile { Count count; T total; };\n\
    \    struct Step { int to; T weight; }; // -1 means no transition\nprivate:\n\
    \    static constexpr Count cap = Count(1)<<64;\n    struct Node {\n        std::uint64_t\
    \ count;\n        int left, right; // negative left encodes saturation; leaf right\
    \ is pos+1\n    };\n    S op_;\n    int n_, q_, sigma_;\n    std::vector<int>\
    \ letters_, root_;\n    std::vector<Step> step_;\n    std::vector<std::optional<T>>\
    \ final_;\n    std::vector<Node> tree_;\n    std::vector<T> sum_;\n\n    void\
    \ check(int pos,int q) const {\n        if (pos < 0 || pos > n_ || q < 0 || q\
    \ >= q_)\n            throw std::out_of_range(\"WordSubsequences: position or\
    \ state\");\n    }\n    int root(int pos,int q) const { return root_[pos*q_+q];\
    \ }\n    const Step& edge(int q,int a) const { return step_[q*sigma_+a]; }\n \
    \   int left(int v) const { return tree_[v].left < 0 ? ~tree_[v].left : tree_[v].left;\
    \ }\n    Count count(int v) const { return tree_[v].left < 0 ? cap : tree_[v].count;\
    \ }\n    int save(int a,int b,Count c,T value) {\n        int v = int(tree_.size());\n\
    \        tree_.push_back({std::uint64_t(c),c >= cap ? ~a : a,b});\n        sum_.push_back(std::move(value));\n\
    \        return v;\n    }\n    int update(int v,int l,int r,int x,int end,Count\
    \ c,const T& value) {\n        if (r-l == 1) return save(0,end,c,value);\n   \
    \     int m = l+(r-l)/2, a = left(v), b = tree_[v].right;\n        if (x < m)\
    \ a = update(a,l,m,x,end,c,value);\n        else b = update(b,m,r,x,end,c,value);\n\
    \        return save(a,b,count(a)+count(b),op_.add(sum_[a],sum_[b]));\n    }\n\
    \    // Return leaf of coordinate x, adding the number of words beginning\n  \
    \  // with a smaller letter to rank.\n    int locate(int v,int x,Count& rank)\
    \ const {\n        if (x == sigma_) {\n            rank = std::min(cap,rank+count(v));\n\
    \            return 0;\n        }\n        int l = 0, r = sigma_;\n        while\
    \ (r-l > 1) {\n            int m = l+(r-l)/2;\n            if (x < m) v = left(v),\
    \ r = m;\n            else {\n                rank = std::min(cap,rank+count(left(v)));\n\
    \                v = tree_[v].right;\n                l = m;\n            }\n\
    \        }\n        return v;\n    }\n    int code(int c) const {\n        return\
    \ int(std::lower_bound(letters_.begin(),letters_.end(),c)-letters_.begin());\n\
    \    }\n\npublic:\n    // limit separately bounds root slots and tree nodes (including\
    \ node 0).\n    // next(state,symbol) is evaluated once per state and distinct\
    \ symbol.\n    template<class Next>\n    WordSubsequences(const std::vector<int>&\
    \ text,const std::vector<std::optional<T>>& final,\n                     Next\
    \ next,std::size_t limit = 16'000'000,S op = {})\n        : op_(std::move(op))\
    \ {\n        if (final.empty()) throw std::invalid_argument(\"WordSubsequences:\
    \ no states\");\n        limit = std::min(limit,std::size_t(INT_MAX));\n     \
    \   if (text.size() >= limit || final.size() > limit/(text.size()+1))\n      \
    \      throw std::length_error(\"WordSubsequences: root slots\");\n        q_\
    \ = int(final.size());\n        n_ = int(text.size());\n        final_ = final;\n\
    \        letters_ = text;\n        std::sort(letters_.begin(),letters_.end());\n\
    \        letters_.erase(std::unique(letters_.begin(),letters_.end()),letters_.end());\n\
    \        sigma_ = int(letters_.size());\n        std::vector<int> encoded(n_),\
    \ freq(sigma_);\n        for (int i = 0; i < n_; ++i) ++freq[encoded[i] = code(text[i])];\n\
    \        std::vector<int> depth(sigma_,1);\n        for (int x = 0; x < sigma_;\
    \ ++x) {\n            int l = 0, r = sigma_;\n            while (r-l > 1) {\n\
    \                int m = l+(r-l)/2;\n                if (x < m) r = m;\n     \
    \           else l = m;\n                ++depth[x];\n            }\n        }\n\
    \        std::size_t nodes = 1;\n        step_.reserve(sigma_*q_);\n        for\
    \ (int q = 0; q < q_; ++q) for (int x = 0; x < sigma_; ++x) {\n            Step\
    \ e = next(q,letters_[x]);\n            if (e.to < -1 || e.to >= q_) throw std::out_of_range(\"\
    WordSubsequences: transition\");\n            if (e.to >= 0) {\n             \
    \   if (std::size_t(freq[x]) > (limit-nodes)/depth[x])\n                    throw\
    \ std::length_error(\"WordSubsequences: nodes\");\n                nodes += std::size_t(freq[x])*depth[x];\n\
    \            }\n            step_.push_back(std::move(e));\n        }\n      \
    \  tree_.reserve(nodes);\n        sum_.reserve(nodes);\n        root_.resize((n_+1)*q_);\n\
    \        save(0,0,0,op_.zero());\n        for (int i = n_; i-- > 0;) for (int\
    \ q = 0; q < q_; ++q) {\n            int v = root(i+1,q), x = encoded[i];\n  \
    \          const Step& e = edge(q,x);\n            if (e.to >= 0) {\n        \
    \        int u = root(i+1,e.to);\n                const auto& f = final_[e.to];\n\
    \                T tail = f ? op_.add(*f,sum_[u]) : T(sum_[u]);\n            \
    \    v = update(v,0,sigma_,x,i+1,count(u)+int(bool(f)),op_.mul(e.weight,tail));\n\
    \            }\n            root_[i*q_+q] = v;\n        }\n    }\n    Profile\
    \ all(int pos,int q) const {\n        check(pos,q);\n        int v = root(pos,q);\n\
    \        return {count(v),sum_[v]};\n    }\n    Profile prefix(int pos,int q,const\
    \ std::vector<int>& pattern) const {\n        check(pos,q);\n        if (pattern.empty())\
    \ return all(pos,q);\n        T factor = op_.one();\n        Count unused = 0;\n\
    \        for (int c : pattern) {\n            int x = code(c);\n            if\
    \ (x == sigma_ || letters_[x] != c) return {0,op_.zero()};\n            int v\
    \ = locate(root(pos,q),x,unused);\n            if (!v) return {0,op_.zero()};\n\
    \            const Step& e = edge(q,x);\n            factor = op_.mul(factor,e.weight);\n\
    \            q = e.to;\n            pos = tree_[v].right;\n        }\n       \
    \ auto p = all(pos,q);\n        if (final_[q]) {\n            p.count = std::min(cap,p.count+1);\n\
    \            p.total = op_.add(*final_[q],p.total);\n        }\n        p.total\
    \ = op_.mul(factor,p.total);\n        return p;\n    }\n    Count less(int pos,int\
    \ q,const std::vector<int>& pattern) const {\n        check(pos,q);\n        Count\
    \ rank = 0;\n        bool nonempty = false;\n        for (int c : pattern) {\n\
    \            if (nonempty && final_[q]) rank = std::min(cap,rank+1);\n       \
    \     int x = code(c), v = locate(root(pos,q),x,rank);\n            if (!v ||\
    \ letters_[x] != c) break;\n            q = edge(q,x).to;\n            pos = tree_[v].right;\n\
    \            nonempty = true;\n        }\n        return rank;\n    }\n    std::optional<std::vector<int>>\
    \ kth(int pos,int q,std::uint64_t k) const {\n        check(pos,q);\n        Count\
    \ rank = k;\n        int v = root(pos,q);\n        if (count(v) <= rank) return\
    \ std::nullopt;\n        std::vector<int> indices;\n        for (;;) {\n     \
    \       int l = 0, r = sigma_;\n            while (r-l > 1) {\n              \
    \  int m = l+(r-l)/2;\n                Count a = count(left(v));\n           \
    \     if (rank < a) v = left(v), r = m;\n                else rank -= a, v = tree_[v].right,\
    \ l = m;\n            }\n            q = edge(q,l).to;\n            pos = tree_[v].right;\n\
    \            indices.push_back(pos-1);\n            if (final_[q]) {\n       \
    \         if (!rank) return indices;\n                --rank;\n            }\n\
    \            v = root(pos,q);\n        }\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/WordSubsequences.hpp
  requiredBy:
  - tests/word_subsequences.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
documentation_of: fast/string/WordSubsequences.hpp
layout: document
title: "DFA \u304C\u53D7\u7406\u3059\u308B\u7570\u306A\u308B\u90E8\u5206\u5217\u306E\
  \u500B\u6570\u3068\u8F9E\u66F8\u9806\u9806\u4F4D"
---

固定した整数列の各接尾区間で、決定性オートマトンが受理する**異なる非空の部分列の値列**を索引化する。位置の選び方の個数ではない。辞書順は整数の昇順で、狭義の接頭辞はそれを延ばした列より前。

## API

`eez::fast::WordSubsequences<S>(text, final, next, limit=16000000, ops={})`。 `text` は `std::vector<int>`。 `final` は状態ごとの `std::optional<T>`（`nullopt` は不受理、零重みでも値があれば受理）。純粋な `next(state,symbol)` は `Step{to,weight}`（遷移なしは −1、その他は状態 ID）。 `ops` の const な `zero,one,add,mul` が半環をなし、値型は `zero()` から決まる。積の可換性は不要。遷移順で重みを掛け、最後に終端重みを右から掛ける。

- `all(pos,q)`：`text[pos..]`、開始状態 `q` の受理部分列の `Profile{count,total}`。
- `prefix(pos,q,pattern)`：指定接頭辞を持つ同じ集計。非空なら接頭辞そのものも受理時は含む。空接頭辞は `all` と同じ。
- `less(pos,q,pattern)`：パターンより辞書順で真に小さい受理列数。
- `kth(pos,q,k)`：0 始まりの辞書順第 `k` 列を、入力での**貪欲最早**の位置列として返す。不在は `std::nullopt`。

件数の型は `__uint128_t`、$2^{64}$ で飽和。重み和には飽和しない。状態数は正が必要。遷移先・位置・状態の範囲違反は `std::out_of_range`。予算不足は `std::length_error`。予算は $(n+1)Q$ 個のルート枠と、番兵 1 個を含む実際の木節点数を**別々に**制限し、上限は `INT_MAX` で丸める。節点数あたりの実メモリは重み型にも依存する。

```cpp
#include "fast/string/WordSubsequences.hpp"
#include <cassert>
struct Semiring {
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return a+b; }
    int mul(int a,int b) const { return a*b; }
};
int main() {
    using W=eez::fast::WordSubsequences<Semiring>;
    W w({1,2,1}, {1}, [](int,int) { return W::Step{0,1}; });
    assert(w.all(0,0).count==6);
    assert((w.kth(0,0,0)==std::vector<int>{0}));
}
```

## 原理と計算量

先頭記号ごとに、その最早出現を選ぶ。後の同記号を選んで作れる継続は最早位置からも作れ、状態遷移・重みは同じなので、埋め込みの重複を数えずに済む。位置を逆順に処理し、各状態で今回現れた記号の枝だけを永続セグメント木で置き換える。枝は遷移後の全継続を持ち、遷移後が受理状態なら空継続も足す。辞書順では短い受理接頭辞を先に数え、その後は木で記号の順に移動する。飽和は非負な件数の加算・順位比較にのみ使い、重みとは独立。

アルファベットサイズ $σ$、実ノード数 $G$ とすると、構築は $O(n\log(n+1)+(n+σ)Q+G)$、空間は $O(n+σ+(n+1)Q+G)$。 `all` は $O(1)$、`prefix`、`less`、`kth` は読む記号数・返す位置数に対し $O((1+\log(σ+1)))$ 倍の時間（早期終了あり）。

## 検証・計測

独立 1,100 例で辞書順・最早埋め込み・終端重み・飽和を照合。Library Checker の Number of Subsequences の公式 16 ケースは、全列を受理する 1 状態で非空部分列のスカラー件数だけをローカルで検証した。オンライン提出は行っていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。疎な 2,500 記号・4 状態、5,000 要素・15,000 問い合わせは構築 1.03 ms＋処理 12.42 ms、全記号を毎回見る方法は 52.31 ms＋606 ms。10 万要素・4,000 記号・3 状態は構築 22.6 ms、5,000 問い合わせ 3.75 ms、メモリ約 9.3 MiB（独立照合は末尾の標本）。一方、10 万要素で総数を一度だけ求めるなら、専用の最終出現漸化式 0.57 ms 対、索引構築 31.1 ms。
