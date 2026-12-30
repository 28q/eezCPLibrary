---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/band_transfer.cpp
    title: tests/band_transfer.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
    title: verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BandTransfer.hpp
  bundledCode: "#line 2 \"fast/dp/BandTransfer.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::band {\n\ntemplate<class F>\nstruct Touch { int x,y; F\
    \ scale,bias; };\n\ntemplate<class F>\nstruct Result { std::vector<F> right,top,values;\
    \ };\n\nnamespace detail {\n\ntemplate<class F, class Conv>\nclass Sweep {\n \
    \   using Vec = std::vector<F>;\n    const std::vector<int>& lo_;\n    const std::vector<int>&\
    \ hi_;\n    const std::vector<Touch<F>>& touch_;\n    Conv& conv_;\n    Result<F>\
    \ out_;\n    std::vector<int> ids_;\n    Vec fact_, inv_;\n\n    bool precedes(int\
    \ i,int j) const {\n        const auto& a = touch_[i];\n        const auto& b\
    \ = touch_[j];\n        return a.x != b.x ? a.x < b.x : a.y < b.y;\n    }\n  \
    \  Vec mul(const Vec& a, const Vec& b) {\n        Vec c = conv_(a,b);\n      \
    \  if (c.size() != a.size()+b.size()-1)\n            throw std::invalid_argument(\"\
    band convolution length\");\n        return c;\n    }\n\n    // Input at offset\
    \ i along one side reaches offset j on the opposite\n    // side via C(d-1+j-i,d-1)\
    \ walks, and offset j on the adjacent output\n    // side via C(j+k-1-i,j), where\
    \ k is the input side length.\n    void side(const Vec& a, Vec& opposite, Vec&\
    \ adjacent) {\n        const int k = int(a.size()), d = int(adjacent.size());\n\
    \        if (std::all_of(a.begin(),a.end(),[](const F& x){ return x == F(0); }))\
    \ return;\n        Vec kernel;\n        kernel.reserve(k+d-1);\n        for (int\
    \ i=0; i<k; ++i) kernel.push_back(fact_[d-1+i]*inv_[d-1]*inv_[i]);\n        auto\
    \ c = mul(a,kernel);\n        for (int j=0; j<k; ++j) opposite[j] = opposite[j]+c[j];\n\
    \        Vec scaled;\n        scaled.reserve(k);\n        for (int i=0; i<k; ++i)\
    \ scaled.push_back(a[i]*inv_[k-1-i]);\n        kernel.assign(fact_.begin(),fact_.begin()+k+d-1);\n\
    \        c = mul(scaled,kernel);\n        for (int j=0; j<d; ++j) adjacent[j]\
    \ = adjacent[j]+c[k-1+j]*inv_[j];\n    }\n\n    void plain(int l,int r,int b,int\
    \ t,int a,int z) {\n        std::sort(ids_.begin()+a,ids_.begin()+z,[&](int i,int\
    \ j){ return precedes(i,j); });\n        for (int x=l; x<r; ++x) {\n         \
    \   F s = out_.top[x];\n            for (int y=b; y<t; ++y) {\n              \
    \  bool active = lo_[x] <= y && y < hi_[x];\n                s = active ? s+out_.right[y]\
    \ : F(0);\n                if (a<z) {\n                    int id = ids_[a];\n\
    \                    const auto& p = touch_[id];\n                    if (p.x\
    \ == x && p.y == y) {\n                        if (active) s = p.scale*s+p.bias;\n\
    \                        out_.values[id] = s;\n                        ++a;\n\
    \                    }\n                }\n                out_.right[y] = s;\n\
    \            }\n            out_.top[x] = s;\n        }\n    }\n\n    // The two\
    \ boundary slices are overwritten in place. Process the\n    // southwest corner\
    \ first and the northeast corner last.\n    void visit(int l,int r,int b,int t,int\
    \ a,int z) {\n        auto left = out_.right.begin()+b, bottom = out_.top.begin()+l;\n\
    \        int w = r-l, h = t-b;\n        if (hi_[r-1] <= b || lo_[l] >= t) {\n\
    \            std::fill(left,left+h,F(0));\n            std::fill(bottom,bottom+w,F(0));\n\
    \            return;\n        }\n        if (std::min(w,h) <= 80) {\n        \
    \    plain(l,r,b,t,a,z);\n            return;\n        }\n        if (a == z &&\
    \ lo_[r-1] <= b && hi_[l] >= t) {\n            Vec right(h,F(0)), top(w,F(0));\n\
    \            side(Vec(left,left+h),right,top);\n            side(Vec(bottom,bottom+w),top,right);\n\
    \            std::copy(right.begin(),right.end(),left);\n            std::copy(top.begin(),top.end(),bottom);\n\
    \            return;\n        }\n        int x = l+w/2, y = b+h/2;\n        auto\
    \ split = [&](int i,int j,auto pred) {\n            return int(std::partition(ids_.begin()+i,ids_.begin()+j,pred)-ids_.begin());\n\
    \        };\n        auto below = [&](int i){ return touch_[i].y < y; };\n   \
    \     int c = split(a,z,[&](int i){ return touch_[i].x < x; });\n        int u\
    \ = split(a,c,below), v = split(c,z,below);\n        visit(l,x,b,y,a,u);\n   \
    \     visit(x,r,b,y,c,v);\n        visit(l,x,y,t,u,c);\n        visit(x,r,y,t,v,z);\n\
    \    }\n\npublic:\n    Sweep(const std::vector<int>& lo,const std::vector<int>&\
    \ hi,\n          const std::vector<Touch<F>>& touch,Conv& conv)\n        : lo_(lo),\
    \ hi_(hi), touch_(touch), conv_(conv) {}\n\n    Result<F> run(Vec left,Vec bottom)\
    \ {\n        static_assert(!std::is_same_v<F,bool>, \"use an exact field type\"\
    );\n        if (left.empty() || bottom.empty() || lo_.size()!=bottom.size() ||\
    \ hi_.size()!=bottom.size())\n            throw std::invalid_argument(\"band shape\"\
    );\n        if (left.size()>INT_MAX/4 || bottom.size()>INT_MAX/4 || touch_.size()>INT_MAX/4)\n\
    \            throw std::length_error(\"band size\");\n        int w = int(bottom.size()),\
    \ h = int(left.size());\n        for (int i=0; i<w; ++i)\n            if (lo_[i]<0\
    \ || lo_[i]>hi_[i] || hi_[i]>h ||\n                (i && (lo_[i]<lo_[i-1] || hi_[i]<hi_[i-1])))\n\
    \                throw std::invalid_argument(\"band boundaries\");\n        for\
    \ (const auto& p : touch_)\n            if (p.x<0 || p.x>=w || p.y<0 || p.y>=h)\n\
    \                throw std::out_of_range(\"band touch\");\n        ids_.resize(touch_.size());\n\
    \        std::iota(ids_.begin(),ids_.end(),0);\n        std::sort(ids_.begin(),ids_.end(),[&](int\
    \ i,int j){ return precedes(i,j); });\n        for (int j=1; j<int(ids_.size());\
    \ ++j)\n            if (!precedes(ids_[j-1],ids_[j])) throw std::invalid_argument(\"\
    band duplicate\");\n\n        int n = w+h-2;\n        fact_.reserve(n+1);\n  \
    \      fact_.push_back(F(1));\n        for (int i=1; i<=n; ++i) fact_.push_back(fact_.back()*F(i));\n\
    \        if (fact_[n] == F(0)) throw std::domain_error(\"band factorial\");\n\
    \        inv_.assign(n+1,F(0));\n        inv_[n] = fact_[n].inv();\n        for\
    \ (int i=n; i>0; --i) inv_[i-1] = inv_[i]*F(i);\n        out_ = {std::move(left),std::move(bottom),Vec(ids_.size(),F(0))};\n\
    \        visit(0,w,0,h,0,int(ids_.size()));\n        return std::move(out_);\n\
    \    }\n};\n\n} // namespace detail\n\n// x grows right, y grows up. An active\
    \ cell sums the incoming values;\n// an optional point rule then replaces that\
    \ sum s by scale*s + bias.\ntemplate<class F,class Conv>\nResult<F> transfer(const\
    \ std::vector<int>& lower, const std::vector<int>& upper,\n                  \
    \ std::vector<F> left, std::vector<F> bottom,\n                   const std::vector<Touch<F>>&\
    \ touches, Conv convolution) {\n    return detail::Sweep<F,Conv>(lower,upper,touches,convolution)\n\
    \        .run(std::move(left),std::move(bottom));\n}\n\n// Count weakly increasing\
    \ sequences with lower[i] <= x[i] < upper[i].\ntemplate<class F,class Conv>\n\
    F count(int m, std::vector<int> lower, std::vector<int> upper, Conv convolution)\
    \ {\n    if (m<=0 || lower.size()!=upper.size()) throw std::invalid_argument(\"\
    band count\");\n    if (m>INT_MAX/4 || lower.size()>=INT_MAX/4) throw std::length_error(\"\
    band size\");\n    int n = int(lower.size());\n    if (!n) return F(1);\n    for\
    \ (int i=0; i<n; ++i)\n        if (lower[i]<0 || lower[i]>upper[i] || upper[i]>m)\n\
    \            throw std::invalid_argument(\"band bounds\");\n    for (int i=1;\
    \ i<n; ++i) lower[i] = std::max(lower[i],lower[i-1]);\n    for (int i=n-1; i>0;\
    \ --i) upper[i-1] = std::min(upper[i-1],upper[i]);\n    for (int i=0; i<n; ++i)\
    \ if (lower[i]>=upper[i]) return F(0);\n    // The chosen value x[i] is the height\
    \ where a path crosses from\n    // column i to i+1. The overlap of these columns\
    \ is [lo[i],hi[i]).\n    lower.insert(lower.begin(),0);\n    upper.push_back(m);\n\
    \    std::vector<F> left(m,F(0));\n    left[0] = F(1);\n    return transfer(lower,upper,std::move(left),std::vector<F>(n+1,F(0)),\n\
    \                    {},std::move(convolution)).right.back();\n}\n\n} // namespace\
    \ eez::fast::band\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BandTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::band {\n\ntemplate<class F>\nstruct Touch { int x,y; F\
    \ scale,bias; };\n\ntemplate<class F>\nstruct Result { std::vector<F> right,top,values;\
    \ };\n\nnamespace detail {\n\ntemplate<class F, class Conv>\nclass Sweep {\n \
    \   using Vec = std::vector<F>;\n    const std::vector<int>& lo_;\n    const std::vector<int>&\
    \ hi_;\n    const std::vector<Touch<F>>& touch_;\n    Conv& conv_;\n    Result<F>\
    \ out_;\n    std::vector<int> ids_;\n    Vec fact_, inv_;\n\n    bool precedes(int\
    \ i,int j) const {\n        const auto& a = touch_[i];\n        const auto& b\
    \ = touch_[j];\n        return a.x != b.x ? a.x < b.x : a.y < b.y;\n    }\n  \
    \  Vec mul(const Vec& a, const Vec& b) {\n        Vec c = conv_(a,b);\n      \
    \  if (c.size() != a.size()+b.size()-1)\n            throw std::invalid_argument(\"\
    band convolution length\");\n        return c;\n    }\n\n    // Input at offset\
    \ i along one side reaches offset j on the opposite\n    // side via C(d-1+j-i,d-1)\
    \ walks, and offset j on the adjacent output\n    // side via C(j+k-1-i,j), where\
    \ k is the input side length.\n    void side(const Vec& a, Vec& opposite, Vec&\
    \ adjacent) {\n        const int k = int(a.size()), d = int(adjacent.size());\n\
    \        if (std::all_of(a.begin(),a.end(),[](const F& x){ return x == F(0); }))\
    \ return;\n        Vec kernel;\n        kernel.reserve(k+d-1);\n        for (int\
    \ i=0; i<k; ++i) kernel.push_back(fact_[d-1+i]*inv_[d-1]*inv_[i]);\n        auto\
    \ c = mul(a,kernel);\n        for (int j=0; j<k; ++j) opposite[j] = opposite[j]+c[j];\n\
    \        Vec scaled;\n        scaled.reserve(k);\n        for (int i=0; i<k; ++i)\
    \ scaled.push_back(a[i]*inv_[k-1-i]);\n        kernel.assign(fact_.begin(),fact_.begin()+k+d-1);\n\
    \        c = mul(scaled,kernel);\n        for (int j=0; j<d; ++j) adjacent[j]\
    \ = adjacent[j]+c[k-1+j]*inv_[j];\n    }\n\n    void plain(int l,int r,int b,int\
    \ t,int a,int z) {\n        std::sort(ids_.begin()+a,ids_.begin()+z,[&](int i,int\
    \ j){ return precedes(i,j); });\n        for (int x=l; x<r; ++x) {\n         \
    \   F s = out_.top[x];\n            for (int y=b; y<t; ++y) {\n              \
    \  bool active = lo_[x] <= y && y < hi_[x];\n                s = active ? s+out_.right[y]\
    \ : F(0);\n                if (a<z) {\n                    int id = ids_[a];\n\
    \                    const auto& p = touch_[id];\n                    if (p.x\
    \ == x && p.y == y) {\n                        if (active) s = p.scale*s+p.bias;\n\
    \                        out_.values[id] = s;\n                        ++a;\n\
    \                    }\n                }\n                out_.right[y] = s;\n\
    \            }\n            out_.top[x] = s;\n        }\n    }\n\n    // The two\
    \ boundary slices are overwritten in place. Process the\n    // southwest corner\
    \ first and the northeast corner last.\n    void visit(int l,int r,int b,int t,int\
    \ a,int z) {\n        auto left = out_.right.begin()+b, bottom = out_.top.begin()+l;\n\
    \        int w = r-l, h = t-b;\n        if (hi_[r-1] <= b || lo_[l] >= t) {\n\
    \            std::fill(left,left+h,F(0));\n            std::fill(bottom,bottom+w,F(0));\n\
    \            return;\n        }\n        if (std::min(w,h) <= 80) {\n        \
    \    plain(l,r,b,t,a,z);\n            return;\n        }\n        if (a == z &&\
    \ lo_[r-1] <= b && hi_[l] >= t) {\n            Vec right(h,F(0)), top(w,F(0));\n\
    \            side(Vec(left,left+h),right,top);\n            side(Vec(bottom,bottom+w),top,right);\n\
    \            std::copy(right.begin(),right.end(),left);\n            std::copy(top.begin(),top.end(),bottom);\n\
    \            return;\n        }\n        int x = l+w/2, y = b+h/2;\n        auto\
    \ split = [&](int i,int j,auto pred) {\n            return int(std::partition(ids_.begin()+i,ids_.begin()+j,pred)-ids_.begin());\n\
    \        };\n        auto below = [&](int i){ return touch_[i].y < y; };\n   \
    \     int c = split(a,z,[&](int i){ return touch_[i].x < x; });\n        int u\
    \ = split(a,c,below), v = split(c,z,below);\n        visit(l,x,b,y,a,u);\n   \
    \     visit(x,r,b,y,c,v);\n        visit(l,x,y,t,u,c);\n        visit(x,r,y,t,v,z);\n\
    \    }\n\npublic:\n    Sweep(const std::vector<int>& lo,const std::vector<int>&\
    \ hi,\n          const std::vector<Touch<F>>& touch,Conv& conv)\n        : lo_(lo),\
    \ hi_(hi), touch_(touch), conv_(conv) {}\n\n    Result<F> run(Vec left,Vec bottom)\
    \ {\n        static_assert(!std::is_same_v<F,bool>, \"use an exact field type\"\
    );\n        if (left.empty() || bottom.empty() || lo_.size()!=bottom.size() ||\
    \ hi_.size()!=bottom.size())\n            throw std::invalid_argument(\"band shape\"\
    );\n        if (left.size()>INT_MAX/4 || bottom.size()>INT_MAX/4 || touch_.size()>INT_MAX/4)\n\
    \            throw std::length_error(\"band size\");\n        int w = int(bottom.size()),\
    \ h = int(left.size());\n        for (int i=0; i<w; ++i)\n            if (lo_[i]<0\
    \ || lo_[i]>hi_[i] || hi_[i]>h ||\n                (i && (lo_[i]<lo_[i-1] || hi_[i]<hi_[i-1])))\n\
    \                throw std::invalid_argument(\"band boundaries\");\n        for\
    \ (const auto& p : touch_)\n            if (p.x<0 || p.x>=w || p.y<0 || p.y>=h)\n\
    \                throw std::out_of_range(\"band touch\");\n        ids_.resize(touch_.size());\n\
    \        std::iota(ids_.begin(),ids_.end(),0);\n        std::sort(ids_.begin(),ids_.end(),[&](int\
    \ i,int j){ return precedes(i,j); });\n        for (int j=1; j<int(ids_.size());\
    \ ++j)\n            if (!precedes(ids_[j-1],ids_[j])) throw std::invalid_argument(\"\
    band duplicate\");\n\n        int n = w+h-2;\n        fact_.reserve(n+1);\n  \
    \      fact_.push_back(F(1));\n        for (int i=1; i<=n; ++i) fact_.push_back(fact_.back()*F(i));\n\
    \        if (fact_[n] == F(0)) throw std::domain_error(\"band factorial\");\n\
    \        inv_.assign(n+1,F(0));\n        inv_[n] = fact_[n].inv();\n        for\
    \ (int i=n; i>0; --i) inv_[i-1] = inv_[i]*F(i);\n        out_ = {std::move(left),std::move(bottom),Vec(ids_.size(),F(0))};\n\
    \        visit(0,w,0,h,0,int(ids_.size()));\n        return std::move(out_);\n\
    \    }\n};\n\n} // namespace detail\n\n// x grows right, y grows up. An active\
    \ cell sums the incoming values;\n// an optional point rule then replaces that\
    \ sum s by scale*s + bias.\ntemplate<class F,class Conv>\nResult<F> transfer(const\
    \ std::vector<int>& lower, const std::vector<int>& upper,\n                  \
    \ std::vector<F> left, std::vector<F> bottom,\n                   const std::vector<Touch<F>>&\
    \ touches, Conv convolution) {\n    return detail::Sweep<F,Conv>(lower,upper,touches,convolution)\n\
    \        .run(std::move(left),std::move(bottom));\n}\n\n// Count weakly increasing\
    \ sequences with lower[i] <= x[i] < upper[i].\ntemplate<class F,class Conv>\n\
    F count(int m, std::vector<int> lower, std::vector<int> upper, Conv convolution)\
    \ {\n    if (m<=0 || lower.size()!=upper.size()) throw std::invalid_argument(\"\
    band count\");\n    if (m>INT_MAX/4 || lower.size()>=INT_MAX/4) throw std::length_error(\"\
    band size\");\n    int n = int(lower.size());\n    if (!n) return F(1);\n    for\
    \ (int i=0; i<n; ++i)\n        if (lower[i]<0 || lower[i]>upper[i] || upper[i]>m)\n\
    \            throw std::invalid_argument(\"band bounds\");\n    for (int i=1;\
    \ i<n; ++i) lower[i] = std::max(lower[i],lower[i-1]);\n    for (int i=n-1; i>0;\
    \ --i) upper[i-1] = std::min(upper[i-1],upper[i]);\n    for (int i=0; i<n; ++i)\
    \ if (lower[i]>=upper[i]) return F(0);\n    // The chosen value x[i] is the height\
    \ where a path crosses from\n    // column i to i+1. The overlap of these columns\
    \ is [lo[i],hi[i]).\n    lower.insert(lower.begin(),0);\n    upper.push_back(m);\n\
    \    std::vector<F> left(m,F(0));\n    left[0] = F(1);\n    return transfer(lower,upper,std::move(left),std::vector<F>(n+1,F(0)),\n\
    \                    {},std::move(convolution)).right.back();\n}\n\n} // namespace\
    \ eez::fast::band\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/BandTransfer.hpp
  requiredBy:
  - tests/band_transfer.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
