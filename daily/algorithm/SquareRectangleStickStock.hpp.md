---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRectangleStickStock.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRectangleStickStock.hpp
  bundledCode: "#line 2 \"daily/algorithm/SquareRectangleStickStock.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRectangleStickStock.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nclass ShapeStickStock{\n    using U=std::uint64_t;std::map<std::uint32_t,U>\
    \ counts_;U total_=0,pairs_=0,quads_=0;\npublic:\n    void add(std::uint32_t len,U\
    \ n=1){if(!len)throw std::invalid_argument(\"positive stick length\");if(!n)return;\n\
    \        if(n>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    stick stock\");\n        auto& c=counts_[len];auto old=c;c+=n;total_+=n;pairs_+=c/2-old/2;quads_+=c/4-old/4;}\n\
    \    bool remove(std::uint32_t len,U n=1){if(!len)throw std::invalid_argument(\"\
    positive stick length\");if(!n)return true;\n        auto it=counts_.find(len);if(it==counts_.end()||it->second<n)return\
    \ false;\n        auto old=it->second,c=old-n;total_-=n;pairs_-=old/2-c/2;quads_-=old/4-c/4;if(c)it->second=c;else\
    \ counts_.erase(it);return true;}\n    bool can_make(U squares,U rectangles)const{return\
    \ squares<=quads_ && squares<=pairs_/2 && rectangles<=pairs_/2-squares;}\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRectangleStickStock.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRectangleStickStock.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nclass ShapeStickStock{\n    using U=std::uint64_t;std::map<std::uint32_t,U>\
    \ counts_;U total_=0,pairs_=0,quads_=0;\npublic:\n    void add(std::uint32_t len,U\
    \ n=1){if(!len)throw std::invalid_argument(\"positive stick length\");if(!n)return;\n\
    \        if(n>std::numeric_limits<U>::max()-total_)throw std::overflow_error(\"\
    stick stock\");\n        auto& c=counts_[len];auto old=c;c+=n;total_+=n;pairs_+=c/2-old/2;quads_+=c/4-old/4;}\n\
    \    bool remove(std::uint32_t len,U n=1){if(!len)throw std::invalid_argument(\"\
    positive stick length\");if(!n)return true;\n        auto it=counts_.find(len);if(it==counts_.end()||it->second<n)return\
    \ false;\n        auto old=it->second,c=old-n;total_-=n;pairs_-=old/2-c/2;quads_-=old/4-c/4;if(c)it->second=c;else\
    \ counts_.erase(it);return true;}\n    bool can_make(U squares,U rectangles)const{return\
    \ squares<=quads_ && squares<=pairs_/2 && rectangles<=pairs_/2-squares;}\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareRectangleStickStock.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareRectangleStickStock.hpp
layout: document
title: "\u68D2\u3092\u8FFD\u52A0\u30FB\u56DE\u53CE\u3057\u306A\u304C\u3089\u6B63\u65B9\
  \u5F62\u3068\u9577\u65B9\u5F62\u3092\u540C\u6642\u306B\u4F5C\u308C\u308B\u304B\u5224\
  \u5B9A\u3059\u308B"
---

長さの袋に棒を追加したり取り去ったりする。切断はできない。正方形には同長4本、長方形には同長2本ずつが必要で、長方形が正方形になってもよい。 指定個数の両図形を同時に組めるか返す。

## API

`ShapeStickStock` の `add(length,count=1), remove(length,count=1), can_make(squares,rectangles)`。0長の棒は不正。除去個数超過なら false で不変。全在庫数は非負64ビット。照会は在庫を消費しない。

~~~cpp
#include "daily/algorithm/SquareRectangleStickStock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ShapeStickStock s; s.add(2,6); s.add(3,2); assert(s.can_make(1,1)); s.remove(2); assert(!s.can_make(1,1));
}
~~~

## 正当性と計算量

長さ別本数 $c_i$ からペア数 $P=\sum\lfloor c_i/2\rfloor$、4本組数 $Q=\sum\lfloor c_i/4\rfloor$ を維持する。まず $S$ 個の正方形を作れるのは $Q\ge S$ のとき。その後ペアは必ず $P-2S$ 組で、任意の2ペアを長方形にできる。従って $P\ge2(S+R)$ も満たすことが必要十分。

異なる長さ $D$ に対し更新 $O(\log(D+2))$、照会 $O(1)$、空間 $O(D)$。
