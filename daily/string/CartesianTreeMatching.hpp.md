---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cartesian_tree_matching.cpp
    title: tests/daily_cartesian_tree_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/CartesianTreeMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/CartesianTreeMatching.hpp
  bundledCode: "#line 2 \"daily/string/CartesianTreeMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/CartesianTreeMatching.hpp.html\n\
    #include <cstddef>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Stable Cartesian trees use the leftmost minimum\
    \ on ties.\ntemplate<class Token,class Compare=std::less<>>\nclass CartesianTreeMatcher\
    \ {\npublic:\n    template<class Pattern>\n    explicit CartesianTreeMatcher(const\
    \ Pattern& pattern,Compare compare={})\n        : cmp_(std::move(compare)),distance_(pattern.size()),failure_(pattern.size())\
    \ {\n        std::vector<Id> stack;\n        for (Id i=0;i<distance_.size();++i)\
    \ {\n            while (!stack.empty() && cmp_(pattern[i],pattern[stack.back()]))\
    \ stack.pop_back();\n            if (!stack.empty()) distance_[i]=i-stack.back();\n\
    \            stack.push_back(i);\n        }\n        for (Id i=1;i<distance_.size();++i)\
    \ {\n            Id k=failure_[i-1];\n            while (k && !same(distance_[i],k))\
    \ k=failure_[k-1];\n            failure_[i]=k+same(distance_[i],k);\n        }\n\
    \    }\n\n    std::size_t pattern_size() const {return distance_.size();}\n  \
    \  std::size_t processed() const {return processed_;}\n\n    void reset() {\n\
    \        processed_=matched_=0;\n        active_.clear();\n    }\n\n    // True\
    \ if a complete match ends just after the newly appended token.\n    bool push(const\
    \ Token& token) {\n        if (processed_==std::numeric_limits<Id>::max())\n \
    \           throw std::length_error(\"Cartesian tree matching stream too long\"\
    );\n        const auto i=processed_++;\n        const auto m=distance_.size();\n\
    \        if (!m) return true;\n        while (!active_.empty() && i-active_.front().first>=m)\
    \ active_.pop_front();\n        while (!active_.empty() && cmp_(token,active_.back().second))\
    \ active_.pop_back();\n        const Id d=active_.empty() ? 0 : i-active_.back().first;\n\
    \        active_.emplace_back(i,token);\n        while (matched_ && !same(d,matched_))\
    \ matched_=failure_[matched_-1];\n        matched_+=same(d,matched_);\n      \
    \  if (matched_!=m) return false;\n        matched_=failure_[matched_-1];\n  \
    \      return true;\n    }\n\nprivate:\n    using Id=std::size_t;\n    Compare\
    \ cmp_;\n    std::vector<Id> distance_,failure_;\n    std::deque<std::pair<Id,Token>>\
    \ active_;\n    Id processed_=0,matched_=0;\n\n    bool same(Id d,Id k) const\
    \ {return distance_[k]==(d>k ? 0 : d);}\n};\n\ntemplate<class Text,class Pattern,class\
    \ Compare=std::less<>>\nstd::vector<std::size_t>\ncartesian_tree_occurrences(const\
    \ Text& text,const Pattern& pattern,Compare cmp={}) {\n    using Token=std::remove_cvref_t<decltype(text[std::size_t(0)])>;\n\
    \    CartesianTreeMatcher<Token,Compare> matcher(pattern,std::move(cmp));\n  \
    \  std::vector<std::size_t> out;\n    if (!matcher.pattern_size()) out.push_back(0);\n\
    \    const std::size_t n=text.size();\n    for (std::size_t i=0;i<n;++i)\n   \
    \     if (matcher.push(text[i])) out.push_back(i+1-matcher.pattern_size());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CartesianTreeMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/CartesianTreeMatching.hpp.html\n\
    #include <cstddef>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Stable Cartesian trees use the leftmost minimum\
    \ on ties.\ntemplate<class Token,class Compare=std::less<>>\nclass CartesianTreeMatcher\
    \ {\npublic:\n    template<class Pattern>\n    explicit CartesianTreeMatcher(const\
    \ Pattern& pattern,Compare compare={})\n        : cmp_(std::move(compare)),distance_(pattern.size()),failure_(pattern.size())\
    \ {\n        std::vector<Id> stack;\n        for (Id i=0;i<distance_.size();++i)\
    \ {\n            while (!stack.empty() && cmp_(pattern[i],pattern[stack.back()]))\
    \ stack.pop_back();\n            if (!stack.empty()) distance_[i]=i-stack.back();\n\
    \            stack.push_back(i);\n        }\n        for (Id i=1;i<distance_.size();++i)\
    \ {\n            Id k=failure_[i-1];\n            while (k && !same(distance_[i],k))\
    \ k=failure_[k-1];\n            failure_[i]=k+same(distance_[i],k);\n        }\n\
    \    }\n\n    std::size_t pattern_size() const {return distance_.size();}\n  \
    \  std::size_t processed() const {return processed_;}\n\n    void reset() {\n\
    \        processed_=matched_=0;\n        active_.clear();\n    }\n\n    // True\
    \ if a complete match ends just after the newly appended token.\n    bool push(const\
    \ Token& token) {\n        if (processed_==std::numeric_limits<Id>::max())\n \
    \           throw std::length_error(\"Cartesian tree matching stream too long\"\
    );\n        const auto i=processed_++;\n        const auto m=distance_.size();\n\
    \        if (!m) return true;\n        while (!active_.empty() && i-active_.front().first>=m)\
    \ active_.pop_front();\n        while (!active_.empty() && cmp_(token,active_.back().second))\
    \ active_.pop_back();\n        const Id d=active_.empty() ? 0 : i-active_.back().first;\n\
    \        active_.emplace_back(i,token);\n        while (matched_ && !same(d,matched_))\
    \ matched_=failure_[matched_-1];\n        matched_+=same(d,matched_);\n      \
    \  if (matched_!=m) return false;\n        matched_=failure_[matched_-1];\n  \
    \      return true;\n    }\n\nprivate:\n    using Id=std::size_t;\n    Compare\
    \ cmp_;\n    std::vector<Id> distance_,failure_;\n    std::deque<std::pair<Id,Token>>\
    \ active_;\n    Id processed_=0,matched_=0;\n\n    bool same(Id d,Id k) const\
    \ {return distance_[k]==(d>k ? 0 : d);}\n};\n\ntemplate<class Text,class Pattern,class\
    \ Compare=std::less<>>\nstd::vector<std::size_t>\ncartesian_tree_occurrences(const\
    \ Text& text,const Pattern& pattern,Compare cmp={}) {\n    using Token=std::remove_cvref_t<decltype(text[std::size_t(0)])>;\n\
    \    CartesianTreeMatcher<Token,Compare> matcher(pattern,std::move(cmp));\n  \
    \  std::vector<std::size_t> out;\n    if (!matcher.pattern_size()) out.push_back(0);\n\
    \    const std::size_t n=text.size();\n    for (std::size_t i=0;i<n;++i)\n   \
    \     if (matcher.push(text[i])) out.push_back(i+1-matcher.pattern_size());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/CartesianTreeMatching.hpp
  requiredBy:
  - tests/daily_cartesian_tree_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/CartesianTreeMatching.hpp
