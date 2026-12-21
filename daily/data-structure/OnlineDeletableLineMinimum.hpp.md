---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_deletable_line_minimum.cpp
    title: tests/daily_online_deletable_line_minimum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineDeletableLineMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineDeletableLineMinimum.hpp
  bundledCode: "#line 2 \"daily/data-structure/OnlineDeletableLineMinimum.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineDeletableLineMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Square-root\
    \ blocks of lines by reusable ID, with online x queries.\n// Comparisons are exact\
    \ for int64_t coefficients and abscissas.\nclass OnlineDeletableLineMinimum {\n\
    public:\n    using I=std::size_t;\n    using Int=std::int64_t;\n    struct Line\
    \ { Int slope,intercept; bool operator==(const Line&) const=default; };\n    struct\
    \ Hit { I id; Line line; std::optional<Int> value; };\nprivate:\n    using U=std::uint64_t;\n\
    \    static constexpr Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    static constexpr U sign=U{1}<<63;\n    static constexpr I none=std::numeric_limits<I>::max();\n\
    \    struct Break { Int start; I id; };\n    struct Block { std::vector<I> sorted;\
    \ std::vector<Break> hull; };\n    I width_,size_=0;\n    std::vector<std::optional<Line>>\
    \ lines_;\n    std::vector<Block> blocks_;\n\n    static I width(I n,I b) {\n\
    \        return b?b:std::max<I>(1,static_cast<I>(std::sqrt(static_cast<long double>(n))));\n\
    \    }\n    bool less(I i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope!=b.slope) return a.slope>b.slope;\n        if(a.intercept!=b.intercept)\
    \ return a.intercept<b.intercept;\n        return i<j;\n    }\n    // First signed\
    \ x at which the lower-slope line j wins over i.\n    std::optional<Int> first_win(I\
    \ i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n        const\
    \ U denominator=U(a.slope)-U(b.slope);\n        const bool strict=i<j; // i wins\
    \ equality, so j needs x > ratio\n        if (b.intercept>=a.intercept) {\n  \
    \          const U m=U(b.intercept)-U(a.intercept),q=m/denominator;\n        \
    \    const U extra=strict || m%denominator!=0;\n            if(q>U(hi)-extra)\
    \ return std::nullopt;\n            return static_cast<Int>(q+extra);\n      \
    \  }\n        const U m=U(a.intercept)-U(b.intercept);\n        U q=m/denominator;\n\
    \        if(strict && m%denominator==0) --q;\n        return q>=sign?lo:-static_cast<Int>(q);\n\
    \    }\n    I better(I i,I j,Int x) const {\n        if(i==none) return j;\n \
    \       if(j==none) return i;\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope==b.slope) return less(i,j)?i:j;\n        if(a.slope<b.slope)\
    \ std::swap(i,j);\n        const auto start=first_win(i,j);\n        return start\
    \ && *start<=x?j:i;\n    }\n    static U magnitude(Int x) { return x<0?0-U(x):U(x);\
    \ }\n    static std::optional<Int> compute(Line a,Int x) {\n        const U s=magnitude(a.slope),z=magnitude(x),b=magnitude(a.intercept);\n\
    \        if(s && z>std::numeric_limits<U>::max()/s) return std::nullopt;\n   \
    \     const U p=s*z;\n        bool negative=(a.slope<0)!=(x<0);\n        U m;\n\
    \        if(negative==(a.intercept<0)) {\n            const U lim=negative?sign:U(hi);\n\
    \            if(p>lim || b>lim-p) return std::nullopt;\n            m=p+b;\n \
    \       } else if(p>=b) m=p-b;\n        else { m=b-p; negative=!negative; }\n\
    \        if(!negative) return m>U(hi)?std::nullopt:std::optional<Int>(static_cast<Int>(m));\n\
    \        if(m>sign) return std::nullopt;\n        return m==sign?lo:-static_cast<Int>(m);\n\
    \    }\n    void rebuild(Block& block) const {\n        auto& hull=block.hull;\n\
    \        hull.clear();\n        I previous=none;\n        for(auto i:block.sorted)\
    \ {\n            if(previous!=none && lines_[previous]->slope==lines_[i]->slope)\
    \ continue;\n            previous=i;\n            std::optional<Int> start=lo;\n\
    \            while(!hull.empty()) {\n                start=first_win(hull.back().id,i);\n\
    \                if(!start || hull.back().start<*start) break;\n             \
    \   hull.pop_back();\n                if(hull.empty()) start=lo;\n           \
    \ }\n            if(start) hull.push_back({*start,i});\n        }\n    }\n   \
    \ void replace(I i,std::optional<Line> line) {\n        auto& old=lines_.at(i);\n\
    \        if(old==line) return;\n        auto& block=blocks_[i/width_];\n     \
    \   auto cmp=[&](I a,I b){return less(a,b);};\n        if(old) {\n           \
    \ block.sorted.erase(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp));\n\
    \            --size_;\n        }\n        old=line;\n        if(old) {\n     \
    \       block.sorted.insert(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp),i);\n\
    \            ++size_;\n        }\n        rebuild(block);\n    }\npublic:\n  \
    \  explicit OnlineDeletableLineMinimum(I ids,I block=0)\n        :width_(width(ids,block)),lines_(ids),blocks_(ids/width_+(ids%width_!=0))\
    \ {\n        for(I k=0;k<blocks_.size();++k) {\n            const auto n=std::min(width_,ids-k*width_);\n\
    \            blocks_[k].sorted.reserve(n);\n            blocks_[k].hull.reserve(n);\n\
    \        }\n    }\n    explicit OnlineDeletableLineMinimum(std::span<const std::optional<Line>>\
    \ initial,I block=0)\n        :OnlineDeletableLineMinimum(initial.size(),block)\
    \ {\n        std::copy(initial.begin(),initial.end(),lines_.begin());\n      \
    \  for(I i=0;i<initial.size();++i) if(initial[i]) {\n            ++size_;\n  \
    \          blocks_[i/width_].sorted.push_back(i);\n        }\n        for(auto&\
    \ b:blocks_) {\n            std::sort(b.sorted.begin(),b.sorted.end(),[&](I i,I\
    \ j){return less(i,j);});\n            rebuild(b);\n        }\n    }\n    I capacity()\
    \ const { return lines_.size(); }\n    I size() const { return size_; }\n    std::optional<Line>\
    \ get(I i) const { return lines_.at(i); }\n    void set(I i,Line line) { replace(i,line);\
    \ }\n    bool erase(I i) {\n        if(!lines_.at(i)) return false;\n        replace(i,std::nullopt);\n\
    \        return true;\n    }\n    std::optional<Hit> minimum(I l,I r,Int x) const\
    \ {\n        if(l>r || r>capacity()) throw std::out_of_range(\"deletable line\
    \ interval\");\n        I best=none;\n        auto i=l;\n        auto one=[&](I\
    \ j) { if(lines_[j]) best=better(best,j,x); };\n        while(i<r && i%width_)\
    \ one(i++);\n        while(r-i>=width_) {\n            const auto& h=blocks_[i/width_].hull;\n\
    \            const auto p=std::upper_bound(h.begin(),h.end(),x,[](Int x,const\
    \ Break& b){return x<b.start;});\n            if(p!=h.begin()) best=better(best,std::prev(p)->id,x);\n\
    \            i+=width_;\n        }\n        while(i<r) one(i++);\n        if(best==none)\
    \ return std::nullopt;\n        const auto line=*lines_[best];\n        return\
    \ Hit{best,line,compute(line,x)};\n    }\n    std::optional<Hit> minimum(Int x)\
    \ const { return minimum(0,capacity(),x); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineDeletableLineMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineDeletableLineMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Square-root\
    \ blocks of lines by reusable ID, with online x queries.\n// Comparisons are exact\
    \ for int64_t coefficients and abscissas.\nclass OnlineDeletableLineMinimum {\n\
    public:\n    using I=std::size_t;\n    using Int=std::int64_t;\n    struct Line\
    \ { Int slope,intercept; bool operator==(const Line&) const=default; };\n    struct\
    \ Hit { I id; Line line; std::optional<Int> value; };\nprivate:\n    using U=std::uint64_t;\n\
    \    static constexpr Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    static constexpr U sign=U{1}<<63;\n    static constexpr I none=std::numeric_limits<I>::max();\n\
    \    struct Break { Int start; I id; };\n    struct Block { std::vector<I> sorted;\
    \ std::vector<Break> hull; };\n    I width_,size_=0;\n    std::vector<std::optional<Line>>\
    \ lines_;\n    std::vector<Block> blocks_;\n\n    static I width(I n,I b) {\n\
    \        return b?b:std::max<I>(1,static_cast<I>(std::sqrt(static_cast<long double>(n))));\n\
    \    }\n    bool less(I i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope!=b.slope) return a.slope>b.slope;\n        if(a.intercept!=b.intercept)\
    \ return a.intercept<b.intercept;\n        return i<j;\n    }\n    // First signed\
    \ x at which the lower-slope line j wins over i.\n    std::optional<Int> first_win(I\
    \ i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n        const\
    \ U denominator=U(a.slope)-U(b.slope);\n        const bool strict=i<j; // i wins\
    \ equality, so j needs x > ratio\n        if (b.intercept>=a.intercept) {\n  \
    \          const U m=U(b.intercept)-U(a.intercept),q=m/denominator;\n        \
    \    const U extra=strict || m%denominator!=0;\n            if(q>U(hi)-extra)\
    \ return std::nullopt;\n            return static_cast<Int>(q+extra);\n      \
    \  }\n        const U m=U(a.intercept)-U(b.intercept);\n        U q=m/denominator;\n\
    \        if(strict && m%denominator==0) --q;\n        return q>=sign?lo:-static_cast<Int>(q);\n\
    \    }\n    I better(I i,I j,Int x) const {\n        if(i==none) return j;\n \
    \       if(j==none) return i;\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope==b.slope) return less(i,j)?i:j;\n        if(a.slope<b.slope)\
    \ std::swap(i,j);\n        const auto start=first_win(i,j);\n        return start\
    \ && *start<=x?j:i;\n    }\n    static U magnitude(Int x) { return x<0?0-U(x):U(x);\
    \ }\n    static std::optional<Int> compute(Line a,Int x) {\n        const U s=magnitude(a.slope),z=magnitude(x),b=magnitude(a.intercept);\n\
    \        if(s && z>std::numeric_limits<U>::max()/s) return std::nullopt;\n   \
    \     const U p=s*z;\n        bool negative=(a.slope<0)!=(x<0);\n        U m;\n\
    \        if(negative==(a.intercept<0)) {\n            const U lim=negative?sign:U(hi);\n\
    \            if(p>lim || b>lim-p) return std::nullopt;\n            m=p+b;\n \
    \       } else if(p>=b) m=p-b;\n        else { m=b-p; negative=!negative; }\n\
    \        if(!negative) return m>U(hi)?std::nullopt:std::optional<Int>(static_cast<Int>(m));\n\
    \        if(m>sign) return std::nullopt;\n        return m==sign?lo:-static_cast<Int>(m);\n\
    \    }\n    void rebuild(Block& block) const {\n        auto& hull=block.hull;\n\
    \        hull.clear();\n        I previous=none;\n        for(auto i:block.sorted)\
    \ {\n            if(previous!=none && lines_[previous]->slope==lines_[i]->slope)\
    \ continue;\n            previous=i;\n            std::optional<Int> start=lo;\n\
    \            while(!hull.empty()) {\n                start=first_win(hull.back().id,i);\n\
    \                if(!start || hull.back().start<*start) break;\n             \
    \   hull.pop_back();\n                if(hull.empty()) start=lo;\n           \
    \ }\n            if(start) hull.push_back({*start,i});\n        }\n    }\n   \
    \ void replace(I i,std::optional<Line> line) {\n        auto& old=lines_.at(i);\n\
    \        if(old==line) return;\n        auto& block=blocks_[i/width_];\n     \
    \   auto cmp=[&](I a,I b){return less(a,b);};\n        if(old) {\n           \
    \ block.sorted.erase(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp));\n\
    \            --size_;\n        }\n        old=line;\n        if(old) {\n     \
    \       block.sorted.insert(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp),i);\n\
    \            ++size_;\n        }\n        rebuild(block);\n    }\npublic:\n  \
    \  explicit OnlineDeletableLineMinimum(I ids,I block=0)\n        :width_(width(ids,block)),lines_(ids),blocks_(ids/width_+(ids%width_!=0))\
    \ {\n        for(I k=0;k<blocks_.size();++k) {\n            const auto n=std::min(width_,ids-k*width_);\n\
    \            blocks_[k].sorted.reserve(n);\n            blocks_[k].hull.reserve(n);\n\
    \        }\n    }\n    explicit OnlineDeletableLineMinimum(std::span<const std::optional<Line>>\
    \ initial,I block=0)\n        :OnlineDeletableLineMinimum(initial.size(),block)\
    \ {\n        std::copy(initial.begin(),initial.end(),lines_.begin());\n      \
    \  for(I i=0;i<initial.size();++i) if(initial[i]) {\n            ++size_;\n  \
    \          blocks_[i/width_].sorted.push_back(i);\n        }\n        for(auto&\
    \ b:blocks_) {\n            std::sort(b.sorted.begin(),b.sorted.end(),[&](I i,I\
    \ j){return less(i,j);});\n            rebuild(b);\n        }\n    }\n    I capacity()\
    \ const { return lines_.size(); }\n    I size() const { return size_; }\n    std::optional<Line>\
    \ get(I i) const { return lines_.at(i); }\n    void set(I i,Line line) { replace(i,line);\
    \ }\n    bool erase(I i) {\n        if(!lines_.at(i)) return false;\n        replace(i,std::nullopt);\n\
    \        return true;\n    }\n    std::optional<Hit> minimum(I l,I r,Int x) const\
    \ {\n        if(l>r || r>capacity()) throw std::out_of_range(\"deletable line\
    \ interval\");\n        I best=none;\n        auto i=l;\n        auto one=[&](I\
    \ j) { if(lines_[j]) best=better(best,j,x); };\n        while(i<r && i%width_)\
    \ one(i++);\n        while(r-i>=width_) {\n            const auto& h=blocks_[i/width_].hull;\n\
    \            const auto p=std::upper_bound(h.begin(),h.end(),x,[](Int x,const\
    \ Break& b){return x<b.start;});\n            if(p!=h.begin()) best=better(best,std::prev(p)->id,x);\n\
    \            i+=width_;\n        }\n        while(i<r) one(i++);\n        if(best==none)\
    \ return std::nullopt;\n        const auto line=*lines_[best];\n        return\
    \ Hit{best,line,compute(line,x)};\n    }\n    std::optional<Hit> minimum(Int x)\
    \ const { return minimum(0,capacity(),x); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OnlineDeletableLineMinimum.hpp
  requiredBy:
  - tests/daily_online_deletable_line_minimum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OnlineDeletableLineMinimum.hpp
