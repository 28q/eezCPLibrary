---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/WidePrefixSum.hpp
    title: "\u7B26\u53F7\u306A\u3057\u6574\u6570\u5217\u306E\u70B9\u52A0\u7B97\u30FB\
      \u533A\u9593\u548C\uFF08\u9AD8\u5206\u5C90\u6728\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/WidePrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/WidePrefixSum.hpp.html\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <vector>\n#if defined(__AVX2__)\n#include <immintrin.h>\n#endif\n\nnamespace\
    \ eez::fast {\n\n// Point addition and half-open range sums modulo 2^32/2^64.\n\
    // Store each node's *exclusive* child prefixes in one aligned cache line.\ntemplate<class\
    \ U = std::uint64_t>\nclass WidePrefixSum {\n    static_assert(std::is_same_v<U,\
    \ std::uint32_t> || std::is_same_v<U, std::uint64_t>);\n    static constexpr unsigned\
    \ B = 64 / sizeof(U);\n    static constexpr unsigned LOG = B == 8 ? 3 : 4;\n \
    \   static constexpr int MAX_LEVELS = (31 + LOG - 1) / LOG;\n    struct alignas(64)\
    \ Block { U value[B]{}; };\n    std::vector<Block> data_;\n    std::array<unsigned,\
    \ MAX_LEVELS> offset_{};\n    int n_ = 0, levels_ = 0;\n    void init(int n) {\n\
    \        if (n < 0) throw std::length_error(\"WidePrefixSum: negative size\");\n\
    \        n_ = n;\n        // Materialise a sentinel slot for prefix_sum(n), even\
    \ on a block boundary.\n        unsigned slots = static_cast<unsigned>(n) + 1,\
    \ total = 0;\n        do {\n            unsigned blocks = (slots - 1) / B + 1;\n\
    \            offset_[levels_++] = total;\n            total += blocks;\n     \
    \       slots = blocks;\n        } while (slots > 1);\n        data_.resize(total);\n\
    \    }\n    static constexpr auto masks() {\n        std::array<Block, B> a{};\n\
    \        for (unsigned j = 0; j < B; ++j)\n            for (unsigned k = j + 1;\
    \ k < B; ++k) a[j].value[k] = ~U(0);\n        return a;\n    }\n    static inline\
    \ void add_block(Block& b, unsigned j, U delta) noexcept {\n#if defined(__AVX2__)\n\
    \        alignas(64) static constexpr auto mask = masks();\n        __m256i val;\n\
    \        if constexpr (sizeof(U) == 8) val = _mm256_set1_epi64x(std::bit_cast<std::int64_t>(delta));\n\
    \        else val = _mm256_set1_epi32(std::bit_cast<std::int32_t>(delta));\n \
    \       auto* dst = reinterpret_cast<__m256i*>(b.value);\n        auto* bits =\
    \ reinterpret_cast<const __m256i*>(mask[j].value);\n        for (unsigned k =\
    \ 0; k < 2; ++k) {\n            __m256i a = _mm256_load_si256(dst+k);\n      \
    \      __m256i d = _mm256_and_si256(val, _mm256_load_si256(bits+k));\n       \
    \     if constexpr (sizeof(U) == 8) a = _mm256_add_epi64(a,d);\n            else\
    \ a = _mm256_add_epi32(a,d);\n            _mm256_store_si256(dst+k,a);\n     \
    \   }\n#else\n        for (unsigned k=j+1; k<B; ++k) b.value[k] += delta;\n#endif\n\
    \    }\n    template<unsigned L>\n    U get_level(unsigned x) const noexcept {\n\
    \        if constexpr (L >= MAX_LEVELS) return 0;\n        else {\n          \
    \  unsigned p = x >> (L*LOG);\n            return data_[offset_[L] + p/B].value[p\
    \ % B];\n        }\n    }\n    template<unsigned L>\n    void add_level(unsigned\
    \ x, U delta) noexcept {\n        if constexpr (L < MAX_LEVELS) {\n          \
    \  unsigned p = x >> (L*LOG);\n            add_block(data_[offset_[L] + p/B],\
    \ p % B, delta);\n        }\n    }\n    template<class F> static void visit(int\
    \ levels, F f) noexcept {\n        // A fixed shift per level exposes independent\
    \ loads to the processor.\n        switch (levels) {\n        case 11: f.template\
    \ operator()<10>(); [[fallthrough]];\n        case 10: f.template operator()<9>();\
    \ [[fallthrough]];\n        case 9: f.template operator()<8>(); [[fallthrough]];\n\
    \        case 8: f.template operator()<7>(); [[fallthrough]];\n        case 7:\
    \ f.template operator()<6>(); [[fallthrough]];\n        case 6: f.template operator()<5>();\
    \ [[fallthrough]];\n        case 5: f.template operator()<4>(); [[fallthrough]];\n\
    \        case 4: f.template operator()<3>(); [[fallthrough]];\n        case 3:\
    \ f.template operator()<2>(); [[fallthrough]];\n        case 2: f.template operator()<1>();\
    \ [[fallthrough]];\n        case 1: f.template operator()<0>(); break;\n     \
    \   }\n    }\npublic:\n    explicit WidePrefixSum(int n = 0) { init(n); }\n  \
    \  explicit WidePrefixSum(const std::vector<U>& a) {\n        if (a.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"WidePrefixSum: size exceeds int\");\n \
    \       init(static_cast<int>(a.size()));\n        for (std::size_t i=0; i<a.size();\
    \ ++i) data_[i/B].value[i%B] = a[i];\n        for (int l=0; l<levels_; ++l) {\n\
    \            unsigned start=offset_[l], end=l+1<levels_ ? offset_[l+1] : static_cast<unsigned>(data_.size());\n\
    \            for (unsigned b=0;b<end-start;++b) {\n                U sum=0;\n\
    \                for (U& v : data_[start+b].value) { U t=v; v=sum; sum+=t; }\n\
    \                if (l+1<levels_) data_[end+b/B].value[b%B]=sum;\n           \
    \ }\n        }\n    }\n    int size() const noexcept { return n_; }\n    std::size_t\
    \ storage_bytes() const noexcept { return sizeof(Block)*data_.capacity(); }\n\
    \    void add(int i, U delta) noexcept {\n        assert(0<=i && i<n_);\n    \
    \    visit(levels_, [&]<unsigned L>() { add_level<L>(static_cast<unsigned>(i),delta);\
    \ });\n    }\n    U prefix_sum(int r) const noexcept {\n        assert(0<=r &&\
    \ r<=n_);\n        U sum=0;\n        visit(levels_, [&]<unsigned L>() { sum+=get_level<L>(static_cast<unsigned>(r));\
    \ });\n        return sum;\n    }\n    U sum(int l, int r) const noexcept {\n\
    \        assert(0<=l && l<=r && r<=n_);\n        // Ancestor prefix terms above\
    \ the highest differing digit cancel.\n        unsigned diff = static_cast<unsigned>(l\
    \ ^ r);\n        if (diff < B) {\n            const U* v = data_[static_cast<unsigned>(l)/B].value;\n\
    \            return v[static_cast<unsigned>(r)%B] - v[static_cast<unsigned>(l)%B];\n\
    \        }\n        const int levels = (std::bit_width(diff) + LOG - 1) / LOG;\n\
    \        U left=0,right=0;\n        visit(levels, [&]<unsigned L>() {\n      \
    \      left+=get_level<L>(static_cast<unsigned>(l));\n            right+=get_level<L>(static_cast<unsigned>(r));\n\
    \        });\n        return right-left;\n    }\n};\n\n} // namespace eez::fast\n\
    #line 2 \"tests/wide_prefix_sum.cpp\"\n#include <algorithm>\n#line 5 \"tests/wide_prefix_sum.cpp\"\
    \n#include <iostream>\n#include <random>\n#line 8 \"tests/wide_prefix_sum.cpp\"\
    \n\ntemplate<class U> void test_width() {\n    using Tree=eez::fast::WidePrefixSum<U>;\n\
    \    using I=unsigned __int128;\n    std::mt19937_64 rng(0xff270051u+sizeof(U));\n\
    \    for(int n: {0,1,2,7,8,9,15,16,17,31,32,33,63,64,65,127,128,129,255,256,257,511,512,513,4095,4096,4097,65535,65536,65537})\
    \ {\n        std::vector<U> a(n);\n        for(auto& x:a) x=static_cast<U>(rng());\n\
    \        Tree x(a),z(n);\n        assert(x.size()==n && z.size()==n && z.sum(0,n)==0);\n\
    \        for(int it=0;it<12;++it) {\n            for(int j=0;j<70 && n;++j) {\n\
    \                int pos=(j==0)?0:(j==1?n-1:int(rng()%n));\n                U\
    \ val=j%3==0?~U(0):static_cast<U>(rng());\n                x.add(pos,val);a[pos]+=val;\n\
    \            }\n            std::vector<I> p(n+1,0);\n            for(int j=0;j<n;++j)\
    \ p[j+1]=p[j]+static_cast<I>(a[j]);\n            for(int j=0;j<=n;++j) assert(x.prefix_sum(j)==static_cast<U>(p[j]));\n\
    \            auto range=[&](int l,int r){assert(x.sum(l,r)==static_cast<U>(p[r]-p[l]));};\n\
    \            for(int j=0;j<=n;++j){range(j,j);if(j<n)range(j,j+1);}\n        \
    \    range(0,n); if(n<=65) for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)range(l,r);\n\
    \            for(int j=0;j<888;++j) {\n                int l=int(rng()%(n+1)),r=int(rng()%(n+1));\
    \ if(l>r)std::swap(l,r);\n                range(l,r);\n            }\n       \
    \ }\n        if(n){Tree copy(x);copy.add(n-1,1);assert(copy.sum(n-1,n)==U(x.sum(n-1,n)+U(1)));}\n\
    \    }\n    bool threw=false;\n    try{Tree negative(-1);}catch(const std::length_error&){threw=true;}\n\
    \    assert(threw);\n    const int n=1<<20;\n    Tree t(n);\n    for(int i:{0,7,15,63,255,4095,65535,262143,n-1})t.add(i,~U(0));\n\
    \    assert(t.prefix_sum(n)==U(0)-U(9));\n    assert(t.sum(n-1,n)==~U(0));\n}\n\
    int main(){test_width<std::uint32_t>();test_width<std::uint64_t>();std::cout<<\"\
    wide prefix sum: OK\\n\";}\n"
  code: "#include \"../fast/data-structure/WidePrefixSum.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <random>\n\
    #include <vector>\n\ntemplate<class U> void test_width() {\n    using Tree=eez::fast::WidePrefixSum<U>;\n\
    \    using I=unsigned __int128;\n    std::mt19937_64 rng(0xff270051u+sizeof(U));\n\
    \    for(int n: {0,1,2,7,8,9,15,16,17,31,32,33,63,64,65,127,128,129,255,256,257,511,512,513,4095,4096,4097,65535,65536,65537})\
    \ {\n        std::vector<U> a(n);\n        for(auto& x:a) x=static_cast<U>(rng());\n\
    \        Tree x(a),z(n);\n        assert(x.size()==n && z.size()==n && z.sum(0,n)==0);\n\
    \        for(int it=0;it<12;++it) {\n            for(int j=0;j<70 && n;++j) {\n\
    \                int pos=(j==0)?0:(j==1?n-1:int(rng()%n));\n                U\
    \ val=j%3==0?~U(0):static_cast<U>(rng());\n                x.add(pos,val);a[pos]+=val;\n\
    \            }\n            std::vector<I> p(n+1,0);\n            for(int j=0;j<n;++j)\
    \ p[j+1]=p[j]+static_cast<I>(a[j]);\n            for(int j=0;j<=n;++j) assert(x.prefix_sum(j)==static_cast<U>(p[j]));\n\
    \            auto range=[&](int l,int r){assert(x.sum(l,r)==static_cast<U>(p[r]-p[l]));};\n\
    \            for(int j=0;j<=n;++j){range(j,j);if(j<n)range(j,j+1);}\n        \
    \    range(0,n); if(n<=65) for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)range(l,r);\n\
    \            for(int j=0;j<888;++j) {\n                int l=int(rng()%(n+1)),r=int(rng()%(n+1));\
    \ if(l>r)std::swap(l,r);\n                range(l,r);\n            }\n       \
    \ }\n        if(n){Tree copy(x);copy.add(n-1,1);assert(copy.sum(n-1,n)==U(x.sum(n-1,n)+U(1)));}\n\
    \    }\n    bool threw=false;\n    try{Tree negative(-1);}catch(const std::length_error&){threw=true;}\n\
    \    assert(threw);\n    const int n=1<<20;\n    Tree t(n);\n    for(int i:{0,7,15,63,255,4095,65535,262143,n-1})t.add(i,~U(0));\n\
    \    assert(t.prefix_sum(n)==U(0)-U(9));\n    assert(t.sum(n-1,n)==~U(0));\n}\n\
    int main(){test_width<std::uint32_t>();test_width<std::uint64_t>();std::cout<<\"\
    wide prefix sum: OK\\n\";}\n"
  dependsOn:
  - fast/data-structure/WidePrefixSum.hpp
  isVerificationFile: false
  path: tests/wide_prefix_sum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/wide_prefix_sum.cpp
layout: document
redirect_from:
- /library/tests/wide_prefix_sum.cpp
- /library/tests/wide_prefix_sum.cpp.html
title: tests/wide_prefix_sum.cpp
---
