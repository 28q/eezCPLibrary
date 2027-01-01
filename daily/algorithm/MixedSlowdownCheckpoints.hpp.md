---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MixedSlowdownCheckpoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedSlowdownCheckpoints.hpp
  bundledCode: "#line 2 \"daily/algorithm/MixedSlowdownCheckpoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MixedSlowdownCheckpoints.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/math/Rational64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n#include\
    \ <compare>\n#include <concepts>\n#line 7 \"daily/math/Rational64.hpp\"\n#include\
    \ <numeric>\n#line 9 \"daily/math/Rational64.hpp\"\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n \
    \   static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/MixedSlowdownCheckpoints.hpp\"\
    \n\nnamespace eez::daily {\ntemplate<class Scalar=Rational64>\ninline Scalar mixed_slowdown_time(std::uint32_t\
    \ finish,std::span<const std::uint32_t>ts,std::span<const std::uint32_t>ds){\n\
    \    using namespace transport_detail;size(ts.size());size(ds.size());std::vector<std::uint32_t>a(ts.begin(),ts.end()),b(ds.begin(),ds.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::size_t i=0,j=0;U\
    \ pace=1;Scalar time(0),pos(0);\n    for(;;){std::uint32_t target=j<b.size()?std::min(finish,b[j]):finish;Scalar\
    \ land=time+(Scalar(target)-pos)*Scalar(pace);\n        if(i<a.size()&&Scalar(a[i])<land){Scalar\
    \ next(a[i]);pos=pos+(next-time)/Scalar(pace);time=next;}\n        else{time=land;pos=Scalar(target);if(target==finish)return\
    \ time;}\n        while(i<a.size()&&Scalar(a[i])==time){++i;++pace;}while(j<b.size()&&Scalar(b[j])==pos){++j;++pace;}\n\
    \    }\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MixedSlowdownCheckpoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MixedSlowdownCheckpoints.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../math/Rational64.hpp\"\n\n\
    namespace eez::daily {\ntemplate<class Scalar=Rational64>\ninline Scalar mixed_slowdown_time(std::uint32_t\
    \ finish,std::span<const std::uint32_t>ts,std::span<const std::uint32_t>ds){\n\
    \    using namespace transport_detail;size(ts.size());size(ds.size());std::vector<std::uint32_t>a(ts.begin(),ts.end()),b(ds.begin(),ds.end());\n\
    \    std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());std::size_t i=0,j=0;U\
    \ pace=1;Scalar time(0),pos(0);\n    for(;;){std::uint32_t target=j<b.size()?std::min(finish,b[j]):finish;Scalar\
    \ land=time+(Scalar(target)-pos)*Scalar(pace);\n        if(i<a.size()&&Scalar(a[i])<land){Scalar\
    \ next(a[i]);pos=pos+(next-time)/Scalar(pace);time=next;}\n        else{time=land;pos=Scalar(target);if(target==finish)return\
    \ time;}\n        while(i<a.size()&&Scalar(a[i])==time){++i;++pace;}while(j<b.size()&&Scalar(b[j])==pos){++j;++pace;}\n\
    \    }\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/math/Rational64.hpp
  isVerificationFile: false
  path: daily/algorithm/MixedSlowdownCheckpoints.hpp
  requiredBy:
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MixedSlowdownCheckpoints.hpp
layout: document
title: "\u6642\u523B\u30FB\u4F4D\u7F6E\u30A4\u30D9\u30F3\u30C8\u3067\u5358\u4F4D\u8DDD\
  \u96E2\u6642\u9593\u304C\u5909\u308F\u308B\u5230\u9054\u6642\u523B\u306E\u6709\u7406\
  \u6570\u8A08\u7B97"
---

## 問題

経過時刻または通過距離が指定値となるたび、単位距離の走行時間が一ずつ増える。全イベントに従った目標距離への到着時刻。

## API

`mixed_slowdown_time<Scalar=Rational64>(finish,times,distances)`。距離・時刻は `uint32_t`。同時に複数の予定があれば件数ぶん減速、ゴール以後の予定は無視。既定の `Rational64` は既約分数が範囲外なら `overflow_error`。より大きな厳密有理数型も指定可能。

## 計算量

予定数 $E$ に対し時間 $O(E\log E)$（有理数演算を単位時間とする）、空間 $O(E)$。

## なぜ正しいか

次に起こるのは、未処理で最も早い時刻指定か最も近い距離指定（あるいはゴール）。現在の一定ペースで両候補の時刻を厳密に比較し、そこまで進めて同時に起きた予定をすべて消費する。以降の予定に対して同じ不変条件が成り立つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MixedSlowdownCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> ts{1},ds{1};auto t=mixed_slowdown_time(4,ts,ds);
    assert(t==Rational64(10));
}
~~~
{% endraw %}
