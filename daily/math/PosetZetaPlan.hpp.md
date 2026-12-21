---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_poset_codes_and_cholesky.cpp
    title: tests/daily_poset_codes_and_cholesky.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PosetZetaPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PosetZetaPlan.hpp
  bundledCode: "#line 2 \"daily/math/PosetZetaPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PosetZetaPlan.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PosetZetaPlan\
    \ {\n    using I=std::size_t;\n    using U=std::uint64_t;\n    std::vector<std::vector<U>>\
    \ later_;\n\n    template<class Visit>\n    void for_each_successor(I i,Visit&&\
    \ visit) const {\n        for(I k=0;k<later_[i].size();++k)\n            for(auto\
    \ w=later_[i][k];w;w&=w-1) visit(64*k+std::countr_zero(w));\n    }\n\n    template<class\
    \ T>\n    std::vector<T> copy(std::span<const T> f) const {\n        if(f.size()!=later_.size())\
    \ throw std::invalid_argument(\"poset value table length mismatch\");\n      \
    \  return {f.begin(),f.end()};\n    }\n\npublic:\n    // Input is topologically\
    \ numbered; edges i -> j require i < j.\n    explicit PosetZetaPlan(const std::vector<std::vector<I>>&\
    \ edges)\n        : later_(edges.size(),std::vector<U>(edges.size()/64+(edges.size()%64!=0)))\
    \ {\n        const auto n=edges.size();\n        for(auto i=n;i-- >0;) for(auto\
    \ j:edges[i]) {\n            if(j<=i || j>=n) throw std::invalid_argument(\"poset\
    \ edges must be topologically ordered\");\n            later_[i][j/64]|=U{1}<<(j%64);\n\
    \            for(I k=0;k<later_[i].size();++k) later_[i][k]|=later_[j][k];\n \
    \       }\n    }\n\n    bool less(I i,I j) const {\n        if(i>=later_.size()\
    \ || j>=later_.size()) throw std::out_of_range(\"poset element index\");\n   \
    \     return ((later_[i][j/64]>>(j%64))&1)!=0;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_zeta(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]+f[i]; });\n        return out;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_mobius(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]-out[i]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_zeta(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]+f[j]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_mobius(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(auto i=out.size();i-- >0;)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]-out[j]; });\n        return out;\n    }\n};\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PosetZetaPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PosetZetaPlan.hpp.html\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass PosetZetaPlan {\n    using\
    \ I=std::size_t;\n    using U=std::uint64_t;\n    std::vector<std::vector<U>>\
    \ later_;\n\n    template<class Visit>\n    void for_each_successor(I i,Visit&&\
    \ visit) const {\n        for(I k=0;k<later_[i].size();++k)\n            for(auto\
    \ w=later_[i][k];w;w&=w-1) visit(64*k+std::countr_zero(w));\n    }\n\n    template<class\
    \ T>\n    std::vector<T> copy(std::span<const T> f) const {\n        if(f.size()!=later_.size())\
    \ throw std::invalid_argument(\"poset value table length mismatch\");\n      \
    \  return {f.begin(),f.end()};\n    }\n\npublic:\n    // Input is topologically\
    \ numbered; edges i -> j require i < j.\n    explicit PosetZetaPlan(const std::vector<std::vector<I>>&\
    \ edges)\n        : later_(edges.size(),std::vector<U>(edges.size()/64+(edges.size()%64!=0)))\
    \ {\n        const auto n=edges.size();\n        for(auto i=n;i-- >0;) for(auto\
    \ j:edges[i]) {\n            if(j<=i || j>=n) throw std::invalid_argument(\"poset\
    \ edges must be topologically ordered\");\n            later_[i][j/64]|=U{1}<<(j%64);\n\
    \            for(I k=0;k<later_[i].size();++k) later_[i][k]|=later_[j][k];\n \
    \       }\n    }\n\n    bool less(I i,I j) const {\n        if(i>=later_.size()\
    \ || j>=later_.size()) throw std::out_of_range(\"poset element index\");\n   \
    \     return ((later_[i][j/64]>>(j%64))&1)!=0;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_zeta(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]+f[i]; });\n        return out;\n    }\n\n    template<class T>\n\
    \    std::vector<T> lower_mobius(std::span<const T> f) const {\n        auto out=copy(f);\n\
    \        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I j){\
    \ out[j]=out[j]-out[i]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_zeta(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(I i=0;i<out.size();++i)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]+f[j]; });\n        return out;\n    }\n\n    template<class\
    \ T>\n    std::vector<T> upper_mobius(std::span<const T> f) const {\n        auto\
    \ out=copy(f);\n        for(auto i=out.size();i-- >0;)\n            for_each_successor(i,[&](I\
    \ j){ out[i]=out[i]-out[j]; });\n        return out;\n    }\n};\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PosetZetaPlan.hpp
  requiredBy:
  - tests/daily_poset_codes_and_cholesky.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PosetZetaPlan.hpp
layout: document
title: "\u534A\u9806\u5E8F\u306E Zeta\u30FBM\xF6bius \u5909\u63DB"
---

## 問題

半順序を表す関係の辺と要素ごとの値が与えられる。各要素の下集合・上集合での和、またはその逆変換を求める。

## API

`PosetZetaPlan(edges), less(i,j), lower_zeta, upper_zeta, lower_mobius, upper_mobius`

`edges[i]` に要素 $i$ から上の要素へ向かう辺の終点を列挙する。番号は0始まりのトポロジカル順で、各辺は $i<j<n$ を満たす。
推移済みの辺や重複辺を含めてよい。辺の向きや番号が不正なら `std::invalid_argument`。
変換には要素自身を含む。下側の変換は $i$ 以下の要素の和、上側は $i$ 以上の要素の和を添字 $i$ に返す。
`less(i,j)` は直接辺に限らず、推移閉包上で $i<j$ が成り立つかを判定する。自分自身に対しては偽、範囲外番号には `std::out_of_range`。
変換は $n$ 要素の `span<const T>` を受け取り、長さが違えば `std::invalid_argument`。
係数型は加算・減算ができるものを使う。\(B=\lceil n/64\rceil\) は各行のワード数、\(P\) は厳密に比較可能な組の数、\(m\) は辺数。

## 計算量

構築 \(O((n+m)B)\)、変換ごと \(O(nB+P)\)、`less` は $O(1)$、領域 \(O(nB)\)。

## 使用例

~~~cpp
#include "daily/math/PosetZetaPlan.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::PosetZetaPlan p({ {1,2},{2},{} });
    const std::vector<int> a{2,5,11};
    const auto z=p.lower_zeta<int>(a);
    assert(z==std::vector<int>({2,7,18}) && p.lower_mobius<int>(z)==a);
}
~~~
