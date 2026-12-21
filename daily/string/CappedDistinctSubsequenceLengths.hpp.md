---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_capped_distinct_subsequence_lengths.cpp
    title: tests/daily_capped_distinct_subsequence_lengths.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/CappedDistinctSubsequenceLengths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CappedDistinctSubsequenceLengths.hpp
  bundledCode: "#line 2 \"daily/string/CappedDistinctSubsequenceLengths.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/string/CappedDistinctSubsequenceLengths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Token, class Compare\
    \ = std::less<>>\nclass CappedDistinctSubsequenceLengths {\npublic:\n    explicit\
    \ CappedDistinctSubsequenceLengths(\n        std::size_t max_length,\n       \
    \ std::uint64_t cap=std::numeric_limits<std::uint64_t>::max(), Compare compare={})\n\
    \        : max_(max_length),cap_(cap),by_last_(std::move(compare)) {\n       \
    \ if (max_>=sum_.max_size()) throw std::length_error(\"distinct subsequence length\
    \ profile too large\");\n        sum_.resize(max_+1);\n        sum_[0].low=std::min(cap_,U(1));\n\
    \    }\n\n    void append(const Token& token) {\n        if (n_==std::numeric_limits<Id>::max())\n\
    \            throw std::length_error(\"distinct subsequence length profile size\
    \ limit\");\n        if (!max_ || !cap_) { ++n_; return; }\n        auto& ends=by_last_.try_emplace(token,max_,U(0)).first->second;\n\
    \        ++n_;\n        for (Id k=std::min(n_,max_);k;--k) {\n            const\
    \ U next=capped(sum_[k-1]);\n            // Replace all length-k words ending\
    \ in this token. The previous\n            // ones are already included in all\
    \ shorter words extended today.\n            sum_[k].subtract(ends[k-1]);\n  \
    \          sum_[k].add(next);\n            ends[k-1]=next;\n        }\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t max_length() const\
    \ { return max_; }\n    std::uint64_t cap() const { return cap_; }\n\n    std::uint64_t\
    \ count(std::size_t length) const {\n        return capped(sum_.at(length));\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  struct WideSum {\n        U low=0, high=0;\n        void add(U x) {\n     \
    \       low+=x;\n            high+=(low<x);\n        }\n        void subtract(U\
    \ x) {\n            high-=(low<x);\n            low-=x;\n        }\n    };\n \
    \   Id n_=0,max_;\n    U cap_;\n    std::vector<WideSum> sum_;\n    std::map<Token,std::vector<U>,Compare>\
    \ by_last_;\n\n    U capped(WideSum sum) const { return sum.high ? cap_ : std::min(cap_,sum.low);\
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CappedDistinctSubsequenceLengths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CappedDistinctSubsequenceLengths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Token, class Compare\
    \ = std::less<>>\nclass CappedDistinctSubsequenceLengths {\npublic:\n    explicit\
    \ CappedDistinctSubsequenceLengths(\n        std::size_t max_length,\n       \
    \ std::uint64_t cap=std::numeric_limits<std::uint64_t>::max(), Compare compare={})\n\
    \        : max_(max_length),cap_(cap),by_last_(std::move(compare)) {\n       \
    \ if (max_>=sum_.max_size()) throw std::length_error(\"distinct subsequence length\
    \ profile too large\");\n        sum_.resize(max_+1);\n        sum_[0].low=std::min(cap_,U(1));\n\
    \    }\n\n    void append(const Token& token) {\n        if (n_==std::numeric_limits<Id>::max())\n\
    \            throw std::length_error(\"distinct subsequence length profile size\
    \ limit\");\n        if (!max_ || !cap_) { ++n_; return; }\n        auto& ends=by_last_.try_emplace(token,max_,U(0)).first->second;\n\
    \        ++n_;\n        for (Id k=std::min(n_,max_);k;--k) {\n            const\
    \ U next=capped(sum_[k-1]);\n            // Replace all length-k words ending\
    \ in this token. The previous\n            // ones are already included in all\
    \ shorter words extended today.\n            sum_[k].subtract(ends[k-1]);\n  \
    \          sum_[k].add(next);\n            ends[k-1]=next;\n        }\n    }\n\
    \n    std::size_t size() const { return n_; }\n    std::size_t max_length() const\
    \ { return max_; }\n    std::uint64_t cap() const { return cap_; }\n\n    std::uint64_t\
    \ count(std::size_t length) const {\n        return capped(sum_.at(length));\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  struct WideSum {\n        U low=0, high=0;\n        void add(U x) {\n     \
    \       low+=x;\n            high+=(low<x);\n        }\n        void subtract(U\
    \ x) {\n            high-=(low<x);\n            low-=x;\n        }\n    };\n \
    \   Id n_=0,max_;\n    U cap_;\n    std::vector<WideSum> sum_;\n    std::map<Token,std::vector<U>,Compare>\
    \ by_last_;\n\n    U capped(WideSum sum) const { return sum.high ? cap_ : std::min(cap_,sum.low);\
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/CappedDistinctSubsequenceLengths.hpp
  requiredBy:
  - tests/daily_capped_distinct_subsequence_lengths.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CappedDistinctSubsequenceLengths.hpp