layout: document
title: "\u524A\u9664\u3068\u7F6E\u63DB\u304C\u3067\u304D\u308B\u30AA\u30F3\u30E9\u30A4\
  \u30F3\u76F4\u7DDA\u6700\u5C0F\u5024"
---

番号付きの直線 $y=ax+b$ の集合に、直線の追加・置換・削除が与えられる。
各照会の座標 $x$ に対し、指定した番号範囲にある直線のうち値を最小にするものを求める。

## API

- `OnlineDeletableLineMinimum(ids,block)`：直線番号は $0$ 以上 `ids` 未満。全番号が空の状態から始める。既定の `block=0` は平方根程度のブロック幅。
  初期直線をまとめて指定する `OnlineDeletableLineMinimum(initial,block)` では、各番号に `optional<Line>` を渡す。
- `set(id,{slope,intercept})`、`erase(id)`、`get(id)`：直線の追加・置換、削除、取得。空の番号の削除は `false`。
- `minimum(l,r,x)`、`minimum(x)`：番号の半開区間または全体で最小の直線を `{id,line,value}` で返す。値が同じなら小さい番号を選ぶ。
- `size()`、`capacity()`：現在ある直線数と番号の上限。

傾き・切片・照会座標は符号付き 64 ビット整数。照会座標や傾きの事前登録は不要。
最小値が符号付き 64 ビットに収まらない場合は `Hit::value` だけが `nullopt`。最小の直線番号と係数はその場合も正しい。
範囲に直線がない場合や空区間では `Hit` 自体が `nullopt`。ID が範囲外、または区間の端点が範囲外・逆順なら `std::out_of_range`。
時間順を後からまとめられる場合は、座標を登録する Li Chao 木と時間分割も候補になる。

## 計算量

番号容量を $N$、ブロック幅を $B$、照会範囲の長さを $L$ とする。
空からの構築・領域 $O(N)$、初期直線付きの構築 $O(N\log(B+1))$、直線の追加・削除・置換 $O(B)$、
照会 $O(1+\min(B,L)+\lfloor L/B\rfloor\log(B+1))$。
$L<B$ の短い照会では、含まれる番号だけを調べるため $O(L)$。その件数が $0$ の場合は定数時間。
ブロック内の下側包絡を傾き順で管理し、勝つ直線が切り替わる最初の整数座標を商と余りから求める。
傾き $a>c$ の二直線 $ax+b,cx+d$ では、後者に切り替わる境界は
$(a-c)x\ge d-b$ を初めて満たす整数（同値で後者の番号が大きいなら狭義不等式）。
二つの差を符号と絶対値で扱うので、比較に係数と照会座標の積を作る必要はない。
