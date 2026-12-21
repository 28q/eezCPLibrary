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
    - https://28q.github.io/eezCPLibrary/daily/math/UnlabeledTreeCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/UnlabeledTreeCounts.hpp
  bundledCode: "#line 2 \"daily/math/UnlabeledTreeCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/UnlabeledTreeCounts.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ntemplate<class T>\nstruct UnlabeledTreeCounts\
    \ { std::vector<T> rooted,unrooted; };\n\n// Counts unlabeled, unordered, nonempty\
    \ trees by size. Divisions are exact or in a field.\ntemplate<class T>\nUnlabeledTreeCounts<T>\
    \ unlabeled_tree_counts(std::size_t n) {\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"tree count table too large\");\n    const auto divide=[](const\
    \ T& x,const T& d) {\n        if(d==T{0}) throw std::domain_error(\"invalid tree\
    \ count denominator\");\n        const T q=[&] {\n            if constexpr(requires\
    \ { d.inv(); }) return x*d.inv();\n            else return x/d;\n        }();\n\
    \        if(!(q*d==x)) throw std::domain_error(\"tree count requires exact division\"\
    );\n        return q;\n    };\n    UnlabeledTreeCounts<T> out{std::vector<T>(n+1,T{0}),std::vector<T>(n+1,T{0})};\n\
    \    if(!n) return out;\n    auto& t=out.rooted;\n    std::vector<T> b(n+1,T{0});\n\
    \    t[1]=T{1};\n    for(std::size_t i=1;i<=n;++i) {\n        if(i>1) {\n    \
    \        T s{0};\n            for(std::size_t k=1;k<i;++k) s=s+b[k]*t[i-k];\n\
    \            t[i]=divide(s,static_cast<T>(i-1));\n        }\n        const auto\
    \ w=static_cast<T>(i)*t[i];\n        for(auto j=i;;j+=i) {\n            b[j]=b[j]+w;\n\
    \            if(n-j<i) break;\n        }\n    }\n    for(std::size_t i=1;i<=n;++i)\
    \ {\n        auto count=t[i];\n        for(std::size_t a=1;a<i-a;++a) count=count-t[a]*t[i-a];\n\
    \        if(i%2==0) {\n            const auto s=t[i/2];\n            count=count-divide(s*(s-T{1}),T{2});\n\
    \        }\n        out.unrooted[i]=count;\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/UnlabeledTreeCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/UnlabeledTreeCounts.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ntemplate<class T>\nstruct UnlabeledTreeCounts\
    \ { std::vector<T> rooted,unrooted; };\n\n// Counts unlabeled, unordered, nonempty\
    \ trees by size. Divisions are exact or in a field.\ntemplate<class T>\nUnlabeledTreeCounts<T>\
    \ unlabeled_tree_counts(std::size_t n) {\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"tree count table too large\");\n    const auto divide=[](const\
    \ T& x,const T& d) {\n        if(d==T{0}) throw std::domain_error(\"invalid tree\
    \ count denominator\");\n        const T q=[&] {\n            if constexpr(requires\
    \ { d.inv(); }) return x*d.inv();\n            else return x/d;\n        }();\n\
    \        if(!(q*d==x)) throw std::domain_error(\"tree count requires exact division\"\
    );\n        return q;\n    };\n    UnlabeledTreeCounts<T> out{std::vector<T>(n+1,T{0}),std::vector<T>(n+1,T{0})};\n\
    \    if(!n) return out;\n    auto& t=out.rooted;\n    std::vector<T> b(n+1,T{0});\n\
    \    t[1]=T{1};\n    for(std::size_t i=1;i<=n;++i) {\n        if(i>1) {\n    \
    \        T s{0};\n            for(std::size_t k=1;k<i;++k) s=s+b[k]*t[i-k];\n\
    \            t[i]=divide(s,static_cast<T>(i-1));\n        }\n        const auto\
    \ w=static_cast<T>(i)*t[i];\n        for(auto j=i;;j+=i) {\n            b[j]=b[j]+w;\n\
    \            if(n-j<i) break;\n        }\n    }\n    for(std::size_t i=1;i<=n;++i)\
    \ {\n        auto count=t[i];\n        for(std::size_t a=1;a<i-a;++a) count=count-t[a]*t[i-a];\n\
    \        if(i%2==0) {\n            const auto s=t[i/2];\n            count=count-divide(s*(s-T{1}),T{2});\n\
    \        }\n        out.unrooted[i]=count;\n    }\n    return out;\n}\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/UnlabeledTreeCounts.hpp
  requiredBy:
  - tests/daily_poset_codes_and_cholesky.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/UnlabeledTreeCounts.hpp
layout: document
title: "\u30E9\u30D9\u30EB\u306A\u3057\u6728\u306E\u9802\u70B9\u6570\u5225\u306E\u500B\
  \u6570"
---

## 問題

頂点数の上限 \(N\) が与えられる。子の左右や並び順を区別せず、同型な木を同一視した、根付き木と根なし木の個数を頂点数ごとに求める。

## API

`unlabeled_tree_counts<T>(n)`

`rooted` と `unrooted` はともに長さ $n+1$ で、添字が頂点数。頂点数0の値は両方0で空の木を数えない。
型は必要な割り算が正確に行えるものを使う。剰余型では $1,\ldots,n-1$ が単元であること。$n\ge2$ のときは根なし木の計算で2の逆元も必要。
整数型では各除算が正確に割り切れる。ゼロ除算や、得た商を掛け戻して一致しない場合は `std::domain_error`。固定幅整数の中間積のあふれは検査しない。

## 計算量

$n>0$ で時間 $O(n^2)$、領域 $O(n)$。$n=0$ はいずれも定数。

## 使用例

~~~cpp
#include "daily/math/UnlabeledTreeCounts.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto a=eez::daily::unlabeled_tree_counts<long long>(5);
    assert(a.rooted[5]==9 && a.unrooted[5]==3);
}
~~~
