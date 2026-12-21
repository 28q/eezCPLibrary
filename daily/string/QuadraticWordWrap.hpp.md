---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadratic_word_wrap.cpp
    title: tests/daily_quadratic_word_wrap.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/QuadraticWordWrap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/QuadraticWordWrap.hpp
  bundledCode: "#line 2 \"daily/string/QuadraticWordWrap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/QuadraticWordWrap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct QuadraticWordWrap {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> boundaries;\n};\n\n// Word widths, fixed inter-word\
    \ gap, and line capacity are measured in the same units.\ninline std::optional<QuadraticWordWrap>\n\
    quadratic_word_wrap(std::span<const std::uint32_t> words,std::uint32_t width,\n\
    \                    std::uint32_t gap=1,bool last_line_free=true) {\n    using\
    \ I=std::size_t;\n    using U=std::uint64_t;\n    constexpr I limit=2000000;\n\
    \    if (width>limit || gap>limit) throw std::invalid_argument(\"quadratic wrap\
    \ width or gap exceeds 2000000\");\n    const I n=words.size();\n    if (n>limit)\
    \ throw std::length_error(\"quadratic wrap needs at most 2000000 words\");\n \
    \   if (!n) return QuadraticWordWrap{0,{0}};\n    std::vector<U> x(n+1),dp(n+1);\n\
    \    std::vector<I> parent(n+1);\n    for (I i=0;i<n;++i) {\n        if (words[i]>width)\
    \ return std::nullopt;\n        x[i+1]=x[i]+words[i]+gap;\n    }\n    const U\
    \ capacity=U(width)+gap;\n    const I none=n+1;\n    std::vector<I> tree(4*(n+1),none);\n\
    \    const auto value=[&](I i,I j) {\n        const U unused=x[i]+capacity-x[j];\
    \ // only called over the feasible interval of line i\n        return std::pair{dp[i]+unused*unused,i};\n\
    \    };\n    const auto better=[&](I a,I b,I j) { return a!=none && (b==none ||\
    \ value(a,j)<value(b,j)); };\n\n    // Inside a covered segment, all candidates\
    \ have the same x^2 term.\n    const auto add_line=[&](auto&& self,I v,I l,I r,I\
    \ src)->void {\n        if (tree[v]==none) {tree[v]=src;return;}\n        const\
    \ I m=(l+r)/2;\n        const bool left=better(src,tree[v],l),mid=better(src,tree[v],m);\n\
    \        if (mid) std::swap(src,tree[v]);\n        if (r-l<=1) return;\n     \
    \   if (left!=mid) self(self,2*v,l,m,src);\n        else self(self,2*v+1,m,r,src);\n\
    \    };\n    const auto add_range=[&](auto&& self,I v,I l,I r,I a,I b,I src)->void\
    \ {\n        if (b<=l || r<=a) return;\n        if (a<=l && r<=b) {add_line(add_line,v,l,r,src);return;}\n\
    \        const I m=(l+r)/2;\n        self(self,2*v,l,m,a,b,src);\n        self(self,2*v+1,m,r,a,b,src);\n\
    \    };\n    const auto insert=[&](I i) {\n        const I end=static_cast<I>(std::upper_bound(x.begin(),x.end(),x[i]+capacity)-x.begin());\n\
    \        add_range(add_range,1,0,n+1,i+1,end,i);\n    };\n    insert(0);\n   \
    \ for (I j=1;j<=n;++j) {\n        I v=1,l=0,r=n+1,best=none;\n        while (true)\
    \ {\n            if (better(tree[v],best,j)) best=tree[v];\n            if (r-l==1)\
    \ break;\n            const I m=(l+r)/2;\n            if (j<m) {v*=2;r=m;}\n \
    \           else {v=2*v+1;l=m;}\n        }\n        const auto [z,i]=value(best,j);\n\
    \        dp[j]=z;\n        parent[j]=i;\n        if (j<n) insert(j);\n    }\n\n\
    \    if (last_line_free) {\n        auto best=std::pair{dp[n-1],n-1};\n      \
    \  for (I i=0;i<n;++i)\n            if (x[i]+capacity>=x[n]) best=std::min(best,std::pair{dp[i],i});\n\
    \        dp[n]=best.first;\n        parent[n]=best.second;\n    }\n    QuadraticWordWrap\
    \ out{dp[n],{n}};\n    for (I j=n;j;j=parent[j]) out.boundaries.push_back(parent[j]);\n\
    \    std::reverse(out.boundaries.begin(),out.boundaries.end());\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/QuadraticWordWrap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/QuadraticWordWrap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct QuadraticWordWrap {\n    std::uint64_t cost;\n\
    \    std::vector<std::size_t> boundaries;\n};\n\n// Word widths, fixed inter-word\
    \ gap, and line capacity are measured in the same units.\ninline std::optional<QuadraticWordWrap>\n\
    quadratic_word_wrap(std::span<const std::uint32_t> words,std::uint32_t width,\n\
    \                    std::uint32_t gap=1,bool last_line_free=true) {\n    using\
    \ I=std::size_t;\n    using U=std::uint64_t;\n    constexpr I limit=2000000;\n\
    \    if (width>limit || gap>limit) throw std::invalid_argument(\"quadratic wrap\
    \ width or gap exceeds 2000000\");\n    const I n=words.size();\n    if (n>limit)\
    \ throw std::length_error(\"quadratic wrap needs at most 2000000 words\");\n \
    \   if (!n) return QuadraticWordWrap{0,{0}};\n    std::vector<U> x(n+1),dp(n+1);\n\
    \    std::vector<I> parent(n+1);\n    for (I i=0;i<n;++i) {\n        if (words[i]>width)\
    \ return std::nullopt;\n        x[i+1]=x[i]+words[i]+gap;\n    }\n    const U\
    \ capacity=U(width)+gap;\n    const I none=n+1;\n    std::vector<I> tree(4*(n+1),none);\n\
    \    const auto value=[&](I i,I j) {\n        const U unused=x[i]+capacity-x[j];\
    \ // only called over the feasible interval of line i\n        return std::pair{dp[i]+unused*unused,i};\n\
    \    };\n    const auto better=[&](I a,I b,I j) { return a!=none && (b==none ||\
    \ value(a,j)<value(b,j)); };\n\n    // Inside a covered segment, all candidates\
    \ have the same x^2 term.\n    const auto add_line=[&](auto&& self,I v,I l,I r,I\
    \ src)->void {\n        if (tree[v]==none) {tree[v]=src;return;}\n        const\
    \ I m=(l+r)/2;\n        const bool left=better(src,tree[v],l),mid=better(src,tree[v],m);\n\
    \        if (mid) std::swap(src,tree[v]);\n        if (r-l<=1) return;\n     \
    \   if (left!=mid) self(self,2*v,l,m,src);\n        else self(self,2*v+1,m,r,src);\n\
    \    };\n    const auto add_range=[&](auto&& self,I v,I l,I r,I a,I b,I src)->void\
    \ {\n        if (b<=l || r<=a) return;\n        if (a<=l && r<=b) {add_line(add_line,v,l,r,src);return;}\n\
    \        const I m=(l+r)/2;\n        self(self,2*v,l,m,a,b,src);\n        self(self,2*v+1,m,r,a,b,src);\n\
    \    };\n    const auto insert=[&](I i) {\n        const I end=static_cast<I>(std::upper_bound(x.begin(),x.end(),x[i]+capacity)-x.begin());\n\
    \        add_range(add_range,1,0,n+1,i+1,end,i);\n    };\n    insert(0);\n   \
    \ for (I j=1;j<=n;++j) {\n        I v=1,l=0,r=n+1,best=none;\n        while (true)\
    \ {\n            if (better(tree[v],best,j)) best=tree[v];\n            if (r-l==1)\
    \ break;\n            const I m=(l+r)/2;\n            if (j<m) {v*=2;r=m;}\n \
    \           else {v=2*v+1;l=m;}\n        }\n        const auto [z,i]=value(best,j);\n\
    \        dp[j]=z;\n        parent[j]=i;\n        if (j<n) insert(j);\n    }\n\n\
    \    if (last_line_free) {\n        auto best=std::pair{dp[n-1],n-1};\n      \
    \  for (I i=0;i<n;++i)\n            if (x[i]+capacity>=x[n]) best=std::min(best,std::pair{dp[i],i});\n\
    \        dp[n]=best.first;\n        parent[n]=best.second;\n    }\n    QuadraticWordWrap\
    \ out{dp[n],{n}};\n    for (I j=n;j;j=parent[j]) out.boundaries.push_back(parent[j]);\n\
    \    std::reverse(out.boundaries.begin(),out.boundaries.end());\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/QuadraticWordWrap.hpp
  requiredBy:
  - tests/daily_quadratic_word_wrap.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/QuadraticWordWrap.hpp
