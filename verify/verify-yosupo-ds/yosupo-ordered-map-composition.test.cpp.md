---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OrderedFoldMap.hpp
    title: "\u672A\u767B\u9332\u30AD\u30FC\u3067\u4F5C\u308B\u9806\u5E8F\u4ED8\u304D\
      \u533A\u9593\u7A4D\u30DE\u30C3\u30D7"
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
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_composite
    links:
    - https://judge.yosupo.jp/problem/point_set_range_composite
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite\"\
    \n#line 2 \"daily/data-structure/OrderedFoldMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <memory>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class T,class Op,class Less=std::less<Key>>\nclass OrderedFoldMap {\n  \
    \  using S=std::size_t;\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n\
    \    struct Node{\n        Key key;\n        T value,fold;\n        std::uint64_t\
    \ priority;\n        S size=1;\n        Ptr left,right;\n        Node(Key k,T\
    \ v,std::uint64_t p):key(std::move(k)),value(std::move(v)),fold(value),priority(p){}\n\
    \    };\n    Ptr root_;\n    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n   \
    \     auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    static S count(const Ptr& p){return p?p->size:0;}\n    const T& fold(const\
    \ Ptr& p) const{return p?p->fold:id_;}\n    void pull(Node& p){\n        p.size=1+count(p.left)+count(p.right);\n\
    \        p.fold=op_(op_(fold(p.left),p.value),fold(p.right));\n    }\n    template<bool\
    \ Left>\n    void rotate(Ptr& p){\n        auto& side=Left?p->left:p->right;\n\
    \        auto q=std::move(side);\n        auto& other=Left?q->right:q->left;\n\
    \        side=std::move(other);\n        pull(*p);\n        other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    void edit(Ptr& p,Key& key,T& value){\n        if(!p){p=std::make_unique<Node>(std::move(key),std::move(value),priority());return;}\n\
    \        if(less_(key,p->key)){edit(p->left,key,value);if(p->left->priority<p->priority)rotate<true>(p);}\n\
    \        else if(less_(p->key,key)){edit(p->right,key,value);if(p->right->priority<p->priority)rotate<false>(p);}\n\
    \        else p->value=std::move(value);\n        pull(*p);\n    }\n    Ptr join(Ptr\
    \ a,Ptr b) {\n        if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=join(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=join(std::move(a),std::move(b->left));pull(*b);return b;\n\
    \    }\n    bool erase(Ptr& p,const Key& key){\n        if(!p)return false;\n\
    \        bool erased;\n        if(less_(key,p->key))erased=erase(p->left,key);\n\
    \        else if(less_(p->key,key))erased=erase(p->right,key);\n        else{p=join(std::move(p->left),std::move(p->right));return\
    \ true;}\n        if(erased)pull(*p);\n        return erased;\n    }\n    T before(const\
    \ Ptr& p,const Key& key) const {\n        if(!p)return id_;\n        if(!less_(p->key,key))return\
    \ before(p->left,key);\n        return op_(op_(fold(p->left),p->value),before(p->right,key));\n\
    \    }\n    T from(const Ptr& p,const Key& key) const {\n        if(!p)return\
    \ id_;\n        if(less_(p->key,key))return from(p->right,key);\n        return\
    \ op_(from(p->left,key),op_(p->value,fold(p->right)));\n    }\n\npublic:\n   \
    \ explicit OrderedFoldMap(T id,Op op,Less less={},std::uint64_t seed=0x5576c9538f712eabULL)\n\
    \        :id_(std::move(id)),op_(std::move(op)),less_(std::move(less)),seed_(seed){}\n\
    \    void set(Key key,T value){edit(root_,key,value);}\n    bool erase(const Key&\
    \ key){return erase(root_,key);}\n    const T* find(const Key& key) const {\n\
    \        const Node* p=root_.get();\n        while(p) {\n            if(less_(key,p->key))p=p->left.get();\n\
    \            else if(less_(p->key,key))p=p->right.get();\n            else return\
    \ &p->value;\n        }\n        return nullptr;\n    }\n    S size() const {return\
    \ count(root_);}\n    S order_of_key(const Key& key) const {\n        S seen=0;const\
    \ Node* p=root_.get();\n        while(p) {\n            if(less_(p->key,key)){seen+=1+count(p->left);p=p->right.get();}\n\
    \            else p=p->left.get();\n        }\n        return seen;\n    }\n \
    \   std::optional<std::pair<Key,T>> kth(S i) const {\n        auto p=root_.get();\n\
    \        while(p){\n            S left=count(p->left);\n            if(i==left)return\
    \ std::pair<Key,T>{p->key,p->value};\n            if(i<left)p=p->left.get();\n\
    \            else{i-=left+1;p=p->right.get();}\n        }\n        return std::nullopt;\n\
    \    }\n    T range_fold(const Key& lo,const Key& hi) const {\n        if(!less_(lo,hi))return\
    \ id_;\n        auto p=root_.get();\n        while(p){\n            if(less_(p->key,lo))p=p->right.get();\n\
    \            else if(!less_(p->key,hi))p=p->left.get();\n            else return\
    \ op_(from(p->left,lo),op_(p->value,before(p->right,hi)));\n        }\n      \
    \  return id_;\n    }\n    T all_fold() const {return fold(root_);}\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#line 7 \"daily/math/ExtendedGcd.hpp\"\
    \n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t\
    \ gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a, std::int64_t b)\
    \ {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using M=eez::daily::ModInt<998244353>;\n    using F=std::pair<M,M>;\n   \
    \ auto combine=[](F left,F right){return F{right.first*left.first,right.first*left.second+right.second};};\n\
    \    eez::daily::OrderedFoldMap<int,F,decltype(combine)> table({1,0},combine);\n\
    \    int n,q;\n    if(!(std::cin>>n>>q))return 0;\n    for(int i=0;i<n;++i){F\
    \ f;std::cin>>f.first>>f.second;table.set(i,f);}\n    while(q--){\n        int\
    \ t;std::cin>>t;\n        if(!t){int i;F f;std::cin>>i>>f.first>>f.second;table.set(i,f);}\n\
    \        else{int l,r;M x;std::cin>>l>>r>>x;auto [a,b]=table.range_fold(l,r);std::cout<<a*x+b<<'\\\
    n';}\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite\"\
    \n#include \"../../daily/data-structure/OrderedFoldMap.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <iostream>\n#include <utility>\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using M=eez::daily::ModInt<998244353>;\n    using\
    \ F=std::pair<M,M>;\n    auto combine=[](F left,F right){return F{right.first*left.first,right.first*left.second+right.second};};\n\
    \    eez::daily::OrderedFoldMap<int,F,decltype(combine)> table({1,0},combine);\n\
    \    int n,q;\n    if(!(std::cin>>n>>q))return 0;\n    for(int i=0;i<n;++i){F\
    \ f;std::cin>>f.first>>f.second;table.set(i,f);}\n    while(q--){\n        int\
    \ t;std::cin>>t;\n        if(!t){int i;F f;std::cin>>i>>f.first>>f.second;table.set(i,f);}\n\
    \        else{int l,r;M x;std::cin>>l>>r>>x;auto [a,b]=table.range_fold(l,r);std::cout<<a*x+b<<'\\\
    n';}\n    }\n}\n"
  dependsOn:
  - daily/data-structure/OrderedFoldMap.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
---
