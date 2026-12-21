---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/poly_euclid.cpp
    title: tests/poly_euclid.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
    title: verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-inv-of-polynomials.test.cpp
    title: verify/verify-yosupo-fps/yosupo-inv-of-polynomials.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PolyEuclid.hpp
  bundledCode: "#line 2 \"fast/fps/PolyEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Exact field,\
    \ low coefficient first, empty zero. Conv(a,b) is an ordinary\n// full linear\
    \ convolution (not a cyclic or truncated product).\ntemplate<class F, class Conv>\n\
    class PolyEuclid {\npublic:\n    using Poly = std::vector<F>;\n    struct Bezout\
    \ { Poly gcd, x, y; };\nprivate:\n    struct Mat { Poly a, b, c, d; };\n    Conv\
    \ conv_;\n\n    static int len(const Poly& a) { return int(a.size()); }\n    static\
    \ void trim(Poly& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n    static void normalize(Poly& a) {\n        if (a.size() > INT_MAX/16)\
    \ throw std::length_error(\"PolyEuclid: size\");\n        trim(a);\n    }\n  \
    \  static void scale(Poly& a, F k) {\n        for (auto& x : a) x = x*k;\n   \
    \ }\n    static Poly sub(Poly a, const Poly& b) {\n        if (a.size() < b.size())\
    \ a.resize(b.size(), F(0));\n        for (int i = 0; i < len(b); ++i) a[i] = a[i]\
    \ - b[i];\n        trim(a);\n        return a;\n    }\n    static Poly add(Poly\
    \ a, const Poly& b) {\n        if (a.size() < b.size()) a.resize(b.size(), F(0));\n\
    \        for (int i = 0; i < len(b); ++i) a[i] = a[i] + b[i];\n        trim(a);\n\
    \        return a;\n    }\n    Poly product(const Poly& a, const Poly& b) const\
    \ {\n        if (a.empty() || b.empty()) return {};\n        if (std::min(len(a),\
    \ len(b)) <= 24) {\n            Poly c(a.size()+b.size()-1,F(0));\n          \
    \  for (int i = 0; i < len(a); ++i)\n                for (int j = 0; j < len(b);\
    \ ++j)\n                    c[i+j] = c[i+j] + a[i]*b[j];\n            return c;\n\
    \        }\n        Poly c = conv_(a,b);\n        if (c.size() != a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"PolyEuclid: convolution length\");\n\
    \        return c;\n    }\n    Poly reciprocal(const Poly& a, int count) const\
    \ {\n        Poly b{a[0].inv()};\n        for (int k = 1; k < count; k *= 2) {\n\
    \            int l = std::min(2*k,count);\n            Poly part(a.begin(),a.begin()+std::min(len(a),l));\n\
    \            Poly t = product(part,b);\n            t.resize(l,F(0));\n      \
    \      t.erase(t.begin(),t.begin()+k);\n            t = product(b,t);\n      \
    \      b.resize(l,F(0));\n            for (int i = k; i < l; ++i) b[i] = F(0)\
    \ - t[i-k];\n        }\n        return b;\n    }\n    std::pair<Poly,Poly> divmod(Poly\
    \ a, const Poly& b) const {\n        if (len(a) < len(b)) return {Poly{},std::move(a)};\n\
    \        int m = len(a)-len(b)+1;\n        Poly q;\n        if (std::min(m,len(b))\
    \ <= 48) {\n            F z = b.back().inv();\n            q.resize(m,F(0));\n\
    \            for (int i = m-1; i >= 0; --i) {\n                F k = a[i+len(b)-1]*z;\n\
    \                q[i] = k;\n                for (int j = 0; j < len(b); ++j) a[i+j]\
    \ = a[i+j] - b[j]*k;\n            }\n        } else {\n            Poly x(a.rbegin(),a.rbegin()+m);\n\
    \            Poly y(b.rbegin(),b.rbegin()+std::min(m,len(b)));\n            q\
    \ = product(x,reciprocal(y,m));\n            q.resize(m,F(0));\n            std::reverse(q.begin(),q.end());\n\
    \            Poly t = product(q,b);\n            for (int i = 0; i < len(b)-1;\
    \ ++i) a[i] = a[i] - t[i];\n        }\n        a.resize(b.size()-1,F(0));\n  \
    \      trim(a);\n        return {std::move(q),std::move(a)};\n    }\n\n    static\
    \ Mat identity() { return {Poly{F(1)}, {}, {}, Poly{F(1)}}; }\n    Poly dot(const\
    \ Poly& a, const Poly& b, const Poly& u, const Poly& v) const {\n        return\
    \ add(product(a,u),product(b,v));\n    }\n    void step(Mat& h, const Poly& q)\
    \ const {\n        h.a = sub(std::move(h.a),product(q,h.c));\n        h.b = sub(std::move(h.b),product(q,h.d));\n\
    \        h.a.swap(h.c);\n        h.b.swap(h.d);\n    }\n    Mat compose(const\
    \ Mat& l, const Mat& r) const {\n        return {dot(l.a,l.b,r.a,r.c),dot(l.a,l.b,r.b,r.d),\n\
    \                dot(l.c,l.d,r.a,r.c),dot(l.c,l.d,r.b,r.d)};\n    }\n    // Product\
    \ of Euclidean steps up to the first second remainder below h.\n    // While its\
    \ divisor has degree >= h the accumulated row degrees\n    // are <= n-h, so coefficients\
    \ of degree < 2h-n cannot affect a step.\n    Mat reduce(const Poly& a, const\
    \ Poly& b, int h) const {\n        if (len(b) <= h) return identity();\n     \
    \   int n = len(a)-1, discard = 2*h-n;\n        if (discard > 0) {\n         \
    \   Poly u(a.begin()+discard,a.end()), v(b.begin()+discard,b.end());\n       \
    \     return reduce(u,v,h-discard);\n        }\n        if (n <= 96) {\n     \
    \       Mat t = identity();\n            Poly u = a, v = b;\n            while\
    \ (len(v) > h) {\n                auto [q,r] = divmod(std::move(u),v);\n     \
    \           step(t,q);\n                u = std::move(v);\n                v =\
    \ std::move(r);\n            }\n            return t;\n        }\n        int\
    \ mid = (n+h+1)/2;\n        Mat t = reduce(a,b,mid);\n        Poly u = dot(t.a,t.b,a,b),\
    \ v = dot(t.c,t.d,a,b);\n        if (len(v) <= h) return t;\n        auto [q,r]\
    \ = divmod(std::move(u),v);\n        step(t,q);\n        if (len(r) <= h) return\
    \ t;\n        return compose(reduce(v,r,h),t);\n    }\n\npublic:\n    explicit\
    \ PolyEuclid(Conv conv) : conv_(std::move(conv)) {}\n    std::pair<Poly,Poly>\
    \ divide(Poly a, Poly b) const {\n        normalize(a);\n        normalize(b);\n\
    \        if (b.empty()) throw std::invalid_argument(\"PolyEuclid: zero divisor\"\
    );\n        return divmod(std::move(a),b);\n    }\n    Bezout extended(Poly a,\
    \ Poly b) const {\n        normalize(a);\n        normalize(b);\n        bool\
    \ swapped = len(a) < len(b);\n        if (swapped) a.swap(b);\n        if (a.empty())\
    \ return {};\n        Mat t = reduce(a,b,0);\n        Poly g = dot(t.a,t.b,a,b);\n\
    \        F z = g.back().inv();\n        scale(g,z);\n        scale(t.a,z);\n \
    \       scale(t.b,z);\n        if (swapped) t.a.swap(t.b);\n        return {std::move(g),std::move(t.a),std::move(t.b)};\n\
    \    }\n    std::optional<Poly> inverse(Poly a, Poly m) const {\n        normalize(a);\n\
    \        normalize(m);\n        if (m.empty()) throw std::invalid_argument(\"\
    PolyEuclid: zero modulus\");\n        if (m.size() == 1) return Poly{};\n    \
    \    auto eg = extended(std::move(a),m);\n        if (eg.gcd.size() != 1) return\
    \ std::nullopt;\n        return divmod(std::move(eg.x),m).second;\n    }\n   \
    \ // Reduced P/Q, Q monic, A*Q = P mod m; return nullopt if impossible.\n    std::optional<std::pair<Poly,Poly>>\
    \ reconstruct(Poly a, Poly m, int u, int v) const {\n        normalize(a);\n \
    \       normalize(m);\n        if (u < 0 || v < 0 || u >= len(m)-1 || v >= len(m)-1-u)\n\
    \            throw std::invalid_argument(\"PolyEuclid: reconstruction degrees\"\
    );\n        a = divmod(std::move(a),m).second;\n        Mat t = reduce(m,a,u+1);\n\
    \        Poly num = dot(t.c,t.d,m,a), den = std::move(t.d);\n        // Every\
    \ admissible answer is the same fraction by the degree bound.\n        // Cancellation\
    \ can lose the congruence, hence check it again.\n        Poly g = extended(num,den).gcd;\n\
    \        num = divmod(std::move(num),g).first;\n        den = divmod(std::move(den),g).first;\n\
    \        if (len(num) > u+1 || len(den) > v+1) return std::nullopt;\n        if\
    \ (!divmod(sub(product(a,den),num),m).second.empty()) return std::nullopt;\n \
    \       F z = den.back().inv();\n        scale(num,z);\n        scale(den,z);\n\
    \        return std::pair{std::move(num),std::move(den)};\n    }\n};\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PolyEuclid.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/PolyEuclid.hpp.html\n#include <algorithm>\n\
    #include <climits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Exact field, low coefficient\
    \ first, empty zero. Conv(a,b) is an ordinary\n// full linear convolution (not\
    \ a cyclic or truncated product).\ntemplate<class F, class Conv>\nclass PolyEuclid\
    \ {\npublic:\n    using Poly = std::vector<F>;\n    struct Bezout { Poly gcd,\
    \ x, y; };\nprivate:\n    struct Mat { Poly a, b, c, d; };\n    Conv conv_;\n\n\
    \    static int len(const Poly& a) { return int(a.size()); }\n    static void\
    \ trim(Poly& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n    static void normalize(Poly& a) {\n        if (a.size() > INT_MAX/16)\
    \ throw std::length_error(\"PolyEuclid: size\");\n        trim(a);\n    }\n  \
    \  static void scale(Poly& a, F k) {\n        for (auto& x : a) x = x*k;\n   \
    \ }\n    static Poly sub(Poly a, const Poly& b) {\n        if (a.size() < b.size())\
    \ a.resize(b.size(), F(0));\n        for (int i = 0; i < len(b); ++i) a[i] = a[i]\
    \ - b[i];\n        trim(a);\n        return a;\n    }\n    static Poly add(Poly\
    \ a, const Poly& b) {\n        if (a.size() < b.size()) a.resize(b.size(), F(0));\n\
    \        for (int i = 0; i < len(b); ++i) a[i] = a[i] + b[i];\n        trim(a);\n\
    \        return a;\n    }\n    Poly product(const Poly& a, const Poly& b) const\
    \ {\n        if (a.empty() || b.empty()) return {};\n        if (std::min(len(a),\
    \ len(b)) <= 24) {\n            Poly c(a.size()+b.size()-1,F(0));\n          \
    \  for (int i = 0; i < len(a); ++i)\n                for (int j = 0; j < len(b);\
    \ ++j)\n                    c[i+j] = c[i+j] + a[i]*b[j];\n            return c;\n\
    \        }\n        Poly c = conv_(a,b);\n        if (c.size() != a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"PolyEuclid: convolution length\");\n\
    \        return c;\n    }\n    Poly reciprocal(const Poly& a, int count) const\
    \ {\n        Poly b{a[0].inv()};\n        for (int k = 1; k < count; k *= 2) {\n\
    \            int l = std::min(2*k,count);\n            Poly part(a.begin(),a.begin()+std::min(len(a),l));\n\
    \            Poly t = product(part,b);\n            t.resize(l,F(0));\n      \
    \      t.erase(t.begin(),t.begin()+k);\n            t = product(b,t);\n      \
    \      b.resize(l,F(0));\n            for (int i = k; i < l; ++i) b[i] = F(0)\
    \ - t[i-k];\n        }\n        return b;\n    }\n    std::pair<Poly,Poly> divmod(Poly\
    \ a, const Poly& b) const {\n        if (len(a) < len(b)) return {Poly{},std::move(a)};\n\
    \        int m = len(a)-len(b)+1;\n        Poly q;\n        if (std::min(m,len(b))\
    \ <= 48) {\n            F z = b.back().inv();\n            q.resize(m,F(0));\n\
    \            for (int i = m-1; i >= 0; --i) {\n                F k = a[i+len(b)-1]*z;\n\
    \                q[i] = k;\n                for (int j = 0; j < len(b); ++j) a[i+j]\
    \ = a[i+j] - b[j]*k;\n            }\n        } else {\n            Poly x(a.rbegin(),a.rbegin()+m);\n\
    \            Poly y(b.rbegin(),b.rbegin()+std::min(m,len(b)));\n            q\
    \ = product(x,reciprocal(y,m));\n            q.resize(m,F(0));\n            std::reverse(q.begin(),q.end());\n\
    \            Poly t = product(q,b);\n            for (int i = 0; i < len(b)-1;\
    \ ++i) a[i] = a[i] - t[i];\n        }\n        a.resize(b.size()-1,F(0));\n  \
    \      trim(a);\n        return {std::move(q),std::move(a)};\n    }\n\n    static\
    \ Mat identity() { return {Poly{F(1)}, {}, {}, Poly{F(1)}}; }\n    Poly dot(const\
    \ Poly& a, const Poly& b, const Poly& u, const Poly& v) const {\n        return\
    \ add(product(a,u),product(b,v));\n    }\n    void step(Mat& h, const Poly& q)\
    \ const {\n        h.a = sub(std::move(h.a),product(q,h.c));\n        h.b = sub(std::move(h.b),product(q,h.d));\n\
    \        h.a.swap(h.c);\n        h.b.swap(h.d);\n    }\n    Mat compose(const\
    \ Mat& l, const Mat& r) const {\n        return {dot(l.a,l.b,r.a,r.c),dot(l.a,l.b,r.b,r.d),\n\
    \                dot(l.c,l.d,r.a,r.c),dot(l.c,l.d,r.b,r.d)};\n    }\n    // Product\
    \ of Euclidean steps up to the first second remainder below h.\n    // While its\
    \ divisor has degree >= h the accumulated row degrees\n    // are <= n-h, so coefficients\
    \ of degree < 2h-n cannot affect a step.\n    Mat reduce(const Poly& a, const\
    \ Poly& b, int h) const {\n        if (len(b) <= h) return identity();\n     \
    \   int n = len(a)-1, discard = 2*h-n;\n        if (discard > 0) {\n         \
    \   Poly u(a.begin()+discard,a.end()), v(b.begin()+discard,b.end());\n       \
    \     return reduce(u,v,h-discard);\n        }\n        if (n <= 96) {\n     \
    \       Mat t = identity();\n            Poly u = a, v = b;\n            while\
    \ (len(v) > h) {\n                auto [q,r] = divmod(std::move(u),v);\n     \
    \           step(t,q);\n                u = std::move(v);\n                v =\
    \ std::move(r);\n            }\n            return t;\n        }\n        int\
    \ mid = (n+h+1)/2;\n        Mat t = reduce(a,b,mid);\n        Poly u = dot(t.a,t.b,a,b),\
    \ v = dot(t.c,t.d,a,b);\n        if (len(v) <= h) return t;\n        auto [q,r]\
    \ = divmod(std::move(u),v);\n        step(t,q);\n        if (len(r) <= h) return\
    \ t;\n        return compose(reduce(v,r,h),t);\n    }\n\npublic:\n    explicit\
    \ PolyEuclid(Conv conv) : conv_(std::move(conv)) {}\n    std::pair<Poly,Poly>\
    \ divide(Poly a, Poly b) const {\n        normalize(a);\n        normalize(b);\n\
    \        if (b.empty()) throw std::invalid_argument(\"PolyEuclid: zero divisor\"\
    );\n        return divmod(std::move(a),b);\n    }\n    Bezout extended(Poly a,\
    \ Poly b) const {\n        normalize(a);\n        normalize(b);\n        bool\
    \ swapped = len(a) < len(b);\n        if (swapped) a.swap(b);\n        if (a.empty())\
    \ return {};\n        Mat t = reduce(a,b,0);\n        Poly g = dot(t.a,t.b,a,b);\n\
    \        F z = g.back().inv();\n        scale(g,z);\n        scale(t.a,z);\n \
    \       scale(t.b,z);\n        if (swapped) t.a.swap(t.b);\n        return {std::move(g),std::move(t.a),std::move(t.b)};\n\
    \    }\n    std::optional<Poly> inverse(Poly a, Poly m) const {\n        normalize(a);\n\
    \        normalize(m);\n        if (m.empty()) throw std::invalid_argument(\"\
    PolyEuclid: zero modulus\");\n        if (m.size() == 1) return Poly{};\n    \
    \    auto eg = extended(std::move(a),m);\n        if (eg.gcd.size() != 1) return\
    \ std::nullopt;\n        return divmod(std::move(eg.x),m).second;\n    }\n   \
    \ // Reduced P/Q, Q monic, A*Q = P mod m; return nullopt if impossible.\n    std::optional<std::pair<Poly,Poly>>\
    \ reconstruct(Poly a, Poly m, int u, int v) const {\n        normalize(a);\n \
    \       normalize(m);\n        if (u < 0 || v < 0 || u >= len(m)-1 || v >= len(m)-1-u)\n\
    \            throw std::invalid_argument(\"PolyEuclid: reconstruction degrees\"\
    );\n        a = divmod(std::move(a),m).second;\n        Mat t = reduce(m,a,u+1);\n\
    \        Poly num = dot(t.c,t.d,m,a), den = std::move(t.d);\n        // Every\
    \ admissible answer is the same fraction by the degree bound.\n        // Cancellation\
    \ can lose the congruence, hence check it again.\n        Poly g = extended(num,den).gcd;\n\
    \        num = divmod(std::move(num),g).first;\n        den = divmod(std::move(den),g).first;\n\
    \        if (len(num) > u+1 || len(den) > v+1) return std::nullopt;\n        if\
    \ (!divmod(sub(product(a,den),num),m).second.empty()) return std::nullopt;\n \
    \       F z = den.back().inv();\n        scale(num,z);\n        scale(den,z);\n\
    \        return std::pair{std::move(num),std::move(den)};\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/PolyEuclid.hpp
  requiredBy:
  - tests/poly_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-inv-of-polynomials.test.cpp
  - verify/verify-yosupo-fps/yosupo-division-of-polynomials.test.cpp
