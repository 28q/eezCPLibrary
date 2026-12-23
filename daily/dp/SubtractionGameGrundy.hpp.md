---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_periodic_and_radial.cpp
    title: tests/daily_periodic_and_radial.cpp
  - icon: ':warning:'
    path: verify/custom/atcoder-dp-k.cpp
    title: verify/custom/atcoder-dp-k.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubtractionGameGrundy.hpp
  bundledCode: "#line 2 \"daily/dp/SubtractionGameGrundy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <unordered_map>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubtractionGameGrundy\
    \ {\n    using U=std::uint64_t;\n    using I=std::size_t;\n    std::vector<I>\
    \ values_;\n    std::optional<std::pair<I,I>> period_;\n\npublic:\n    // Compute\
    \ at most max_values entries. Zero-sized moves are invalid.\n    explicit SubtractionGameGrundy(std::vector<U>\
    \ moves,I max_values) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(!max_values || max_values>values_.max_size())\n            throw std::invalid_argument(\"\
    invalid subtraction game budget\");\n        std::sort(moves.begin(),moves.end());\n\
    \        moves.erase(std::unique(moves.begin(),moves.end()),moves.end());\n  \
    \      if(moves.empty()) { values_.push_back(0);period_={{0,1}};return; }\n  \
    \      if(!moves[0]) throw std::invalid_argument(\"subtraction move must be positive\"\
    );\n        const auto width=moves.back()<=max_values?static_cast<I>(moves.back()):I{0};\n\
    \        constexpr U base=0xc2b2ae3d27d4eb4fULL;\n        U high=1;\n        for(auto\
    \ x=base,p=U(width);p;) {\n            if(p&1) high*=x;\n            p>>=1;\n\
    \            if(p) x*=x;\n        }\n        U hash=0;\n        std::vector<I>\
    \ mark(moves.size()+1,0);\n        std::unordered_multimap<U,I> seen;\n      \
    \  for(I i=0;i<max_values;++i) {\n            for(auto m:moves) {\n          \
    \      if(m>i) break;\n                mark[values_[i-static_cast<I>(m)]]=i+1;\n\
    \            }\n            I x=0;\n            while(mark[x]==i+1) ++x;\n   \
    \         values_.push_back(x);\n            if(!width) continue;\n          \
    \  hash=hash*base+U(x)+1;\n            if(i>=width) hash-=(U(values_[i-width])+1)*high;\n\
    \            if(i+1<width) continue;\n            const I start=i+1-width;\n \
    \           const auto [l,r]=seen.equal_range(hash);\n            for(auto it=l;it!=r;++it)\
    \ {\n                const auto before=it->second;\n                if(std::equal(values_.begin()+start,values_.end(),values_.begin()+before))\
    \ {\n                    period_={{before,start-before}};\n                  \
    \  return;\n                }\n            }\n            seen.emplace(hash,start);\n\
    \        }\n    }\n\n    I computed() const { return values_.size(); }\n\n   \
    \ // If present: first valid index, positive period length.\n    std::optional<std::pair<I,I>>\
    \ period() const { return period_; }\n\n    I grundy(U heap) const {\n       \
    \ if(heap<values_.size()) return values_[static_cast<I>(heap)];\n        if(!period_)\
    \ throw std::out_of_range(\"subtraction game beyond computed prefix\");\n    \
    \    const auto [start,length]=*period_;\n        return values_[start+static_cast<I>((heap-start)%length)];\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubtractionGameGrundy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/SubtractionGameGrundy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <unordered_map>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SubtractionGameGrundy\
    \ {\n    using U=std::uint64_t;\n    using I=std::size_t;\n    std::vector<I>\
    \ values_;\n    std::optional<std::pair<I,I>> period_;\n\npublic:\n    // Compute\
    \ at most max_values entries. Zero-sized moves are invalid.\n    explicit SubtractionGameGrundy(std::vector<U>\
    \ moves,I max_values) {\n        static_assert(std::numeric_limits<I>::digits<=64);\n\
    \        if(!max_values || max_values>values_.max_size())\n            throw std::invalid_argument(\"\
    invalid subtraction game budget\");\n        std::sort(moves.begin(),moves.end());\n\
    \        moves.erase(std::unique(moves.begin(),moves.end()),moves.end());\n  \
    \      if(moves.empty()) { values_.push_back(0);period_={{0,1}};return; }\n  \
    \      if(!moves[0]) throw std::invalid_argument(\"subtraction move must be positive\"\
    );\n        const auto width=moves.back()<=max_values?static_cast<I>(moves.back()):I{0};\n\
    \        constexpr U base=0xc2b2ae3d27d4eb4fULL;\n        U high=1;\n        for(auto\
    \ x=base,p=U(width);p;) {\n            if(p&1) high*=x;\n            p>>=1;\n\
    \            if(p) x*=x;\n        }\n        U hash=0;\n        std::vector<I>\
    \ mark(moves.size()+1,0);\n        std::unordered_multimap<U,I> seen;\n      \
    \  for(I i=0;i<max_values;++i) {\n            for(auto m:moves) {\n          \
    \      if(m>i) break;\n                mark[values_[i-static_cast<I>(m)]]=i+1;\n\
    \            }\n            I x=0;\n            while(mark[x]==i+1) ++x;\n   \
    \         values_.push_back(x);\n            if(!width) continue;\n          \
    \  hash=hash*base+U(x)+1;\n            if(i>=width) hash-=(U(values_[i-width])+1)*high;\n\
    \            if(i+1<width) continue;\n            const I start=i+1-width;\n \
    \           const auto [l,r]=seen.equal_range(hash);\n            for(auto it=l;it!=r;++it)\
    \ {\n                const auto before=it->second;\n                if(std::equal(values_.begin()+start,values_.end(),values_.begin()+before))\
    \ {\n                    period_={{before,start-before}};\n                  \
    \  return;\n                }\n            }\n            seen.emplace(hash,start);\n\
    \        }\n    }\n\n    I computed() const { return values_.size(); }\n\n   \
    \ // If present: first valid index, positive period length.\n    std::optional<std::pair<I,I>>\
    \ period() const { return period_; }\n\n    I grundy(U heap) const {\n       \
    \ if(heap<values_.size()) return values_[static_cast<I>(heap)];\n        if(!period_)\
    \ throw std::out_of_range(\"subtraction game beyond computed prefix\");\n    \
    \    const auto [start,length]=*period_;\n        return values_[start+static_cast<I>((heap-start)%length)];\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/SubtractionGameGrundy.hpp
  requiredBy:
  - tests/daily_periodic_and_radial.cpp
  - verify/custom/atcoder-dp-k.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/SubtractionGameGrundy.hpp
