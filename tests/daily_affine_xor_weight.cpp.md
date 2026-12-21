---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/AffineXorWeightDistribution.hpp
    title: "\u30A2\u30D5\u30A3\u30F3 XOR \u7A7A\u9593\u306E\u30CF\u30DF\u30F3\u30B0\
      \u91CD\u307F\u5206\u5E03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/AffineXorWeightDistribution.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorWeightDistribution.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace xor_weight_detail\
    \ {\n\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\n// Arithmetic modulo 2^128\
    \ for signed 64-by-32-bit products.\nstruct Sum {\n    U lo=0,hi=0;\n    void\
    \ add_product(I a,I b) noexcept {\n        const U x=static_cast<U>(a<0?-a:a),y=static_cast<U>(b<0?-b:b);\n\
    \        const U p0=(x&0xffffffffULL)*y,p1=(x>>32)*y;\n        const U low=p0+(p1<<32),high=(p1>>32)+(low<p0);\n\
    \        if ((a<0)==(b<0)) {\n            const U next=lo+low;\n            hi+=high+(next<lo);\n\
    \            lo=next;\n        } else {\n            hi-=high+(lo<low);\n    \
    \        lo-=low;\n        }\n    }\n    U divided(unsigned shift) const noexcept\
    \ {\n        return shift?(lo>>shift)|(hi<<(64-shift)):lo;\n    }\n};\n\ntemplate<class\
    \ Callback>\nvoid gray(std::span<const U> basis,U x,Callback visit) {\n    visit(x);\n\
    \    for (U i=1;i<(U{1}<<basis.size());++i) {\n        x^=basis[std::countr_zero(i)];\n\
    \        visit(x);\n    }\n}\n\n} // namespace xor_weight_detail\n\n// Result[k]\
    \ counts distinct vectors of weight k in offset XOR span(generators).\ninline\
    \ std::vector<std::uint64_t> affine_xor_weight_distribution(\n        unsigned\
    \ width,std::span<const std::uint64_t> generators,\n        std::uint64_t offset=0,unsigned\
    \ max_enumeration_bits=22) {\n    using namespace xor_weight_detail;\n    if (width>64||(width<64&&(offset>>width)))\
    \ throw std::invalid_argument(\"XOR weight width\");\n    std::array<U,64> pivots{};\n\
    \    std::vector<U> basis;\n    for (auto x:generators) {\n        if (width<64&&(x>>width))\
    \ throw std::invalid_argument(\"XOR generator does not fit\");\n        while\
    \ (x) {\n            const auto i=std::bit_width(x)-1;\n            if (pivots[i])\
    \ x^=pivots[i];\n            else { pivots[i]=x;basis.push_back(x);break; }\n\
    \        }\n    }\n    const auto rank=static_cast<unsigned>(basis.size()),codim=width-rank;\n\
    \    if ((rank<codim?rank:codim)>max_enumeration_bits)\n        throw std::length_error(\"\
    XOR weight enumeration budget\");\n    std::vector<U> result(width+1);\n    if\
    \ (rank<=codim) {\n        gray(basis,offset,[&](U x){++result[std::popcount(x)];});\n\
    \        return result;\n    }\n\n    std::vector<U> dual;\n    for (unsigned\
    \ i=0;i<width;++i) if (!pivots[i]) {\n        U x=U{1}<<i;\n        for (unsigned\
    \ j=0;j<width;++j)\n            if (pivots[j]&&std::popcount(pivots[j]&x)%2) x^=U{1}<<j;\n\
    \        dual.push_back(x);\n    }\n    std::array<I,65> signed_counts{},row{};\n\
    \    gray(dual,0,[&](U x){\n        signed_counts[std::popcount(x)]+=std::popcount(x&offset)%2?-1:1;\n\
    \    });\n    // row[j] = [z^j](1-z)^i (1+z)^(width-i) for the current dual weight\
    \ i.\n    row[0]=1;\n    for (unsigned i=1;i<=width;++i)\n        for (unsigned\
    \ j=i;j>0;--j) row[j]+=row[j-1];\n    std::array<Sum,65> sums{};\n    for (unsigned\
    \ i=0;i<=width;++i) {\n        if (signed_counts[i])\n            for (unsigned\
    \ j=0;j<=width;++j) sums[j].add_product(row[j],signed_counts[i]);\n        if\
    \ (i==width) break;\n        auto previous=row[0];\n        for (unsigned j=1;j<=width;++j)\
    \ {\n            const auto old=row[j];\n            row[j]=row[j]-previous-row[j-1];\n\
    \            previous=old;\n        }\n    }\n    for (unsigned j=0;j<=width;++j)\
    \ result[j]=sums[j].divided(codim);\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_affine_xor_weight.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <random>\n#include <set>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing V=std::vector<U>;\n\nstatic V binom(unsigned n)\
    \ {\n    V b(n+1);b[0]=1;\n    for (unsigned i=1;i<=n;++i)\n        for (unsigned\
    \ j=i;j>0;--j) b[j]+=b[j-1];\n    return b;\n}\n\nint main() {\n    std::mt19937_64\
    \ rng(75694701);\n    for (int z=0;z<2700;++z) {\n        const unsigned width=rng()%13;\n\
    \        const U mask=(U{1}<<width)-1;\n        const U offset=rng()&mask;\n \
    \       V g(rng()%19);\n        for (auto& x:g) x=rng()&mask;\n        std::set<U>\
    \ span{offset};\n        for (const auto x:g) {\n            const V old(span.begin(),span.end());\n\
    \            for (const auto y:old) span.insert(x^y);\n        }\n        V brute(width+1);\n\
    \        for (const auto x:span) ++brute[std::popcount(x)];\n        assert(affine_xor_weight_distribution(width,g,offset)==brute);\n\
    \    }\n    V full;\n    for (unsigned i=0;i<64;++i) full.push_back(U{1}<<i);\n\
    \    assert(affine_xor_weight_distribution(64,full,~U{0})==binom(64));\n    V\
    \ even;\n    for (unsigned i=1;i<64;++i) even.push_back(U{1}|(U{1}<<i));\n   \
    \ for (U offset:{U{0},U{1},U{1}<<63}) {\n        auto brute=binom(64);\n     \
    \   for (unsigned j=0;j<=64;++j) if (j%2!=std::popcount(offset)%2U) brute[j]=0;\n\
    \        assert(affine_xor_weight_distribution(64,even,offset)==brute);\n    }\n\
    \    // Independent product of local binomial lists for blocks of fixed parity.\n\
    \    for (int z=0;z<550;++z) {\n        std::array<unsigned,64> positions{};\n\
    \        for (unsigned i=0;i<64;++i) positions[i]=i;\n        std::shuffle(positions.begin(),positions.end(),rng);\n\
    \        const U offset=rng();\n        unsigned cursor=0;\n        V g,poly{1};\n\
    \        while (cursor<64) {\n            const unsigned len=std::min(3+static_cast<unsigned>(rng()%16),64-cursor);\n\
    \            const auto first=U{1}<<positions[cursor];\n            auto parity=std::popcount(first&offset)%2;\n\
    \            for (unsigned j=1;j<len;++j) {\n                const auto bit=U{1}<<positions[cursor+j];\n\
    \                parity^=std::popcount(bit&offset)%2;\n                g.push_back(first|bit);\n\
    \            }\n            auto b=binom(len);\n            for (unsigned j=0;j<=len;++j)\
    \ if (j%2!=static_cast<unsigned>(parity)) b[j]=0;\n            V next(poly.size()+len);\n\
    \            for (std::size_t i=0;i<poly.size();++i)\n                for (unsigned\
    \ j=0;j<=len;++j) next[i+j]+=poly[i]*b[j];\n            poly.swap(next);\n   \
    \         cursor+=len;\n        }\n        assert(affine_xor_weight_distribution(64,g,offset)==poly);\n\
    \    }\n    // Deficit 21 forces substantial signed intermediate sums without\
    \ 128-bit compiler extensions.\n    V fixed;\n    for (unsigned i=21;i<64;++i)\
    \ fixed.push_back(U{1}<<i);\n    for (U offset:{U{0},U{1},(U{1}<<21)-1}) {\n \
    \       V expected(65);\n        const auto b=binom(43);\n        std::copy(b.begin(),b.end(),expected.begin()+std::popcount(offset));\n\
    \        assert(affine_xor_weight_distribution(64,fixed,offset)==expected);\n\
    \    }\n    assert(affine_xor_weight_distribution(0,{})==V{1});\n    try { (void)affine_xor_weight_distribution(16,std::span<const\
    \ U>(full.data(),8),0,7);assert(false); }\n    catch (const std::length_error&)\
    \ {}\n    try { (void)affine_xor_weight_distribution(8,V{256});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)affine_xor_weight_distribution(65,{});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/AffineXorWeightDistribution.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <random>\n#include <set>\n\nusing\
    \ namespace eez::daily;\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\nstatic\
    \ V binom(unsigned n) {\n    V b(n+1);b[0]=1;\n    for (unsigned i=1;i<=n;++i)\n\
    \        for (unsigned j=i;j>0;--j) b[j]+=b[j-1];\n    return b;\n}\n\nint main()\
    \ {\n    std::mt19937_64 rng(75694701);\n    for (int z=0;z<2700;++z) {\n    \
    \    const unsigned width=rng()%13;\n        const U mask=(U{1}<<width)-1;\n \
    \       const U offset=rng()&mask;\n        V g(rng()%19);\n        for (auto&\
    \ x:g) x=rng()&mask;\n        std::set<U> span{offset};\n        for (const auto\
    \ x:g) {\n            const V old(span.begin(),span.end());\n            for (const\
    \ auto y:old) span.insert(x^y);\n        }\n        V brute(width+1);\n      \
    \  for (const auto x:span) ++brute[std::popcount(x)];\n        assert(affine_xor_weight_distribution(width,g,offset)==brute);\n\
    \    }\n    V full;\n    for (unsigned i=0;i<64;++i) full.push_back(U{1}<<i);\n\
    \    assert(affine_xor_weight_distribution(64,full,~U{0})==binom(64));\n    V\
    \ even;\n    for (unsigned i=1;i<64;++i) even.push_back(U{1}|(U{1}<<i));\n   \
    \ for (U offset:{U{0},U{1},U{1}<<63}) {\n        auto brute=binom(64);\n     \
    \   for (unsigned j=0;j<=64;++j) if (j%2!=std::popcount(offset)%2U) brute[j]=0;\n\
    \        assert(affine_xor_weight_distribution(64,even,offset)==brute);\n    }\n\
    \    // Independent product of local binomial lists for blocks of fixed parity.\n\
    \    for (int z=0;z<550;++z) {\n        std::array<unsigned,64> positions{};\n\
    \        for (unsigned i=0;i<64;++i) positions[i]=i;\n        std::shuffle(positions.begin(),positions.end(),rng);\n\
    \        const U offset=rng();\n        unsigned cursor=0;\n        V g,poly{1};\n\
    \        while (cursor<64) {\n            const unsigned len=std::min(3+static_cast<unsigned>(rng()%16),64-cursor);\n\
    \            const auto first=U{1}<<positions[cursor];\n            auto parity=std::popcount(first&offset)%2;\n\
    \            for (unsigned j=1;j<len;++j) {\n                const auto bit=U{1}<<positions[cursor+j];\n\
    \                parity^=std::popcount(bit&offset)%2;\n                g.push_back(first|bit);\n\
    \            }\n            auto b=binom(len);\n            for (unsigned j=0;j<=len;++j)\
    \ if (j%2!=static_cast<unsigned>(parity)) b[j]=0;\n            V next(poly.size()+len);\n\
    \            for (std::size_t i=0;i<poly.size();++i)\n                for (unsigned\
    \ j=0;j<=len;++j) next[i+j]+=poly[i]*b[j];\n            poly.swap(next);\n   \
    \         cursor+=len;\n        }\n        assert(affine_xor_weight_distribution(64,g,offset)==poly);\n\
    \    }\n    // Deficit 21 forces substantial signed intermediate sums without\
    \ 128-bit compiler extensions.\n    V fixed;\n    for (unsigned i=21;i<64;++i)\
    \ fixed.push_back(U{1}<<i);\n    for (U offset:{U{0},U{1},(U{1}<<21)-1}) {\n \
    \       V expected(65);\n        const auto b=binom(43);\n        std::copy(b.begin(),b.end(),expected.begin()+std::popcount(offset));\n\
    \        assert(affine_xor_weight_distribution(64,fixed,offset)==expected);\n\
    \    }\n    assert(affine_xor_weight_distribution(0,{})==V{1});\n    try { (void)affine_xor_weight_distribution(16,std::span<const\
    \ U>(full.data(),8),0,7);assert(false); }\n    catch (const std::length_error&)\
    \ {}\n    try { (void)affine_xor_weight_distribution(8,V{256});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)affine_xor_weight_distribution(65,{});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/AffineXorWeightDistribution.hpp
  isVerificationFile: false
  path: tests/daily_affine_xor_weight.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_affine_xor_weight.cpp
layout: document
redirect_from:
- /library/tests/daily_affine_xor_weight.cpp
- /library/tests/daily_affine_xor_weight.cpp.html
title: tests/daily_affine_xor_weight.cpp
---