documentation_of: fast/dp/BandTransfer.hpp
layout: document
title: "\u5358\u8ABF\u5883\u754C\u306B\u631F\u307E\u308C\u305F\u683C\u5B50\u7D4C\u8DEF\
  \u6570\u30FB\u70B9\u4F5C\u7528\u4ED8\u304D DP"
---

格子で右・上へ移る経路を、二つの単調な境界の間で集約する。長方形の左辺・下辺へ任意の値を入れ、右辺・上辺の全出力を求める。少数のマスでは通過前に値を置換し、その場で観測できる。単なる一点の経路数や特定の障害物問題に限定しない。

## API

名前空間は `eez::fast::band`。

- `transfer(lower,upper,left,bottom,touches,convolution)`: 横幅 $$W=\texttt{bottom.size()}$$、高さ $$H=\texttt{left.size()}$$ を正とする。マス $$(x,y)$$ は $$0\le x<W,\;0\le y<H$$。有効範囲は各列 $$\texttt{lower[x]}\le y<\texttt{upper[x]}$$。両境界とも非減少、$$0\le\texttt{lower[x]}\le\texttt{upper[x]}\le H$$（空の列可）。
- 有効なマスの値は左と下から入る値の和。左端では `left[y]`、下端では `bottom[x]` が対応する入力。無効マスは 0 として扱い、右・上へも 0 を渡す。
- `Touch<F>{x,y,scale,bias}`: そのマスが有効なら、流入和 $$s$$ を $$\mathrm{scale}\,s+\mathrm{bias}$$ に置き換える。結果を `Result::values` に指定順で返し、無効マスの観測は 0。観測だけなら `scale=1,bias=0`。同一座標を複数回指定できない。出力の `right[y]` と `top[x]` はそれぞれ右端と上端の値。
- `count<F>(m,lower,upper,convolution)`: 値が $$[0,m)$$ の弱増加列 $$a_i$$ で、各 $$\texttt{lower[i]}\le a_i<\texttt{upper[i]}$$ を満たす個数。境界が単調でなくても可。下限を接頭辞最大、上限を接尾辞最小で締めてから処理する。空配列の列は 1 通り。
- 型 $$F$$ は厳密な可換体（`bool` 不可）。`F(0)`、整数からの構築、等値、加算、乗算、非零元の `.inv()` を用いる。$$(W+H-2)!$$ が可逆でなければ `std::domain_error`（たとえば素数法では法が $$W+H-2$$ より大きいこと）。
- `convolution(a,b)` は同じ体の線形畳み込みを長さ $$\lvert a\rvert+\lvert b\rvert-1$$ で返す。ゼロ末尾を勝手に切らない。ヘッダーは NTT や特定の法に依存しない。サイズ上限は各 $$W,H,k$$ が `INT_MAX/4`、ただし畳み込み側の上限も適用される。形・単調性・重複・畳み込み出力長が不正なら `std::invalid_argument`、観測座標の範囲外は `std::out_of_range`、サイズ上限超過は `std::length_error`。

