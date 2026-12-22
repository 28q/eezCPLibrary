---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_repeated_subsequence_counter.cpp
    title: tests/daily_repeated_subsequence_counter.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubsequenceCounter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubsequenceCounter.hpp
  bundledCode: "#line 2 \"daily/string/RepeatedSubsequenceCounter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubsequenceCounter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RepeatedSubsequenceCounter {\npublic:\n    using\
    \ U=std::uint64_t;\n    struct Count { U value; bool overflow; };\nprivate:\n\
    \    std::vector<U> prefix_{0};\n    std::size_t entry_=0;\n    static constexpr\
    \ U max_=std::numeric_limits<U>::max();\n\n    U cycle_length() const { return\
    \ prefix_.size()-1-entry_; }\n    U cycle_gain() const { return prefix_.back()-prefix_[entry_];\
    \ }\n\npublic:\n    RepeatedSubsequenceCounter(std::string_view base,std::string_view\
    \ pattern) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        if (pattern.empty()) throw std::invalid_argument(\"empty repeated subsequence\
    \ pattern\");\n        constexpr auto unvisited=std::numeric_limits<std::size_t>::max();\n\
    \        std::vector<std::size_t> seen(pattern.size(),unvisited);\n        std::size_t\
    \ phase=0;\n        while (seen[phase]==unvisited) {\n            seen[phase]=prefix_.size()-1;\n\
    \            U made=0;\n            for (char c:base) if (c==pattern[phase]) {\n\
    \                if (++phase==pattern.size()) { phase=0; ++made; }\n         \
    \   }\n            // At most |pattern| blocks have been scanned, and each full\n\
    \            // copy consumes |pattern| bytes, so this sum is at most |base|.\n\
    \            prefix_.push_back(prefix_.back()+made);\n        }\n        entry_=seen[phase];\n\
    \    }\n\n    Count count(U base_copies) const {\n        if (base_copies<prefix_.size())\
    \ return {prefix_[std::size_t(base_copies)],false};\n        const U length=cycle_length(),gain=cycle_gain(),m=base_copies-U(entry_);\n\
    \        const auto rounds=m/length;\n        const auto initial=prefix_[entry_+std::size_t(m%length)];\n\
    \        if (gain && rounds>(max_-initial)/gain) return {max_,true};\n       \
    \ return {initial+rounds*gain,false};\n    }\n    std::optional<U> minimum_base_copies(U\
    \ target_copies) const {\n        const auto gain=cycle_gain();\n        const\
    \ U initial=prefix_[entry_];\n        if (target_copies<=initial)\n          \
    \  return U(std::lower_bound(prefix_.begin(),prefix_.begin()+entry_+1,target_copies)-prefix_.begin());\n\
    \        if (!gain) return std::nullopt;\n        const auto extra=target_copies-initial,rounds=(extra-1)/gain;\n\
    \        const auto inside=initial+(extra-rounds*gain);\n        const U last=std::lower_bound(prefix_.begin()+entry_+1,prefix_.end(),inside)-prefix_.begin();\n\
    \        const auto length=cycle_length();\n        if (rounds>(max_-last)/length)\
    \ return std::nullopt;\n        return rounds*length+last;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RepeatedSubsequenceCounter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RepeatedSubsequenceCounter.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RepeatedSubsequenceCounter {\npublic:\n    using\
    \ U=std::uint64_t;\n    struct Count { U value; bool overflow; };\nprivate:\n\
    \    std::vector<U> prefix_{0};\n    std::size_t entry_=0;\n    static constexpr\
    \ U max_=std::numeric_limits<U>::max();\n\n    U cycle_length() const { return\
    \ prefix_.size()-1-entry_; }\n    U cycle_gain() const { return prefix_.back()-prefix_[entry_];\
    \ }\n\npublic:\n    RepeatedSubsequenceCounter(std::string_view base,std::string_view\
    \ pattern) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        if (pattern.empty()) throw std::invalid_argument(\"empty repeated subsequence\
    \ pattern\");\n        constexpr auto unvisited=std::numeric_limits<std::size_t>::max();\n\
    \        std::vector<std::size_t> seen(pattern.size(),unvisited);\n        std::size_t\
    \ phase=0;\n        while (seen[phase]==unvisited) {\n            seen[phase]=prefix_.size()-1;\n\
    \            U made=0;\n            for (char c:base) if (c==pattern[phase]) {\n\
    \                if (++phase==pattern.size()) { phase=0; ++made; }\n         \
    \   }\n            // At most |pattern| blocks have been scanned, and each full\n\
    \            // copy consumes |pattern| bytes, so this sum is at most |base|.\n\
    \            prefix_.push_back(prefix_.back()+made);\n        }\n        entry_=seen[phase];\n\
    \    }\n\n    Count count(U base_copies) const {\n        if (base_copies<prefix_.size())\
    \ return {prefix_[std::size_t(base_copies)],false};\n        const U length=cycle_length(),gain=cycle_gain(),m=base_copies-U(entry_);\n\
    \        const auto rounds=m/length;\n        const auto initial=prefix_[entry_+std::size_t(m%length)];\n\
    \        if (gain && rounds>(max_-initial)/gain) return {max_,true};\n       \
    \ return {initial+rounds*gain,false};\n    }\n    std::optional<U> minimum_base_copies(U\
    \ target_copies) const {\n        const auto gain=cycle_gain();\n        const\
    \ U initial=prefix_[entry_];\n        if (target_copies<=initial)\n          \
    \  return U(std::lower_bound(prefix_.begin(),prefix_.begin()+entry_+1,target_copies)-prefix_.begin());\n\
    \        if (!gain) return std::nullopt;\n        const auto extra=target_copies-initial,rounds=(extra-1)/gain;\n\
    \        const auto inside=initial+(extra-rounds*gain);\n        const U last=std::lower_bound(prefix_.begin()+entry_+1,prefix_.end(),inside)-prefix_.begin();\n\
    \        const auto length=cycle_length();\n        if (rounds>(max_-last)/length)\
    \ return std::nullopt;\n        return rounds*length+last;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/RepeatedSubsequenceCounter.hpp
  requiredBy:
  - tests/daily_repeated_subsequence_counter.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RepeatedSubsequenceCounter.hpp
