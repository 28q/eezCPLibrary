---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/AffineXorMap.hpp
    title: "\u30D3\u30C3\u30C8\u5217\u4E0A\u306E\u30A2\u30D5\u30A3\u30F3 XOR \u5199\
      \u50CF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorMap.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass AffineXorMap {\n    using U=std::uint64_t;\n \
    \   std::vector<U> columns_;\n    U offset_;\n\n    bool fits(U x) const noexcept\
    \ { return width()==64||(x>>width())==0; }\n    U linear(U x) const noexcept {\n\
    \        U y=0;\n        for (;x;x&=x-1) y^=columns_[std::countr_zero(x)];\n \
    \       return y;\n    }\n\n    struct Reduction {\n        std::array<U,64> pivot{},source{};\n\
    \        std::size_t rank=0;\n    };\n\n    Reduction reduce() const noexcept\
    \ {\n        Reduction r;\n        for (std::size_t i=0;i<width();++i) {\n   \
    \         U x=columns_[i],witness=U{1}<<i;\n            while (x) {\n        \
    \        const auto p=std::bit_width(x)-1;\n                if (r.pivot[p]) {\
    \ x^=r.pivot[p];witness^=r.source[p]; }\n                else { r.pivot[p]=x;r.source[p]=witness;++r.rank;break;\
    \ }\n            }\n        }\n        return r;\n    }\n\npublic:\n    // columns[i]\
    \ is the image of the i-th one-hot bit under the linear part.\n    explicit AffineXorMap(std::vector<U>\
    \ columns,U offset=0):\n        columns_(std::move(columns)),offset_(offset) {\n\
    \        if (width()>64||!fits(offset_)) throw std::invalid_argument(\"invalid\
    \ XOR map width or offset\");\n        for (const auto x:columns_) if (!fits(x))\
    \ throw std::invalid_argument(\"XOR map column outside width\");\n    }\n\n  \
    \  static AffineXorMap identity(std::size_t width) {\n        if (width>64) throw\
    \ std::invalid_argument(\"invalid XOR map width\");\n        std::vector<U> images(width);\n\
    \        for (std::size_t i=0;i<width;++i) images[i]=U{1}<<i;\n        return\
    \ AffineXorMap(std::move(images));\n    }\n\n    std::size_t width() const noexcept\
    \ { return columns_.size(); }\n    U offset() const noexcept { return offset_;\
    \ }\n    const auto& columns() const noexcept { return columns_; }\n\n    U apply(U\
    \ x) const {\n        if (!fits(x)) throw std::out_of_range(\"XOR map argument\
    \ outside width\");\n        return linear(x)^offset_;\n    }\n\n    // this.compose(inner).apply(x)\
    \ == this->apply(inner.apply(x)).\n    AffineXorMap compose(const AffineXorMap&\
    \ inner) const {\n        if (width()!=inner.width()) throw std::invalid_argument(\"\
    XOR map widths differ\");\n        std::vector<U> images;\n        images.reserve(width());\n\
    \        for (const auto x:inner.columns_) images.push_back(linear(x));\n    \
    \    return AffineXorMap(std::move(images),linear(inner.offset_)^offset_);\n \
    \   }\n\n    AffineXorMap power(U k) const {\n        auto result=identity(width()),base=*this;\n\
    \        while (k) {\n            if (k&1) result=result.compose(base);\n    \
    \        k>>=1;\n            if (k) base=base.compose(base);\n        }\n    \
    \    return result;\n    }\n\n    std::size_t rank() const noexcept { return reduce().rank;\
    \ }\n\n    std::optional<AffineXorMap> inverse() const {\n        const auto r=reduce();\n\
    \        if (r.rank!=width()) return std::nullopt;\n        std::vector<U> images(width());\n\
    \        for (std::size_t i=0;i<width();++i) {\n            U x=U{1}<<i;\n   \
    \         while (x) {\n                const auto p=std::bit_width(x)-1;\n   \
    \             x^=r.pivot[p];\n                images[i]^=r.source[p];\n      \
    \      }\n        }\n        AffineXorMap inv(std::move(images));\n        inv.offset_=inv.linear(offset_);\n\
    \        return inv;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_affine_xor_map.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n#include <set>\n\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\
    \nstatic U direct(const V& columns,U off,U x) {\n    for (std::size_t i=0;i<columns.size();++i)\
    \ if ((x>>i)&1) off^=columns[i];\n    return off;\n}\n\nint main() {\n    for\
    \ (unsigned n=0;n<=3;++n) {\n        const auto width=U{1}<<n,mask=width-1;\n\
    \        const auto total=U{1}<<(n*(n+1));\n        for (U spec=0;spec<total;++spec)\
    \ {\n            U bits=spec;\n            V columns(n);\n            for (auto&\
    \ c:columns) { c=bits&mask;bits>>=n; }\n            const U off=bits;\n      \
    \      const AffineXorMap map(columns,off);\n            std::set<U> image;\n\
    \            const auto k=spec%27;\n            const auto iterate=map.power(k);\n\
    \            for (U x=0;x<width;++x) {\n                const auto y=direct(columns,off,x);\n\
    \                image.insert(y);\n                assert(map.apply(x)==y);\n\
    \                U current=x;\n                for (U i=0;i<k;++i) current=direct(columns,off,current);\n\
    \                assert(iterate.apply(x)==current);\n            }\n         \
    \   assert(map.rank()==static_cast<std::size_t>(std::bit_width(image.size())-1));\n\
    \            const auto inv=map.inverse();\n            assert(bool(inv)==(image.size()==width));\n\
    \            if (inv) for (U x=0;x<width;++x) {\n                assert(inv->apply(map.apply(x))==x);\n\
    \                assert(map.apply(inv->apply(x))==x);\n            }\n       \
    \ }\n    }\n    std::mt19937_64 rng(757821);\n    for (unsigned z=0;z<500;++z)\
    \ {\n        const unsigned n=1+rng()%64;\n        const U mask=n==64?~U{0}:(U{1}<<n)-1;\n\
    \        auto c=AffineXorMap::identity(n).columns();\n        for (unsigned q=0;q<3*n;++q)\
    \ {\n            const auto i=rng()%n,j=rng()%n;\n            if (i!=j) c[i]^=c[j];\n\
    \        }\n        V b(n);\n        for (auto& x:b) x=rng()&mask;\n        const\
    \ auto oa=rng()&mask,ob=rng()&mask;\n        const AffineXorMap a(c,oa),d(b,ob);\n\
    \        const auto inv=a.inverse();\n        const auto compose=a.compose(d);\n\
    \        assert(inv&&a.rank()==n);\n        for (unsigned j=0;j<20;++j) {\n  \
    \          const U x=rng()&mask;\n            assert(inv->apply(direct(c,oa,x))==x);\n\
    \            assert(compose.apply(x)==direct(c,oa,direct(b,ob,x)));\n        }\n\
    \        c.front()=0;\n        assert(!AffineXorMap(c,oa).inverse());\n    }\n\
    \    V rotated(64);\n    for (unsigned i=0;i<64;++i) rotated[i]=std::rotl(U{1}<<i,1);\n\
    \    const AffineXorMap rotor(rotated,1);\n    for (U k:{U{0},U{1},U{64},U{65},(U{1}<<63),std::numeric_limits<U>::max()})\
    \ {\n        const U periods=k/64,steps=k%64,x=rng();\n        U expected=std::rotl(x,static_cast<int>(steps));\n\
    \        if (periods%2) expected^=~U{0};\n        for (U i=0;i<steps;++i) expected^=U{1}<<i;\n\
    \        assert(rotor.power(k).apply(x)==expected);\n    }\n    try { (void)AffineXorMap({2});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)AffineXorMap::identity(65);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)AffineXorMap({1}).apply(2);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    try { (void)AffineXorMap({1}).compose(AffineXorMap({1,2}));assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/AffineXorMap.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n#include <set>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing V=std::vector<U>;\n\nstatic U direct(const V& columns,U\
    \ off,U x) {\n    for (std::size_t i=0;i<columns.size();++i) if ((x>>i)&1) off^=columns[i];\n\
    \    return off;\n}\n\nint main() {\n    for (unsigned n=0;n<=3;++n) {\n     \
    \   const auto width=U{1}<<n,mask=width-1;\n        const auto total=U{1}<<(n*(n+1));\n\
    \        for (U spec=0;spec<total;++spec) {\n            U bits=spec;\n      \
    \      V columns(n);\n            for (auto& c:columns) { c=bits&mask;bits>>=n;\
    \ }\n            const U off=bits;\n            const AffineXorMap map(columns,off);\n\
    \            std::set<U> image;\n            const auto k=spec%27;\n         \
    \   const auto iterate=map.power(k);\n            for (U x=0;x<width;++x) {\n\
    \                const auto y=direct(columns,off,x);\n                image.insert(y);\n\
    \                assert(map.apply(x)==y);\n                U current=x;\n    \
    \            for (U i=0;i<k;++i) current=direct(columns,off,current);\n      \
    \          assert(iterate.apply(x)==current);\n            }\n            assert(map.rank()==static_cast<std::size_t>(std::bit_width(image.size())-1));\n\
    \            const auto inv=map.inverse();\n            assert(bool(inv)==(image.size()==width));\n\
    \            if (inv) for (U x=0;x<width;++x) {\n                assert(inv->apply(map.apply(x))==x);\n\
    \                assert(map.apply(inv->apply(x))==x);\n            }\n       \
    \ }\n    }\n    std::mt19937_64 rng(757821);\n    for (unsigned z=0;z<500;++z)\
    \ {\n        const unsigned n=1+rng()%64;\n        const U mask=n==64?~U{0}:(U{1}<<n)-1;\n\
    \        auto c=AffineXorMap::identity(n).columns();\n        for (unsigned q=0;q<3*n;++q)\
    \ {\n            const auto i=rng()%n,j=rng()%n;\n            if (i!=j) c[i]^=c[j];\n\
    \        }\n        V b(n);\n        for (auto& x:b) x=rng()&mask;\n        const\
    \ auto oa=rng()&mask,ob=rng()&mask;\n        const AffineXorMap a(c,oa),d(b,ob);\n\
    \        const auto inv=a.inverse();\n        const auto compose=a.compose(d);\n\
    \        assert(inv&&a.rank()==n);\n        for (unsigned j=0;j<20;++j) {\n  \
    \          const U x=rng()&mask;\n            assert(inv->apply(direct(c,oa,x))==x);\n\
    \            assert(compose.apply(x)==direct(c,oa,direct(b,ob,x)));\n        }\n\
    \        c.front()=0;\n        assert(!AffineXorMap(c,oa).inverse());\n    }\n\
    \    V rotated(64);\n    for (unsigned i=0;i<64;++i) rotated[i]=std::rotl(U{1}<<i,1);\n\
    \    const AffineXorMap rotor(rotated,1);\n    for (U k:{U{0},U{1},U{64},U{65},(U{1}<<63),std::numeric_limits<U>::max()})\
    \ {\n        const U periods=k/64,steps=k%64,x=rng();\n        U expected=std::rotl(x,static_cast<int>(steps));\n\
    \        if (periods%2) expected^=~U{0};\n        for (U i=0;i<steps;++i) expected^=U{1}<<i;\n\
    \        assert(rotor.power(k).apply(x)==expected);\n    }\n    try { (void)AffineXorMap({2});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)AffineXorMap::identity(65);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)AffineXorMap({1}).apply(2);assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    try { (void)AffineXorMap({1}).compose(AffineXorMap({1,2}));assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/AffineXorMap.hpp
  isVerificationFile: false
  path: tests/daily_affine_xor_map.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_affine_xor_map.cpp
layout: document
redirect_from:
- /library/tests/daily_affine_xor_map.cpp
- /library/tests/daily_affine_xor_map.cpp.html
title: tests/daily_affine_xor_map.cpp
---
