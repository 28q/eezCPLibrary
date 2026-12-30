---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_multiset_window.cpp
    title: tests/daily_minimum_multiset_window.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/MinimumMultisetWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumMultisetWindow.hpp
  bundledCode: "#line 2 \"daily/string/MinimumMultisetWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumMultisetWindow.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <ranges>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Token,class Less=std::less<Token>>\nclass MinimumMultisetWindow {\npublic:\n\
    \    using Window=std::pair<std::size_t,std::size_t>;\nprivate:\n    using Z=std::size_t;\n\
    \    struct Bucket {\n        Z need=0,filled=0,head=0;\n        std::vector<Z>\
    \ recent;\n    };\n    std::map<Token,Bucket,Less> buckets_;\n    std::set<Z>\
    \ frontiers_;\n    Z processed_=0;\n    std::optional<Window> best_;\n\npublic:\n\
    \    template<class Seq>\n    explicit MinimumMultisetWindow(const Seq& requirements,Less\
    \ less={}) : buckets_(std::move(less)) {\n        for (const auto& value:requirements)\
    \ {\n            auto& need=buckets_[value].need;\n            if (need==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"window quota too large\");\n            ++need;\n\
    \        }\n        for (auto& [key,b]:buckets_) b.recent.resize(b.need);\n  \
    \      if (buckets_.empty()) best_=Window{0,0};\n    }\n    void reset() {\n \
    \       processed_=0;\n        frontiers_.clear();\n        for (auto& [key,b]:buckets_)\
    \ b.head=b.filled=0;\n        best_.reset();\n        if (buckets_.empty()) best_=Window{0,0};\n\
    \    }\n    Z processed() const { return processed_; }\n    std::optional<Window>\
    \ best() const { return best_; }\n\n    std::optional<Window> push(const Token&\
    \ value) {\n        if (processed_==std::numeric_limits<Z>::max())\n         \
    \   throw std::length_error(\"window input stream too long\");\n        const\
    \ auto i=processed_++;\n        if (buckets_.empty()) return Window{processed_,processed_};\n\
    \        auto it=buckets_.find(value);\n        if (it!=buckets_.end()) {\n  \
    \          auto& b=it->second;\n            if (b.filled<b.need) {\n         \
    \       b.recent[b.filled++]=i;\n                if (b.filled==b.need) frontiers_.insert(b.recent.front());\n\
    \            } else {\n                frontiers_.erase(b.recent[b.head]);\n \
    \               b.recent[b.head++]=i;\n                if (b.head==b.need) b.head=0;\n\
    \                frontiers_.insert(b.recent[b.head]);\n            }\n       \
    \ }\n        if (frontiers_.size()!=buckets_.size()) return std::nullopt;\n  \
    \      const Window out{*frontiers_.begin(),processed_};\n        if (!best_ ||\
    \ out.second-out.first<best_->second-best_->first) best_=out;\n        return\
    \ out;\n    }\n};\n\ntemplate<class Seq,class Less=std::less<std::ranges::range_value_t<const\
    \ Seq>>>\nMinimumMultisetWindow(const Seq&,Less={}) -> MinimumMultisetWindow<std::ranges::range_value_t<const\
    \ Seq>,Less>;\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumMultisetWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/MinimumMultisetWindow.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <ranges>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Token,class Less=std::less<Token>>\nclass MinimumMultisetWindow {\npublic:\n\
    \    using Window=std::pair<std::size_t,std::size_t>;\nprivate:\n    using Z=std::size_t;\n\
    \    struct Bucket {\n        Z need=0,filled=0,head=0;\n        std::vector<Z>\
    \ recent;\n    };\n    std::map<Token,Bucket,Less> buckets_;\n    std::set<Z>\
    \ frontiers_;\n    Z processed_=0;\n    std::optional<Window> best_;\n\npublic:\n\
    \    template<class Seq>\n    explicit MinimumMultisetWindow(const Seq& requirements,Less\
    \ less={}) : buckets_(std::move(less)) {\n        for (const auto& value:requirements)\
    \ {\n            auto& need=buckets_[value].need;\n            if (need==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"window quota too large\");\n            ++need;\n\
    \        }\n        for (auto& [key,b]:buckets_) b.recent.resize(b.need);\n  \
    \      if (buckets_.empty()) best_=Window{0,0};\n    }\n    void reset() {\n \
    \       processed_=0;\n        frontiers_.clear();\n        for (auto& [key,b]:buckets_)\
    \ b.head=b.filled=0;\n        best_.reset();\n        if (buckets_.empty()) best_=Window{0,0};\n\
    \    }\n    Z processed() const { return processed_; }\n    std::optional<Window>\
    \ best() const { return best_; }\n\n    std::optional<Window> push(const Token&\
    \ value) {\n        if (processed_==std::numeric_limits<Z>::max())\n         \
    \   throw std::length_error(\"window input stream too long\");\n        const\
    \ auto i=processed_++;\n        if (buckets_.empty()) return Window{processed_,processed_};\n\
    \        auto it=buckets_.find(value);\n        if (it!=buckets_.end()) {\n  \
    \          auto& b=it->second;\n            if (b.filled<b.need) {\n         \
    \       b.recent[b.filled++]=i;\n                if (b.filled==b.need) frontiers_.insert(b.recent.front());\n\
    \            } else {\n                frontiers_.erase(b.recent[b.head]);\n \
    \               b.recent[b.head++]=i;\n                if (b.head==b.need) b.head=0;\n\
    \                frontiers_.insert(b.recent[b.head]);\n            }\n       \
    \ }\n        if (frontiers_.size()!=buckets_.size()) return std::nullopt;\n  \
    \      const Window out{*frontiers_.begin(),processed_};\n        if (!best_ ||\
    \ out.second-out.first<best_->second-best_->first) best_=out;\n        return\
    \ out;\n    }\n};\n\ntemplate<class Seq,class Less=std::less<std::ranges::range_value_t<const\
    \ Seq>>>\nMinimumMultisetWindow(const Seq&,Less={}) -> MinimumMultisetWindow<std::ranges::range_value_t<const\
    \ Seq>,Less>;\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/MinimumMultisetWindow.hpp
  requiredBy:
  - tests/daily_minimum_multiset_window.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/MinimumMultisetWindow.hpp