```cpp
#include "fast/dp/BandTransfer.hpp"
#include <cassert>
struct F {
    int v;
    explicit F(int a):v(a%101){}
    F operator+(F b)const{return F(v+b.v);}
    F operator*(F b)const{return F(v*b.v);}
    bool operator==(const F&)const=default;
    F inv()const{
        for(int i=1;i<101;++i)if((v*i)%101==1)return F(i);
        throw std::domain_error("zero inverse");
    }
};
int main(){
    auto convolution=[](const std::vector<F>& a,const std::vector<F>& b){
        std::vector<F> c(a.size()+b.size()-1,F(0));
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    std::vector<eez::fast::band::Touch<F>> touch = { {1,0,F(2),F(1)} };
    auto r=eez::fast::band::transfer({0,0},{2,2},{F(1),F(0)},
                                    {F(0),F(0)},touch,convolution);
    assert(r.right[1]==F(4) && r.values[0]==F(3));
}
```

## 仕組みと計算量

長方形を分割し、左下から右上の依存順に、境界値の配列を上書きする。点変更がなく全マス有効な小長方形は、左・下からの寄与を重ね合わせて処理する。例えば入力辺の長さを $$k$$、隣の出力辺の長さを $$d$$ とすると、入口 $$i$$ から向かいの出力 $$j$$ までの経路数は $$\binom{d-1+j-i}{d-1}$$（$$j<i$$ なら 0）。入口 $$i$$ から隣の出力 $$j$$ までは $$\binom{j+k-1-i}{j}$$。前者は差 $$j-i$$ の畳み込み、後者は分母の階乗をそれぞれの辺に分離した畳み込みになる。全マス無効と判定できる領域は出力を 0 にし、短辺が定数以下の部分は直接 DP。点変更がある領域は分割する。列の上下限が同方向に進むので、各境界は単調階段になる。