layout: document
title: "\u53CD\u5FA9\u6587\u5B57\u5217\u306B\u542B\u3081\u3089\u308C\u308B\u53CD\u5FA9\
  \u90E8\u5206\u5217\u306E\u56DE\u6570"
---

## 問題

2つのバイト列 $A,B$ が与えられる。 $A$ を $N$ 回反復した列から、部分列として $B$ を何回連ねて取り出せるかを求める。または、 $B$ を $K$ 回連ねるために必要な最小の $N$ を求める。

## API

- `RepeatedSubsequenceCounter(base,pattern)`：$A$ と非空の $B$ を渡す。空の $A$ は可。
- `count(n)`：作れる $B$ の連続コピーの最大個数。取り出した列の内部での連結を指し、元の列では位置が連続している必要はない。
- `Count.value` は符号なし64ビット。真の値が型の上限を超える場合だけ `overflow=true` で飽和する。
- `minimum_base_copies(k)`：目標 $K$ を満たす最小の $N$。不可能、または必要回数が符号なし64ビットに収まらなければ `nullopt`。 $K=0$ なら0。

~~~cpp
#include "daily/string/RepeatedSubsequenceCounter.hpp"
#include <cassert>
int main() {
    const eez::daily::RepeatedSubsequenceCounter counter("acb","ab");
    assert(counter.count(4).value==4);
    assert(counter.minimum_base_copies(3)==3);
}
~~~

## 計算量

空でない $A$ では前処理時間 $$O(\lvert A\rvert\lvert B\rvert)$$、空なら $$O(\lvert B\rvert)$$。領域 $$O(\lvert B\rvert)$$。回数照会は $$O(1)$$、逆照会は $$O(\log \lvert B\rvert)$$（$$\lvert B\rvert=1$$ では定数時間）。

元の列を1コピー読むたび、次に照合する $B$ の中の位置と、完了したコピー数を記録する。位置が再び一致したら以降は同じ周期になる。
