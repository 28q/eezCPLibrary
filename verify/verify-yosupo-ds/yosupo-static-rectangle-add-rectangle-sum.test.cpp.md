---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SeparableRectangleSum.hpp
    title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\
      \u5F62\u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum\"\
    \n#line 2 \"daily/data-structure/SeparableRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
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
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp\"\
    \n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n,q;\n\
    \    if (!(std::cin>>n>>q)) return 0;\n    std::vector<eez::daily::WeightedRectangle<int,Mint>>\
    \ updates(n);\n    for(auto& update:updates) {\n        auto& [l,d,r,u]=update.box;\n\
    \        int w;\n        std::cin>>l>>d>>r>>u>>w;\n        update.weight=Mint(w);\n\
    \    }\n    std::vector<eez::daily::HalfOpenRectangle<int>> queries(q);\n    for(auto&\
    \ [l,d,r,u]:queries) std::cin>>l>>d>>r>>u;\n    auto prefix=[](int x){return Mint(x);};\n\
    \    auto result=eez::daily::separable_rectangle_sum<int,Mint>(updates,queries,prefix,prefix);\n\
    \    for(auto x:result) std::cout<<x.val()<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum\"\
    \n#include \"../../daily/data-structure/SeparableRectangleSum.hpp\"\n#include\
    \ \"../../daily/convolution/ntt998.hpp\"\n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<eez::daily::WeightedRectangle<int,Mint>>\
    \ updates(n);\n    for(auto& update:updates) {\n        auto& [l,d,r,u]=update.box;\n\
    \        int w;\n        std::cin>>l>>d>>r>>u>>w;\n        update.weight=Mint(w);\n\
    \    }\n    std::vector<eez::daily::HalfOpenRectangle<int>> queries(q);\n    for(auto&\
    \ [l,d,r,u]:queries) std::cin>>l>>d>>r>>u;\n    auto prefix=[](int x){return Mint(x);};\n\
    \    auto result=eez::daily::separable_rectangle_sum<int,Mint>(updates,queries,prefix,prefix);\n\
    \    for(auto x:result) std::cout<<x.val()<<'\\n';\n}\n"
  dependsOn:
  - daily/data-structure/SeparableRectangleSum.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-static-rectangle-add-rectangle-sum.test.cpp
---