layout: document
title: "\u77F3\u53D6\u308A\u30B2\u30FC\u30E0\u306E Grundy \u6570\u3068\u5468\u671F"
---

## 問題

取り除ける石の個数集合と山の大きさが与えられる。最後に手を出せない側が負けるゲームの Grundy 数を求める。

## API

`SubtractionGameGrundy(moves,max_values), grundy(heap), period(), computed()`

移動量は `std::vector<std::uint64_t>`。並び順・重複は無視する。移動量0と予算0は `std::invalid_argument`。手が一つもなければ全ての山で Grundy 数0、周期情報は `{0,1}`。複数の独立な山の勝敗は Grundy 数の XOR で判定できる。
周期が見つかった場合は `period()` が0始まりの開始位置と正の周期長を返す。最小の周期や最も早い開始位置は保証しない。ハッシュが一致した窓は実際の値も比較するため、衝突だけで誤った周期を返さない。
`computed()` は山0から計算済みの要素数。`grundy(heap)` の山サイズは `std::uint64_t`。未発見（`period()==std::nullopt`）のときに計算済み範囲外を照会すると `std::out_of_range`。予算内で周期を見つける保証はない。
$$K$$ は重複を含む入力移動量の数、$$B$$ は計算済み要素数、$$M$$ は最大移動量、$$C$$ は比較したハッシュ候補の組数。ハッシュ表の操作時間は平均で評価している。

[AtCoder Educational DP Contest K: Stones](https://atcoder.jp/contests/dp/tasks/dp_k) は、山が一つの場合の勝敗判定。

## 計算量

移動量がある場合の前処理 $$O(K\log K+BK+CM)$$、領域 $$O(B+K)$$、照会 $$O(1)$$。ハッシュ窓は最大移動量 $$M$$ が予算以下のときだけ構成する。

## 使用例

~~~cpp
#include "daily/dp/SubtractionGameGrundy.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SubtractionGameGrundy game({1,2,3},100);
    assert(game.period() && game.grundy(1000000000)==0);
}
~~~
