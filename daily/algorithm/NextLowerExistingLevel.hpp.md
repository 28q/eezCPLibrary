---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NextLowerExistingLevel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NextLowerExistingLevel.hpp
  bundledCode: "#line 2 \"daily/algorithm/NextLowerExistingLevel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NextLowerExistingLevel.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ next_lower_equalization_steps(std::span<const std::int32_t> values){\n    using\
    \ U=std::uint64_t;std::map<std::int32_t,std::size_t> freq;for(auto x:values)++freq[x];U\
    \ total=0,rank=0;\n    for(const auto& it:freq){U count=it.second;if(count &&\
    \ rank>(std::numeric_limits<U>::max()-total)/count)throw std::overflow_error(\"\
    steps\");total+=rank*count;++rank;}\n    return total;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NextLowerExistingLevel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NextLowerExistingLevel.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ next_lower_equalization_steps(std::span<const std::int32_t> values){\n    using\
    \ U=std::uint64_t;std::map<std::int32_t,std::size_t> freq;for(auto x:values)++freq[x];U\
    \ total=0,rank=0;\n    for(const auto& it:freq){U count=it.second;if(count &&\
    \ rank>(std::numeric_limits<U>::max()-total)/count)throw std::overflow_error(\"\
    steps\");total+=rank*count;++rank;}\n    return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NextLowerExistingLevel.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NextLowerExistingLevel.hpp
layout: document
title: "\u6700\u5927\u306E\u4E00\u54C1\u3092\u76F4\u4E0B\u306E\u65E2\u5B58\u5024\u306B\
  \u4E0B\u3052\u7D9A\u3051\u3066\u5168\u54C1\u3092\u305D\u308D\u3048\u308B"
---

各手で現在最大値の品を一つ選び、最大値より小さい既存値のうち最も大きいものまで下げる。 全ての値が一致するまでに必要な操作回数を求める。

## API

`next_lower_equalization_steps(values)` は64ビットの回数。空・全て同値は0。符号付き32ビット値。回数の64ビット超過は `overflow_error`。

~~~cpp
#include "daily/algorithm/NextLowerExistingLevel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{5,1,3}; assert(next_lower_equalization_steps(a)==3);
}
~~~

## 正当性と計算量

初期値の相異なる順位を下から $0,1,\ldots$ とする。ある順位の品を一つでも処理するのは、それより高い順位を全てその順位へ統合した後。まだ低い順位は一つも消えていないので、一手は対象の順位を必ずちょうど 1 減らす。順位合計が 0 になるまでの手数は初期の順位合計そのものである。

異種数 $D$ として時間 $O(N\log(D+2))$、空間 $O(D)$。