layout: document
title: "\u91CD\u8907\u500B\u6570\u3092\u6307\u5B9A\u3057\u305F\u591A\u91CD\u96C6\u5408\
  \u3092\u542B\u3080\u6700\u77ED\u9023\u7D9A\u533A\u9593\uFF08\u7A93\uFF09"
---

## 問題

必要な要素の多重集合に対して、逐次入力される列から、各要素を必要個数以上含む最短の連続区間を求める。並び順は条件に含めない。

## API

- `MinimumMultisetWindow(requirements,less={})`：必要な要素を出現個数だけ渡す。比較 `less` は厳密弱順序とし、両方向が偽なら同じ要素とみなす。入力列の参照は保持しない。
- `push(x)`：1要素を追加し、現在の入力長を右端とする、0始まりの最短有効半開区間を返す。追加した要素が要求外でも、有効ならその右端の区間を返す。なければ `nullopt`。
- `best()`：入力済みの全体で最短の区間。同じ長さなら左端が最小のものを返す。
- `processed()`：入力済みの要素数。`reset()`：必要な多重集合を保ったまま本文を空に戻す。
- 必要な多重集合が空なら、$i$ 回の追加後の `push` は空区間 $[i,i)$ を返す。全体の最短区間は $[0,0)$。

~~~cpp
#include "daily/string/MinimumMultisetWindow.hpp"
#include <cassert>
#include <string_view>
int main() {
    eez::daily::MinimumMultisetWindow window(std::string_view("aab"));
    for (char c : std::string_view("xbaa")) window.push(c);
    const auto r=window.best();
    assert(r && r->first==1 && r->second==4);
}
~~~

## 計算量

必要要素の合計を $R$、その異なる種類数を $\sigma$ とする。
$\sigma\ge2$ で構築 $O(R\log\sigma)$、各追加 $O(\log\sigma)$。1種類なら構築 $O(R)$・各追加は定数時間で、要件が空なら構築も定数時間。領域 $O(R)$。全体の最短窓の照会は $O(1)$、リセットは種類数に線形（空なら定数時間）。

必要な個数だけ各値の直近の位置を保持する。すべての値の必要個数を満たすために、各値の保持位置の最小値を越えて区間の左端を進めることはできない。
