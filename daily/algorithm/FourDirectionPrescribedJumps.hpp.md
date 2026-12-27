---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/dp/BitsetSubsetSum.hpp
    title: "\u30D3\u30C3\u30C8\u96C6\u5408\u3092\u4F7F\u3063\u305F\u90E8\u5206\u548C"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourDirectionPrescribedJumps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDirectionPrescribedJumps.hpp
  bundledCode: "#line 2 \"daily/algorithm/FourDirectionPrescribedJumps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FourDirectionPrescribedJumps.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/dp/BitsetSubsetSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html\n\n\
    #line 5 \"daily/dp/BitsetSubsetSum.hpp\"\n#include <bit>\n#include <cstddef>\n\
    #line 9 \"daily/dp/BitsetSubsetSum.hpp\"\n#include <optional>\n#line 12 \"daily/dp/BitsetSubsetSum.hpp\"\
    \n\nnamespace eez::daily {\n\nclass BitsetSubsetSum {\n    using U = std::uint64_t;\n\
    \    using Size = std::size_t;\n    struct Step { Size from, id; };\n    Size\
    \ limit_, count_ = 0;\n    std::vector<U> bits_;\n    std::vector<Step> via_;\n\
    \npublic:\n    explicit BitsetSubsetSum(Size limit, bool keep_witness = false)\n\
    \        : limit_(limit), bits_(limit / 64 + 1) {\n        if (keep_witness) {\n\
    \            if (limit >= via_.max_size()) throw std::length_error(\"subset-sum\
    \ witness table too large\");\n            via_.resize(limit + 1);\n        }\n\
    \        bits_[0] = 1;\n    }\n\n    Size limit() const { return limit_; }\n \
    \   bool possible(Size sum) const { return sum <= limit_ && (bits_[sum / 64] >>\
    \ (sum % 64) & 1); }\n\n    Size add(Size weight) {\n        if (count_ == std::numeric_limits<Size>::max())\
    \ throw std::length_error(\"too many weights\");\n        const auto id = count_++;\n\
    \        if (!weight || weight > limit_) return id;\n        const Size whole\
    \ = weight / 64, rem = weight % 64;\n        for (Size j = bits_.size(); j > whole;)\
    \ {\n            --j;\n            U shift = bits_[j - whole] << rem;\n      \
    \      if (rem && j > whole) shift |= bits_[j - whole - 1] >> (64 - rem);\n  \
    \          if (j + 1 == bits_.size()) shift &= ~U{0} >> (63 - limit_ % 64);\n\
    \            if (!via_.empty()) for (U x = shift & ~bits_[j]; x; x &= x - 1) {\n\
    \                const Size sum = 64 * j + std::countr_zero(x);\n            \
    \    via_[sum] = {sum - weight, id};\n            }\n            bits_[j] |= shift;\n\
    \        }\n        return id;\n    }\n\n    std::optional<std::vector<Size>>\
    \ witness(Size sum) const {\n        if (via_.empty()) throw std::logic_error(\"\
    witness storage is disabled\");\n        if (!possible(sum)) return std::nullopt;\n\
    \        std::vector<Size> ids;\n        while (sum) {\n            ids.push_back(via_[sum].id);\n\
    \            sum = via_[sum].from;\n        }\n        // Each predecessor existed\
    \ before its successor's item was inserted.\n        std::reverse(ids.begin(),\
    \ ids.end());\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 6 \"daily/algorithm/FourDirectionPrescribedJumps.hpp\"\n#include <string>\n\
    \nnamespace eez::daily {\ninline std::optional<std::string> prescribed_compass_jumps(std::span<const\
    \ std::uint32_t>lengths,std::int32_t x,std::int32_t y,std::size_t sum_limit=4000000){\n\
    \    using namespace transport_detail;size(lengths.size());U total=0;for(auto\
    \ v:lengths)total+=v;\n    std::int64_t z[2]={std::int64_t(x)+y,std::int64_t(x)-y};U\
    \ want[2];bool flip[2];\n    for(int i=0;i<2;++i){U mag=U(z[i]<0?-z[i]:z[i]);if(mag>total||((mag^total)&1))return\
    \ {};\n        want[i]=(total-mag)/2;flip[i]=z[i]>0;}\n    U limit=std::max(want[0],want[1]);if(limit>sum_limit)throw\
    \ std::length_error(\"jump subset state cap\");\n    BitsetSubsetSum dp(std::size_t(limit),true);for(auto\
    \ v:lengths)dp.add(v);\n    std::vector<unsigned char>pos(lengths.size(),(flip[0]?1:0)|(flip[1]?2:0));\n\
    \    for(int dim=0;dim<2;++dim){auto got=dp.witness(std::size_t(want[dim]));if(!got)return\
    \ {};for(auto j:*got)pos[j]^=1u<<dim;}\n    std::string result;result.reserve(pos.size());for(auto\
    \ p:pos)result+=\"LUDR\"[p];return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourDirectionPrescribedJumps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FourDirectionPrescribedJumps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../dp/BitsetSubsetSum.hpp\"\n\
    #include <optional>\n#include <string>\n\nnamespace eez::daily {\ninline std::optional<std::string>\
    \ prescribed_compass_jumps(std::span<const std::uint32_t>lengths,std::int32_t\
    \ x,std::int32_t y,std::size_t sum_limit=4000000){\n    using namespace transport_detail;size(lengths.size());U\
    \ total=0;for(auto v:lengths)total+=v;\n    std::int64_t z[2]={std::int64_t(x)+y,std::int64_t(x)-y};U\
    \ want[2];bool flip[2];\n    for(int i=0;i<2;++i){U mag=U(z[i]<0?-z[i]:z[i]);if(mag>total||((mag^total)&1))return\
    \ {};\n        want[i]=(total-mag)/2;flip[i]=z[i]>0;}\n    U limit=std::max(want[0],want[1]);if(limit>sum_limit)throw\
    \ std::length_error(\"jump subset state cap\");\n    BitsetSubsetSum dp(std::size_t(limit),true);for(auto\
    \ v:lengths)dp.add(v);\n    std::vector<unsigned char>pos(lengths.size(),(flip[0]?1:0)|(flip[1]?2:0));\n\
    \    for(int dim=0;dim<2;++dim){auto got=dp.witness(std::size_t(want[dim]));if(!got)return\
    \ {};for(auto j:*got)pos[j]^=1u<<dim;}\n    std::string result;result.reserve(pos.size());for(auto\
    \ p:pos)result+=\"LUDR\"[p];return result;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/dp/BitsetSubsetSum.hpp
  isVerificationFile: false
  path: daily/algorithm/FourDirectionPrescribedJumps.hpp
  requiredBy:
  - tests/sequence_transport/batch2_06.cpp
  - tests/sequence_transport/official2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourDirectionPrescribedJumps.hpp
layout: document
title: "\u9577\u3055\u6307\u5B9A\u306E\u8DF3\u8E8D\u3092\u56DB\u65B9\u5411\u306B\u5272\
  \u308A\u632F\u308A\u76EE\u6A19\u5EA7\u6A19\u3078\u7740\u304F"
---

## 問題

指定長のジャンプごとに東西南北の一方向を選び、指定最終座標に至る方向列を構成する。

## API

`prescribed_compass_jumps(lengths,x,y,sum_limit)` は原点から $(x,y)$ までの `R/L/U/D` 列。`uint32_t` の跳躍長は 0 も許す。`sum_limit` は実際に保持する部分和の上限（既定 4,000,000）、超過なら `length_error`。目標は `int32_t`。

## 計算量

跳躍数 $N$、必要な最大部分和 $S$ として時間 $O(N(1+S/64)+S)$、空間 $O(N+S)$。

## なぜ正しいか

斜め座標 $u=x+y, v=x-y$ では四方向の一歩が二つの独立な符号選択に一致する。総長 $T$ に対し、正に振る長さの総和をそれぞれ $(T+u)/2,(T+v)/2$ にすればよい。大きい目標は補集合を使い、一度の部分和 DP から二つの証人を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FourDirectionPrescribedJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,3};auto moves=prescribed_compass_jumps(a,2,3);
    assert(moves && *moves=="RU");
}
~~~
{% endraw %}