layout: document
title: "\u672B\u5C3E\u8FFD\u52A0\u3067\u304D\u308B\u9577\u3055\u5225\u306E\u7570\u306A\
  \u308B\u90E8\u5206\u5217\u306E\u6570"
---

## 問題

列の末尾に要素を追加しながら、指定された長さの異なる部分列の個数を求める。
異なる添字から作っても値列が同じなら1つと数える。個数は指定した上限で打ち切る。

## API

- `eez::daily::CappedDistinctSubsequenceLengths<Token>(max_length,cap,compare)`：長さ $0$ から `max_length` を管理する。上限 `cap` は既定で `UINT64_MAX`。
- `append(token)`：末尾に要素を追加する。比較器は厳密弱順序で、両方向が偽の値は同じ記号とみなす。本文全体は保持しないが、出現した異なる記号を表として保持する。
- `count(length)`：真の個数と `cap` の小さい方。長さが最大管理長を超えると `out_of_range`。等号と超過は区別しない。管理範囲内で現在の列より長い部分列の個数は0。空部分列は1種類で、上限0なら0になる。
- `size()`、`max_length()`、`cap()` は現在の列長、最大管理長、個数上限。
  管理長が表の最大サイズ以上の場合や、追加で現在長が `SIZE_MAX` を超えると `std::length_error`。

~~~cpp
#include "daily/string/CappedDistinctSubsequenceLengths.hpp"
#include <cassert>
#include <string_view>
int main() {
    eez::daily::CappedDistinctSubsequenceLengths<char> index(4, 3);
    for (char c : std::string_view("abab")) index.append(c);
    assert(index.count(0) == 1 && index.count(1) == 2 && index.count(2) == 3);
}
~~~

## 計算量

長さ別の個数を末尾の値で分ける。値 $x$ の追加で、$x$ で終わる候補は、それ以前の長さが1短い全候補に $x$ を付けた集合に置き換わる。
各末尾の候補数は上限で打ち切るが、その和は広い整数で保持するので、置き換え時の減算で情報を失わない。

最大管理長 $K$、現れた値の種類数 $D$ に対して、追加1回は時間 $O(K+\log(D+1)+1)$。
構築は長さ別表の初期化に $O(K+1)$、照会は $O(1)$、保存領域は $O((K+1)(D+1))$。
上限か管理長が0なら、追加は長さを更新するだけで $O(1)$、記号ごとの表を作らない。

## 検証問題

- [Codeforces 1183E: Subsequences (easy version)](https://codeforces.com/problemset/problem/1183/E)（長い部分列から必要数を選ぶ）
