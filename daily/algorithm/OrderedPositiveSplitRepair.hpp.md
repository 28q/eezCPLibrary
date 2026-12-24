---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_07.cpp
    title: tests/sequence_transforms/range_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPositiveSplitRepair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPositiveSplitRepair.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedPositiveSplitRepair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPositiveSplitRepair.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct OrderedSplitBlock{int lower,smaller,larger;};\n\
    struct OrderedSplitRepair{std::uint64_t moves;std::vector<OrderedSplitBlock> blocks;};\n\
    // Split x into two ordered positive summands. Make the full sequence nondecreasing.\n\
    // Each block expands into smaller copies of lower, then larger copies of lower+1.\n\
    inline std::optional<OrderedSplitRepair> ordered_positive_split_repair(std::span<const\
    \ int> p){\n    OrderedSplitRepair out{0,std::vector<OrderedSplitBlock>(p.size())};int\
    \ cap=std::numeric_limits<int>::max();\n    for(auto i=p.size();i>0;){\n     \
    \   --i;if(p[i]<=0)return std::nullopt;\n        const int k=1+(p[i]-1)/cap,r=p[i]%k;cap=p[i]/k;\n\
    \        if(out.moves>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(k-1))throw\
    \ std::overflow_error(\"split count\");\n        out.moves+=std::uint64_t(k-1);out.blocks[i]={cap,k-r,r};\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPositiveSplitRepair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPositiveSplitRepair.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct OrderedSplitBlock{int lower,smaller,larger;};\n\
    struct OrderedSplitRepair{std::uint64_t moves;std::vector<OrderedSplitBlock> blocks;};\n\
    // Split x into two ordered positive summands. Make the full sequence nondecreasing.\n\
    // Each block expands into smaller copies of lower, then larger copies of lower+1.\n\
    inline std::optional<OrderedSplitRepair> ordered_positive_split_repair(std::span<const\
    \ int> p){\n    OrderedSplitRepair out{0,std::vector<OrderedSplitBlock>(p.size())};int\
    \ cap=std::numeric_limits<int>::max();\n    for(auto i=p.size();i>0;){\n     \
    \   --i;if(p[i]<=0)return std::nullopt;\n        const int k=1+(p[i]-1)/cap,r=p[i]%k;cap=p[i]/k;\n\
    \        if(out.moves>std::numeric_limits<std::uint64_t>::max()-std::uint64_t(k-1))throw\
    \ std::overflow_error(\"split count\");\n        out.moves+=std::uint64_t(k-1);out.blocks[i]={cap,k-r,r};\n\
    \    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedPositiveSplitRepair.hpp
  requiredBy:
  - tests/sequence_transforms/range_07.cpp
  timestamp: '2026-12-25 02:30:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPositiveSplitRepair.hpp
layout: document
title: "\u4E00\u70B9\u3092\u6B63\u306E\u4E8C\u6570\u306B\u5206\u5272\u3057\u3066\u975E\
  \u6E1B\u5C11\u5217\u306B\u3059\u308B"
---

正整数列の要素を、和が元の値である順序付きの正整数二個に分割し、全体を非減少にする。 最小手数と圧縮後の各ブロック。

## API

`eez::daily::ordered_positive_split_repair(p)`

各ブロックは lower を smaller 個、lower+1 を larger 個並べる。非正値は std::nullopt。合計手数の上限超過は std::overflow_error。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPositiveSplitRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,9,3};
    auto a=ordered_positive_split_repair(p);
    assert(a && a->moves==2 && a->blocks[1].smaller==3);
}
~~~

## 成立する理由

右から見て次ブロックの先頭が c なら、値 x を上限 c のパーツにするには少なくとも $k=\lceil x/c\rceil$ 個必要。k 個を可能な限り等しくすると最小のパーツも最大限になり、左側の分割を不利にしない。パーツ個数より一少ない回数の二分で構成できる。
