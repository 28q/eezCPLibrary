---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/HermitePointTree.hpp
    title: "Hermite \u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/polynomial_interpolation
    links:
    - https://judge.yosupo.jp/problem/polynomial_interpolation
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/polynomial_interpolation\"\
    \n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/HermitePointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/HermitePointTree.hpp.html\n\
    // Product tree for exact multipoint Hasse jets and confluent interpolation.\n\
    \n#line 10 \"daily/fps/HermitePointTree.hpp\"\n#include <utility>\n#line 12 \"\
    daily/fps/HermitePointTree.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class T,\
    \ class Convolve>\nclass HermitePointTree {\n    using Poly = std::vector<T>;\n\
    \    using Span = std::span<const T>;\n    using Size = std::size_t;\n    static\
    \ constexpr Size cutoff = 32;\n\npublic:\n    struct Point { T x; Size multiplicity;\
    \ };\n\nprivate:\n    std::vector<Point> points_;\n    std::vector<Size> offsets_;\n\
    \    std::vector<Poly> product_;\n    T zero_, one_;\n    Convolve convolve_;\n\
    \n    Poly multiply(Span a,Span b) const {\n        if (a.empty() || b.empty())\
    \ return {};\n        const Size limit=Poly().max_size();\n        if (b.size()>limit\
    \ || a.size()>limit-(b.size()-1))\n            throw std::length_error(\"Hermite\
    \ convolution too large\");\n        const Size length=a.size()+b.size()-1;\n\
    \        if (std::min(a.size(),b.size())>cutoff) {\n            auto c=convolve_(a,b);\n\
    \            if (c.size()!=length) throw std::length_error(\"wrong Hermite convolution\
    \ length\");\n            return c;\n        }\n        Poly c(length,zero_);\n\
    \        for (Size i=0;i<a.size();++i)\n            for (Size j=0;j<b.size();++j)\
    \ c[i+j]=c[i+j]+a[i]*b[j];\n        return c;\n    }\n\n    Poly linear_power(T\
    \ c,Size n) const {\n        if (n==1) return {std::move(c),one_};\n        Poly\
    \ ans{one_}, base{c,one_};\n        while (n) {\n            if (n&1) ans=multiply(ans,base);\n\
    \            n>>=1;\n            if (n) base=multiply(base,base);\n        }\n\
    \        return ans;\n    }\n\n    void build(Size v,Size l,Size r) {\n      \
    \  if (r-l==1) {\n            product_[v]=linear_power(zero_-points_[l].x,points_[l].multiplicity);\n\
    \            return;\n        }\n        const Size m=l+(r-l)/2;\n        build(2*v,l,m);\n\
    \        build(2*v+1,m,r);\n        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n\
    \    }\n\n    Poly reciprocal(Span a,T a0inv,Size n) const {\n        Poly h{std::move(a0inv)};\n\
    \        while (h.size()<n) {\n            const Size next=h.size()+std::min(h.size(),n-h.size());\n\
    \            Poly e=multiply(a.first(std::min(next,a.size())),h);\n          \
    \  e.resize(next,zero_);\n            for (auto& x:e) x=zero_-x;\n           \
    \ e[0]=e[0]+one_+one_;\n            h=multiply(h,e);\n            h.resize(next,zero_);\n\
    \        }\n        return h;\n    }\n\n    Poly remainder(Span f,Span g) const\
    \ {\n        if (f.size()<g.size()) return Poly(f.begin(),f.end());\n        const\
    \ Size degree=g.size()-1, qn=f.size()-degree;\n        if (std::min(degree,qn)<=cutoff)\
    \ {\n            Poly a(f.begin(),f.end());\n            for (Size k=qn;k-- >\
    \ 0;)\n                for (Size j=0;j<degree;++j) a[k+j]=a[k+j]-a[k+degree]*g[j];\n\
    \            a.resize(degree,zero_);\n            return a;\n        }\n     \
    \   Poly gr(g.rbegin(),g.rbegin()+std::min(g.size(),qn));\n        Poly fq(f.rbegin(),f.rbegin()+qn);\n\
    \        Poly q=multiply(fq,reciprocal(gr,one_,qn));\n        q.resize(qn,zero_);\n\
    \        std::reverse(q.begin(),q.end());\n        Poly rem=multiply(q,g.first(degree));\n\
    \        rem.resize(degree,zero_);\n        for (Size i=0;i<degree;++i) rem[i]=f[i]-rem[i];\n\
    \        return rem;\n    }\n\n    Poly shifted(Span f,const T& c) const {\n \
    \       if (f.size()<=1 || c==zero_) return Poly(f.begin(),f.end());\n       \
    \ std::vector<Poly> powers;\n        if (f.size()>cutoff) {\n            powers.push_back({c,one_});\n\
    \            for (Size k=1;k<=((f.size()-1)/2);k*=2)\n                powers.push_back(multiply(powers.back(),powers.back()));\n\
    \        }\n        const auto visit=[&](auto&& self,Span a)->Poly {\n       \
    \     if (a.size()<=cutoff) {\n                Poly result(a.size(),zero_);\n\
    \                for (Size i=a.size();i-- > 0;) {\n                    for (Size\
    \ j=a.size()-i;j-- > 1;)\n                        result[j]=result[j]*c+result[j-1];\n\
    \                    result[0]=result[0]*c+a[i];\n                }\n        \
    \        return result;\n            }\n            const Size k=std::bit_floor(a.size()-1);\n\
    \            const Poly low=self(self,a.first(k)), high=self(self,a.subspan(k));\n\
    \            Poly ans=multiply(high,powers[std::bit_width(k)-1]);\n          \
    \  for (Size i=0;i<low.size();++i) ans[i]=ans[i]+low[i];\n            return ans;\n\
    \        };\n        return visit(visit,f);\n    }\n\n    void evaluate_at(Size\
    \ v,Size l,Size r,Span f,Poly& out) const {\n        const Size count=r-l, degrees=offsets_[r]-offsets_[l];\n\
    \        if (count==degrees && count<=cutoff) {\n            for (Size i=l;i<r;++i)\
    \ {\n                T val=zero_;\n                for (Size j=f.size();j-- >\
    \ 0;) val=val*points_[i].x+f[j];\n                out[offsets_[i]]=val;\n    \
    \        }\n        } else if (count==1) {\n            const Poly local=shifted(f,points_[l].x);\n\
    \            std::copy(local.begin(),local.end(),out.begin()+offsets_[l]);\n \
    \       } else {\n            const Size m=l+count/2;\n            evaluate_at(2*v,l,m,remainder(f,product_[2*v]),out);\n\
    \            evaluate_at(2*v+1,m,r,remainder(f,product_[2*v+1]),out);\n      \
    \  }\n    }\n\n    void local_weights(Size v,Size l,Size r,Span outside,std::vector<Poly>&\
    \ out) const {\n        if (r-l==1) {\n            out[l]=shifted(outside,points_[l].x);\n\
    \            return;\n        }\n        const Size mid=l+(r-l)/2;\n        for\
    \ (int right=0;right<2;++right) {\n            const Size j=2*v+right,k=2*v+(1-right);\n\
    \            Poly a=remainder(outside,product_[j]), b=remainder(product_[k],product_[j]);\n\
    \            Poly next=remainder(multiply(a,b),product_[j]);\n            local_weights(j,right?mid:l,right?r:mid,next,out);\n\
    \        }\n    }\n\n    Poly recover(Size v,Size l,Size r,const std::vector<Poly>&\
    \ local) const {\n        if (r-l==1) return local[l];\n        const Size m=l+(r-l)/2;\n\
    \        Poly a=multiply(recover(2*v,l,m,local),product_[2*v+1]);\n        const\
    \ Poly b=multiply(recover(2*v+1,m,r,local),product_[2*v]);\n        for (Size\
    \ i=0;i<a.size();++i) a[i]=a[i]+b[i];\n        return a;\n    }\n\npublic:\n \
    \   HermitePointTree(std::span<const Point> points,T zero,T one,Convolve convolve,\n\
    \                     Size max_total=4'000'000)\n        : zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve))\
    \ {\n        if (points.size()>product_.max_size()/4 || points.size()>max_total)\n\
    \            throw std::length_error(\"too many Hermite points\");\n        offsets_.push_back(0);\n\
    \        for (const auto& p:points) {\n            if (p.multiplicity==0) throw\
    \ std::invalid_argument(\"zero Hermite multiplicity\");\n            if (p.multiplicity>max_total-total()\
    \ || p.multiplicity>=Poly().max_size()-total())\n                throw std::length_error(\"\
    Hermite multiplicity budget exceeded\");\n            offsets_.push_back(total()+p.multiplicity);\n\
    \        }\n        points_.assign(points.begin(),points.end());\n        if (!points_.empty())\
    \ {\n            product_.resize(4*points_.size());\n            build(1,0,points_.size());\n\
    \        }\n    }\n\n    Size size() const { return points_.size(); }\n    Size\
    \ total() const { return offsets_.empty() ? 0 : offsets_.back(); }\n    std::span<const\
    \ Size> offsets() const { return offsets_; }\n\n    Poly evaluate(Span coefficients)\
    \ const {\n        Poly out(total(),zero_);\n        if (size()) evaluate_at(1,0,size(),remainder(coefficients,product_[1]),out);\n\
    \        return out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span\
    \ jets,Inverse inverse) const {\n        if (jets.size()!=total()) throw std::invalid_argument(\"\
    wrong number of Hermite jets\");\n        if (!size()) return {};\n        std::vector<Poly>\
    \ local(size());\n        if (size()==total()) {\n            Poly derivative(total(),zero_);\n\
    \            T k=one_;\n            for (Size i=1;i<=total();++i,k=k+one_) derivative[i-1]=product_[1][i]*k;\n\
    \            const Poly d=evaluate(derivative);\n            for (Size i=0;i<size();++i)\
    \ local[i]={d[i]};\n        } else {\n            local_weights(1,0,size(),Poly{one_},local);\n\
    \        }\n        Poly prefix(size()+1,one_);\n        for (Size i=0;i<size();++i)\
    \ {\n            if (local[i].empty() || local[i][0]==zero_)\n               \
    \ throw std::invalid_argument(\"distinct Hermite points required for interpolation\"\
    );\n            prefix[i+1]=prefix[i]*local[i][0];\n        }\n        T inv=inverse(prefix.back());\n\
    \        if (!(inv*prefix.back()==one_)) throw std::invalid_argument(\"invalid\
    \ field inverse\");\n        for (Size i=size();i-- > 0;) {\n            const\
    \ T weight=inv*prefix[i];\n            inv=inv*local[i][0];\n            const\
    \ Size m=points_[i].multiplicity;\n            if (m==1) {\n                local[i]={jets[offsets_[i]]*weight};\n\
    \            } else {\n                Poly f=multiply(jets.subspan(offsets_[i],m),reciprocal(local[i],weight,m));\n\
    \                f.resize(m,zero_);\n                local[i]=shifted(f,zero_-points_[i].x);\n\
    \            }\n        }\n        return recover(1,0,size(),local);\n    }\n\
    };\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using namespace eez::daily;\n    using ntt998::mint;\n    using Tree=HermitePointTree<mint,decltype(&ntt998::convolution)>;\n\
    \    int n, x;\n    if (!(std::cin >> n)) return 0;\n    std::vector<mint> y(n);\n\
    \    std::vector<Tree::Point> p(n,Tree::Point{mint(0),1});\n    for (auto& e :\
    \ p) { std::cin >> x; e.x = x; }\n    for (auto& e : y) { std::cin >> x; e = x;\
    \ }\n    const Tree tree(p, mint(0), mint(1), ntt998::convolution);\n    const\
    \ auto result = tree.interpolate(y, [](mint a) { return a.inv(); });\n    for\
    \ (std::size_t i = 0; i < result.size(); ++i)\n        std::cout << result[i].val()\
    \ << (i + 1 == result.size() ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/polynomial_interpolation\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/fps/HermitePointTree.hpp\"\
    \n#include <iostream>\n#include <span>\n#include <vector>\n\nint main() {\n  \
    \  std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    using namespace\
    \ eez::daily;\n    using ntt998::mint;\n    using Tree=HermitePointTree<mint,decltype(&ntt998::convolution)>;\n\
    \    int n, x;\n    if (!(std::cin >> n)) return 0;\n    std::vector<mint> y(n);\n\
    \    std::vector<Tree::Point> p(n,Tree::Point{mint(0),1});\n    for (auto& e :\
    \ p) { std::cin >> x; e.x = x; }\n    for (auto& e : y) { std::cin >> x; e = x;\
    \ }\n    const Tree tree(p, mint(0), mint(1), ntt998::convolution);\n    const\
    \ auto result = tree.interpolate(y, [](mint a) { return a.inv(); });\n    for\
    \ (std::size_t i = 0; i < result.size(); ++i)\n        std::cout << result[i].val()\
    \ << (i + 1 == result.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/HermitePointTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
- /verify/verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp.html
title: verify/verify-yosupo-fps/hermite-polynomial-interpolation.test.cpp
---