layout: document
title: "Cartesian\u6728\u306E\u5F62\u304C\u7B49\u3057\u3044\u9023\u7D9A\u90E8\u5206\
  \u5217\u306E\u7167\u5408"
---

## 問題

本文列とパターン列に対して、パターンと同じ形のCartesian木を持つ連続部分列の開始位置を求める。
各区間で比較器による最小の要素を根にし、同値なら最も左の位置を根にする。

## API

- `eez::daily::cartesian_tree_occurrences(text,pattern,cmp=std::less<>{})`：添字と長さで参照できる列から、一致する0始まりの位置を昇順で返す。空パターンは全境界に一致する。
- `CartesianTreeMatcher<Token,Compare>(pattern,cmp)`：ストリーム版。`push(token)` で1要素追加し、その直後の境界でパターン長の一致が終わる場合に真を返す。空パターンでは追加前の境界0も一致する。
- `reset()` は本文だけを消去する。`processed()` は処理済み要素数、`pattern_size()` はパターン長。
- 比較器は厳密弱順序。値そのものやすべての位置対の大小関係ではなく、再帰的な最小位置の構造だけを比較する。

~~~cpp
#include "daily/string/CartesianTreeMatching.hpp"
#include <cassert>
int main() {
    const std::vector<int> t{7,3,5,1,4},p{2,1,4};
    const auto hit=eez::daily::cartesian_tree_occurrences(t,p);
    assert((hit==std::vector<std::size_t>{0,2}));
}
~~~

## 計算量

各位置から、左にある直近の「自分より大きくない」要素までの距離を使う。
比較対象の窓の外にある先行要素は存在しないものとして、KMPの接頭辞長を更新する。

本文長 $N$、パターン長 $M$ に対して時間 $O(N+M)$、出力以外の領域 $O(M)$。
ストリームの追加1回は償却 $O(1)$。比較・要素のコピー1回は定数時間とする。

参考：[Park らの Cartesian Tree Matching and Indexing](https://doi.org/10.4230/LIPIcs.CPM.2019.16)。
