---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_range_record_index.cpp
    title: tests/daily_online_range_record_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeRecordIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeRecordIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineRangeRecordIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeRecordIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <functional>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// With std::less, a record exceeds\
    \ the running maximum (or equals it in weak mode).\ntemplate<class T, class Less\
    \ = std::less<>>\nclass OnlineRangeRecordIndex {\npublic:\n    enum class Direction\
    \ { forward, backward };\n    enum class Ties { strict, weak };\n    struct Profile\
    \ {\n        std::size_t count = 0;\n        std::optional<std::size_t> last;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    using List = std::vector<std::size_t>;\n    std::vector<T>\
    \ values_;\n    [[no_unique_address]] Less less_;\n    std::size_t width_;\n \
    \   std::vector<std::array<List,4>> records_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);\n\
    \    }\n    bool qualifies(std::size_t i, std::size_t best, bool weak) const {\n\
    \        return best == size() || (weak ? !less_(values_[i], values_[best])\n\
    \                                     : less_(values_[best], values_[i]));\n \
    \   }\n    void rebuild(std::size_t b) {\n        const auto l = b*width_, len\
    \ = std::min(width_,size()-l);\n        for (int d = 0; d < 2; ++d) {\n      \
    \      auto& strict = records_[b][2*d];\n            auto& weak = records_[b][2*d+1];\n\
    \            strict.clear();\n            weak.clear();\n            auto best\
    \ = size();\n            for (std::size_t t = 0; t < len; ++t) {\n           \
    \     const auto i = l + (d != 0 ? len-1-t : t);\n                if (qualifies(i,best,false))\
    \ strict.push_back(i);\n                if (qualifies(i,best,true)) { weak.push_back(i);\
    \ best = i; }\n            }\n        }\n    }\n\n    // If kth is engaged, stop\
    \ once it is found and use result.last to return it.\n    Profile run(std::size_t\
    \ l, std::size_t r, Direction dir, Ties ties,\n                std::optional<std::size_t>\
    \ kth) const {\n        if (l > r || r > size()) throw std::out_of_range(\"record\
    \ index range\");\n        const bool reverse = dir == Direction::backward, weak\
    \ = ties == Ties::weak;\n        auto best = size();\n        std::size_t count\
    \ = 0;\n        while (l < r) {\n            const auto i = reverse ? r-1 : l,\
    \ b = i/width_, begin = b*width_;\n            const auto end = begin + std::min(width_,size()-begin);\n\
    \            const bool whole = reverse ? r == end && l <= begin : l == begin\
    \ && end <= r;\n            if (whole) {\n                const auto& a = records_[b][2*reverse+weak];\n\
    \                const auto it = std::partition_point(a.begin(),a.end(),\n   \
    \                 [&](std::size_t j) { return !qualifies(j,best,weak); });\n \
    \               const auto add = std::size_t(a.end()-it);\n                if\
    \ (kth && *kth-count < add) return {0,it[*kth-count]};\n                if (add\
    \ != 0) best = a.back();\n                count += add;\n                if (reverse)\
    \ r = begin;\n                else l = end;\n            } else {\n          \
    \      if (qualifies(i,best,weak)) {\n                    if (kth && *kth == count)\
    \ return {0,i};\n                    best = i;\n                    ++count;\n\
    \                }\n                if (reverse) --r;\n                else ++l;\n\
    \            }\n        }\n        if (kth || best == size()) return {count,std::nullopt};\n\
    \        return {count,best};\n    }\n\npublic:\n    explicit OnlineRangeRecordIndex(std::vector<T>\
    \ values, Less less = {},\n                                    std::size_t block_width\
    \ = 0)\n        : values_(std::move(values)), less_(std::move(less)),\n      \
    \    width_(block_width ? block_width : default_width(values_.size())),\n    \
    \      records_(values_.size()/width_ + (values_.size()%width_ != 0)) {\n    \
    \    for (std::size_t b = 0; b < records_.size(); ++b) rebuild(b);\n    }\n  \
    \  std::size_t size() const { return values_.size(); }\n    decltype(auto) get(std::size_t\
    \ i) const { return values_.at(i); }\n\n    void set(std::size_t i, T value) {\n\
    \        values_.at(i) = std::move(value);\n        rebuild(i/width_);\n    }\n\
    \    Profile profile(std::size_t l, std::size_t r, Direction d = Direction::forward,\n\
    \                    Ties t = Ties::strict) const {\n        return run(l,r,d,t,std::nullopt);\n\
    \    }\n    std::optional<std::size_t> kth(std::size_t l, std::size_t r, std::size_t\
    \ k,\n                                  Direction d = Direction::forward, Ties\
    \ t = Ties::strict) const {\n        return run(l,r,d,t,k).last;\n    }\n};\n\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeRecordIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeRecordIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <functional>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// With std::less, a record exceeds\
    \ the running maximum (or equals it in weak mode).\ntemplate<class T, class Less\
    \ = std::less<>>\nclass OnlineRangeRecordIndex {\npublic:\n    enum class Direction\
    \ { forward, backward };\n    enum class Ties { strict, weak };\n    struct Profile\
    \ {\n        std::size_t count = 0;\n        std::optional<std::size_t> last;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    using List = std::vector<std::size_t>;\n    std::vector<T>\
    \ values_;\n    [[no_unique_address]] Less less_;\n    std::size_t width_;\n \
    \   std::vector<std::array<List,4>> records_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);\n\
    \    }\n    bool qualifies(std::size_t i, std::size_t best, bool weak) const {\n\
    \        return best == size() || (weak ? !less_(values_[i], values_[best])\n\
    \                                     : less_(values_[best], values_[i]));\n \
    \   }\n    void rebuild(std::size_t b) {\n        const auto l = b*width_, len\
    \ = std::min(width_,size()-l);\n        for (int d = 0; d < 2; ++d) {\n      \
    \      auto& strict = records_[b][2*d];\n            auto& weak = records_[b][2*d+1];\n\
    \            strict.clear();\n            weak.clear();\n            auto best\
    \ = size();\n            for (std::size_t t = 0; t < len; ++t) {\n           \
    \     const auto i = l + (d != 0 ? len-1-t : t);\n                if (qualifies(i,best,false))\
    \ strict.push_back(i);\n                if (qualifies(i,best,true)) { weak.push_back(i);\
    \ best = i; }\n            }\n        }\n    }\n\n    // If kth is engaged, stop\
    \ once it is found and use result.last to return it.\n    Profile run(std::size_t\
    \ l, std::size_t r, Direction dir, Ties ties,\n                std::optional<std::size_t>\
    \ kth) const {\n        if (l > r || r > size()) throw std::out_of_range(\"record\
    \ index range\");\n        const bool reverse = dir == Direction::backward, weak\
    \ = ties == Ties::weak;\n        auto best = size();\n        std::size_t count\
    \ = 0;\n        while (l < r) {\n            const auto i = reverse ? r-1 : l,\
    \ b = i/width_, begin = b*width_;\n            const auto end = begin + std::min(width_,size()-begin);\n\
    \            const bool whole = reverse ? r == end && l <= begin : l == begin\
    \ && end <= r;\n            if (whole) {\n                const auto& a = records_[b][2*reverse+weak];\n\
    \                const auto it = std::partition_point(a.begin(),a.end(),\n   \
    \                 [&](std::size_t j) { return !qualifies(j,best,weak); });\n \
    \               const auto add = std::size_t(a.end()-it);\n                if\
    \ (kth && *kth-count < add) return {0,it[*kth-count]};\n                if (add\
    \ != 0) best = a.back();\n                count += add;\n                if (reverse)\
    \ r = begin;\n                else l = end;\n            } else {\n          \
    \      if (qualifies(i,best,weak)) {\n                    if (kth && *kth == count)\
    \ return {0,i};\n                    best = i;\n                    ++count;\n\
    \                }\n                if (reverse) --r;\n                else ++l;\n\
    \            }\n        }\n        if (kth || best == size()) return {count,std::nullopt};\n\
    \        return {count,best};\n    }\n\npublic:\n    explicit OnlineRangeRecordIndex(std::vector<T>\
    \ values, Less less = {},\n                                    std::size_t block_width\
    \ = 0)\n        : values_(std::move(values)), less_(std::move(less)),\n      \
    \    width_(block_width ? block_width : default_width(values_.size())),\n    \
    \      records_(values_.size()/width_ + (values_.size()%width_ != 0)) {\n    \
    \    for (std::size_t b = 0; b < records_.size(); ++b) rebuild(b);\n    }\n  \
    \  std::size_t size() const { return values_.size(); }\n    decltype(auto) get(std::size_t\
    \ i) const { return values_.at(i); }\n\n    void set(std::size_t i, T value) {\n\
    \        values_.at(i) = std::move(value);\n        rebuild(i/width_);\n    }\n\
    \    Profile profile(std::size_t l, std::size_t r, Direction d = Direction::forward,\n\
    \                    Ties t = Ties::strict) const {\n        return run(l,r,d,t,std::nullopt);\n\
    \    }\n    std::optional<std::size_t> kth(std::size_t l, std::size_t r, std::size_t\
    \ k,\n                                  Direction d = Direction::forward, Ties\
    \ t = Ties::strict) const {\n        return run(l,r,d,t,k).last;\n    }\n};\n\n\
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineRangeRecordIndex.hpp
  requiredBy:
  - tests/daily_online_range_record_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineRangeRecordIndex.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u533A\u9593\u8D70\u67FB\u4E2D\u306E\u6700\
  \u5927\u5024\uFF0F\u6700\u5C0F\u5024\u306E\u66F4\u65B0\u4F4D\u7F6E\u306E\u500B\u6570\
  \u3068\u9806\u4F4D"
---

長さ $N$ の列と、一点の置換および区間 $[l,r)$ の照会が与えられる。
指定方向に区間を走査し、それまでの最大値を更新する要素の個数や、前から第 $k$ 個の更新位置を求める。

同値でも更新とみなす場合や、最大値の代わりに最小値を更新する場合も扱える。

## API

- `OnlineRangeRecordIndex(values,less,block_width)`：初期列を渡す。比較の既定値は `std::less<>`、ブロック幅 $0$ は自動設定。
- `set(i,x)`、`get(i)`：位置 $i$ の置換と値の取得。
- `size()`：列長。
- `profile(l,r,d,t)`：記録更新回数 `count` と、最後の更新位置 `last`。空区間の `last` は `nullopt`。
- `kth(l,r,k,d,t)`：走査中の $0$ 始まり第 $k$ 更新位置。該当位置がなければ `nullopt`。
- `Direction::forward` / `backward`：左から右 / 右から左。既定は左から右。
- `Ties::strict` / `weak`：比較上の同値を無視 / 採用。既定は厳密更新。

区間の先頭要素は必ず記録に含む。区間より左・右にある要素は見ない。
`std::greater<>` に替えると最小値を更新する位置を扱える。
比較関数は狭義弱順序で `const` で呼び出せること。範囲外の添字や、逆順・範囲外の区間端点は `std::out_of_range`。有効な範囲で順位に対応する要素がない場合は `nullopt`。

[ABC372 D](https://atcoder.jp/contests/abc372/tasks/abc372_d) の右側に見えるビルの個数は、相異なる高さの接尾区間の更新回数に一致する。
この問題のように点更新なしですべての接尾区間を一度だけ求めるなら、右からの単調スタックが $O(N)$ で速い。

## 計算量

構築・領域 $O(N)$。ブロック幅 $B$ に対し、点更新 $O(B)$、値取得 $O(1)$。
長さ $L$ の区間の照会は、高々二つの端を走査し、完全ブロックを二分探索する。
比較回数は $O(\min(L,B)+\lfloor L/B\rfloor\log(B+1))$。空区間では比較なし・定数時間。既定では $B$ を $\sqrt N$ 程度に取る。

ブロック内で記録となる値は走査順に単調。
区間外ではなく、直前に処理した部分の記録値を下限として、各完全ブロックのうち実際に更新となる接尾部分だけを使う。
