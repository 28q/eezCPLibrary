---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotonePointErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotonePointErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotonePointErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotonePointErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Erase an interior point only when\
    \ its value lies between its two CURRENT neighbors.\ninline std::optional<std::vector<std::size_t>>\
    \ monotone_point_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(p.empty())return\
    \ std::vector<std::size_t>{};\n    if(!m || p.front()!=q.front() || p.back()!=q.back()\
    \ || (n>1 && m<2))return std::nullopt;\n    if(n==1)return std::vector<std::size_t>{};\n\
    \    std::vector<std::size_t> keep{0};std::size_t i=1;\n    for(std::size_t j=1;j+1<m;++j){\n\
    \        while(i<n-1 && p[i]!=q[j])++i;\n        if(i==n-1)return std::nullopt;\n\
    \        keep.push_back(i++);\n    }\n    keep.push_back(n-1);std::vector<std::size_t>\
    \ erased;\n    for(std::size_t k=1;k<keep.size();++k){\n        const auto l=keep[k-1],r=keep[k];const\
    \ bool up=p[l]<=p[r];\n        for(auto a=l+1;a<=r;++a){\n            if(up?p[a-1]>p[a]:p[a-1]<p[a])return\
    \ std::nullopt;\n            if(a<r)erased.push_back(a);\n        }\n    }\n \
    \   return erased;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotonePointErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotonePointErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Erase an interior point only when\
    \ its value lies between its two CURRENT neighbors.\ninline std::optional<std::vector<std::size_t>>\
    \ monotone_point_erasure(\n        std::span<const int> p,std::span<const int>\
    \ q){\n    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;\n    if(p.empty())return\
    \ std::vector<std::size_t>{};\n    if(!m || p.front()!=q.front() || p.back()!=q.back()\
    \ || (n>1 && m<2))return std::nullopt;\n    if(n==1)return std::vector<std::size_t>{};\n\
    \    std::vector<std::size_t> keep{0};std::size_t i=1;\n    for(std::size_t j=1;j+1<m;++j){\n\
    \        while(i<n-1 && p[i]!=q[j])++i;\n        if(i==n-1)return std::nullopt;\n\
    \        keep.push_back(i++);\n    }\n    keep.push_back(n-1);std::vector<std::size_t>\
    \ erased;\n    for(std::size_t k=1;k<keep.size();++k){\n        const auto l=keep[k-1],r=keep[k];const\
    \ bool up=p[l]<=p[r];\n        for(auto a=l+1;a<=r;++a){\n            if(up?p[a-1]>p[a]:p[a-1]<p[a])return\
    \ std::nullopt;\n            if(a<r)erased.push_back(a);\n        }\n    }\n \
    \   return erased;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotonePointErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotonePointErasure.hpp
layout: document
title: "\u4E21\u96A3\u306E\u5024\u306E\u9593\u306B\u3042\u308B\u8981\u7D20\u306E\u524A\
  \u9664\u306B\u3088\u308B\u5217\u5909\u63DB"
---

両隣の値で挟まれた内部の点だけを取り除き、元の順序を保ちながら目標列にする。 消す元添字の合法な順番。

## API

`eez::daily::monotone_point_erasure(p,q)`

等号を認める。先頭と末尾は消せず、谷や山を直接は消せない。不能なら `std::nullopt`。

**計算量：** $O(N+M)$ 時間、出力を含め $O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotonePointErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,2,0},q{1,3,0};
    auto a=monotone_point_erasure(p,q);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

操作前後で隣接差の絶対値の総和（全変動）は変化しない。よって端点を残す部分列 Q であることに加えて、対応する各区間で P が単調であることが必要。Q の貪欲な埋め込みで十分である：もし一つでも可能な埋め込みがあれば P,Q の全変動が等しく、どの埋め込みでも三角不等式に余分がなく各隙間が単調になる。単調な区間の中間点は左から消してよい。