documentation_of: fast/fps/PolyEuclid.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u9AD8\u901F\u9664\u7B97\u30FB\u62E1\u5F35 gcd\u30FB\
  \u6709\u7406\u5FA9\u5143"
---

正確な体上の多項式を half-GCD で処理する。係数は低次から、空列は零。入力末尾の零は無視し、出力は末尾の零を除いた形。

## API

`eez::fast::PolyEuclid<F,Conv> pe(conv)`。 `Poly = std::vector<F>`。 `F` は 0・1、加減乗算、比較、非零元の `.inv()` を持つ正確な体。 `Conv` は const 呼び出しで **通常の全長線形畳み込み**を返す（非空の長さ $a,b$ に対し $a+b-1$ 要素、末尾の零も残す）。循環積や切り詰め積は不可。小積ではコールバックを呼ばず直接計算する。内部積が大きくなるので、コールバック自身の長さ上限にも注意。

| メソッド | 結果 |
| --- | --- |
| `divide(a,b)` | $a=bq+r$ かつ $\deg r<\deg b$ の `{q,r}` |
| `extended(a,b)` | `Bezout{gcd,x,y}`：モニックな gcd と $ax+by=\mathrm{gcd}$。両方が零なら 3 要素とも空 |
| `inverse(a,m)` | $a^{-1}\bmod m$ があれば最小次数の代表、なければ `nullopt`。非零定数法なら空多項式 |
| `reconstruct(a,m,u,v)` | $aQ\equiv P\pmod m$、$\deg P\le u,\deg Q\le v$、$Q$ モニック、$\gcd(P,Q)=\gcd(Q,m)=1$ の `{P,Q}`。なければ `nullopt` |

