---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SparseAffineRangeSum.hpp
    title: "\u5DE8\u5927\u306A\u914D\u5217\u3078\u306E\u533A\u9593\u30A2\u30D5\u30A3\
      \u30F3\u5199\u50CF\u3068\u533A\u9593\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/range_affine_range_sum_large_array
    links:
    - https://judge.yosupo.jp/problem/range_affine_range_sum_large_array
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_affine_range_sum_large_array\"\
    \n#line 2 \"daily/data-structure/SparseAffineRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// The implicit array starts with a single uniform value.\ntemplate<class\
    \ T>\nclass SparseAffineRangeSum {\n    using I=std::uint32_t;\n    using U=std::uint64_t;\n\
    \    struct Affine {T a,b;};\n    using Tag=std::optional<Affine>;\n    struct\
    \ Node {T sum,fill;Tag lazy;I left=0,right=0;};\n    U n_;\n    T initial_;\n\
    \    std::vector<Node> nodes_;\n\n    static Affine compose(const Affine& newer,const\
    \ Affine& older){\n        return {newer.a*older.a,newer.a*older.b+newer.b};\n\
    \    }\n    static Tag join(const Tag& newer,const Tag& older){\n        return\
    \ newer&&older ? Tag(compose(*newer,*older)) : (newer?newer:older);\n    }\n \
    \   static T map(const Affine& f,const T& v,U len){return f.a*v+f.b*T(len);}\n\
    \    static T point(const Affine& f,const T& v){return f.a*v+f.b;}\n    I make(U\
    \ len,const T& fill){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"SparseAffineRangeSum nodes\");\n        nodes_.push_back({fill*T(len),fill,std::nullopt});return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    void cover(I p,U len,const Affine&\
    \ f){\n        auto& a=nodes_[p];\n        a.sum=map(f,a.sum,len);\n        if(a.left||a.right)a.lazy=join(Tag(f),a.lazy);\n\
    \        else a.fill=point(f,a.fill);\n    }\n    void push(I p,U left,U right){\n\
    \        auto& a=nodes_[p];\n        if(!a.lazy)return;\n        const auto f=*a.lazy;\n\
    \        if(a.left)cover(a.left,left,f);\n        if(a.right)cover(a.right,right,f);\n\
    \        a.fill=point(f,a.fill);a.lazy.reset();\n    }\n    I update(I p,U l,U\
    \ r,U a,U b,const Affine& f,const T& fill){\n        if(r<=a||b<=l)return p;\n\
    \        if(!p)p=make(r-l,fill);\n        if(a<=l&&r<=b){cover(p,r-l,f);return\
    \ p;}\n        const U m=l+(r-l)/2;\n        push(p,m-l,r-m);\n        T child_fill=nodes_[p].fill;\n\
    \        I x=update(nodes_[p].left,l,m,a,b,f,child_fill);\n        I y=update(nodes_[p].right,m,r,a,b,f,child_fill);\n\
    \        auto& q=nodes_[p];q.left=x;q.right=y;\n        q.sum=(x?nodes_[x].sum:child_fill*T(m-l))+(y?nodes_[y].sum:child_fill*T(r-m));\n\
    \        return p;\n    }\n    T read(I p,U l,U r,U a,U b,const Tag& carry,const\
    \ T& fill) const {\n        if(r<=a||b<=l)return T{};\n        if(!p||(!nodes_[p].left&&!nodes_[p].right)){\n\
    \            const auto& x=p?nodes_[p].fill:fill;\n            return (carry?point(*carry,x):x)*T((r<b?r:b)-(l>a?l:a));\n\
    \        }\n        const auto& x=nodes_[p];\n        if(a<=l&&r<=b)return carry?map(*carry,x.sum,r-l):x.sum;\n\
    \        auto c=join(carry,x.lazy);\n        U m=l+(r-l)/2;\n        return read(x.left,l,m,a,b,c,x.fill)+read(x.right,m,r,a,b,c,x.fill);\n\
    \    }\n    void check(U l,U r)const{if(l>r||r>n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ range\");}\n    I root_=0;\n\npublic:\n    explicit SparseAffineRangeSum(U n,T\
    \ initial=T{}):n_(n),initial_(std::move(initial)){\n        nodes_.push_back({T{},initial_,std::nullopt});\n\
    \    }\n    U size()const{return n_;}\n    std::size_t allocated_nodes()const{return\
    \ nodes_.size()-1;}\n    void apply(U l,U r,const T& a,const T& b){\n        check(l,r);if(l<r)root_=update(root_,0,n_,l,r,{a,b},initial_);\n\
    \    }\n    T sum(U l,U r)const{\n        check(l,r);\n        return l==r?T{}:read(root_,0,n_,l,r,std::nullopt,initial_);\n\
    \    }\n    T get(U i)const{\n        if(i>=n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp\"\
    \n#include <iostream>\nint main(){\n    std::ios::sync_with_stdio(false);\n  \
    \  std::cin.tie(nullptr);\n    using M=eez::daily::ModInt<998244353>;\n    std::uint64_t\
    \ n,q;\n    if(!(std::cin>>n>>q))return 0;\n    eez::daily::SparseAffineRangeSum<M>\
    \ s(n);\n    while(q--){\n        int type;std::uint64_t l,r;std::cin>>type>>l>>r;\n\
    \        if(type==0){M a,b;std::cin>>a>>b;s.apply(l,r,a,b);}\n        else std::cout<<s.sum(l,r)<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_affine_range_sum_large_array\"\
    \n#include \"../../daily/data-structure/SparseAffineRangeSum.hpp\"\n#include \"\
    ../../daily/math/ModInt.hpp\"\n#include <iostream>\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using M=eez::daily::ModInt<998244353>;\n    std::uint64_t\
    \ n,q;\n    if(!(std::cin>>n>>q))return 0;\n    eez::daily::SparseAffineRangeSum<M>\
    \ s(n);\n    while(q--){\n        int type;std::uint64_t l,r;std::cin>>type>>l>>r;\n\
    \        if(type==0){M a,b;std::cin>>a>>b;s.apply(l,r,a,b);}\n        else std::cout<<s.sum(l,r)<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/SparseAffineRangeSum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
---