$$N=W+H$$、点 $$k$$ 個、長さ $$L$$ の畳み込みを $$O(L\log L)$$ と仮定。深さ $$d$$ で二つの単調階段が交差する分割枠は $$O(2^d)$$ 個、各周長は $$O(N/2^d)$$ なので、点変更なしに訪れる各深さの周長合計は $$O(N)$$。点変更で余分に開く親は高々 $$\min(4^d,k)$$ 個で、周長の追加は各深さで $$O(N\sqrt{k})$$ 以下。従って点なしは $$O(N\log^2 N)$$、ありでは安全な上界として $$O(N\sqrt{k}\log^2 N+k\log(k+N))$$（点分割・整列込み）。メモリは $$O(N+k)$$ と、渡した畳み込みの作業領域。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行の中央値。12,000×12,000 の全領域＋15 点で本実装 0.226 秒、直接 DP 0.268 秒。広い斜め帯＋30 点では 0.224 秒 対 0.307 秒。4,000×4,000 の広い帯＋30 点では逆に 34.4 ms 対 24.3 ms。対角線周囲の幅 9 に絞った 131,072×131,072 ＋256 点では 27.8 ms 対、帯の中だけ走査する専用 DP 3.05 ms で、細い帯には専用法が有利。以上の比較では全出力を照合した。

131,072×131,072 の点なし全領域は 0.144 秒、対角線で切った半領域は 0.952 秒。各境界の 257 位置で二項係数・投票数の式と照合。全領域に加算点を散らして 256 個置くと 8.54 秒（全観測と境界サンプルを独立な二項係数の重ね合わせで照合）。点が少なくても分割の仕方によっては大きな定数倍がかかる。

[Library Checker: Number of Increasing Sequences Between Two Sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) の公式 17 ケースをローカルで照合。`count` の専用アダプターであり、任意境界入力・点作用・観測は独立テストで確認する。