有理復元では $u,v\ge0$ かつ $u+v<\deg m$ が必要。零除数、零法、範囲違反、不正な畳み込みの長さは `std::invalid_argument`、入力の係数数が `INT_MAX/16` を超えると `std::length_error`。合成数の剰余環や近似浮動小数点には使えない。

```cpp
#include "fast/fps/PolyEuclid.hpp"
#include <cassert>
#include <vector>

struct Bit {
    int v;
    Bit(int n) : v(n & 1) {}
    Bit operator+(Bit b) const { return v ^ b.v; }
    Bit operator-(Bit b) const { return *this+b; }
    Bit operator*(Bit b) const { return v & b.v; }
    bool operator==(Bit b) const { return v == b.v; }
    Bit inv() const { assert(v); return *this; }
};

int main() {
    using P=std::vector<Bit>;
    const auto conv=[](const P& a,const P& b) {
        P c(a.size()+b.size()-1,0);
        for(std::size_t i=0;i<a.size();++i)
            for(std::size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    eez::fast::PolyEuclid<Bit,decltype(conv)> e(conv);
    auto z=e.inverse({1,1}, {0,0,0,1});
    assert((z == P{1,1,1}));
    auto f=e.reconstruct({1,1,1}, {0,0,0,1}, 0, 1);
    assert((f && f->first == P{1} && f->second == P{1,1}));
}
```

