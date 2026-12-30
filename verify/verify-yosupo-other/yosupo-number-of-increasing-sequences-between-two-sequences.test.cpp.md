---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/dp/BandTransfer.hpp
    title: "\u5358\u8ABF\u5883\u754C\u306B\u631F\u307E\u308C\u305F\u683C\u5B50\u7D4C\
      \u8DEF\u6570\u30FB\u70B9\u4F5C\u7528\u4ED8\u304D DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences
    links:
    - https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences\"\
    \n#line 2 \"fast/dp/BandTransfer.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html\n\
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
    \ eez::fast::band\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include <span>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp\"\
    \n#include <iostream>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;std::vector<int> a(n),b(n);for(int& i:a)std::cin>>i;for(int&\
    \ i:b)std::cin>>i;\n namespace ntt=eez::daily::ntt998;\n auto x=eez::fast::band::count<ntt::mint>(m,std::move(a),std::move(b),[](const\
    \ auto& x,const auto& y){return ntt::convolution(x,y);});\n std::cout<<x.val()<<'\\\
    n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences\"\
    \n#include \"../../fast/dp/BandTransfer.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\nint main(){std::cin.tie(nullptr)->sync_with_stdio(false);int\
    \ n,m;if(!(std::cin>>n>>m))return 0;std::vector<int> a(n),b(n);for(int& i:a)std::cin>>i;for(int&\
    \ i:b)std::cin>>i;\n namespace ntt=eez::daily::ntt998;\n auto x=eez::fast::band::count<ntt::mint>(m,std::move(a),std::move(b),[](const\
    \ auto& x,const auto& y){return ntt::convolution(x,y);});\n std::cout<<x.val()<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/dp/BandTransfer.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp.html
title: verify/verify-yosupo-other/yosupo-number-of-increasing-sequences-between-two-sequences.test.cpp
---
