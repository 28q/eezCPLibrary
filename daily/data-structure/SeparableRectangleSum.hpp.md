---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredRectangleAddSum.hpp
    title: "\u767B\u9332\u6E08\u307F\u9577\u65B9\u5F62\u306E\u52A0\u7B97\u3068\u683C\
      \u5B50\u70B9\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u7DCF\u548C"
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  - icon: ':warning:'
    path: tests/separable_rectangle_sum.cpp
    title: tests/separable_rectangle_sum.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SeparableRectangleSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/SeparableRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Coord>\nstruct HalfOpenRectangle { Coord left,bottom,right,top; };\ntemplate<class\
    \ Coord,class T>\nstruct WeightedRectangle { HalfOpenRectangle<Coord> box; T weight;\
    \ };\n\n// Sum over the intersection of every update and each query, measured\
    \ by\n// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative ring.\ntemplate<class\
    \ Coord,class T,class F,class G>\nstd::vector<T> separable_rectangle_sum(\n  \
    \  std::span<const WeightedRectangle<Coord,T>> updates,\n    std::span<const HalfOpenRectangle<Coord>>\
    \ queries,\n    F x_prefix,G y_prefix,T zero=T{}) {\n    enum Kind { query_left,query_right,add_left,add_right\
    \ };\n    struct Event { Coord x; std::size_t index; Kind kind; };\n    using\
    \ Moments=std::array<T,4>;\n    std::vector<Event> events;\n    std::vector<Coord>\
    \ ys;\n    auto nonempty=[](const HalfOpenRectangle<Coord>& b) {\n        if(b.right<b.left\
    \ || b.top<b.bottom)\n            throw std::invalid_argument(\"inverted rectangle\"\
    );\n        return b.left<b.right && b.bottom<b.top;\n    };\n    for(std::size_t\
    \ i=0;i<updates.size();++i) {\n        const auto& b=updates[i].box;\n       \
    \ if(!nonempty(b)) continue;\n        events.push_back({b.left,i,add_left});\n\
    \        events.push_back({b.right,i,add_right});\n        ys.push_back(b.bottom);\
    \ ys.push_back(b.top);\n    }\n    for(std::size_t i=0;i<queries.size();++i) {\n\
    \        const auto& b=queries[i];\n        if(!nonempty(b)) continue;\n     \
    \   events.push_back({b.left,i,query_left});\n        events.push_back({b.right,i,query_right});\n\
    \    }\n    std::sort(events.begin(),events.end(),[](const Event& a,const Event&\
    \ b) {\n        if(a.x<b.x) return true;\n        if(b.x<a.x) return false;\n\
    \        return a.kind<b.kind; // query uses only updates at strictly smaller\
    \ x\n    });\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end(),[](const\
    \ Coord& a,const Coord& b) {\n        return !(a<b) && !(b<a);\n    }),ys.end());\n\
    \    Moments empty{zero,zero,zero,zero};\n    std::vector<Moments> bit(ys.size()+1,empty);\n\
    \    std::vector<T> answer(queries.size(),zero);\n    auto rank=[&](const Coord&\
    \ y) {\n        return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \    };\n    auto add=[&](const Coord& y,const T& x,const T& w) {\n        const\
    \ T z=y_prefix(y), wx=w*x, wz=w*z;\n        const Moments m{w,wx,wz,wx*z};\n \
    \       for(auto i=rank(y)+1;i<bit.size();i+=i&-i)\n            for(int j=0;j<4;++j)\
    \ bit[i][j]=bit[i][j]+m[j];\n    };\n    auto corner=[&](const Coord& y,const\
    \ T& x) {\n        auto m=empty;\n        for(auto i=rank(y);i;i-=i&-i)\n    \
    \        for(int j=0;j<4;++j) m[j]=m[j]+bit[i][j];\n        const T z=y_prefix(y);\n\
    \        return (x*m[0]-m[1])*z-x*m[2]+m[3];\n    };\n    for(const auto& e:events)\
    \ {\n        const T x=x_prefix(e.x);\n        if(e.kind==query_left || e.kind==query_right)\
    \ {\n            const auto& b=queries[e.index];\n            const T delta=corner(b.top,x)-corner(b.bottom,x);\n\
    \            auto& a=answer[e.index];\n            a=e.kind==query_left ? a-delta\
    \ : a+delta;\n        } else {\n            const auto& item=updates[e.index];\n\
    \            const T w=e.kind==add_left ? item.weight : zero-item.weight;\n  \
    \          add(item.box.bottom,x,w);\n            add(item.box.top,x,zero-w);\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SeparableRectangleSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Coord>\nstruct HalfOpenRectangle { Coord left,bottom,right,top; };\ntemplate<class\
    \ Coord,class T>\nstruct WeightedRectangle { HalfOpenRectangle<Coord> box; T weight;\
    \ };\n\n// Sum over the intersection of every update and each query, measured\
    \ by\n// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative ring.\ntemplate<class\
    \ Coord,class T,class F,class G>\nstd::vector<T> separable_rectangle_sum(\n  \
    \  std::span<const WeightedRectangle<Coord,T>> updates,\n    std::span<const HalfOpenRectangle<Coord>>\
    \ queries,\n    F x_prefix,G y_prefix,T zero=T{}) {\n    enum Kind { query_left,query_right,add_left,add_right\
    \ };\n    struct Event { Coord x; std::size_t index; Kind kind; };\n    using\
    \ Moments=std::array<T,4>;\n    std::vector<Event> events;\n    std::vector<Coord>\
    \ ys;\n    auto nonempty=[](const HalfOpenRectangle<Coord>& b) {\n        if(b.right<b.left\
    \ || b.top<b.bottom)\n            throw std::invalid_argument(\"inverted rectangle\"\
    );\n        return b.left<b.right && b.bottom<b.top;\n    };\n    for(std::size_t\
    \ i=0;i<updates.size();++i) {\n        const auto& b=updates[i].box;\n       \
    \ if(!nonempty(b)) continue;\n        events.push_back({b.left,i,add_left});\n\
    \        events.push_back({b.right,i,add_right});\n        ys.push_back(b.bottom);\
    \ ys.push_back(b.top);\n    }\n    for(std::size_t i=0;i<queries.size();++i) {\n\
    \        const auto& b=queries[i];\n        if(!nonempty(b)) continue;\n     \
    \   events.push_back({b.left,i,query_left});\n        events.push_back({b.right,i,query_right});\n\
    \    }\n    std::sort(events.begin(),events.end(),[](const Event& a,const Event&\
    \ b) {\n        if(a.x<b.x) return true;\n        if(b.x<a.x) return false;\n\
    \        return a.kind<b.kind; // query uses only updates at strictly smaller\
    \ x\n    });\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end(),[](const\
    \ Coord& a,const Coord& b) {\n        return !(a<b) && !(b<a);\n    }),ys.end());\n\
    \    Moments empty{zero,zero,zero,zero};\n    std::vector<Moments> bit(ys.size()+1,empty);\n\
    \    std::vector<T> answer(queries.size(),zero);\n    auto rank=[&](const Coord&\
    \ y) {\n        return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \    };\n    auto add=[&](const Coord& y,const T& x,const T& w) {\n        const\
    \ T z=y_prefix(y), wx=w*x, wz=w*z;\n        const Moments m{w,wx,wz,wx*z};\n \
    \       for(auto i=rank(y)+1;i<bit.size();i+=i&-i)\n            for(int j=0;j<4;++j)\
    \ bit[i][j]=bit[i][j]+m[j];\n    };\n    auto corner=[&](const Coord& y,const\
    \ T& x) {\n        auto m=empty;\n        for(auto i=rank(y);i;i-=i&-i)\n    \
    \        for(int j=0;j<4;++j) m[j]=m[j]+bit[i][j];\n        const T z=y_prefix(y);\n\
    \        return (x*m[0]-m[1])*z-x*m[2]+m[3];\n    };\n    for(const auto& e:events)\
    \ {\n        const T x=x_prefix(e.x);\n        if(e.kind==query_left || e.kind==query_right)\
    \ {\n            const auto& b=queries[e.index];\n            const T delta=corner(b.top,x)-corner(b.bottom,x);\n\
    \            auto& a=answer[e.index];\n            a=e.kind==query_left ? a-delta\
    \ : a+delta;\n        } else {\n            const auto& item=updates[e.index];\n\
    \            const T w=e.kind==add_left ? item.weight : zero-item.weight;\n  \
    \          add(item.box.bottom,x,w);\n            add(item.box.top,x,zero-w);\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SeparableRectangleSum.hpp
  requiredBy:
  - daily/data-structure/RegisteredRectangleAddSum.hpp
  - tests/separable_rectangle_sum.cpp
  - tests/daily_rank_inversion_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
  - verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
documentation_of: daily/data-structure/SeparableRectangleSum.hpp
layout: document
title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\u5F62\
  \u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
---

すべての長方形加算を先に与え、問い合わせ長方形との共通部分の
重み付き面積をまとめて求めます。単位マスを数えるほか、
横方向と縦方向の重みを別々に指定できます。

```cpp
#include "daily/data-structure/SeparableRectangleSum.hpp"

int main() {
    using namespace eez::daily;
    std::vector<WeightedRectangle<int, long long>> updates;
    updates.push_back({ {0, 0, 3, 2}, 2});
    std::vector<HalfOpenRectangle<int>> queries;
    queries.push_back({1, -1, 2, 1});
    auto ans = separable_rectangle_sum<int, long long>(
        updates, queries, [](long long x) { return x * x; },
        [](long long y) { return y; });
    return ans[0] != 6; // 2 * (2² - 1²) * (1 - 0)
}
```

## API

`eez::daily::separable_rectangle_sum<Coord,T>(updates, queries, F, G, zero=T{})`。
updates は `std::span<const WeightedRectangle<Coord,T>>`、
queries は `std::span<const HalfOpenRectangle<Coord>>` を渡します。
`WeightedRectangle` のフィールドは `box, weight`、
`HalfOpenRectangle` は `left, bottom, right, top` です。

長方形は `[left,right) × [bottom,top)` とします。
加算値が w の長方形と問い合わせの共通部分 `[l,r) × [d,u)` は、
`w * (F(r)-F(l)) * (G(u)-G(d))` を寄与します。
戻り値の順番は queries と同じです。幅・高さのどちらかが 0 なら寄与はありません。
境界の順が逆なら `std::invalid_argument`。更新・照会の全境界を先に検査し、不正な長方形があれば F・G を一度も呼ばない。

座標型では大小比較のみを使い、座標の差や +1 は計算しません。
F と G は座標を T へ写す累積重み。同じ座標には毎回同じ値を返すこと。
単調性は不要で、累積値の差が負なら寄与も負になり得る。問い合わせは座標順で処理するが、答えは入力順。
整数格子上で `F(x)=x, G(y)=y` とすれば通常の総和です。
T は加減乗算ができる可換環で、zero は加法単位元です。
演算の表現範囲は呼び出し側で管理してください。

加算長方形を境界の差分点に変換し、横方向に走査しながら
縦方向の Fenwick 木に 4 種の係数を足します。
同じ横座標の問い合わせは加算より先に処理します。
加算数 U と問い合わせ数 Q の合計を N として、
$O(N\log N)$ 時間・$O(N)$ 領域を使う。$N\le1$ なら定数時間。座標比較・環演算が定数時間の場合の値。
空の長方形は F・G を呼ばない。空でない加算・照会それぞれ一件につき F を2回、G を4回呼ぶ。各呼び出しの計算費用は上の時間に別途加える。C++20 で動作し、SIMD は不要です。