## 原理と計算量

除算の商は、最高次側を反転して級数逆元の Newton 倍化から得る。拡張 gcd では Euclid の各段を 2×2 多項式行列にし、次の余りの次数が目標を下回るまでの段をまとめる。

具体的に上の次数を $n=\deg u$、目標次数を任意に $h\in[0,n]$ とする。次数 $h$ 以上の除数を使う連続段で、商の次数和は次数降下を足した $n-h$ 以下。従って変換行列の行次数も高々 $n-h$。入力の次数 $2h-n$ 未満を捨てても、各商を決める係数に及ぶ誤差は次数 $h$ 未満。高位部分だけで最初の半分の行列を求め、全入力に適用する。その境界で 1 段進め、残りの半分を再帰して合成する。

復元では $a\bmod m$ から出発し、分子次数の上限で止まる余りと $a$ の Bézout 係数を候補にする。最後の除数の次数は $u+1$ 以上。そのため、停止した余りに対応する $a$ の係数の次数は $\deg m-(u+1)$ 以下（最後の余りが零でも、連続する商の次数和で同じ上界が成り立つ）。正しい候補があれば、これと $u+v<\deg m$ から交差差の次数は $\deg m$ 未満で、合同式から零なので同じ比を表す。任意の 2 解の交差差 $P_1Q_2-P_2Q_1$ は $m$ の倍数で次数が $\deg m$ 未満、従って零なので、既約かつモニックなら一意。候補の共通因子を取り除いた後にも合同式を再検査する。この時点で分母と法に共通因子があれば分子も割られ、既約性に反する。

長さ $n$ の畳み込み時間 $M(n)$ に対し、（$M(n)/n$ が非減少なら）除算は $O(M(n))$、拡張 gcd・逆元・復元は $O(M(n)\log n)$。作業領域は $O(n)$＋コールバックの作業領域。NTT 利用時の代表例はそれぞれ $O(n\log n)$ と $O(n\log^2n)$。

## 検証・計測

Library Checker の Division of Polynomials 35 件、Inv of Polynomials 18 件をローカルで照合。この 2 問は通常の除算・逆元のみを検証する。Bézout 恒等式、モニック gcd、有理復元は独立な直接計算と照合。オンライン提出はない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、法 998244353、3 シード中央値。密な次数 8,192 の拡張 gcd は約 0.172 s、二次の直接 Euclid は 0.695 s。次数 50,000 は約 1.40 s、ピーク約 7.1 MiB（恒等式照合を含む）、直接法は計測していない。次数 12 の 3,000 組では 14.2 ms 対 15.4 ms と近く、次数 8,000 と一次式の 10 組は 2.70 ms 対 1.94 ms で直接法が速い。法 $x^{2048}$ に対する構成済みの 6 復元は約 0.158 s。