layout: document
title: "\u884C\u306E\u4F59\u308A\u5E45\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u306B\
  \u3059\u308B\u6539\u884C"
---

## 問題

語の幅の列、語間の空き幅、行の最大幅に対して、語を分割せず順番に行へ並べる。
各行の余り幅の二乗和が最小になる改行位置を求める。最後の行だけ費用から除くこともできる。

## API

- `eez::daily::quadratic_word_wrap(words,width,gap=1,last_line_free=true)`：`uint32_t` の語幅列、行幅、語間幅を渡す。余り幅は行幅から語幅の和と語間幅の和を引いた値。
- `cost` は最小費用、`boundaries` は0始まりの境界列（0と語数を含む）。隣り合う境界から行の半開区間を得る。
- 行幅に収まらない語があれば `nullopt`。空入力は費用0、境界は0のみ。幅0の語も許す。
- 行幅・語間幅の上限は $2\times10^6$、語数の上限は $2\times10^6$。前者の超過は `invalid_argument`、後者は `length_error`。

~~~cpp
#include "daily/string/QuadraticWordWrap.hpp"
#include <cassert>
int main() {
    const std::uint32_t w[]{3,2,3};
    const auto r=eez::daily::quadratic_word_wrap(w,6);
    assert(r && r->cost==0 && r->boundaries[1]==2);
}
~~~

## 計算量

行末候補の位置に対して、同じ二次項を持つ費用関数を、幅に収まる区間だけ Li Chao 木へ登録する。
各行末で最小費用を選び、前の境界を記録する。

語数 $N$ に対して時間 $O(N\log^2 N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。
