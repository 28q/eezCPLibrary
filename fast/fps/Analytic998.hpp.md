---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ntt998.hpp
    title: "NTT \u3068\u591A\u9805\u5F0F\u7573\u307F\u8FBC\u307F\uFF08mod 998244353\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/fps/detail/fps998_inv.hpp
    title: "fast FPS \u9006\u5143\u306E\u5185\u90E8\u5B9F\u88C5"
  - icon: ':heavy_check_mark:'
    path: fast/fps/detail/fps998_inv_ntt.hpp
    title: "fast FPS \u9006\u5143\u306E\u5185\u90E8\u5909\u63DB\u30AB\u30FC\u30CD\u30EB"
  - icon: ':heavy_check_mark:'
    path: fast/fps/fps998.hpp
    title: "FPS \u9006\u5143\uFF08fast\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/fps_analytic998.cpp
    title: benchmarks/fps_analytic998.cpp
  - icon: ':warning:'
    path: fast/fps/MatrixSeries.hpp
    title: "\u591A\u9805\u5F0F\u884C\u5217\u306E\u7A4D\u30FB\u9006\u884C\u5217\u30FB\
      \u884C\u5217\u5F0F\uFF08fast\uFF09"
  - icon: ':warning:'
    path: tests/fast_analytic998.cpp
    title: tests/fast_analytic998.cpp
  - icon: ':warning:'
    path: tests/fast_matrix_series.cpp
    title: tests/fast_matrix_series.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/Analytic998.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/Analytic998.hpp
  bundledCode: "#line 2 \"fast/fps/Analytic998.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/Analytic998.hpp.html\n\
    #line 2 \"fast/fps/fps998.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/fps998.hpp.html\n\
    \n#include <bit>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\n#line 2 \"fast/fps/detail/fps998_inv.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/detail/fps998_inv.hpp.html\n\
    #include <algorithm>\n#line 6 \"fast/fps/detail/fps998_inv.hpp\"\n#include <cstdint>\n\
    #line 8 \"fast/fps/detail/fps998_inv.hpp\"\n#include <type_traits>\n#line 2 \"\
    fast/fps/detail/fps998_inv_ntt.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/detail/fps998_inv_ntt.hpp.html\n\
    #line 4 \"fast/fps/detail/fps998_inv_ntt.hpp\"\n#include <array>\n#line 6 \"fast/fps/detail/fps998_inv_ntt.hpp\"\
    \n#include <cassert>\n#line 9 \"fast/fps/detail/fps998_inv_ntt.hpp\"\n#include\
    \ <cstring>\n#line 2 \"fast/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/ntt998.hpp.html\r\
    \n#if !defined(__AVX2__) && !defined(_M_AVX2)\r\n#error \"Compile with -mavx2\
    \ (see README.md).\"\r\n#endif\r\n#line 2 \"ntt998.hpp\"\r\n\r\n#if defined(__GNUC__)\
    \ && !defined(__clang__) && \\\r\n    (defined(__x86_64__) || defined(__i386__))\r\
    \n#pragma GCC optimize(\"O3,unroll-loops\")\r\n#pragma GCC target(\"avx2,bmi,bmi2,lzcnt,popcnt\"\
    )\r\n#elif defined(__clang__) && \\\r\n    (defined(__x86_64__) || defined(__i386__))\r\
    \n#pragma clang attribute push( \\\r\n    __attribute__((target(\"avx2,bmi,bmi2,lzcnt,popcnt,ssse3\"\
    ))), \\\r\n    apply_to = function)\r\n#endif\r\n\r\n#include <bits/stdc++.h>\r\
    \n#include <immintrin.h>\r\n\r\n#line 1 \"math/modint998.hpp\"\r\n\r\n#line 25\
    \ \"fast/convolution/ntt998.hpp\"\n\r\nstruct modint998 {\r\n    using u32 = std::uint32_t;\r\
    \n    using i32 = std::int32_t;\r\n    using u64 = std::uint64_t;\r\n\r\n    static\
    \ constexpr u32 MOD = 998244353u;\r\n    static constexpr u32 MOD2 = MOD * 2;\r\
    \n    static constexpr u32 primitive_root = 3;\r\n    static constexpr int max_power_of_two\
    \ = 23;\r\n\r\nprivate:\r\n    static constexpr u32 R = 3296722945u;\r\n    static\
    \ constexpr u32 N2 = 932051910u;\r\n\r\n    struct montgomery_tag {};\r\n\r\n\
    \    constexpr modint998(u32 x, montgomery_tag) : a(x) {}\r\n\r\n    static constexpr\
    \ u32 reduce(u64 x) {\r\n        return static_cast<u32>(\r\n            (x +\
    \ u64(static_cast<u32>(x) * u32(-R)) * MOD) >> 32\r\n        );\r\n    }\r\n\r\
    \npublic:\r\n    u32 a;\r\n\r\n    static_assert(MOD < (u32(1) << 30));\r\n  \
    \  static_assert((MOD & 1) != 0);\r\n    static_assert(R * MOD == 1);\r\n\r\n\
    \    constexpr modint998() : a(0) {}\r\n\r\n    template <class T, std::enable_if_t<std::is_integral_v<T>\
    \ &&\r\n                                        std::is_signed_v<T>, int> = 0>\r\
    \n    constexpr modint998(T x) : a(0) {\r\n        const std::int64_t y =\r\n\
    \            static_cast<std::int64_t>(x) % std::int64_t(MOD) + MOD;\r\n     \
    \   a = reduce(u64(y) * N2);\r\n    }\r\n\r\n    template <class T, std::enable_if_t<std::is_integral_v<T>\
    \ &&\r\n                                        std::is_unsigned_v<T>, int> =\
    \ 0>\r\n    constexpr modint998(T x)\r\n        : a(reduce(((u64(x) % MOD) + MOD)\
    \ * N2)) {}\r\n\r\n    static constexpr modint998 raw(u32 x) {\r\n        return\
    \ modint998(reduce(u64(x) * N2), montgomery_tag{});\r\n    }\r\n\r\n    static\
    \ constexpr modint998 montgomery_raw(u32 x) {\r\n        return modint998(x, montgomery_tag{});\r\
    \n    }\r\n\r\n    static constexpr u32 mod() { return MOD; }\r\n    static constexpr\
    \ u32 get_mod() { return MOD; }\r\n\r\n    constexpr u32 val() const {\r\n   \
    \     const u32 x = reduce(a);\r\n        return x >= MOD ? x - MOD : x;\r\n \
    \   }\r\n\r\n    constexpr u32 get() const { return val(); }\r\n\r\n    constexpr\
    \ modint998& operator+=(const modint998& rhs) {\r\n        a += rhs.a - MOD2;\r\
    \n        if (i32(a) < 0) a += MOD2;\r\n        return *this;\r\n    }\r\n\r\n\
    \    constexpr modint998& operator-=(const modint998& rhs) {\r\n        a -= rhs.a;\r\
    \n        if (i32(a) < 0) a += MOD2;\r\n        return *this;\r\n    }\r\n\r\n\
    \    constexpr modint998& operator*=(const modint998& rhs) {\r\n        a = reduce(u64(a)\
    \ * rhs.a);\r\n        return *this;\r\n    }\r\n\r\n    constexpr modint998&\
    \ operator/=(const modint998& rhs) {\r\n        return *this *= rhs.inv();\r\n\
    \    }\r\n\r\n    constexpr modint998 operator+() const { return *this; }\r\n\
    \    constexpr modint998 operator-() const { return modint998() - *this; }\r\n\
    \r\n    friend constexpr modint998 operator+(modint998 lhs, const modint998& rhs)\
    \ {\r\n        return lhs += rhs;\r\n    }\r\n\r\n    friend constexpr modint998\
    \ operator-(modint998 lhs, const modint998& rhs) {\r\n        return lhs -= rhs;\r\
    \n    }\r\n\r\n    friend constexpr modint998 operator*(modint998 lhs, const modint998&\
    \ rhs) {\r\n        return lhs *= rhs;\r\n    }\r\n\r\n    friend constexpr modint998\
    \ operator/(modint998 lhs, const modint998& rhs) {\r\n        return lhs /= rhs;\r\
    \n    }\r\n\r\n    friend constexpr bool operator==(const modint998& lhs, const\
    \ modint998& rhs) {\r\n        const u32 x = lhs.a >= MOD ? lhs.a - MOD : lhs.a;\r\
    \n        const u32 y = rhs.a >= MOD ? rhs.a - MOD : rhs.a;\r\n        return\
    \ x == y;\r\n    }\r\n\r\n    friend constexpr bool operator!=(const modint998&\
    \ lhs, const modint998& rhs) {\r\n        return !(lhs == rhs);\r\n    }\r\n\r\
    \n    constexpr modint998& operator++() {\r\n        return *this += raw(1);\r\
    \n    }\r\n\r\n    constexpr modint998 operator++(int) {\r\n        modint998\
    \ old = *this;\r\n        ++*this;\r\n        return old;\r\n    }\r\n\r\n   \
    \ constexpr modint998& operator--() {\r\n        return *this -= raw(1);\r\n \
    \   }\r\n\r\n    constexpr modint998 operator--(int) {\r\n        modint998 old\
    \ = *this;\r\n        --*this;\r\n        return old;\r\n    }\r\n\r\n    constexpr\
    \ modint998 pow(u64 exponent) const {\r\n        modint998 result = raw(1);\r\n\
    \        modint998 base = *this;\r\n        while (exponent != 0) {\r\n      \
    \      if (exponent & 1) result *= base;\r\n            base *= base;\r\n    \
    \        exponent >>= 1;\r\n        }\r\n        return result;\r\n    }\r\n\r\
    \n    constexpr modint998 inv() const {\r\n        assert(val() != 0);\r\n\r\n\
    \        const modint998 x = *this;\r\n        modint998 a2 = x * x;\r\n     \
    \   modint998 a4 = a2 * a2;\r\n        modint998 a8 = a4 * a4;\r\n        modint998\
    \ a16 = a8 * a8;\r\n        modint998 a32 = a16 * a16;\r\n        modint998 a33\
    \ = a32 * x;\r\n        modint998 a49 = a33 * a16;\r\n        modint998 a82 =\
    \ a49 * a33;\r\n        modint998 a164 = a82 * a82;\r\n        modint998 a328\
    \ = a164 * a164;\r\n        modint998 r = a328 * a49;\r\n\r\n        a2 = r *\
    \ r;\r\n        a4 = a2 * a2;\r\n        a8 = a4 * a4;\r\n        modint998 a9\
    \ = a8 * r;\r\n        modint998 a18 = a9 * a9;\r\n        r = a18 * a9;\r\n\r\
    \n        a2 = r * r;\r\n        a4 = a2 * a2;\r\n        a8 = a4 * a4;\r\n  \
    \      a16 = a8 * a8;\r\n        modint998 a17 = a16 * r;\r\n        a33 = a17\
    \ * a16;\r\n        modint998 a66 = a33 * a33;\r\n        modint998 a132 = a66\
    \ * a66;\r\n        modint998 a264 = a132 * a132;\r\n        r = a264 * a17;\r\
    \n\r\n        a2 = r * r;\r\n        a4 = a2 * a2;\r\n        a8 = a4 * a4;\r\n\
    \        a16 = a8 * a8;\r\n        a32 = a16 * a16;\r\n        modint998 a64 =\
    \ a32 * a32;\r\n        modint998 a65 = a64 * r;\r\n        modint998 a73 = a65\
    \ * a8;\r\n        modint998 a138 = a73 * a65;\r\n        modint998 a276 = a138\
    \ * a138;\r\n        return a276 * a73;\r\n    }\r\n\r\n    constexpr modint998\
    \ inverse() const { return inv(); }\r\n\r\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const modint998& x) {\r\n        return os << x.val();\r\n    }\r\n\r\n\
    \    friend std::istream& operator>>(std::istream& is, modint998& x) {\r\n   \
    \     std::int64_t value;\r\n        is >> value;\r\n        x = modint998(value);\r\
    \n        return is;\r\n    }\r\n};\r\n\r\nstatic_assert(sizeof(modint998) ==\
    \ 4);\r\nstatic_assert(std::is_trivially_copyable_v<modint998>);\r\n\r\nusing\
    \ mint998 = modint998;\r\n\r\n#line 18 \"ntt998.hpp\"\r\n\r\n#if defined(_MSC_VER)\r\
    \n#define EEZ_NTT998_ALWAYS_INLINE __forceinline\r\n#define EEZ_NTT998_RESTRICT\
    \ __restrict\r\n#elif defined(__GNUC__) || defined(__clang__)\r\n#define EEZ_NTT998_ALWAYS_INLINE\
    \ inline __attribute__((always_inline))\r\n#define EEZ_NTT998_RESTRICT __restrict__\r\
    \n#else\r\n#define EEZ_NTT998_ALWAYS_INLINE inline\r\n#define EEZ_NTT998_RESTRICT\r\
    \n#endif\r\n\r\nnamespace eez::ntt998{\r\n\r\nusing mint=modint998;\r\nusing u32=std::uint32_t;\r\
    \nusing usize=std::size_t;\r\n\r\ninline constexpr u32 mod=mint::MOD;\r\ninline\
    \ constexpr usize max_ntt_size=usize(1)<<23;\r\ninline constexpr usize max_convolution_size=usize(1)<<25;\r\
    \ninline constexpr usize max_size=max_ntt_size;\r\ninline constexpr usize naive_cutoff=60;\r\
    \n\r\ninline void forward(std::span<mint> a) noexcept;\r\ninline void inverse(std::span<mint>\
    \ a) noexcept;\r\ninline std::vector<mint> convolution(std::span<const mint> a,std::span<const\
    \ mint> b);\r\ninline std::vector<mint> square(std::span<const mint> a);\r\n\r\
    \ninline std::vector<mint> convolution(const std::vector<mint>& a,const std::vector<mint>&\
    \ b){\r\n    return convolution(std::span<const mint>(a.data(),a.size()),std::span<const\
    \ mint>(b.data(),b.size()));\r\n}\r\n\r\ninline std::vector<mint> square(const\
    \ std::vector<mint>& a){\r\n    return square(std::span<const mint>(a.data(),a.size()));\r\
    \n}\r\n\r\nnamespace detail{\r\n\r\ntemplate<class T>\r\nclass aligned_allocator{\r\
    \npublic:\r\n    using value_type=T;\r\n    using is_always_equal=std::true_type;\r\
    \n    aligned_allocator() noexcept=default;\r\n    template<class U> constexpr\
    \ aligned_allocator(const aligned_allocator<U>&) noexcept{}\r\n    [[nodiscard]]\
    \ T* allocate(usize n){\r\n        return static_cast<T*>(::operator new(n*sizeof(T),std::align_val_t{64}));\r\
    \n    }\r\n    void deallocate(T* p,usize) noexcept{\r\n        ::operator delete(p,std::align_val_t{64});\r\
    \n    }\r\n    template<class U> struct rebind{using other=aligned_allocator<U>;};\r\
    \n};\r\n\r\ntemplate<class T,class U>\r\nconstexpr bool operator==(const aligned_allocator<T>&,const\
    \ aligned_allocator<U>&) noexcept{return true;}\r\n\r\ntemplate<class T,class\
    \ U>\r\nconstexpr bool operator!=(const aligned_allocator<T>&,const aligned_allocator<U>&)\
    \ noexcept{return false;}\r\n\r\nusing aligned_vector=std::vector<mint,aligned_allocator<mint>>;\r\
    \n\r\n}\r\n\r\nclass workspace{\r\npublic:\r\n    workspace()=default;\r\n   \
    \ explicit workspace(usize n){reserve(n);}\r\n    void reserve(usize n){\r\n \
    \       if(a_.size()<n)a_.resize(n);\r\n        if(b_.size()<n)b_.resize(n);\r\
    \n    }\r\n    [[nodiscard]] usize capacity()const noexcept{return std::min(a_.size(),b_.size());}\r\
    \nprivate:\r\n    friend void convolution_to(std::span<const mint>,std::span<const\
    \ mint>,std::span<mint>,workspace&);\r\n    friend void square_to(std::span<const\
    \ mint>,std::span<mint>,workspace&);\r\n    detail::aligned_vector a_;\r\n   \
    \ detail::aligned_vector b_;\r\n};\r\n\r\ninline void convolution_to(std::span<const\
    \ mint> a,std::span<const mint> b,std::span<mint> out,workspace& ws);\r\ninline\
    \ void square_to(std::span<const mint> a,std::span<mint> out,workspace& ws);\r\
    \n\r\nclass frequency_buffer{\r\npublic:\r\n    frequency_buffer()=default;\r\n\
    \    [[nodiscard]] usize size()const noexcept{return data_.size();}\r\nprivate:\r\
    \n    friend void forward_to(std::span<const mint>,frequency_buffer&,usize);\r\
    \n    friend void pointwise_multiply(frequency_buffer&,const frequency_buffer&);\r\
    \n    friend void pointwise_square(frequency_buffer&);\r\n    friend void inverse_to(frequency_buffer&,std::span<mint>);\r\
    \n    std::vector<mint> data_;\r\n};\r\n\r\ninline void forward_to(std::span<const\
    \ mint> src,frequency_buffer& dst,usize n);\r\ninline void pointwise_multiply(frequency_buffer&\
    \ lhs,const frequency_buffer& rhs);\r\ninline void pointwise_square(frequency_buffer&\
    \ a);\r\ninline void inverse_to(frequency_buffer& src,std::span<mint> out);\r\n\
    \r\nconstexpr usize convolution_size(usize n,usize m) noexcept{\r\n    return\
    \ n&&m?n+m-1:0;\r\n}\r\n\r\nconstexpr usize transform_size(usize n,usize m) noexcept{\r\
    \n    if(!n||!m)return 0;\r\n    if(n>max_ntt_size||m>max_ntt_size)return 0;\r\
    \n    if(n>max_ntt_size-m+1)return 0;\r\n    const usize z=n+m-1;\r\n    usize\
    \ x=1;\r\n    while(x<z)x<<=1;\r\n    return x;\r\n}\r\n\r\nconstexpr usize convolution_transform_size(usize\
    \ n,usize m) noexcept{\r\n    if(!n||!m)return 0;\r\n    if(n>max_convolution_size||m>max_convolution_size)return\
    \ 0;\r\n    if(n>max_convolution_size-m+1)return 0;\r\n    const usize z=n+m-1;\r\
    \n    usize x=1;\r\n    while(x<z)x<<=1;\r\n    return x;\r\n}\r\n\r\nconstexpr\
    \ bool valid_ntt_size(usize n) noexcept{\r\n    return n!=0&&(n&(n-1))==0&&n<=max_ntt_size;\r\
    \n}\r\n\r\nconstexpr bool valid_convolution_transform_size(usize n) noexcept{\r\
    \n    return n>=32&&(n&(n-1))==0&&n<=max_convolution_size;\r\n}\r\n\r\nnamespace\
    \ detail{\r\n\r\nusing word=u32;\r\nusing u64=std::uint64_t;\r\n\r\ninline constexpr\
    \ word mod=mint::MOD;\r\ninline constexpr word mod2=2*mod;\r\ninline constexpr\
    \ unsigned max_log=23;\r\ninline constexpr word montgomery_ninv=998244351u;\r\n\
    inline constexpr word montgomery_one=mint::raw(1).a;\r\n\r\nstatic_assert(mod<(word(1)<<30));\r\
    \nstatic_assert(word(mod*montgomery_ninv)==~word(0));\r\nstatic_assert(sizeof(mint)==sizeof(word));\r\
    \n\r\nEEZ_NTT998_ALWAYS_INLINE constexpr word raw(const mint& x) noexcept{return\
    \ x.a;}\r\nEEZ_NTT998_ALWAYS_INLINE constexpr mint from_raw(word x) noexcept{return\
    \ mint::montgomery_raw(x);}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE constexpr word mul(word\
    \ a,word b) noexcept{\r\n    const u64 x=u64(a)*b;\r\n    const word q=static_cast<word>(x)*montgomery_ninv;\r\
    \n    return static_cast<word>((x+u64(q)*mod)>>32);\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ constexpr word add(word a,word b) noexcept{\r\n    const word x=a+b;\r\n   \
    \ return x>=mod2?x-mod2:x;\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE constexpr word\
    \ sub(word a,word b) noexcept{\r\n    return a>=b?a-b:a+mod2-b;\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ constexpr word canonicalize(word a) noexcept{\r\n    return a>=mod?a-mod:a;\r\
    \n}\r\n\r\nstruct twiddle_table{\r\n    std::array<word,max_log+1> root{};\r\n\
    \    std::array<word,max_log+1> iroot{};\r\n    std::array<word,max_log+1> rate1{};\r\
    \n    std::array<word,max_log+1> rate3{};\r\n    std::array<word,max_log+1> irate3{};\r\
    \n\r\n    constexpr twiddle_table(){\r\n        root[max_log]=mint::raw(mint::primitive_root).pow((mod-1)>>max_log).a;\r\
    \n        iroot[max_log]=mint::montgomery_raw(root[max_log]).inv().a;\r\n    \
    \    for(int i=int(max_log)-1;i>=0;--i){\r\n            root[usize(i)]=mul(root[usize(i+1)],root[usize(i+1)]);\r\
    \n            iroot[usize(i)]=mul(iroot[usize(i+1)],iroot[usize(i+1)]);\r\n  \
    \      }\r\n        word prod=montgomery_one;\r\n        for(unsigned i=0;i+1<=max_log;++i){\r\
    \n            rate1[i]=mul(root[i+1],prod);\r\n            prod=mul(prod,iroot[i+1]);\r\
    \n        }\r\n        prod=montgomery_one;\r\n        word iprod=montgomery_one;\r\
    \n        for(unsigned i=0;i+3<=max_log;++i){\r\n            rate3[i]=mul(root[i+3],prod);\r\
    \n            irate3[i]=mul(iroot[i+3],iprod);\r\n            prod=mul(prod,iroot[i+3]);\r\
    \n            iprod=mul(iprod,root[i+3]);\r\n        }\r\n    }\r\n};\r\n\r\n\
    inline constexpr twiddle_table twiddles{};\r\n\r\nEEZ_NTT998_ALWAYS_INLINE word\
    \ forward_rate1(unsigned i) noexcept{return twiddles.rate1[i];}\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ word forward_rate3(unsigned i) noexcept{return twiddles.rate3[i];}\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ word inverse_rate3(unsigned i) noexcept{return twiddles.irate3[i];}\r\n\r\n\
    EEZ_NTT998_ALWAYS_INLINE unsigned twiddle_index(u32 block) noexcept{\r\n    return\
    \ static_cast<unsigned>(std::countr_zero(~block));\r\n}\r\n\r\n#if defined(__AVX2__)\
    \ || defined(_M_AVX2)\r\n\r\nusing vec=__m256i;\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ vec load8(const mint* p) noexcept{\r\n    return _mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(static_cast<const void*>(p)));\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ void store8(mint* p,vec x) noexcept{\r\n    _mm256_storeu_si256(reinterpret_cast<__m256i*>(static_cast<void*>(p)),x);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec broadcast(word x) noexcept{\r\n    return\
    \ _mm256_set1_epi32(static_cast<int>(x));\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ vec add8(vec a,vec b) noexcept{\r\n    const vec two_p=broadcast(mod2);\r\n\
    \    vec x=_mm256_sub_epi32(_mm256_add_epi32(a,b),two_p);\r\n    return _mm256_add_epi32(x,_mm256_and_si256(_mm256_srai_epi32(x,31),two_p));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec sub8(vec a,vec b) noexcept{\r\n    const\
    \ vec two_p=broadcast(mod2);\r\n    vec x=_mm256_sub_epi32(a,b);\r\n    return\
    \ _mm256_add_epi32(x,_mm256_and_si256(_mm256_srai_epi32(x,31),two_p));\r\n}\r\n\
    \r\nEEZ_NTT998_ALWAYS_INLINE vec mul8(vec a,vec b) noexcept{\r\n    const vec\
    \ ninv=broadcast(montgomery_ninv);\r\n    const vec prime=broadcast(mod);\r\n\
    \    const vec pe=_mm256_mul_epu32(a,b);\r\n    const vec po=_mm256_mul_epu32(_mm256_bsrli_epi128(a,4),_mm256_bsrli_epi128(b,4));\r\
    \n    const vec qe=_mm256_mul_epu32(pe,ninv);\r\n    const vec qo=_mm256_mul_epu32(po,ninv);\r\
    \n    const vec re=_mm256_add_epi64(pe,_mm256_mul_epu32(qe,prime));\r\n    const\
    \ vec ro=_mm256_add_epi64(po,_mm256_mul_epu32(qo,prime));\r\n    return _mm256_or_si256(_mm256_bsrli_epi128(re,4),ro);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec mul8_fixed(vec a,vec b,vec bninv) noexcept{\r\
    \n    const vec prime=broadcast(mod);\r\n    const vec oa=_mm256_bsrli_epi128(a,4);\r\
    \n    const vec pe=_mm256_mul_epu32(a,b);\r\n    const vec po=_mm256_mul_epu32(oa,b);\r\
    \n    const vec qe=_mm256_mul_epu32(a,bninv);\r\n    const vec qo=_mm256_mul_epu32(oa,bninv);\r\
    \n    const vec re=_mm256_add_epi64(pe,_mm256_mul_epu32(qe,prime));\r\n    const\
    \ vec ro=_mm256_add_epi64(po,_mm256_mul_epu32(qo,prime));\r\n    return _mm256_or_si256(_mm256_bsrli_epi128(re,4),ro);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec canonicalize8(vec x) noexcept{\r\n   \
    \ const vec prime=broadcast(mod);\r\n    vec y=_mm256_sub_epi32(x,prime);\r\n\
    \    return _mm256_add_epi32(y,_mm256_and_si256(_mm256_srai_epi32(y,31),prime));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec pack_four(word x0,word x1) noexcept{\r\
    \n    return _mm256_setr_epi32(\r\n        static_cast<int>(x0),static_cast<int>(x0),static_cast<int>(x0),static_cast<int>(x0),\r\
    \n        static_cast<int>(x1),static_cast<int>(x1),static_cast<int>(x1),static_cast<int>(x1)\r\
    \n    );\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec load2x4(const mint* p0,const\
    \ mint* p1) noexcept{\r\n    const __m128i lo=_mm_loadu_si128(reinterpret_cast<const\
    \ __m128i*>(static_cast<const void*>(p0)));\r\n    const __m128i hi=_mm_loadu_si128(reinterpret_cast<const\
    \ __m128i*>(static_cast<const void*>(p1)));\r\n    return _mm256_set_m128i(hi,lo);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void store2x4(mint* p0,mint* p1,vec x) noexcept{\r\
    \n    _mm_storeu_si128(reinterpret_cast<__m128i*>(static_cast<void*>(p0)),_mm256_castsi256_si128(x));\r\
    \n    _mm_storeu_si128(reinterpret_cast<__m128i*>(static_cast<void*>(p1)),_mm256_extracti128_si256(x,1));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void transpose_8x4_to_4x8(vec v0,vec v1,vec\
    \ v2,vec v3,vec& x0,vec& x1,vec& x2,vec& x3) noexcept{\r\n    const vec t0=_mm256_unpacklo_epi32(v0,v1);\r\
    \n    const vec t1=_mm256_unpackhi_epi32(v0,v1);\r\n    const vec t2=_mm256_unpacklo_epi32(v2,v3);\r\
    \n    const vec t3=_mm256_unpackhi_epi32(v2,v3);\r\n    const vec perm=_mm256_setr_epi32(0,4,1,5,2,6,3,7);\r\
    \n    x0=_mm256_permutevar8x32_epi32(_mm256_unpacklo_epi64(t0,t2),perm);\r\n \
    \   x1=_mm256_permutevar8x32_epi32(_mm256_unpackhi_epi64(t0,t2),perm);\r\n   \
    \ x2=_mm256_permutevar8x32_epi32(_mm256_unpacklo_epi64(t1,t3),perm);\r\n    x3=_mm256_permutevar8x32_epi32(_mm256_unpackhi_epi64(t1,t3),perm);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void transpose_4x8_to_8x4(vec x0,vec x1,vec\
    \ x2,vec x3,vec& v0,vec& v1,vec& v2,vec& v3) noexcept{\r\n    const vec perm=_mm256_setr_epi32(0,2,4,6,1,3,5,7);\r\
    \n    const vec q0=_mm256_permutevar8x32_epi32(x0,perm);\r\n    const vec q1=_mm256_permutevar8x32_epi32(x1,perm);\r\
    \n    const vec q2=_mm256_permutevar8x32_epi32(x2,perm);\r\n    const vec q3=_mm256_permutevar8x32_epi32(x3,perm);\r\
    \n    const vec t0=_mm256_unpacklo_epi64(q0,q1);\r\n    const vec t2=_mm256_unpackhi_epi64(q0,q1);\r\
    \n    const vec t1=_mm256_unpacklo_epi64(q2,q3);\r\n    const vec t3=_mm256_unpackhi_epi64(q2,q3);\r\
    \n    v0=_mm256_castps_si256(_mm256_shuffle_ps(_mm256_castsi256_ps(t0),_mm256_castsi256_ps(t1),_MM_SHUFFLE(2,0,2,0)));\r\
    \n    v1=_mm256_castps_si256(_mm256_shuffle_ps(_mm256_castsi256_ps(t0),_mm256_castsi256_ps(t1),_MM_SHUFFLE(3,1,3,1)));\r\
    \n    v2=_mm256_castps_si256(_mm256_shuffle_ps(_mm256_castsi256_ps(t2),_mm256_castsi256_ps(t3),_MM_SHUFFLE(2,0,2,0)));\r\
    \n    v3=_mm256_castps_si256(_mm256_shuffle_ps(_mm256_castsi256_ps(t2),_mm256_castsi256_ps(t3),_MM_SHUFFLE(3,1,3,1)));\r\
    \n}\r\n\r\n#endif\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void forward_butterfly(mint*\
    \ b,usize stride,usize i,word r1,word r2,word r3) noexcept{\r\n    const word\
    \ x0=raw(b[i]);\r\n    const word x1=mul(raw(b[stride+i]),r1);\r\n    const word\
    \ x2=mul(raw(b[2*stride+i]),r2);\r\n    const word x3=mul(raw(b[3*stride+i]),r3);\r\
    \n    const word s02=add(x0,x2);\r\n    const word d02=sub(x0,x2);\r\n    const\
    \ word s13=add(x1,x3);\r\n    const word t=mul(sub(x1,x3),twiddles.root[2]);\r\
    \n    b[i]=from_raw(add(s02,s13));\r\n    b[stride+i]=from_raw(sub(s02,s13));\r\
    \n    b[2*stride+i]=from_raw(add(d02,t));\r\n    b[3*stride+i]=from_raw(sub(d02,t));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void inverse_butterfly(mint* b,usize stride,usize\
    \ i,word r1,word r2,word r3) noexcept{\r\n    const word x0=raw(b[i]);\r\n   \
    \ const word x1=raw(b[stride+i]);\r\n    const word x2=raw(b[2*stride+i]);\r\n\
    \    const word x3=raw(b[3*stride+i]);\r\n    const word s01=add(x0,x1);\r\n \
    \   const word d01=sub(x0,x1);\r\n    const word s23=add(x2,x3);\r\n    const\
    \ word t=mul(sub(x2,x3),twiddles.iroot[2]);\r\n    b[i]=from_raw(add(s01,s23));\r\
    \n    b[stride+i]=from_raw(mul(add(d01,t),r1));\r\n    b[2*stride+i]=from_raw(mul(sub(s01,s23),r2));\r\
    \n    b[3*stride+i]=from_raw(mul(sub(d01,t),r3));\r\n}\r\n\r\ninline void forward_radix4_scalar(mint*\
    \ EEZ_NTT998_RESTRICT a,usize blocks,usize stride) noexcept{\r\n    {\r\n    \
    \    mint* const b=a;\r\n        for(usize i=0;i<stride;++i){\r\n            const\
    \ word x0=raw(b[i]);\r\n            const word x1=raw(b[stride+i]);\r\n      \
    \      const word x2=raw(b[2*stride+i]);\r\n            const word x3=raw(b[3*stride+i]);\r\
    \n            const word s02=add(x0,x2);\r\n            const word d02=sub(x0,x2);\r\
    \n            const word s13=add(x1,x3);\r\n            const word t=mul(sub(x1,x3),twiddles.root[2]);\r\
    \n            b[i]=from_raw(add(s02,s13));\r\n            b[stride+i]=from_raw(sub(s02,s13));\r\
    \n            b[2*stride+i]=from_raw(add(d02,t));\r\n            b[3*stride+i]=from_raw(sub(d02,t));\r\
    \n        }\r\n    }\r\n    if(blocks==1)return;\r\n    word rot=forward_rate3(0);\r\
    \n    for(usize s=1;s<blocks;++s){\r\n        const word rot2=mul(rot,rot);\r\n\
    \        const word rot3=mul(rot2,rot);\r\n        mint* const b=a+s*4*stride;\r\
    \n        for(usize i=0;i<stride;++i)forward_butterfly(b,stride,i,rot,rot2,rot3);\r\
    \n        if(s+1<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\ninline void inverse_radix4_scalar(mint* EEZ_NTT998_RESTRICT\
    \ a,usize blocks,usize stride) noexcept{\r\n    {\r\n        mint* const b=a;\r\
    \n        for(usize i=0;i<stride;++i){\r\n            const word x0=raw(b[i]);\r\
    \n            const word x1=raw(b[stride+i]);\r\n            const word x2=raw(b[2*stride+i]);\r\
    \n            const word x3=raw(b[3*stride+i]);\r\n            const word s01=add(x0,x1);\r\
    \n            const word d01=sub(x0,x1);\r\n            const word s23=add(x2,x3);\r\
    \n            const word t=mul(sub(x2,x3),twiddles.iroot[2]);\r\n            b[i]=from_raw(add(s01,s23));\r\
    \n            b[stride+i]=from_raw(add(d01,t));\r\n            b[2*stride+i]=from_raw(sub(s01,s23));\r\
    \n            b[3*stride+i]=from_raw(sub(d01,t));\r\n        }\r\n    }\r\n  \
    \  if(blocks==1)return;\r\n    word rot=inverse_rate3(0);\r\n    for(usize s=1;s<blocks;++s){\r\
    \n        const word rot2=mul(rot,rot);\r\n        const word rot3=mul(rot2,rot);\r\
    \n        mint* const b=a+s*4*stride;\r\n        for(usize i=0;i<stride;++i)inverse_butterfly(b,stride,i,rot,rot2,rot3);\r\
    \n        if(s+1<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\n#if defined(__AVX2__) || defined(_M_AVX2)\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ void forward_radix4_large_block(mint* EEZ_NTT998_RESTRICT b,usize stride,vec\
    \ imag,word r1,word r2,word r3) noexcept{\r\n    const vec w1=broadcast(r1);\r\
    \n    const vec w2=broadcast(r2);\r\n    const vec w3=broadcast(r3);\r\n    for(usize\
    \ i=0;i<stride;i+=8){\r\n        const vec x0=load8(b+i);\r\n        const vec\
    \ x1=mul8(load8(b+stride+i),w1);\r\n        const vec x2=mul8(load8(b+2*stride+i),w2);\r\
    \n        const vec x3=mul8(load8(b+3*stride+i),w3);\r\n        const vec s02=add8(x0,x2);\r\
    \n        const vec d02=sub8(x0,x2);\r\n        const vec s13=add8(x1,x3);\r\n\
    \        const vec t=mul8(sub8(x1,x3),imag);\r\n        store8(b+i,add8(s02,s13));\r\
    \n        store8(b+stride+i,sub8(s02,s13));\r\n        store8(b+2*stride+i,add8(d02,t));\r\
    \n        store8(b+3*stride+i,sub8(d02,t));\r\n    }\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ void inverse_radix4_large_block(mint* EEZ_NTT998_RESTRICT b,usize stride,vec\
    \ iimag,word r1,word r2,word r3) noexcept{\r\n    const vec w1=broadcast(r1);\r\
    \n    const vec w2=broadcast(r2);\r\n    const vec w3=broadcast(r3);\r\n    for(usize\
    \ i=0;i<stride;i+=8){\r\n        const vec x0=load8(b+i);\r\n        const vec\
    \ x1=load8(b+stride+i);\r\n        const vec x2=load8(b+2*stride+i);\r\n     \
    \   const vec x3=load8(b+3*stride+i);\r\n        const vec s01=add8(x0,x1);\r\n\
    \        const vec d01=sub8(x0,x1);\r\n        const vec s23=add8(x2,x3);\r\n\
    \        const vec t=mul8(sub8(x2,x3),iimag);\r\n        store8(b+i,add8(s01,s23));\r\
    \n        store8(b+stride+i,mul8(add8(d01,t),w1));\r\n        store8(b+2*stride+i,mul8(sub8(s01,s23),w2));\r\
    \n        store8(b+3*stride+i,mul8(sub8(d01,t),w3));\r\n    }\r\n}\r\n\r\ninline\
    \ void forward_radix4_large(mint* EEZ_NTT998_RESTRICT a,usize blocks,usize stride)\
    \ noexcept{\r\n    const vec imag=broadcast(twiddles.root[2]);\r\n    {\r\n  \
    \      mint* const b=a;\r\n        for(usize i=0;i<stride;i+=8){\r\n         \
    \   const vec x0=load8(b+i);\r\n            const vec x1=load8(b+stride+i);\r\n\
    \            const vec x2=load8(b+2*stride+i);\r\n            const vec x3=load8(b+3*stride+i);\r\
    \n            const vec s02=add8(x0,x2);\r\n            const vec d02=sub8(x0,x2);\r\
    \n            const vec s13=add8(x1,x3);\r\n            const vec t=mul8(sub8(x1,x3),imag);\r\
    \n            store8(b+i,add8(s02,s13));\r\n            store8(b+stride+i,sub8(s02,s13));\r\
    \n            store8(b+2*stride+i,add8(d02,t));\r\n            store8(b+3*stride+i,sub8(d02,t));\r\
    \n        }\r\n    }\r\n    if(blocks==1)return;\r\n    word rot=forward_rate3(0);\r\
    \n    usize s=1;\r\n    for(;s+8<=blocks;s+=8){\r\n        alignas(32) word r1[8],r2[8],r3[8];\r\
    \n        for(unsigned lane=0;lane<8;++lane){\r\n            r1[lane]=rot;\r\n\
    \            if(s+lane+1<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s+lane))));\r\
    \n        }\r\n        const vec w1=_mm256_load_si256(reinterpret_cast<const vec*>(r1));\r\
    \n        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n \
    \       _mm256_store_si256(reinterpret_cast<vec*>(r2),w2);\r\n        _mm256_store_si256(reinterpret_cast<vec*>(r3),w3);\r\
    \n        for(unsigned lane=0;lane<8;++lane)forward_radix4_large_block(a+(s+lane)*4*stride,stride,imag,r1[lane],r2[lane],r3[lane]);\r\
    \n    }\r\n    for(;s<blocks;++s){\r\n        const word rot2=mul(rot,rot);\r\n\
    \        const word rot3=mul(rot2,rot);\r\n        forward_radix4_large_block(a+s*4*stride,stride,imag,rot,rot2,rot3);\r\
    \n        if(s+1<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\ninline void inverse_radix4_large(mint* EEZ_NTT998_RESTRICT\
    \ a,usize blocks,usize stride) noexcept{\r\n    const vec iimag=broadcast(twiddles.iroot[2]);\r\
    \n    {\r\n        mint* const b=a;\r\n        for(usize i=0;i<stride;i+=8){\r\
    \n            const vec x0=load8(b+i);\r\n            const vec x1=load8(b+stride+i);\r\
    \n            const vec x2=load8(b+2*stride+i);\r\n            const vec x3=load8(b+3*stride+i);\r\
    \n            const vec s01=add8(x0,x1);\r\n            const vec d01=sub8(x0,x1);\r\
    \n            const vec s23=add8(x2,x3);\r\n            const vec t=mul8(sub8(x2,x3),iimag);\r\
    \n            store8(b+i,add8(s01,s23));\r\n            store8(b+stride+i,add8(d01,t));\r\
    \n            store8(b+2*stride+i,sub8(s01,s23));\r\n            store8(b+3*stride+i,sub8(d01,t));\r\
    \n        }\r\n    }\r\n    if(blocks==1)return;\r\n    word rot=inverse_rate3(0);\r\
    \n    usize s=1;\r\n    for(;s+8<=blocks;s+=8){\r\n        alignas(32) word r1[8],r2[8],r3[8];\r\
    \n        for(unsigned lane=0;lane<8;++lane){\r\n            r1[lane]=rot;\r\n\
    \            if(s+lane+1<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s+lane))));\r\
    \n        }\r\n        const vec w1=_mm256_load_si256(reinterpret_cast<const vec*>(r1));\r\
    \n        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n \
    \       _mm256_store_si256(reinterpret_cast<vec*>(r2),w2);\r\n        _mm256_store_si256(reinterpret_cast<vec*>(r3),w3);\r\
    \n        for(unsigned lane=0;lane<8;++lane)inverse_radix4_large_block(a+(s+lane)*4*stride,stride,iimag,r1[lane],r2[lane],r3[lane]);\r\
    \n    }\r\n    for(;s<blocks;++s){\r\n        const word rot2=mul(rot,rot);\r\n\
    \        const word rot3=mul(rot2,rot);\r\n        inverse_radix4_large_block(a+s*4*stride,stride,iimag,rot,rot2,rot3);\r\
    \n        if(s+1<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\ninline void forward_radix4_p4(mint* EEZ_NTT998_RESTRICT a,usize\
    \ blocks) noexcept{\r\n    if(blocks<2){\r\n        forward_radix4_scalar(a,blocks,4);\r\
    \n        return;\r\n    }\r\n    const vec imag=broadcast(twiddles.root[2]);\r\
    \n    word rot=montgomery_one;\r\n    for(usize s=0;s<blocks;s+=2){\r\n      \
    \  const word r10=rot;\r\n        rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n        const word r11=rot;\r\n        const vec w1=pack_four(r10,r11);\r\n\
    \        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n  \
    \      mint* const b0=a+s*16;\r\n        mint* const b1=b0+16;\r\n        const\
    \ vec x0=load2x4(b0,b1);\r\n        const vec x1=mul8(load2x4(b0+4,b1+4),w1);\r\
    \n        const vec x2=mul8(load2x4(b0+8,b1+8),w2);\r\n        const vec x3=mul8(load2x4(b0+12,b1+12),w3);\r\
    \n        const vec s02=add8(x0,x2);\r\n        const vec d02=sub8(x0,x2);\r\n\
    \        const vec s13=add8(x1,x3);\r\n        const vec t=mul8(sub8(x1,x3),imag);\r\
    \n        store2x4(b0,b1,add8(s02,s13));\r\n        store2x4(b0+4,b1+4,sub8(s02,s13));\r\
    \n        store2x4(b0+8,b1+8,add8(d02,t));\r\n        store2x4(b0+12,b1+12,sub8(d02,t));\r\
    \n        if(s+2<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s+1))));\r\
    \n    }\r\n}\r\n\r\ninline void inverse_radix4_p4(mint* EEZ_NTT998_RESTRICT a,usize\
    \ blocks) noexcept{\r\n    if(blocks<2){\r\n        inverse_radix4_scalar(a,blocks,4);\r\
    \n        return;\r\n    }\r\n    const vec iimag=broadcast(twiddles.iroot[2]);\r\
    \n    word rot=montgomery_one;\r\n    for(usize s=0;s<blocks;s+=2){\r\n      \
    \  const word r10=rot;\r\n        rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n        const word r11=rot;\r\n        const vec w1=pack_four(r10,r11);\r\n\
    \        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n  \
    \      mint* const b0=a+s*16;\r\n        mint* const b1=b0+16;\r\n        const\
    \ vec x0=load2x4(b0,b1);\r\n        const vec x1=load2x4(b0+4,b1+4);\r\n     \
    \   const vec x2=load2x4(b0+8,b1+8);\r\n        const vec x3=load2x4(b0+12,b1+12);\r\
    \n        const vec s01=add8(x0,x1);\r\n        const vec d01=sub8(x0,x1);\r\n\
    \        const vec s23=add8(x2,x3);\r\n        const vec t=mul8(sub8(x2,x3),iimag);\r\
    \n        store2x4(b0,b1,add8(s01,s23));\r\n        store2x4(b0+4,b1+4,mul8(add8(d01,t),w1));\r\
    \n        store2x4(b0+8,b1+8,mul8(sub8(s01,s23),w2));\r\n        store2x4(b0+12,b1+12,mul8(sub8(d01,t),w3));\r\
    \n        if(s+2<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s+1))));\r\
    \n    }\r\n}\r\n\r\ninline void forward_radix4_p1(mint* EEZ_NTT998_RESTRICT a,usize\
    \ blocks) noexcept{\r\n    const vec imag=broadcast(twiddles.root[2]);\r\n   \
    \ word rot=montgomery_one;\r\n    usize s=0;\r\n    for(;s+8<=blocks;s+=8){\r\n\
    \        alignas(32) word r1[8];\r\n        for(unsigned lane=0;lane<8;++lane){\r\
    \n            r1[lane]=rot;\r\n            if(s+lane+1<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s+lane))));\r\
    \n        }\r\n        const vec w1=_mm256_load_si256(reinterpret_cast<const vec*>(r1));\r\
    \n        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n \
    \       mint* const b=a+4*s;\r\n        vec x0,x1,x2,x3;\r\n        transpose_8x4_to_4x8(load8(b),load8(b+8),load8(b+16),load8(b+24),x0,x1,x2,x3);\r\
    \n        x1=mul8(x1,w1);\r\n        x2=mul8(x2,w2);\r\n        x3=mul8(x3,w3);\r\
    \n        const vec s02=add8(x0,x2);\r\n        const vec d02=sub8(x0,x2);\r\n\
    \        const vec s13=add8(x1,x3);\r\n        const vec t=mul8(sub8(x1,x3),imag);\r\
    \n        vec v0,v1,v2,v3;\r\n        transpose_4x8_to_8x4(add8(s02,s13),sub8(s02,s13),add8(d02,t),sub8(d02,t),v0,v1,v2,v3);\r\
    \n        store8(b,v0);\r\n        store8(b+8,v1);\r\n        store8(b+16,v2);\r\
    \n        store8(b+24,v3);\r\n    }\r\n    for(;s<blocks;++s){\r\n        const\
    \ word rot2=mul(rot,rot);\r\n        const word rot3=mul(rot2,rot);\r\n      \
    \  forward_butterfly(a+4*s,1,0,rot,rot2,rot3);\r\n        if(s+1<blocks)rot=mul(rot,forward_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\ninline void inverse_radix4_p1(mint* EEZ_NTT998_RESTRICT a,usize\
    \ blocks) noexcept{\r\n    const vec iimag=broadcast(twiddles.iroot[2]);\r\n \
    \   word rot=montgomery_one;\r\n    usize s=0;\r\n    for(;s+8<=blocks;s+=8){\r\
    \n        alignas(32) word r1[8];\r\n        for(unsigned lane=0;lane<8;++lane){\r\
    \n            r1[lane]=rot;\r\n            if(s+lane+1<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s+lane))));\r\
    \n        }\r\n        const vec w1=_mm256_load_si256(reinterpret_cast<const vec*>(r1));\r\
    \n        const vec w2=mul8(w1,w1);\r\n        const vec w3=mul8(w2,w1);\r\n \
    \       mint* const b=a+4*s;\r\n        vec x0,x1,x2,x3;\r\n        transpose_8x4_to_4x8(load8(b),load8(b+8),load8(b+16),load8(b+24),x0,x1,x2,x3);\r\
    \n        const vec s01=add8(x0,x1);\r\n        const vec d01=sub8(x0,x1);\r\n\
    \        const vec s23=add8(x2,x3);\r\n        const vec t=mul8(sub8(x2,x3),iimag);\r\
    \n        vec v0,v1,v2,v3;\r\n        transpose_4x8_to_8x4(add8(s01,s23),mul8(add8(d01,t),w1),mul8(sub8(s01,s23),w2),mul8(sub8(d01,t),w3),v0,v1,v2,v3);\r\
    \n        store8(b,v0);\r\n        store8(b+8,v1);\r\n        store8(b+16,v2);\r\
    \n        store8(b+24,v3);\r\n    }\r\n    for(;s<blocks;++s){\r\n        const\
    \ word rot2=mul(rot,rot);\r\n        const word rot3=mul(rot2,rot);\r\n      \
    \  inverse_butterfly(a+4*s,1,0,rot,rot2,rot3);\r\n        if(s+1<blocks)rot=mul(rot,inverse_rate3(twiddle_index(static_cast<u32>(s))));\r\
    \n    }\r\n}\r\n\r\n#endif\r\n\r\ninline void forward_radix2_first(mint* EEZ_NTT998_RESTRICT\
    \ a,usize n) noexcept{\r\n    const usize half=n>>1;\r\n    usize i=0;\r\n#if\
    \ defined(__AVX2__) || defined(_M_AVX2)\r\n    for(;i+8<=half;i+=8){\r\n     \
    \   const vec x=load8(a+i);\r\n        const vec y=load8(a+half+i);\r\n      \
    \  store8(a+i,add8(x,y));\r\n        store8(a+half+i,sub8(x,y));\r\n    }\r\n\
    #endif\r\n    for(;i<half;++i){\r\n        const word x=raw(a[i]);\r\n       \
    \ const word y=raw(a[half+i]);\r\n        a[i]=from_raw(add(x,y));\r\n       \
    \ a[half+i]=from_raw(sub(x,y));\r\n    }\r\n}\r\n\r\ninline void forward_radix4_stage(mint*\
    \ EEZ_NTT998_RESTRICT a,usize n,int stage) noexcept{\r\n    const int h=static_cast<int>(std::countr_zero(n));\r\
    \n    assert(stage>=0&&stage+2<=h);\r\n    const usize stride=usize(1)<<(h-stage-2);\r\
    \n    const usize blocks=usize(1)<<stage;\r\n#if defined(__AVX2__) || defined(_M_AVX2)\r\
    \n    if(stride>=8)forward_radix4_large(a,blocks,stride);\r\n    else if(stride==4)forward_radix4_p4(a,blocks);\r\
    \n    else if(stride==1)forward_radix4_p1(a,blocks);\r\n    else forward_radix4_scalar(a,blocks,stride);\r\
    \n#else\r\n    forward_radix4_scalar(a,blocks,stride);\r\n#endif\r\n}\r\n\r\n\
    inline void inverse_radix4_stage(mint* EEZ_NTT998_RESTRICT a,usize n,int stage)\
    \ noexcept{\r\n    const int h=static_cast<int>(std::countr_zero(n));\r\n    assert(stage>=0&&stage+2<=h);\r\
    \n    const usize stride=usize(1)<<(h-stage-2);\r\n    const usize blocks=usize(1)<<stage;\r\
    \n#if defined(__AVX2__) || defined(_M_AVX2)\r\n    if(stride>=8)inverse_radix4_large(a,blocks,stride);\r\
    \n    else if(stride==4)inverse_radix4_p4(a,blocks);\r\n    else if(stride==1)inverse_radix4_p1(a,blocks);\r\
    \n    else inverse_radix4_scalar(a,blocks,stride);\r\n#else\r\n    inverse_radix4_scalar(a,blocks,stride);\r\
    \n#endif\r\n}\r\n\r\ninline void final_radix2_scale(mint* EEZ_NTT998_RESTRICT\
    \ a,usize n,word scale_mont) noexcept{\r\n    const usize half=n>>1;\r\n    usize\
    \ i=0;\r\n#if defined(__AVX2__) || defined(_M_AVX2)\r\n    const vec scale=broadcast(scale_mont);\r\
    \n    for(;i+8<=half;i+=8){\r\n        const vec x=load8(a+i);\r\n        const\
    \ vec y=load8(a+half+i);\r\n        store8(a+i,mul8(add8(x,y),scale));\r\n   \
    \     store8(a+half+i,mul8(sub8(x,y),scale));\r\n    }\r\n#endif\r\n    for(;i<half;++i){\r\
    \n        const word x=raw(a[i]);\r\n        const word y=raw(a[half+i]);\r\n\
    \        a[i]=from_raw(mul(add(x,y),scale_mont));\r\n        a[half+i]=from_raw(mul(sub(x,y),scale_mont));\r\
    \n    }\r\n}\r\n\r\ninline void final_radix4_scale(mint* EEZ_NTT998_RESTRICT a,usize\
    \ n,word scale_mont) noexcept{\r\n    const usize stride=n>>2;\r\n    usize i=0;\r\
    \n#if defined(__AVX2__) || defined(_M_AVX2)\r\n    const vec iimag=broadcast(twiddles.iroot[2]);\r\
    \n    const vec scale=broadcast(scale_mont);\r\n    for(;i+8<=stride;i+=8){\r\n\
    \        const vec x0=load8(a+i);\r\n        const vec x1=load8(a+stride+i);\r\
    \n        const vec x2=load8(a+2*stride+i);\r\n        const vec x3=load8(a+3*stride+i);\r\
    \n        const vec s01=add8(x0,x1);\r\n        const vec d01=sub8(x0,x1);\r\n\
    \        const vec s23=add8(x2,x3);\r\n        const vec t=mul8(sub8(x2,x3),iimag);\r\
    \n        store8(a+i,mul8(add8(s01,s23),scale));\r\n        store8(a+stride+i,mul8(add8(d01,t),scale));\r\
    \n        store8(a+2*stride+i,mul8(sub8(s01,s23),scale));\r\n        store8(a+3*stride+i,mul8(sub8(d01,t),scale));\r\
    \n    }\r\n#endif\r\n    for(;i<stride;++i){\r\n        const word x0=raw(a[i]);\r\
    \n        const word x1=raw(a[stride+i]);\r\n        const word x2=raw(a[2*stride+i]);\r\
    \n        const word x3=raw(a[3*stride+i]);\r\n        const word s01=add(x0,x1);\r\
    \n        const word d01=sub(x0,x1);\r\n        const word s23=add(x2,x3);\r\n\
    \        const word t=mul(sub(x2,x3),twiddles.iroot[2]);\r\n        a[i]=from_raw(mul(add(s01,s23),scale_mont));\r\
    \n        a[stride+i]=from_raw(mul(add(d01,t),scale_mont));\r\n        a[2*stride+i]=from_raw(mul(sub(s01,s23),scale_mont));\r\
    \n        a[3*stride+i]=from_raw(mul(sub(d01,t),scale_mont));\r\n    }\r\n}\r\n\
    \r\ninline void forward_dif(mint* EEZ_NTT998_RESTRICT a,usize n) noexcept{\r\n\
    \    if(n<=1)return;\r\n    const int h=static_cast<int>(std::countr_zero(n));\r\
    \n    int stage=0;\r\n    if(h&1){\r\n        forward_radix2_first(a,n);\r\n \
    \       stage=1;\r\n    }\r\n    for(;stage<h;stage+=2)forward_radix4_stage(a,n,stage);\r\
    \n}\r\n\r\ninline void inverse_dit(mint* EEZ_NTT998_RESTRICT a,usize n) noexcept{\r\
    \n    if(n<=1)return;\r\n    const int h=static_cast<int>(std::countr_zero(n));\r\
    \n    const word scale=mint::raw(static_cast<u32>(n)).inv().a;\r\n    if(h&1){\r\
    \n        for(int stage=h-2;stage>=1;stage-=2)inverse_radix4_stage(a,n,stage);\r\
    \n        final_radix2_scale(a,n,scale);\r\n    }else{\r\n        for(int stage=h-2;stage>=2;stage-=2)inverse_radix4_stage(a,n,stage);\r\
    \n        final_radix4_scale(a,n,scale);\r\n    }\r\n}\r\n\r\n#if defined(__AVX2__)\
    \ || defined(_M_AVX2)\r\n\r\nclass aligned_uninitialized_buffer{\r\n    static_assert(std::is_trivially_destructible_v<mint>);\r\
    \n    mint* data_=nullptr;\r\npublic:\r\n    explicit aligned_uninitialized_buffer(usize\
    \ n)\r\n        :data_(static_cast<mint*>(::operator new[](n*sizeof(mint),std::align_val_t{64}))){}\r\
    \n    aligned_uninitialized_buffer(const aligned_uninitialized_buffer&)=delete;\r\
    \n    aligned_uninitialized_buffer& operator=(const aligned_uninitialized_buffer&)=delete;\r\
    \n    ~aligned_uninitialized_buffer(){\r\n        ::operator delete[](data_,std::align_val_t{64});\r\
    \n    }\r\n    mint* data() noexcept{return data_;}\r\n    const mint* data()const\
    \ noexcept{return data_;}\r\n};\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec load8_aligned(const\
    \ mint* p) noexcept{\r\n    return _mm256_load_si256(reinterpret_cast<const __m256i*>(static_cast<const\
    \ void*>(p)));\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void store8_aligned(mint*\
    \ p,vec x) noexcept{\r\n    _mm256_store_si256(reinterpret_cast<__m256i*>(static_cast<void*>(p)),x);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec shrink4_to_2(vec x) noexcept{\r\n    return\
    \ _mm256_min_epu32(x,_mm256_sub_epi32(x,broadcast(mod2)));\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ vec lazy_add8(vec a,vec b) noexcept{return _mm256_add_epi32(a,b);}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ vec lazy_sub8(vec a,vec b) noexcept{\r\n    return _mm256_add_epi32(a,_mm256_sub_epi32(broadcast(mod2),b));\r\
    \n}\r\n\r\ntemplate<bool trivial_twiddle,bool convert_input=false>\r\ninline void\
    \ forward_radix4_block_lazy(mint* b,usize stride,word r1) noexcept{\r\n    const\
    \ word imag=canonicalize(twiddles.root[2]);\r\n    const vec vimag=broadcast(imag);\r\
    \n    const vec vimag_ninv=broadcast(imag*montgomery_ninv);\r\n    const vec vr1=broadcast(r1);\r\
    \n    const vec vr1_ninv=broadcast(r1*montgomery_ninv);\r\n    const word r2=canonicalize(mul(r1,r1));\r\
    \n    const vec vr2=broadcast(r2);\r\n    const vec vr2_ninv=broadcast(r2*montgomery_ninv);\r\
    \n    const word r3=canonicalize(mul(r2,r1));\r\n    const vec vr3=broadcast(r3);\r\
    \n    const vec vr3_ninv=broadcast(r3*montgomery_ninv);\r\n\r\n    for(usize i=0;i<stride;i+=8){\r\
    \n        vec x0=shrink4_to_2(load8_aligned(b+i));\r\n        vec x1=load8_aligned(b+stride+i);\r\
    \n        vec x2=load8_aligned(b+2*stride+i);\r\n        vec x3=load8_aligned(b+3*stride+i);\r\
    \n        if constexpr(!trivial_twiddle){\r\n            x1=mul8_fixed(x1,vr1,vr1_ninv);\r\
    \n            x2=mul8_fixed(x2,vr2,vr2_ninv);\r\n            x3=mul8_fixed(x3,vr3,vr3_ninv);\r\
    \n        }else{\r\n            x1=shrink4_to_2(x1);\r\n            x2=shrink4_to_2(x2);\r\
    \n            x3=shrink4_to_2(x3);\r\n        }\r\n        vec s02=lazy_add8(x0,x2);\r\
    \n        vec d02=lazy_sub8(x0,x2);\r\n        vec s13=lazy_add8(x1,x3);\r\n \
    \       const vec t=mul8_fixed(lazy_sub8(x1,x3),vimag,vimag_ninv);\r\n       \
    \ s02=shrink4_to_2(s02);\r\n        d02=shrink4_to_2(d02);\r\n        s13=shrink4_to_2(s13);\r\
    \n        vec y0=lazy_add8(s02,s13);\r\n        vec y1=lazy_sub8(s02,s13);\r\n\
    \        vec y2=lazy_add8(d02,t);\r\n        vec y3=lazy_sub8(d02,t);\r\n    \
    \    if constexpr(convert_input){\r\n            constexpr word r2c=932051910u;\r\
    \n            const vec vr=broadcast(r2c);\r\n            const vec vn=broadcast(r2c*montgomery_ninv);\r\
    \n            y0=mul8_fixed(y0,vr,vn);\r\n            y1=mul8_fixed(y1,vr,vn);\r\
    \n            y2=mul8_fixed(y2,vr,vn);\r\n            y3=mul8_fixed(y3,vr,vn);\r\
    \n        }\r\n        store8_aligned(b+i,y0);\r\n        store8_aligned(b+stride+i,y1);\r\
    \n        store8_aligned(b+2*stride+i,y2);\r\n        store8_aligned(b+3*stride+i,y3);\r\
    \n    }\r\n}\r\n\r\ntemplate<bool trivial_twiddle,bool convert_input=false>\r\n\
    EEZ_NTT998_ALWAYS_INLINE void forward_radix4_block_pair_lazy(mint* EEZ_NTT998_RESTRICT\
    \ a,mint* EEZ_NTT998_RESTRICT b,usize stride,word r1) noexcept{\r\n    forward_radix4_block_lazy<trivial_twiddle,convert_input>(a,stride,r1);\r\
    \n    forward_radix4_block_lazy<trivial_twiddle,convert_input>(b,stride,r1);\r\
    \n}\r\n\r\ntemplate<bool trivial_twiddle,bool apply_scale,bool convert_output=false,bool\
    \ direct_output=false,bool shrink_output=false>\r\ninline void inverse_radix4_block_lazy(mint*\
    \ b,usize stride,word r1,word scale) noexcept{\r\n    const word iimag=canonicalize(twiddles.iroot[2]);\r\
    \n    const vec viimag=broadcast(iimag);\r\n    const vec viimag_ninv=broadcast(iimag*montgomery_ninv);\r\
    \n    const vec vr1=broadcast(r1);\r\n    const vec vr1_ninv=broadcast(r1*montgomery_ninv);\r\
    \n    const word r2=canonicalize(mul(r1,r1));\r\n    const vec vr2=broadcast(r2);\r\
    \n    const vec vr2_ninv=broadcast(r2*montgomery_ninv);\r\n    const word r3=canonicalize(mul(r2,r1));\r\
    \n    const vec vr3=broadcast(r3);\r\n    const vec vr3_ninv=broadcast(r3*montgomery_ninv);\r\
    \n    const word sc=canonicalize(scale);\r\n\r\n    for(usize i=0;i<stride;i+=8){\r\
    \n        const vec x0=shrink4_to_2(load8_aligned(b+i));\r\n        const vec\
    \ x1=shrink4_to_2(load8_aligned(b+stride+i));\r\n        const vec x2=shrink4_to_2(load8_aligned(b+2*stride+i));\r\
    \n        const vec x3=shrink4_to_2(load8_aligned(b+3*stride+i));\r\n        vec\
    \ s01=lazy_add8(x0,x1);\r\n        vec d01=lazy_sub8(x0,x1);\r\n        vec s23=lazy_add8(x2,x3);\r\
    \n        const vec t=mul8_fixed(lazy_sub8(x2,x3),viimag,viimag_ninv);\r\n   \
    \     s01=shrink4_to_2(s01);\r\n        d01=shrink4_to_2(d01);\r\n        s23=shrink4_to_2(s23);\r\
    \n        vec y0=lazy_add8(s01,s23);\r\n        vec y1=lazy_add8(d01,t);\r\n \
    \       vec y2=lazy_sub8(s01,s23);\r\n        vec y3=lazy_sub8(d01,t);\r\n   \
    \     if constexpr(apply_scale){\r\n            const word s0=sc;\r\n        \
    \    const word s1=trivial_twiddle?s0:canonicalize(mul(s0,r1));\r\n          \
    \  const word s2=trivial_twiddle?s0:canonicalize(mul(s0,r2));\r\n            const\
    \ word s3=trivial_twiddle?s0:canonicalize(mul(s0,r3));\r\n            y0=mul8_fixed(y0,broadcast(s0),broadcast(s0*montgomery_ninv));\r\
    \n            y1=mul8_fixed(y1,broadcast(s1),broadcast(s1*montgomery_ninv));\r\
    \n            y2=mul8_fixed(y2,broadcast(s2),broadcast(s2*montgomery_ninv));\r\
    \n            y3=mul8_fixed(y3,broadcast(s3),broadcast(s3*montgomery_ninv));\r\
    \n        }else if constexpr(!trivial_twiddle){\r\n            y1=mul8_fixed(y1,vr1,vr1_ninv);\r\
    \n            y2=mul8_fixed(y2,vr2,vr2_ninv);\r\n            y3=mul8_fixed(y3,vr3,vr3_ninv);\r\
    \n        }\r\n        if constexpr(convert_output){\r\n            const vec\
    \ one=broadcast(1);\r\n            const vec ninv=broadcast(montgomery_ninv);\r\
    \n            y0=canonicalize8(mul8_fixed(y0,one,ninv));\r\n            y1=canonicalize8(mul8_fixed(y1,one,ninv));\r\
    \n            y2=canonicalize8(mul8_fixed(y2,one,ninv));\r\n            y3=canonicalize8(mul8_fixed(y3,one,ninv));\r\
    \n        }else if constexpr(direct_output){\r\n            y0=canonicalize8(shrink4_to_2(y0));\r\
    \n            y1=canonicalize8(shrink4_to_2(y1));\r\n            y2=canonicalize8(shrink4_to_2(y2));\r\
    \n            y3=canonicalize8(shrink4_to_2(y3));\r\n        }else if constexpr(shrink_output\
    \ && !apply_scale){\r\n            // Only the final stage must expose Montgomery\
    \ values in [0, 2p).\r\n            // apply_scale already reduces each product\
    \ to this range.\r\n            y0=shrink4_to_2(y0);\r\n            y1=shrink4_to_2(y1);\r\
    \n            y2=shrink4_to_2(y2);\r\n            y3=shrink4_to_2(y3);\r\n   \
    \     }\r\n        store8_aligned(b+i,y0);\r\n        store8_aligned(b+stride+i,y1);\r\
    \n        store8_aligned(b+2*stride+i,y2);\r\n        store8_aligned(b+3*stride+i,y3);\r\
    \n    }\r\n}\r\n\r\ninline unsigned adaptive_leaf_log(usize n) noexcept{\r\n \
    \   const unsigned h=static_cast<unsigned>(std::countr_zero(n));\r\n    return(h&1u)?3u:4u;\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\nEEZ_NTT998_ALWAYS_INLINE void\
    \ forward_cache_node(mint* EEZ_NTT998_RESTRICT base,usize block_size,unsigned\
    \ layer,usize block,usize blocks_at_layer,std::array<word,max_log/2+1>& rotation)\
    \ noexcept{\r\n    const usize stride=block_size>>2;\r\n    if constexpr(convert_input)forward_radix4_block_lazy<true,true>(base,stride,montgomery_one);\r\
    \n    else if(block==0)forward_radix4_block_lazy<true>(base,stride,montgomery_one);\r\
    \n    else forward_radix4_block_lazy<false>(base,stride,rotation[layer]);\r\n\
    \    if(block+1<blocks_at_layer)rotation[layer]=canonicalize(mul(rotation[layer],forward_rate3(twiddle_index(static_cast<u32>(block)))));\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_cache_block(mint*\
    \ EEZ_NTT998_RESTRICT base,usize block_size,unsigned layer,usize block,usize blocks_at_layer,std::array<word,max_log/2+1>&\
    \ rotation) noexcept{\r\n    forward_cache_node<convert_input>(base,block_size,layer,block,blocks_at_layer,rotation);\r\
    \n    const usize child_size=block_size>>2;\r\n    for(usize child=0;child<4;++child){\r\
    \n        mint* const p=base+child*child_size;\r\n        const usize cb=block*4+child;\r\
    \n        forward_cache_node(p,child_size,layer+1,cb,blocks_at_layer*4,rotation);\r\
    \n        const usize gsize=child_size>>2;\r\n        for(usize g=0;g<4;++g)forward_cache_node(p+g*gsize,gsize,layer+2,cb*4+g,blocks_at_layer*16,rotation);\r\
    \n    }\r\n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_cache_dfs(mint*\
    \ EEZ_NTT998_RESTRICT base,usize block_size,usize leaf_size,unsigned layer,usize\
    \ block,usize blocks_at_layer,std::array<word,max_log/2+1>& rotation) noexcept{\r\
    \n    if(block_size==leaf_size*64){\r\n        forward_cache_block<convert_input>(base,block_size,layer,block,blocks_at_layer,rotation);\r\
    \n        return;\r\n    }\r\n    const usize stride=block_size>>2;\r\n    if\
    \ constexpr(convert_input)forward_radix4_block_lazy<true,true>(base,stride,montgomery_one);\r\
    \n    else if(block==0)forward_radix4_block_lazy<true>(base,stride,montgomery_one);\r\
    \n    else forward_radix4_block_lazy<false>(base,stride,rotation[layer]);\r\n\
    \    if(block+1<blocks_at_layer)rotation[layer]=canonicalize(mul(rotation[layer],forward_rate3(twiddle_index(static_cast<u32>(block)))));\r\
    \n    const usize child_size=block_size>>2;\r\n    if(child_size==leaf_size)return;\r\
    \n    for(usize child=0;child<4;++child)forward_cache_dfs<false>(base+child*child_size,child_size,leaf_size,layer+1,block*4+child,blocks_at_layer*4,rotation);\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\nEEZ_NTT998_ALWAYS_INLINE void\
    \ forward_cache_pair_node(mint* EEZ_NTT998_RESTRICT a,mint* EEZ_NTT998_RESTRICT\
    \ b,usize block_size,unsigned layer,usize block,usize blocks_at_layer,std::array<word,max_log/2+1>&\
    \ rotation) noexcept{\r\n    const usize stride=block_size>>2;\r\n    if constexpr(convert_input)forward_radix4_block_pair_lazy<true,true>(a,b,stride,montgomery_one);\r\
    \n    else if(block==0)forward_radix4_block_pair_lazy<true>(a,b,stride,montgomery_one);\r\
    \n    else forward_radix4_block_pair_lazy<false>(a,b,stride,rotation[layer]);\r\
    \n    if(block+1<blocks_at_layer)rotation[layer]=canonicalize(mul(rotation[layer],forward_rate3(twiddle_index(static_cast<u32>(block)))));\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_cache_pair_block(mint*\
    \ EEZ_NTT998_RESTRICT a,mint* EEZ_NTT998_RESTRICT b,usize block_size,unsigned\
    \ layer,usize block,usize blocks_at_layer,std::array<word,max_log/2+1>& rotation)\
    \ noexcept{\r\n    forward_cache_pair_node<convert_input>(a,b,block_size,layer,block,blocks_at_layer,rotation);\r\
    \n    const usize child_size=block_size>>2;\r\n    for(usize child=0;child<4;++child){\r\
    \n        mint* const pa=a+child*child_size;\r\n        mint* const pb=b+child*child_size;\r\
    \n        const usize cb=block*4+child;\r\n        forward_cache_pair_node(pa,pb,child_size,layer+1,cb,blocks_at_layer*4,rotation);\r\
    \n        const usize gsize=child_size>>2;\r\n        for(usize g=0;g<4;++g)forward_cache_pair_node(pa+g*gsize,pb+g*gsize,gsize,layer+2,cb*4+g,blocks_at_layer*16,rotation);\r\
    \n    }\r\n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_cache_pair_dfs(mint*\
    \ EEZ_NTT998_RESTRICT a,mint* EEZ_NTT998_RESTRICT b,usize block_size,usize leaf_size,unsigned\
    \ layer,usize block,usize blocks_at_layer,std::array<word,max_log/2+1>& rotation)\
    \ noexcept{\r\n    if(block_size==leaf_size*64){\r\n        forward_cache_pair_block<convert_input>(a,b,block_size,layer,block,blocks_at_layer,rotation);\r\
    \n        return;\r\n    }\r\n    forward_cache_pair_node<convert_input>(a,b,block_size,layer,block,blocks_at_layer,rotation);\r\
    \n    const usize child_size=block_size>>2;\r\n    if(child_size==leaf_size)return;\r\
    \n    for(usize child=0;child<4;++child)forward_cache_pair_dfs<false>(a+child*child_size,b+child*child_size,child_size,leaf_size,layer+1,block*4+child,blocks_at_layer*4,rotation);\r\
    \n}\r\n\r\ntemplate<bool apply_scale,bool convert_output=false,bool direct_output=false,bool\
    \ shrink_output=false>\r\nEEZ_NTT998_ALWAYS_INLINE void inverse_cache_node(mint*\
    \ EEZ_NTT998_RESTRICT base,usize block_size,unsigned layer,usize block,usize blocks_at_layer,word\
    \ scale,std::array<word,max_log/2+1>& rotation) noexcept{\r\n    const usize stride=block_size>>2;\r\
    \n    if(block==0)inverse_radix4_block_lazy<true,apply_scale,convert_output,direct_output,shrink_output>(base,stride,montgomery_one,scale);\r\
    \n    else inverse_radix4_block_lazy<false,apply_scale,convert_output,direct_output,shrink_output>(base,stride,rotation[layer],scale);\r\
    \n    if(block+1<blocks_at_layer)rotation[layer]=canonicalize(mul(rotation[layer],inverse_rate3(twiddle_index(static_cast<u32>(block)))));\r\
    \n}\r\n\r\ntemplate<bool scale_leaf,bool convert_output=false,bool direct_output=false,bool\
    \ shrink_output=false>\r\ninline void inverse_cache_block(mint* EEZ_NTT998_RESTRICT\
    \ base,usize block_size,unsigned layer,usize block,usize blocks_at_layer,word\
    \ scale,std::array<word,max_log/2+1>& rotation) noexcept{\r\n    const usize child_size=block_size>>2;\r\
    \n    const usize gsize=child_size>>2;\r\n    for(usize child=0;child<4;++child){\r\
    \n        mint* const p=base+child*child_size;\r\n        const usize cb=block*4+child;\r\
    \n        for(usize g=0;g<4;++g)inverse_cache_node<scale_leaf>(p+g*gsize,gsize,layer+2,cb*4+g,blocks_at_layer*16,scale,rotation);\r\
    \n        inverse_cache_node<false>(p,child_size,layer+1,cb,blocks_at_layer*4,scale,rotation);\r\
    \n    }\r\n    inverse_cache_node<false,convert_output,direct_output,shrink_output>(base,block_size,layer,block,blocks_at_layer,scale,rotation);\r\
    \n}\r\n\r\ntemplate<bool scale_leaf,bool convert_output=false,bool direct_output=false,bool\
    \ shrink_output=false>\r\ninline void inverse_cache_dfs(mint* EEZ_NTT998_RESTRICT\
    \ base,usize block_size,usize leaf_size,unsigned layer,usize block,usize blocks_at_layer,word\
    \ scale,std::array<word,max_log/2+1>& rotation) noexcept{\r\n    if(block_size==leaf_size*64){\r\
    \n        inverse_cache_block<scale_leaf,convert_output,direct_output,shrink_output>(base,block_size,layer,block,blocks_at_layer,scale,rotation);\r\
    \n        return;\r\n    }\r\n    const usize child_size=block_size>>2;\r\n  \
    \  if(child_size!=leaf_size){\r\n        for(usize child=0;child<4;++child)inverse_cache_dfs<scale_leaf,false>(base+child*child_size,child_size,leaf_size,layer+1,block*4+child,blocks_at_layer*4,scale,rotation);\r\
    \n    }\r\n    const usize stride=block_size>>2;\r\n    if constexpr(scale_leaf){\r\
    \n        if(child_size==leaf_size){\r\n            if(block==0)inverse_radix4_block_lazy<true,true,convert_output,direct_output,shrink_output>(base,stride,montgomery_one,scale);\r\
    \n            else inverse_radix4_block_lazy<false,true,convert_output,direct_output,shrink_output>(base,stride,rotation[layer],scale);\r\
    \n        }else if(block==0)inverse_radix4_block_lazy<true,false,convert_output,direct_output,shrink_output>(base,stride,montgomery_one,scale);\r\
    \n        else inverse_radix4_block_lazy<false,false,convert_output,direct_output,shrink_output>(base,stride,rotation[layer],scale);\r\
    \n    }else if(block==0)inverse_radix4_block_lazy<true,false,convert_output,direct_output,shrink_output>(base,stride,montgomery_one,scale);\r\
    \n    else inverse_radix4_block_lazy<false,false,convert_output,direct_output,shrink_output>(base,stride,rotation[layer],scale);\r\
    \n    if(block+1<blocks_at_layer)rotation[layer]=canonicalize(mul(rotation[layer],inverse_rate3(twiddle_index(static_cast<u32>(block)))));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void convert_to_montgomery(mint* a,usize n)\
    \ noexcept{\r\n    constexpr word r2=932051910u;\r\n    const vec vr2=broadcast(r2);\r\
    \n    const vec vn=broadcast(r2*montgomery_ninv);\r\n    for(usize i=0;i<n;i+=8)store8_aligned(a+i,mul8_fixed(load8_aligned(a+i),vr2,vn));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void convert_from_montgomery(mint* a,usize\
    \ n) noexcept{\r\n    const vec one=broadcast(1);\r\n    const vec ninv=broadcast(montgomery_ninv);\r\
    \n    for(usize i=0;i<n;i+=8)store8_aligned(a+i,canonicalize8(mul8_fixed(load8_aligned(a+i),one,ninv)));\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_adaptive(mint*\
    \ a,usize n,unsigned leaf_log) noexcept{\r\n    const usize leaf_size=usize(1)<<leaf_log;\r\
    \n    if(n==leaf_size){\r\n        if constexpr(convert_input)convert_to_montgomery(a,n);\r\
    \n        return;\r\n    }\r\n    std::array<word,max_log/2+1> rotation{};\r\n\
    \    rotation.fill(canonicalize(montgomery_one));\r\n    if((std::countr_zero(n)-leaf_log)&1u){\r\
    \n        forward_radix2_first(a,n);\r\n        if constexpr(convert_input)convert_to_montgomery(a,n);\r\
    \n        forward_cache_dfs(a,n>>1,leaf_size,0,0,2,rotation);\r\n        forward_cache_dfs(a+(n>>1),n>>1,leaf_size,0,1,2,rotation);\r\
    \n        return;\r\n    }\r\n    forward_cache_dfs<convert_input>(a,n,leaf_size,0,0,1,rotation);\r\
    \n}\r\n\r\ntemplate<bool convert_input=false>\r\ninline void forward_adaptive_pair(mint*\
    \ EEZ_NTT998_RESTRICT a,mint* EEZ_NTT998_RESTRICT b,usize n,unsigned leaf_log)\
    \ noexcept{\r\n    const usize leaf_size=usize(1)<<leaf_log;\r\n    if(n==leaf_size){\r\
    \n        if constexpr(convert_input){\r\n            convert_to_montgomery(a,n);\r\
    \n            convert_to_montgomery(b,n);\r\n        }\r\n        return;\r\n\
    \    }\r\n    std::array<word,max_log/2+1> rotation{};\r\n    rotation.fill(canonicalize(montgomery_one));\r\
    \n    if((std::countr_zero(n)-leaf_log)&1u){\r\n        forward_radix2_first(a,n);\r\
    \n        forward_radix2_first(b,n);\r\n        if constexpr(convert_input){\r\
    \n            convert_to_montgomery(a,n);\r\n            convert_to_montgomery(b,n);\r\
    \n        }\r\n        forward_cache_pair_dfs(a,b,n>>1,leaf_size,0,0,2,rotation);\r\
    \n        forward_cache_pair_dfs(a+(n>>1),b+(n>>1),n>>1,leaf_size,0,1,2,rotation);\r\
    \n        return;\r\n    }\r\n    forward_cache_pair_dfs<convert_input>(a,b,n,leaf_size,0,0,1,rotation);\r\
    \n}\r\n\r\ntemplate<bool convert_output=false,bool direct_output=false>\r\ninline\
    \ void inverse_adaptive(mint* a,usize n,unsigned leaf_log) noexcept{\r\n    const\
    \ usize leaf_size=usize(1)<<leaf_log;\r\n    if(n==leaf_size){\r\n        if constexpr(convert_output)convert_from_montgomery(a,n);\r\
    \n        return;\r\n    }\r\n    const word scale=mint::raw(static_cast<word>(n>>leaf_log)).inv().a;\r\
    \n    std::array<word,max_log/2+1> rotation{};\r\n    rotation.fill(canonicalize(montgomery_one));\r\
    \n    if((std::countr_zero(n)-leaf_log)&1u){\r\n        inverse_cache_dfs<true>(a,n>>1,leaf_size,0,0,2,scale,rotation);\r\
    \n        inverse_cache_dfs<true>(a+(n>>1),n>>1,leaf_size,0,1,2,scale,rotation);\r\
    \n        const usize half=n>>1;\r\n        for(usize i=0;i<half;i+=8){\r\n  \
    \          const vec x=shrink4_to_2(load8_aligned(a+i));\r\n            const\
    \ vec y=shrink4_to_2(load8_aligned(a+half+i));\r\n            vec z0=lazy_add8(x,y);\r\
    \n            vec z1=lazy_sub8(x,y);\r\n            if constexpr(convert_output){\r\
    \n                const vec one=broadcast(1);\r\n                const vec ninv=broadcast(montgomery_ninv);\r\
    \n                z0=canonicalize8(mul8_fixed(z0,one,ninv));\r\n             \
    \   z1=canonicalize8(mul8_fixed(z1,one,ninv));\r\n            }else if constexpr(direct_output){\r\
    \n                z0=canonicalize8(shrink4_to_2(z0));\r\n                z1=canonicalize8(shrink4_to_2(z1));\r\
    \n            }else{\r\n                z0=shrink4_to_2(z0);\r\n             \
    \   z1=shrink4_to_2(z1);\r\n            }\r\n            store8_aligned(a+i,z0);\r\
    \n            store8_aligned(a+half+i,z1);\r\n        }\r\n        return;\r\n\
    \    }\r\n    inverse_cache_dfs<true,convert_output,direct_output,true>(a,n,leaf_size,0,0,1,scale,rotation);\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE __m128i reduce_four_accumulators(vec x) noexcept{\r\
    \n    const vec ninv=broadcast(montgomery_ninv);\r\n    const vec prime=broadcast(mod);\r\
    \n    const vec q=_mm256_mul_epu32(x,ninv);\r\n    const vec sum=_mm256_add_epi64(x,_mm256_mul_epu32(q,prime));\r\
    \n    const vec high=_mm256_bsrli_epi128(sum,4);\r\n    const vec packed=_mm256_permutevar8x32_epi32(high,_mm256_setr_epi32(0,2,4,6,0,0,0,0));\r\
    \n    return _mm256_castsi256_si128(packed);\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ vec reduce_eight_accumulators(vec even,vec odd) noexcept{\r\n    const vec ninv=broadcast(montgomery_ninv);\r\
    \n    const vec prime=broadcast(mod);\r\n    const vec qe=_mm256_mul_epu32(even,ninv);\r\
    \n    const vec qo=_mm256_mul_epu32(odd,ninv);\r\n    const vec re=_mm256_add_epi64(even,_mm256_mul_epu32(qe,prime));\r\
    \n    const vec ro=_mm256_add_epi64(odd,_mm256_mul_epu32(qo,prime));\r\n    return\
    \ shrink4_to_2(_mm256_or_si256(_mm256_bsrli_epi128(re,4),ro));\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE\
    \ void leaf_product8x4(mint* EEZ_NTT998_RESTRICT a,mint* EEZ_NTT998_RESTRICT b,usize\
    \ first_block,const std::array<word,4>& modulus) noexcept{\r\n    alignas(64)\
    \ word lhs[4][16];\r\n    alignas(64) vec even[4]{};\r\n    alignas(64) vec odd[4]{};\r\
    \n    for(unsigned k=0;k<4;++k){\r\n        const usize off=(first_block+k)*8;\r\
    \n        const vec x=canonicalize8(shrink4_to_2(load8_aligned(a+off)));\r\n \
    \       const vec y=canonicalize8(shrink4_to_2(load8_aligned(b+off)));\r\n   \
    \     const word w=canonicalize(modulus[k]);\r\n        _mm256_store_si256(reinterpret_cast<vec*>(lhs[k]),mul8_fixed(x,broadcast(w),broadcast(w*montgomery_ninv)));\r\
    \n        _mm256_store_si256(reinterpret_cast<vec*>(lhs[k]+8),x);\r\n        store8_aligned(b+off,y);\r\
    \n    }\r\n    for(unsigned i=0;i<8;++i){\r\n        for(unsigned k=0;k<4;++k){\r\
    \n            const usize off=(first_block+k)*8;\r\n            const vec y=broadcast(raw(b[off+i]));\r\
    \n            const vec x=_mm256_loadu_si256(reinterpret_cast<const vec*>(lhs[k]+8-i));\r\
    \n            even[k]=_mm256_add_epi64(even[k],_mm256_mul_epu32(y,x));\r\n   \
    \         odd[k]=_mm256_add_epi64(odd[k],_mm256_mul_epu32(y,_mm256_bsrli_epi128(x,4)));\r\
    \n        }\r\n    }\r\n    for(unsigned k=0;k<4;++k)store8_aligned(a+(first_block+k)*8,reduce_eight_accumulators(even[k],odd[k]));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void leaf_product16x2_karatsuba(mint* EEZ_NTT998_RESTRICT\
    \ a,const mint* EEZ_NTT998_RESTRICT b,usize first_block,const std::array<word,2>&\
    \ modulus) noexcept{\r\n    const vec split=_mm256_setr_epi32(0,2,4,6,1,3,5,7);\r\
    \n    alignas(64) word lhs[6][16];\r\n    alignas(64) word rhs[6][8];\r\n    alignas(64)\
    \ vec even[6]{};\r\n    alignas(64) vec odd[6]{};\r\n    word w[2];\r\n    for(unsigned\
    \ k=0;k<2;++k){\r\n        const usize off=(first_block+k)*16;\r\n        const\
    \ vec ax0=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(a+off))),split);\r\
    \n        const vec ax1=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(a+off+8))),split);\r\
    \n        const vec bx0=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(b+off))),split);\r\
    \n        const vec bx1=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(b+off+8))),split);\r\
    \n        const vec ae=_mm256_permute2x128_si256(ax0,ax1,0x20);\r\n        const\
    \ vec ao=_mm256_permute2x128_si256(ax0,ax1,0x31);\r\n        const vec be=_mm256_permute2x128_si256(bx0,bx1,0x20);\r\
    \n        const vec bo=_mm256_permute2x128_si256(bx0,bx1,0x31);\r\n        const\
    \ vec lx[3]{ae,ao,canonicalize8(add8(ae,ao))};\r\n        const vec ry[3]{be,bo,canonicalize8(add8(be,bo))};\r\
    \n        w[k]=canonicalize(modulus[k]);\r\n        const vec vw=broadcast(w[k]);\r\
    \n        const vec vn=broadcast(w[k]*montgomery_ninv);\r\n        for(unsigned\
    \ j=0;j<3;++j){\r\n            const unsigned p=k*3+j;\r\n            _mm256_store_si256(reinterpret_cast<vec*>(lhs[p]),mul8_fixed(lx[j],vw,vn));\r\
    \n            _mm256_store_si256(reinterpret_cast<vec*>(lhs[p]+8),lx[j]);\r\n\
    \            _mm256_store_si256(reinterpret_cast<vec*>(rhs[p]),ry[j]);\r\n   \
    \     }\r\n    }\r\n    for(unsigned i=0;i<8;++i){\r\n        for(unsigned p=0;p<6;++p){\r\
    \n            const vec y=broadcast(rhs[p][i]);\r\n            const vec x=_mm256_loadu_si256(reinterpret_cast<const\
    \ vec*>(lhs[p]+8-i));\r\n            even[p]=_mm256_add_epi64(even[p],_mm256_mul_epu32(y,x));\r\
    \n            odd[p]=_mm256_add_epi64(odd[p],_mm256_mul_epu32(y,_mm256_bsrli_epi128(x,4)));\r\
    \n        }\r\n    }\r\n    for(unsigned k=0;k<2;++k){\r\n        const vec p0=reduce_eight_accumulators(even[k*3],odd[k*3]);\r\
    \n        const vec p1=reduce_eight_accumulators(even[k*3+1],odd[k*3+1]);\r\n\
    \        const vec p2=reduce_eight_accumulators(even[k*3+2],odd[k*3+2]);\r\n \
    \       vec yp1=_mm256_permutevar8x32_epi32(p1,_mm256_setr_epi32(7,0,1,2,3,4,5,6));\r\
    \n        yp1=_mm256_insert_epi32(yp1,canonicalize(mul(static_cast<word>(_mm256_extract_epi32(p1,7)),w[k])),0);\r\
    \n        const vec ce=add8(p0,yp1);\r\n        const vec co=sub8(sub8(p2,p0),p1);\r\
    \n        const vec lo=_mm256_unpacklo_epi32(ce,co);\r\n        const vec hi=_mm256_unpackhi_epi32(ce,co);\r\
    \n        const usize off=(first_block+k)*16;\r\n        store8_aligned(a+off,_mm256_permute2x128_si256(lo,hi,0x20));\r\
    \n        store8_aligned(a+off+8,_mm256_permute2x128_si256(lo,hi,0x31));\r\n \
    \   }\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE word twice(word x) noexcept{return\
    \ x+x;}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec pack4_u32(word x0,word x1,word x2,word\
    \ x3) noexcept{\r\n    return _mm256_cvtepu32_epi64(_mm_setr_epi32(static_cast<int>(x0),static_cast<int>(x1),static_cast<int>(x2),static_cast<int>(x3)));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec mul4_u32(word a0,word b0,word a1,word\
    \ b1,word a2,word b2,word a3,word b3) noexcept{\r\n    return _mm256_mul_epu32(pack4_u32(a0,a1,a2,a3),pack4_u32(b0,b1,b2,b3));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE u64 hsum4_u64(vec x) noexcept{\r\n    __m128i\
    \ s=_mm_add_epi64(_mm256_castsi256_si128(x),_mm256_extracti128_si256(x,1));\r\n\
    \    s=_mm_add_epi64(s,_mm_srli_si128(s,8));\r\n    return static_cast<u64>(_mm_cvtsi128_si64(s));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE vec square8_packed(vec vx,word w) noexcept{\r\
    \n    alignas(32) word x[8],xw[8];\r\n    vx=canonicalize8(shrink4_to_2(vx));\r\
    \n    w=canonicalize(w);\r\n    _mm256_store_si256(reinterpret_cast<vec*>(x),vx);\r\
    \n    _mm256_store_si256(reinterpret_cast<vec*>(xw),mul8_fixed(vx,broadcast(w),broadcast(w*montgomery_ninv)));\r\
    \n\r\n    u64 a0=hsum4_u64(mul4_u32(x[0],x[0],twice(xw[1]),x[7],twice(xw[2]),x[6],twice(xw[3]),x[5]));\r\
    \n    const u64 a1=hsum4_u64(mul4_u32(twice(x[0]),x[1],twice(xw[2]),x[7],twice(xw[3]),x[6],twice(xw[4]),x[5]));\r\
    \n    u64 a2=hsum4_u64(mul4_u32(twice(x[0]),x[2],x[1],x[1],twice(xw[3]),x[7],twice(xw[4]),x[6]));\r\
    \n    const u64 a3=hsum4_u64(mul4_u32(twice(x[0]),x[3],twice(x[1]),x[2],twice(xw[4]),x[7],twice(xw[5]),x[6]));\r\
    \n    u64 a4=hsum4_u64(mul4_u32(twice(x[0]),x[4],twice(x[1]),x[3],x[2],x[2],twice(xw[5]),x[7]));\r\
    \n    const u64 a5=hsum4_u64(mul4_u32(twice(x[0]),x[5],twice(x[1]),x[4],twice(x[2]),x[3],twice(xw[6]),x[7]));\r\
    \n    u64 a6=hsum4_u64(mul4_u32(twice(x[0]),x[6],twice(x[1]),x[5],twice(x[2]),x[4],x[3],x[3]));\r\
    \n    const u64 a7=hsum4_u64(mul4_u32(twice(x[0]),x[7],twice(x[1]),x[6],twice(x[2]),x[5],twice(x[3]),x[4]));\r\
    \n\r\n    const vec extra=mul4_u32(xw[4],x[4],xw[5],x[5],xw[6],x[6],xw[7],x[7]);\r\
    \n    alignas(32) u64 e[4];\r\n    _mm256_store_si256(reinterpret_cast<vec*>(e),extra);\r\
    \n    a0+=e[0];\r\n    a2+=e[1];\r\n    a4+=e[2];\r\n    a6+=e[3];\r\n\r\n   \
    \ const vec lo=_mm256_setr_epi64x(static_cast<long long>(a0),static_cast<long\
    \ long>(a1),static_cast<long long>(a2),static_cast<long long>(a3));\r\n    const\
    \ vec hi=_mm256_setr_epi64x(static_cast<long long>(a4),static_cast<long long>(a5),static_cast<long\
    \ long>(a6),static_cast<long long>(a7));\r\n    return shrink4_to_2(_mm256_set_m128i(reduce_four_accumulators(hi),reduce_four_accumulators(lo)));\r\
    \n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void leaf_square8x4(mint* EEZ_NTT998_RESTRICT\
    \ a,usize first_block,const std::array<word,4>& modulus) noexcept{\r\n    for(unsigned\
    \ k=0;k<4;++k){\r\n        const usize off=(first_block+k)*8;\r\n        store8_aligned(a+off,square8_packed(load8_aligned(a+off),modulus[k]));\r\
    \n    }\r\n}\r\n\r\nEEZ_NTT998_ALWAYS_INLINE void leaf_square16x2_karatsuba(mint*\
    \ EEZ_NTT998_RESTRICT a,usize first_block,const std::array<word,2>& modulus) noexcept{\r\
    \n    const vec split=_mm256_setr_epi32(0,2,4,6,1,3,5,7);\r\n    for(unsigned\
    \ k=0;k<2;++k){\r\n        const usize off=(first_block+k)*16;\r\n        const\
    \ vec x0=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(a+off))),split);\r\
    \n        const vec x1=_mm256_permutevar8x32_epi32(canonicalize8(shrink4_to_2(load8_aligned(a+off+8))),split);\r\
    \n        const vec xe=_mm256_permute2x128_si256(x0,x1,0x20);\r\n        const\
    \ vec xo=_mm256_permute2x128_si256(x0,x1,0x31);\r\n        const vec xs=canonicalize8(add8(xe,xo));\r\
    \n        const word w=canonicalize(modulus[k]);\r\n        const vec p0=square8_packed(xe,w);\r\
    \n        const vec p1=square8_packed(xo,w);\r\n        const vec p2=square8_packed(xs,w);\r\
    \n        vec yp1=_mm256_permutevar8x32_epi32(p1,_mm256_setr_epi32(7,0,1,2,3,4,5,6));\r\
    \n        yp1=_mm256_insert_epi32(yp1,canonicalize(mul(static_cast<word>(_mm256_extract_epi32(p1,7)),w)),0);\r\
    \n        const vec ce=add8(p0,yp1);\r\n        const vec co=sub8(sub8(p2,p0),p1);\r\
    \n        const vec lo=_mm256_unpacklo_epi32(ce,co);\r\n        const vec hi=_mm256_unpackhi_epi32(ce,co);\r\
    \n        store8_aligned(a+off,_mm256_permute2x128_si256(lo,hi,0x20));\r\n   \
    \     store8_aligned(a+off+8,_mm256_permute2x128_si256(lo,hi,0x31));\r\n    }\r\
    \n}\r\n\r\ntemplate<unsigned leaf_size,unsigned parallel_blocks>\r\ninline void\
    \ leaf_products(mint* a,mint* b,usize n) noexcept{\r\n    const usize blocks=n/leaf_size;\r\
    \n    word w=montgomery_one;\r\n    for(usize s=0;s<blocks;s+=parallel_blocks){\r\
    \n        std::array<word,parallel_blocks> modulus{};\r\n        for(unsigned\
    \ k=0;k<parallel_blocks;++k){\r\n            modulus[k]=w;\r\n            const\
    \ usize block=s+k;\r\n            if(block+1<blocks)w=mul(w,forward_rate1(twiddle_index(static_cast<u32>(block))));\r\
    \n        }\r\n        if constexpr(leaf_size==8)leaf_product8x4(a,b,s,modulus);\r\
    \n        else leaf_product16x2_karatsuba(a,b,s,modulus);\r\n    }\r\n}\r\n\r\n\
    template<unsigned leaf_size,unsigned parallel_blocks>\r\ninline void leaf_squares(mint*\
    \ a,usize n) noexcept{\r\n    const usize blocks=n/leaf_size;\r\n    word w=montgomery_one;\r\
    \n    for(usize s=0;s<blocks;s+=parallel_blocks){\r\n        std::array<word,parallel_blocks>\
    \ modulus{};\r\n        for(unsigned k=0;k<parallel_blocks;++k){\r\n         \
    \   modulus[k]=w;\r\n            const usize block=s+k;\r\n            if(block+1<blocks)w=mul(w,forward_rate1(twiddle_index(static_cast<u32>(block))));\r\
    \n        }\r\n        if constexpr(leaf_size==8)leaf_square8x4(a,s,modulus);\r\
    \n        else leaf_square16x2_karatsuba(a,s,modulus);\r\n    }\r\n}\r\n\r\ninline\
    \ void convolution_adaptive_inplace(mint* a,mint* b,usize n) noexcept{\r\n   \
    \ const unsigned leaf_log=adaptive_leaf_log(n);\r\n    forward_adaptive_pair(a,b,n,leaf_log);\r\
    \n    if(leaf_log==3)leaf_products<8,4>(a,b,n);\r\n    else leaf_products<16,2>(a,b,n);\r\
    \n    inverse_adaptive(a,n,leaf_log);\r\n}\r\n\r\ninline void square_adaptive_inplace(mint*\
    \ a,usize n) noexcept{\r\n    const unsigned leaf_log=adaptive_leaf_log(n);\r\n\
    \    forward_adaptive(a,n,leaf_log);\r\n    if(leaf_log==3)leaf_squares<8,4>(a,n);\r\
    \n    else leaf_squares<16,2>(a,n);\r\n    inverse_adaptive(a,n,leaf_log);\r\n\
    }\r\n\r\ninline void convolution_adaptive_normal_inplace(mint* a,mint* b,usize\
    \ n) noexcept{\r\n    const unsigned leaf_log=adaptive_leaf_log(n);\r\n    forward_adaptive_pair<true>(a,b,n,leaf_log);\r\
    \n    if(leaf_log==3)leaf_products<8,4>(a,b,n);\r\n    else leaf_products<16,2>(a,b,n);\r\
    \n    inverse_adaptive<true>(a,n,leaf_log);\r\n}\r\n\r\ninline void convolution_adaptive_mixed_normal_inplace(mint*\
    \ a,mint* b,usize n) noexcept{\r\n    const unsigned leaf_log=adaptive_leaf_log(n);\r\
    \n    forward_adaptive_pair(a,b,n,leaf_log);\r\n    if(leaf_log==3)leaf_products<8,4>(a,b,n);\r\
    \n    else leaf_products<16,2>(a,b,n);\r\n    inverse_adaptive<false,true>(a,n,leaf_log);\r\
    \n}\r\n\r\n#endif\r\n\r\ninline void pointwise_multiply(mint* EEZ_NTT998_RESTRICT\
    \ a,const mint* EEZ_NTT998_RESTRICT b,usize n) noexcept{\r\n    usize i=0;\r\n\
    #if defined(__AVX2__) || defined(_M_AVX2)\r\n    for(;i+8<=n;i+=8)store8(a+i,mul8(load8(a+i),load8(b+i)));\r\
    \n#endif\r\n    for(;i<n;++i)a[i]=from_raw(mul(raw(a[i]),raw(b[i])));\r\n}\r\n\
    \r\ninline void pointwise_square(mint* EEZ_NTT998_RESTRICT a,usize n) noexcept{\r\
    \n    usize i=0;\r\n#if defined(__AVX2__) || defined(_M_AVX2)\r\n    for(;i+8<=n;i+=8){\r\
    \n        const vec x=load8(a+i);\r\n        store8(a+i,mul8(x,x));\r\n    }\r\
    \n#endif\r\n    for(;i<n;++i)a[i]=from_raw(mul(raw(a[i]),raw(a[i])));\r\n}\r\n\
    \r\n}\r\n\r\ninline void forward(std::span<mint> a) noexcept{\r\n    if(a.size()<=1)return;\r\
    \n    assert(valid_ntt_size(a.size()));\r\n    detail::forward_dif(a.data(),a.size());\r\
    \n}\r\n\r\ninline void inverse(std::span<mint> a) noexcept{\r\n    if(a.size()<=1)return;\r\
    \n    assert(valid_ntt_size(a.size()));\r\n    detail::inverse_dit(a.data(),a.size());\r\
    \n}\r\n\r\nnamespace detail{\r\n\r\ninline std::vector<mint> convolution_naive(std::span<const\
    \ mint> a,std::span<const mint> b){\r\n    std::vector<mint> result(convolution_size(a.size(),b.size()));\r\
    \n    for(usize i=0;i<a.size();++i)\r\n        for(usize j=0;j<b.size();++j)\r\
    \n            result[i+j]+=a[i]*b[j];\r\n    return result;\r\n}\r\n\r\ninline\
    \ std::vector<mint> square_naive(std::span<const mint> a){\r\n    std::vector<mint>\
    \ result(convolution_size(a.size(),a.size()));\r\n    for(usize i=0;i<a.size();++i){\r\
    \n        result[2*i]+=a[i]*a[i];\r\n        for(usize j=i+1;j<a.size();++j){\r\
    \n            const mint p=a[i]*a[j];\r\n            result[i+j]+=p+p;\r\n   \
    \     }\r\n    }\r\n    return result;\r\n}\r\n\r\ninline usize checked_transform_size(usize\
    \ n,usize m){\r\n    const usize result=convolution_transform_size(n,m);\r\n \
    \   if(n&&m&&!result)throw std::length_error(\"eez::ntt998: convolution exceeds\
    \ the 2^25 transform limit\");\r\n    return result;\r\n}\r\n\r\ninline void require_ntt_size(usize\
    \ n){\r\n    if(!valid_ntt_size(n))throw std::invalid_argument(\"eez::ntt998:\
    \ transform length must be a power of two in [1, 2^23]\");\r\n}\r\n\r\n}\r\n\r\
    \n#if defined(__AVX2__) || defined(_M_AVX2)\r\n\r\nusing convolution_buffer=detail::aligned_vector;\r\
    \n\r\ninline void convolution_inplace(convolution_buffer& a,convolution_buffer&\
    \ b){\r\n    if(a.size()!=b.size()||!valid_convolution_transform_size(a.size()))\r\
    \n        throw std::invalid_argument(\"eez::ntt998::convolution_inplace: buffer\
    \ sizes must match and be a power of two in [32, 2^25]\");\r\n    detail::convolution_adaptive_inplace(a.data(),b.data(),a.size());\r\
    \n}\r\n\r\n#endif\r\n\r\ninline std::vector<mint> convolution(std::span<const\
    \ mint> a,std::span<const mint> b){\r\n    if(a.empty()||b.empty())return {};\r\
    \n    if(a.data()==b.data()&&a.size()==b.size())return square(a);\r\n    if(std::min(a.size(),b.size())<=naive_cutoff)return\
    \ detail::convolution_naive(a,b);\r\n\r\n    const usize result_size=convolution_size(a.size(),b.size());\r\
    \n    const usize n=detail::checked_transform_size(a.size(),b.size());\r\n   \
    \ detail::aligned_vector fa(n),fb(n);\r\n    std::copy(a.begin(),a.end(),fa.begin());\r\
    \n    std::copy(b.begin(),b.end(),fb.begin());\r\n    detail::convolution_adaptive_inplace(fa.data(),fb.data(),n);\r\
    \n\r\n    std::vector<mint> result(result_size);\r\n    std::copy_n(fa.data(),result_size,result.data());\r\
    \n    return result;\r\n}\r\n\r\ninline std::vector<mint> square(std::span<const\
    \ mint> a){\r\n    if(a.empty())return {};\r\n    if(a.size()<=naive_cutoff)return\
    \ detail::square_naive(a);\r\n\r\n    const usize result_size=convolution_size(a.size(),a.size());\r\
    \n    const usize n=detail::checked_transform_size(a.size(),a.size());\r\n   \
    \ detail::aligned_vector fa(n);\r\n    std::copy(a.begin(),a.end(),fa.begin());\r\
    \n    detail::square_adaptive_inplace(fa.data(),n);\r\n\r\n    std::vector<mint>\
    \ result(result_size);\r\n    std::copy_n(fa.data(),result_size,result.data());\r\
    \n    return result;\r\n}\r\n\r\ninline void convolution_to(std::span<const mint>\
    \ a,std::span<const mint> b,std::span<mint> out,workspace& ws){\r\n    if(a.empty()||b.empty())return;\r\
    \n    const usize result_size=convolution_size(a.size(),b.size());\r\n    if(out.size()<result_size)throw\
    \ std::invalid_argument(\"eez::ntt998::convolution_to: output span is too small\"\
    );\r\n\r\n    if(a.data()==b.data()&&a.size()==b.size()){\r\n        square_to(a,out,ws);\r\
    \n        return;\r\n    }\r\n\r\n    if(std::min(a.size(),b.size())<=naive_cutoff){\r\
    \n        std::fill_n(out.begin(),result_size,mint{});\r\n        for(usize i=0;i<a.size();++i)\r\
    \n            for(usize j=0;j<b.size();++j)\r\n                out[i+j]+=a[i]*b[j];\r\
    \n        return;\r\n    }\r\n\r\n    const usize n=detail::checked_transform_size(a.size(),b.size());\r\
    \n    ws.reserve(n);\r\n    std::fill_n(ws.a_.begin(),n,mint{});\r\n    std::fill_n(ws.b_.begin(),n,mint{});\r\
    \n    std::copy(a.begin(),a.end(),ws.a_.begin());\r\n    std::copy(b.begin(),b.end(),ws.b_.begin());\r\
    \n    detail::convolution_adaptive_inplace(ws.a_.data(),ws.b_.data(),n);\r\n \
    \   std::copy_n(ws.a_.begin(),result_size,out.begin());\r\n}\r\n\r\ninline void\
    \ square_to(std::span<const mint> a,std::span<mint> out,workspace& ws){\r\n  \
    \  if(a.empty())return;\r\n    const usize result_size=convolution_size(a.size(),a.size());\r\
    \n    if(out.size()<result_size)throw std::invalid_argument(\"eez::ntt998::square_to:\
    \ output span is too small\");\r\n\r\n    if(a.size()<=naive_cutoff){\r\n    \
    \    std::fill_n(out.begin(),result_size,mint{});\r\n        for(usize i=0;i<a.size();++i){\r\
    \n            out[2*i]+=a[i]*a[i];\r\n            for(usize j=i+1;j<a.size();++j){\r\
    \n                const mint p=a[i]*a[j];\r\n                out[i+j]+=p+p;\r\n\
    \            }\r\n        }\r\n        return;\r\n    }\r\n\r\n    const usize\
    \ n=detail::checked_transform_size(a.size(),a.size());\r\n    ws.reserve(n);\r\
    \n    std::fill_n(ws.a_.begin(),n,mint{});\r\n    std::copy(a.begin(),a.end(),ws.a_.begin());\r\
    \n    detail::square_adaptive_inplace(ws.a_.data(),n);\r\n    std::copy_n(ws.a_.begin(),result_size,out.begin());\r\
    \n}\r\n\r\ninline void forward_to(std::span<const mint> src,frequency_buffer&\
    \ dst,usize n){\r\n    detail::require_ntt_size(n);\r\n    if(src.size()>n)throw\
    \ std::invalid_argument(\"eez::ntt998::forward_to: source is longer than transform\"\
    );\r\n    dst.data_.assign(n,mint{});\r\n    std::copy(src.begin(),src.end(),dst.data_.begin());\r\
    \n    detail::forward_dif(dst.data_.data(),n);\r\n}\r\n\r\ninline void pointwise_multiply(frequency_buffer&\
    \ lhs,const frequency_buffer& rhs){\r\n    if(lhs.size()!=rhs.size())throw std::invalid_argument(\"\
    eez::ntt998::pointwise_multiply: transform sizes differ\");\r\n    detail::pointwise_multiply(lhs.data_.data(),rhs.data_.data(),lhs.data_.size());\r\
    \n}\r\n\r\ninline void pointwise_square(frequency_buffer& a){\r\n    detail::pointwise_square(a.data_.data(),a.data_.size());\r\
    \n}\r\n\r\ninline void inverse_to(frequency_buffer& src,std::span<mint> out){\r\
    \n    if(src.data_.empty()){\r\n        if(!out.empty())throw std::invalid_argument(\"\
    eez::ntt998::inverse_to: empty transform\");\r\n        return;\r\n    }\r\n \
    \   if(out.size()>src.data_.size())throw std::invalid_argument(\"eez::ntt998::inverse_to:\
    \ output is longer than transform\");\r\n    detail::inverse_dit(src.data_.data(),src.data_.size());\r\
    \n    std::copy_n(src.data_.begin(),out.size(),out.begin());\r\n}\r\n\r\n}\r\n\
    \r\n#undef EEZ_NTT998_ALWAYS_INLINE\r\n#undef EEZ_NTT998_RESTRICT\r\n\r\n\r\n\
    // Public streaming API preserving submission #393594's mixed-normal path.\r\n\
    // read(): next coefficient in [0, mod); called for n values, then m values.\r\
    \n// write(u32): receives n+m-1 canonical coefficients, or none for an empty input.\r\
    \n// This API never exposes normal-representation data as ordinary modint values.\r\
    \nnamespace eez::ntt998{\r\ntemplate<class Reader,class Writer>\r\ninline void\
    \ convolution_normal_io(usize n,usize m,Reader&& read,Writer&& write){\r\n   \
    \ if(std::min(n,m)<=naive_cutoff){\r\n        std::vector<mint> a(n),b(m);\r\n\
    \        for(auto& x:a)x=read();\r\n        for(auto& x:b)x=read();\r\n      \
    \  const auto c=convolution(a,b);\r\n        for(const auto& x:c)write(x.get());\r\
    \n        return;\r\n    }\r\n    const usize z=detail::checked_transform_size(n,m);\r\
    \n    const usize result_size=n+m-1;\r\n    detail::aligned_uninitialized_buffer\
    \ a(z),b(z);\r\n    mint* const first=n<m?b.data():a.data();\r\n    mint* const\
    \ second=n<m?a.data():b.data();\r\n    for(usize i=0;i<n;++i)\r\n        std::construct_at(first+i,mint::montgomery_raw(read()));\r\
    \n    for(usize i=0;i<m;++i)\r\n        std::construct_at(second+i,mint::montgomery_raw(read()));\r\
    \n    const usize a_size=std::max(n,m),b_size=std::min(n,m);\r\n    std::uninitialized_value_construct_n(a.data()+a_size,z-a_size);\r\
    \n    std::uninitialized_value_construct_n(b.data()+b_size,z-b_size);\r\n    detail::convert_to_montgomery(b.data(),(b_size+7)&~usize(7));\r\
    \n    detail::convolution_adaptive_mixed_normal_inplace(a.data(),b.data(),z);\r\
    \n    for(usize i=0;i<result_size;++i)write(a.data()[i].a);\r\n}\r\n}\r\n#line\
    \ 12 \"fast/fps/detail/fps998_inv_ntt.hpp\"\n\n#if defined(__GNUC__) && !defined(__clang__)\
    \ && (defined(__x86_64__) || defined(__i386__))\n#pragma GCC push_options\n#pragma\
    \ GCC optimize(\"O3,unroll-loops\")\n#pragma GCC target(\"avx2,bmi,bmi2,lzcnt,popcnt\"\
    )\n#define EEZ_FPS998_ALWAYS_INLINE inline __attribute__((always_inline))\n#define\
    \ EEZ_FPS998_RESTRICT __restrict__\n#elif defined(__clang__) && (defined(__x86_64__)\
    \ || defined(__i386__))\n#pragma clang attribute push(__attribute__((target(\"\
    avx2,bmi,bmi2,lzcnt,popcnt,ssse3\"))),apply_to=function)\n#define EEZ_FPS998_ALWAYS_INLINE\
    \ inline __attribute__((always_inline))\n#define EEZ_FPS998_RESTRICT __restrict__\n\
    #else\n#define EEZ_FPS998_ALWAYS_INLINE inline\n#define EEZ_FPS998_RESTRICT\n\
    #endif\n\nnamespace eez::fps998::detail::inv_ntt{\nusing mint=ntt998::mint;\n\
    using usize=std::size_t;\nnamespace nd=ntt998::detail;\n\ninline constexpr std::uint32_t\
    \ inv2_value=(mint::MOD+1u)>>1;\ninline constexpr nd::word inv2_mont=nd::canonicalize(mint::raw(inv2_value).a);\n\
    \nEEZ_FPS998_ALWAYS_INLINE nd::word shrink4_scalar(nd::word x) noexcept{\n   \
    \ return x>=nd::mod2?x-nd::mod2:x;\n}\nEEZ_FPS998_ALWAYS_INLINE nd::vec neg8(nd::vec\
    \ x) noexcept{\n    return nd::sub8(_mm256_setzero_si256(),x);\n}\nEEZ_FPS998_ALWAYS_INLINE\
    \ void zero_n(mint* p,usize n) noexcept{\n    std::fill_n(p,n,mint{});\n}\nEEZ_FPS998_ALWAYS_INLINE\
    \ void copy_n(mint* dst,const mint* src,usize n) noexcept{\n    if(n) std::memcpy(dst,src,n*sizeof(mint));\n\
    }\n\ninline void copy_shrink4_to2(mint* EEZ_FPS998_RESTRICT dst,const mint* EEZ_FPS998_RESTRICT\
    \ src,usize n) noexcept{\n    usize i=0;\n    for(;i+8<=n;i+=8) nd::store8(dst+i,nd::shrink4_to_2(nd::load8(src+i)));\n\
    \    for(;i<n;++i) dst[i]=nd::from_raw(shrink4_scalar(nd::raw(src[i])));\n}\n\n\
    inline void sub_inplace(mint* EEZ_FPS998_RESTRICT a,const mint* EEZ_FPS998_RESTRICT\
    \ b,usize n) noexcept{\n    usize i=0;\n    for(;i+8<=n;i+=8){\n        const\
    \ nd::vec x=nd::shrink4_to_2(nd::load8_aligned(a+i));\n        const nd::vec y=nd::shrink4_to_2(nd::load8_aligned(b+i));\n\
    \        nd::store8_aligned(a+i,nd::sub8(x,y));\n    }\n    for(;i<n;++i){\n \
    \       const nd::word x=shrink4_scalar(nd::raw(a[i]));\n        const nd::word\
    \ y=shrink4_scalar(nd::raw(b[i]));\n        a[i]=nd::from_raw(nd::sub(x,y));\n\
    \    }\n}\n\ntemplate<unsigned leaf_size,unsigned parallel_blocks>\ninline void\
    \ leaf_products_shifted(mint* EEZ_FPS998_RESTRICT a,mint* EEZ_FPS998_RESTRICT\
    \ b,usize n,nd::word shift) noexcept{\n    const usize blocks=n/leaf_size;\n \
    \   assert(blocks%parallel_blocks==0);\n    nd::word w=nd::canonicalize(shift);\n\
    \    for(usize s=0;s<blocks;s+=parallel_blocks){\n        std::array<nd::word,parallel_blocks>\
    \ modulus{};\n        for(unsigned k=0;k<parallel_blocks;++k){\n            modulus[k]=w;\n\
    \            const usize block=s+k;\n            if(block+1<blocks)\n        \
    \        w=nd::canonicalize(nd::mul(w,nd::forward_rate1(nd::twiddle_index(static_cast<ntt998::u32>(block)))));\n\
    \        }\n        if constexpr(leaf_size==8) nd::leaf_product8x4(a,b,s,modulus);\n\
    \        else{\n            static_assert(leaf_size==16&&parallel_blocks==2);\n\
    \            nd::leaf_product16x2_karatsuba(a,b,s,modulus);\n        }\n    }\n\
    }\n\ntemplate<unsigned leaf_size>\ninline void block_twist(mint* EEZ_FPS998_RESTRICT\
    \ a,usize n,nd::word ratio) noexcept{\n    static_assert(leaf_size==8||leaf_size==16);\n\
    \    ratio=nd::canonicalize(ratio);\n    nd::word w=nd::canonicalize(nd::montgomery_one);\n\
    \    const usize blocks=n/leaf_size;\n    for(usize s=0;s<blocks;++s){\n     \
    \   const nd::word c=nd::canonicalize(w);\n        const nd::vec vc=nd::broadcast(c);\n\
    \        const nd::vec vcn=nd::broadcast(c*nd::montgomery_ninv);\n        mint*\
    \ const p=a+s*leaf_size;\n        if constexpr(leaf_size==8){\n            nd::store8_aligned(p,nd::mul8_fixed(nd::load8_aligned(p),vc,vcn));\n\
    \        }else{\n            nd::store8_aligned(p,nd::mul8_fixed(nd::load8_aligned(p),vc,vcn));\n\
    \            nd::store8_aligned(p+8,nd::mul8_fixed(nd::load8_aligned(p+8),vc,vcn));\n\
    \        }\n        if(s+1<blocks) w=nd::canonicalize(nd::mul(w,ratio));\n   \
    \ }\n}\n\ntemplate<unsigned leaf_size,unsigned parallel_blocks>\ninline void cubic_leaf(mint*\
    \ EEZ_FPS998_RESTRICT a,mint* EEZ_FPS998_RESTRICT b,usize n,nd::word shift) noexcept{\n\
    \    leaf_products_shifted<leaf_size,parallel_blocks>(a,b,n,shift);\n    leaf_products_shifted<leaf_size,parallel_blocks>(a,b,n,shift);\n\
    \    sub_inplace(a,b,n);\n}\n\ninline void cubic_cyclic(mint* EEZ_FPS998_RESTRICT\
    \ a,mint* EEZ_FPS998_RESTRICT b,usize n) noexcept{\n    assert(n>=16);\n    assert(std::has_single_bit(n));\n\
    \    assert(n<=ntt998::max_convolution_size);\n    const unsigned leaf_log=nd::adaptive_leaf_log(n);\n\
    \    nd::forward_adaptive_pair(a,b,n,leaf_log);\n    if(leaf_log==3) cubic_leaf<8,4>(a,b,n,nd::montgomery_one);\n\
    \    else{\n        assert(leaf_log==4);\n        cubic_leaf<16,2>(a,b,n,nd::montgomery_one);\n\
    \    }\n    nd::inverse_adaptive(a,n,leaf_log);\n}\n\ninline void cubic_negacyclic(mint*\
    \ EEZ_FPS998_RESTRICT a,mint* EEZ_FPS998_RESTRICT b,usize n) noexcept{\n    assert(n>=16);\n\
    \    assert(std::has_single_bit(n));\n    assert(n<=ntt998::max_convolution_size);\n\
    \    const unsigned leaf_log=nd::adaptive_leaf_log(n);\n    const usize blocks=n>>leaf_log;\n\
    \    const unsigned block_log=static_cast<unsigned>(std::countr_zero(blocks));\n\
    \    assert(block_log+1<=nd::max_log);\n    const nd::word psi=nd::canonicalize(nd::twiddles.root[block_log+1]);\n\
    \    const nd::word ipsi=nd::canonicalize(nd::twiddles.iroot[block_log+1]);\n\n\
    \    if(leaf_log==3){\n        block_twist<8>(a,n,psi);\n        block_twist<8>(b,n,psi);\n\
    \    }else{\n        assert(leaf_log==4);\n        block_twist<16>(a,n,psi);\n\
    \        block_twist<16>(b,n,psi);\n    }\n\n    nd::forward_adaptive_pair(a,b,n,leaf_log);\n\
    \    if(leaf_log==3) cubic_leaf<8,4>(a,b,n,psi);\n    else cubic_leaf<16,2>(a,b,n,psi);\n\
    \    nd::inverse_adaptive(a,n,leaf_log);\n\n    if(leaf_log==3) block_twist<8>(a,n,ipsi);\n\
    \    else block_twist<16>(a,n,ipsi);\n}\n\ninline void fold_f_cyclic(std::span<const\
    \ mint> f,mint* EEZ_FPS998_RESTRICT a,usize m) noexcept{\n    const usize lo=std::min(f.size(),m);\n\
    \    copy_n(a,f.data(),lo);\n    zero_n(a+lo,m-lo);\n    if(f.size()<=m) return;\n\
    \    const usize hi=std::min(f.size()-m,m);\n    usize i=0;\n    for(;i+8<=hi;i+=8){\n\
    \        const nd::vec x=nd::shrink4_to_2(nd::load8_aligned(a+i));\n        const\
    \ nd::vec y=nd::shrink4_to_2(nd::load8(f.data()+m+i));\n        nd::store8_aligned(a+i,nd::add8(x,y));\n\
    \    }\n    for(;i<hi;++i){\n        const nd::word x=shrink4_scalar(nd::raw(a[i]));\n\
    \        const nd::word y=shrink4_scalar(nd::raw(f[m+i]));\n        a[i]=nd::from_raw(nd::add(x,y));\n\
    \    }\n}\n\ninline void recover_high(const mint* EEZ_FPS998_RESTRICT a,mint*\
    \ out,usize m,usize len) noexcept{\n    const nd::vec vhalf=nd::broadcast(inv2_mont);\n\
    \    const nd::vec vhalfn=nd::broadcast(inv2_mont*nd::montgomery_ninv);\n    usize\
    \ i=0;\n    for(;i+8<=len;i+=8){\n        const nd::vec a0=nd::shrink4_to_2(nd::load8(a+i));\n\
    \        const nd::vec a1=nd::shrink4_to_2(nd::load8(a+m+i));\n        const nd::vec\
    \ b=nd::shrink4_to_2(nd::load8(out+i));\n        nd::vec x=nd::add8(a0,a1);\n\
    \        x=nd::add8(x,b);\n        x=nd::mul8_fixed(x,vhalf,vhalfn);\n       \
    \ nd::store8(out+i,neg8(x));\n    }\n    for(;i<len;++i){\n        const nd::word\
    \ a0=shrink4_scalar(nd::raw(a[i]));\n        const nd::word a1=shrink4_scalar(nd::raw(a[m+i]));\n\
    \        const nd::word b=shrink4_scalar(nd::raw(out[i]));\n        nd::word x=nd::add(a0,a1);\n\
    \        x=nd::add(x,b);\n        x=nd::mul(x,inv2_mont);\n        out[i]=nd::from_raw(nd::sub(0,x));\n\
    \    }\n}\n\ninline void step_3half(std::span<const mint> f,std::span<mint> out,mint*\
    \ EEZ_FPS998_RESTRICT a,mint* EEZ_FPS998_RESTRICT b,usize m) noexcept{\n    const\
    \ usize n=m<<1;\n    assert(m>=16);\n    assert(std::has_single_bit(m));\n   \
    \ assert(n<=ntt998::max_convolution_size);\n    assert(out.size()>m);\n\n    const\
    \ usize len=std::min(m,out.size()-m);\n    if(!len) return;\n\n    fold_f_cyclic(f,a,m);\n\
    \    copy_n(b,out.data(),m);\n    cubic_cyclic(a,b,m);\n\n    copy_shrink4_to2(out.data()+m,a,len);\n\
    \n    const usize fn=std::min(f.size(),n);\n    copy_n(a,f.data(),fn);\n    zero_n(a+fn,n-fn);\n\
    \n    copy_n(b,out.data(),m);\n    zero_n(b+m,m);\n\n    cubic_negacyclic(a,b,n);\n\
    \    recover_high(a,out.data()+m,m,len);\n}\n}\n\n#undef EEZ_FPS998_RESTRICT\n\
    #undef EEZ_FPS998_ALWAYS_INLINE\n\n#if defined(__clang__) && (defined(__x86_64__)\
    \ || defined(__i386__))\n#pragma clang attribute pop\n#elif defined(__GNUC__)\
    \ && !defined(__clang__) && (defined(__x86_64__) || defined(__i386__))\n#pragma\
    \ GCC pop_options\n#endif\n#line 10 \"fast/fps/detail/fps998_inv.hpp\"\n\n#if\
    \ defined(__GNUC__) && !defined(__clang__) && (defined(__x86_64__) || defined(__i386__))\n\
    #pragma GCC push_options\n#pragma GCC optimize(\"O3,unroll-loops\")\n#pragma GCC\
    \ target(\"avx2,bmi,bmi2,lzcnt,popcnt\")\n#elif defined(__clang__) && (defined(__x86_64__)\
    \ || defined(__i386__))\n#pragma clang attribute push(__attribute__((target(\"\
    avx2,bmi,bmi2,lzcnt,popcnt,ssse3\"))),apply_to=function)\n#endif\n\nnamespace\
    \ eez::fps998::detail{\nusing mint=ntt998::mint;\nusing usize=std::size_t;\nnamespace\
    \ nd=ntt998::detail;\n\ninline constexpr usize inv_naive_cutoff=64;\nstatic_assert(std::has_single_bit(inv_naive_cutoff));\n\
    static_assert(std::is_trivially_copyable_v<mint>);\nstatic_assert(sizeof(mint)==sizeof(std::uint32_t));\n\
    \nstruct inv_workspace{\n    nd::aligned_vector a,b;\n    void reserve(usize n){a.reserve(n);b.reserve(n);}\n\
    \    void ensure(usize n){if(a.size()<n)a.resize(n);if(b.size()<n)b.resize(n);}\n\
    \    [[nodiscard]] usize capacity() const noexcept{return std::min(a.capacity(),b.capacity());}\n\
    };\n\ninline void inv_naive_prefix(std::span<const mint> f,std::span<mint> g){\n\
    \    if(g.empty()) return;\n    const mint g0=f[0].inv();\n    g[0]=g0;\n    for(usize\
    \ i=1;i<g.size();++i){\n        mint s{};\n        const usize r=std::min(i,f.size()-1);\n\
    \        for(usize j=1;j<=r;++j) s+=f[j]*g[i-j];\n        g[i]=-s*g0;\n    }\n\
    }\n\ninline void inv_step_3half(std::span<const mint> f,std::span<mint> out,inv_workspace&\
    \ ws,usize m){\n    const usize n=m<<1;\n    ws.ensure(n);\n    inv_ntt::step_3half(f,out,ws.a.data(),ws.b.data(),m);\n\
    }\n\ninline void inv_to_impl(std::span<const mint> f,std::span<mint> out,inv_workspace&\
    \ ws){\n    const usize target=out.size();\n    const usize base=std::min(target,inv_naive_cutoff);\n\
    \    inv_naive_prefix(f,out.first(base));\n    if(target<=inv_naive_cutoff) return;\n\
    \    ws.reserve(std::bit_ceil(target));\n    for(usize m=inv_naive_cutoff;m<target;m<<=1)\n\
    \        inv_step_3half(f,out,ws,m);\n}\n}\n\n#if defined(__clang__) && (defined(__x86_64__)\
    \ || defined(__i386__))\n#pragma clang attribute pop\n#elif defined(__GNUC__)\
    \ && !defined(__clang__) && (defined(__x86_64__) || defined(__i386__))\n#pragma\
    \ GCC pop_options\n#endif\n#line 11 \"fast/fps/fps998.hpp\"\n\nnamespace eez::fps998{\n\
    \nusing mint=ntt998::mint;\nusing usize=std::size_t;\nusing poly=std::vector<mint>;\n\
    \ninline constexpr usize max_size=ntt998::max_convolution_size;\n\nclass workspace{\n\
    public:\n    workspace()=default;\n\n    explicit workspace(usize n){\n      \
    \  reserve(n);\n    }\n\n    void reserve(usize n){\n        if(n==0) return;\n\
    \n        if(n>max_size)\n            throw std::length_error(\n             \
    \   \"eez::fps998::workspace: size exceeds 2^25\"\n            );\n\n        inv_.reserve(std::bit_ceil(n));\n\
    \    }\n\n    [[nodiscard]] usize capacity() const noexcept{\n        return inv_.capacity();\n\
    \    }\n\nprivate:\n    friend void inv_to(\n        std::span<const mint>,\n\
    \        std::span<mint>,\n        workspace&\n    );\n\n    detail::inv_workspace\
    \ inv_;\n};\n\ninline void inv_to(\n    std::span<const mint> f,\n    std::span<mint>\
    \ out,\n    workspace& ws\n){\n    if(out.empty()) return;\n\n    if(f.empty())\n\
    \        throw std::invalid_argument(\n            \"eez::fps998::inv_to: input\
    \ is empty\"\n        );\n\n    if(f[0]==mint{})\n        throw std::invalid_argument(\n\
    \            \"eez::fps998::inv_to: constant term must be nonzero\"\n        );\n\
    \n    if(out.size()>max_size)\n        throw std::length_error(\n            \"\
    eez::fps998::inv_to: result exceeds the 2^25 limit\"\n        );\n\n    detail::inv_to_impl(f,out,ws.inv_);\n\
    }\n\ninline void inv_to(\n    std::span<const mint> f,\n    std::span<mint> out\n\
    ){\n    workspace ws;\n    inv_to(f,out,ws);\n}\n\ninline poly inv(\n    std::span<const\
    \ mint> f,\n    usize n,\n    workspace& ws\n){\n    poly result(n);\n    inv_to(f,result,ws);\n\
    \    return result;\n}\n\ninline poly inv(\n    std::span<const mint> f,\n   \
    \ usize n\n){\n    workspace ws;\n    return inv(f,n,ws);\n}\n\ninline poly inv(\n\
    \    std::span<const mint> f,\n    workspace& ws\n){\n    return inv(f,f.size(),ws);\n\
    }\n\ninline poly inv(\n    std::span<const mint> f\n){\n    workspace ws;\n  \
    \  return inv(f,f.size(),ws);\n}\n\n}\n#line 5 \"fast/fps/Analytic998.hpp\"\n\
    #include <optional>\n#line 7 \"fast/fps/Analytic998.hpp\"\n\nnamespace eez::fps998\
    \ {\n\ninline constexpr usize analytic_max_size=ntt998::max_ntt_size;\n\nnamespace\
    \ analytic_detail {\ninline void check(usize n) {\n    if(n>analytic_max_size)\
    \ throw std::length_error(\"analytic FPS precision exceeds 2^23\");\n}\n// All\
    \ indices are units. One inverse, two sequential sweeps.\ninline poly reciprocals(usize\
    \ n) {\n    poly r(n);\n    if(n<2)return r;\n    mint z=1;\n    for(usize i=1;i<n;++i){r[i]=z;z*=mint(i);}\n\
    \    z=z.inv();\n    for(usize i=n-1;i>0;--i){r[i]*=z;z*=mint(i);}\n    return\
    \ r;\n}\nusing terms=std::vector<std::pair<usize,mint>>;\ninline constexpr usize\
    \ sparse_cutoff=24;\ninline std::span<const mint> trim(std::span<const mint> f)\
    \ {\n    while(!f.empty() && f.back()==mint{}) f=f.first(f.size()-1);\n    return\
    \ f;\n}\ninline terms support(std::span<const mint> a,usize limit) {\n    terms\
    \ s;\n    for(usize j=1;j<a.size();++j) if(a[j]!=mint{}){\n        s.emplace_back(j,a[j]);\
    \ if(s.size()>limit)break;\n    }\n    return s;\n}\ninline poly sparse_exp(const\
    \ terms& s,usize n,const poly& reciproc) {\n    auto t=s;\n    for(auto& [j,x]:t)x*=mint(j);\n\
    \    poly g(n);g[0]=1;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n   \
    \     for(auto [j,x]:t){if(j>i)break;sum+=x*g[i-j];}\n        g[i]=sum*reciproc[i];\n\
    \    }\n    return g;\n}\n// For g=f^alpha, f Dg=alpha g Df gives at output i\
    \ a term\n// (((alpha+1)*j-i)*f[j]/f[0])*g[i-j]. At i=j the weight is alpha*j*f[j]/f[0];\n\
    // update it by a subtraction per row, instead of multiplying by j inside the\
    \ loop.\ninline poly sparse_power(const terms& terms,usize n,mint alpha,mint scale,mint\
    \ inv_c,const poly& recip) {\n    struct term {usize j;mint x,w;};\n    std::vector<term>\
    \ s;s.reserve(terms.size());\n    for(auto [j,z]:terms){const auto x=z*inv_c;s.push_back({j,x,alpha*mint(j)*x});}\n\
    \    poly g(n);g[0]=scale;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n\
    \        for(auto& v:s){if(v.j>i)break;sum+=v.w*g[i-v.j];v.w-=v.x;}\n        g[i]=sum*recip[i];\n\
    \    }\n    return g;\n}\ninline poly small_product(std::span<const mint> a,std::span<const\
    \ mint> b,usize n){\n    auto r=ntt998::convolution(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \    r.resize(n); return r;\n}\ninline poly exp_with(std::span<const mint> f,usize\
    \ n,const poly& reciproc) {\n    const auto sparse_limit=n<=64?n:sparse_cutoff;\n\
    \    auto s=support(f,sparse_limit);\n    if(s.size()<=sparse_limit)return sparse_exp(s,n,reciproc);\n\
    \    constexpr usize start=64;\n    auto g=sparse_exp(support(f.first(std::min(f.size(),start)),start),start,reciproc);\n\
    \    g.reserve(n);\n    // D=x d/dx. For a Newton lift only [m,m+t) of g*Df is\
    \ needed:\n    // Dg is zero there, and wraps in a length-2m cyclic product land\
    \ below m.\n    poly df(f.size());for(usize j=1;j<f.size();++j)df[j]=f[j]*mint(j);\n\
    \    ntt998::frequency_buffer G,T;\n    workspace iw;\n    for(usize m=start;m<n;m*=2)\
    \ {\n        const usize t=std::min(m,n-m),z=2*m;\n        poly e(t);\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j) {\n                const usize\
    \ v=m+j,hi=std::min(v,df.size()-1);\n                for(usize k=j+1;k<=hi;++k)e[j]+=df[k]*g[v-k];\n\
    \            }\n        } else {\n            ntt998::forward_to(g,G,z);\n   \
    \         ntt998::forward_to(std::span(df).first(std::min(df.size(),m+t)),T,z);\n\
    \            ntt998::pointwise_multiply(T,G);\n            poly full(m+t);ntt998::inverse_to(T,full);\n\
    \            std::copy_n(full.begin()+m,t,e.begin());\n        }\n        // e/g\
    \ = x^{-m}D(f-log(g)); integrate, then apply the high correction.\n        auto\
    \ h=inv(g,t,iw);\n        auto u=small_product(e,h,t);\n        for(usize j=0;j<t;++j)u[j]*=reciproc[m+j];\n\
    \        if(t<=m/2) {\n            auto v=small_product(g,u,t);\n            g.insert(g.end(),v.begin(),v.end());\n\
    \        } else {\n            ntt998::forward_to(u,T,z);\n            ntt998::pointwise_multiply(T,G);\n\
    \            g.resize(m+t);\n            ntt998::inverse_to(T,std::span(g).subspan(m,t));\n\
    \        }\n    }\n    return g;\n}\ninline poly log_with(std::span<const mint>\
    \ f,usize n,const poly& reciproc) {\n    auto s=support(f,n<=64?n:sparse_cutoff);\n\
    \    if(s.size()<=(n<=64?n:sparse_cutoff)){\n        // f D(log f)=Df. Keep coefficients\
    \ of D(log f) until the final division.\n        poly g(n);\n        for(usize\
    \ j=1;j<n;++j){\n            mint v=j<f.size()?mint(j)*f[j]:mint{};\n        \
    \    for(auto [k,x]:s){if(k>=j)break;v-=x*g[j-k];}\n            g[j]=v;\n    \
    \    }\n        for(usize j=1;j<n;++j)g[j]*=reciproc[j];\n        return g;\n\
    \    }\n    poly d(f.size()-1);\n    for(usize j=0;j<d.size();++j)d[j]=mint(j+1)*f[j+1];\n\
    \    auto r=small_product(d,inv(f,n-1),n-1);\n    r.resize(n);\n    for(usize\
    \ j=n-1;j>0;--j)r[j]=r[j-1]*reciproc[j];\n    r[0]=0; return r;\n}\n} // namespace\
    \ analytic_detail\n\n// Modulo 998244353, output exactly n coefficients (read\
    \ missing coefficients as zero).\ninline poly exp(std::span<const mint> f,usize\
    \ n) {\n    analytic_detail::check(n);if(!n)return {};\n    f=f.first(std::min(n,f.size()));\n\
    \    if(!f.empty() && f[0]!=mint{})throw std::invalid_argument(\"exp requires\
    \ constant 0\");\n    f=analytic_detail::trim(f);\n    if(f.empty()){poly r(n);r[0]=1;return\
    \ r;}\n    return analytic_detail::exp_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly log(std::span<const mint> f,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    f=f.first(std::min(n,f.size()));\n    if(f.empty() || f[0]!=mint(1))throw\
    \ std::invalid_argument(\"log requires constant 1\");\n    f=analytic_detail::trim(f);\n\
    \    if(f.size()==1)return poly(n);\n    return analytic_detail::log_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly pow(std::span<const mint> f,std::uint64_t k,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    if(!k){poly r(n);r[0]=1;return r;}\n    f=f.first(std::min(n,f.size()));\n\
    \    usize v=0;while(v<f.size() && f[v]==mint{})++v;\n    if(v==f.size() || (v\
    \ && k>(n-1)/v))return poly(n);\n    if(k==1){poly r(f.begin(),f.end());r.resize(n);return\
    \ r;}\n    const usize shift=v*static_cast<usize>(k),len=n-shift;\n    f=analytic_detail::trim(f.subspan(v,std::min(len,f.size()-v)));\n\
    \    if(f.size()==1 || mint(k)==mint{}){poly r(n);r[shift]=f[0].pow(k);return\
    \ r;}\n    if(k==2){auto r=ntt998::square(f);r.resize(len);r.insert(r.begin(),shift,mint{});return\
    \ r;}\n    const auto alpha=mint(k),scale=f[0].pow(k),inv_c=f[0].inv();\n    auto\
    \ reciproc=analytic_detail::reciprocals(len);\n    const auto cutoff=len<=64?len:analytic_detail::sparse_cutoff;\n\
    \    auto s=analytic_detail::support(f,cutoff);\n    poly g;\n    if(s.size()<=cutoff)\
    \ {\n        g=analytic_detail::sparse_power(s,len,alpha,scale,inv_c,reciproc);\n\
    \    } else {\n        poly a(f.begin(),f.end());\n        for(auto& x:a)x*=inv_c;\n\
    \        auto l=analytic_detail::log_with(a,len,reciproc);\n        for(auto&\
    \ x:l)x*=alpha;\n        g=analytic_detail::exp_with(l,len,reciproc);\n      \
    \  for(auto& x:g)x*=scale;\n    }\n    g.insert(g.begin(),shift,mint{});\n   \
    \ return g;\n}\n// Choose the sign of the first nonzero coefficient via a scalar\
    \ root callback.\ntemplate<class Root>\ninline std::optional<poly> sqrt(std::span<const\
    \ mint> f,usize n,Root root) {\n    analytic_detail::check(n);if(!n)return poly{};\n\
    \    f=analytic_detail::trim(f.first(std::min(n,f.size())));\n    usize v=0;while(v<f.size()\
    \ && f[v]==mint{})++v;\n    if(v==f.size())return poly(n);\n    if(v%2)return\
    \ std::nullopt;\n    auto c=root(f[v]);\n    if(!c || (*c)*(*c)!=f[v])return std::nullopt;\n\
    \    const usize len=n-v;\n    f=f.subspan(v);\n    const mint inv2=mint::raw((mint::MOD+1)/2);\n\
    \    if(f.size()==1){poly g(n);g[v/2]=*c;return g;}\n    if(len>64){\n       \
    \ auto terms=analytic_detail::support(f,analytic_detail::sparse_cutoff);\n   \
    \     if(terms.size()<=analytic_detail::sparse_cutoff){\n            auto g=analytic_detail::sparse_power(terms,len,inv2,*c,f[0].inv(),analytic_detail::reciprocals(len));\n\
    \            g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n        }\n\
    \    }\n    const mint inv2c=inv2*c->inv();\n    const usize base=std::min<usize>(64,len);\n\
    \    poly g;g.reserve(len);g.push_back(*c);\n    for(usize i=1;i<base;++i) {\n\
    \        mint a=i<f.size()?f[i]:mint{};\n        for(usize j=1;j<i;++j)a-=g[j]*g[i-j];\n\
    \        g.push_back(a*inv2c);\n    }\n    workspace iw;\n    while(g.size()<len)\
    \ {\n        const usize m=g.size(),t=std::min(len-m,m);\n        poly e(t);\n\
    \        // Only [m,m+t) of g^2 contributes to the Newton correction.\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j)\n                for(usize\
    \ k=j+1;k<m;++k)e[j]+=g[k]*g[m+j-k];\n        } else {\n            auto sq=ntt998::square(g);\n\
    \            for(usize j=0;j<t && m+j<sq.size();++j)e[j]=sq[m+j];\n        }\n\
    \        for(usize j=0;j<t;++j)e[j]=((m+j<f.size()?f[m+j]:mint{})-e[j])*inv2;\n\
    \        auto b=analytic_detail::small_product(e,inv(g,t,iw),t);\n        g.insert(g.end(),b.begin(),b.end());\n\
    \    }\n    g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n}\n} // namespace\
    \ eez::fps998\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/Analytic998.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/Analytic998.hpp.html\n#include\
    \ \"fps998.hpp\"\n#include <cstdint>\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::fps998 {\n\ninline constexpr usize analytic_max_size=ntt998::max_ntt_size;\n\
    \nnamespace analytic_detail {\ninline void check(usize n) {\n    if(n>analytic_max_size)\
    \ throw std::length_error(\"analytic FPS precision exceeds 2^23\");\n}\n// All\
    \ indices are units. One inverse, two sequential sweeps.\ninline poly reciprocals(usize\
    \ n) {\n    poly r(n);\n    if(n<2)return r;\n    mint z=1;\n    for(usize i=1;i<n;++i){r[i]=z;z*=mint(i);}\n\
    \    z=z.inv();\n    for(usize i=n-1;i>0;--i){r[i]*=z;z*=mint(i);}\n    return\
    \ r;\n}\nusing terms=std::vector<std::pair<usize,mint>>;\ninline constexpr usize\
    \ sparse_cutoff=24;\ninline std::span<const mint> trim(std::span<const mint> f)\
    \ {\n    while(!f.empty() && f.back()==mint{}) f=f.first(f.size()-1);\n    return\
    \ f;\n}\ninline terms support(std::span<const mint> a,usize limit) {\n    terms\
    \ s;\n    for(usize j=1;j<a.size();++j) if(a[j]!=mint{}){\n        s.emplace_back(j,a[j]);\
    \ if(s.size()>limit)break;\n    }\n    return s;\n}\ninline poly sparse_exp(const\
    \ terms& s,usize n,const poly& reciproc) {\n    auto t=s;\n    for(auto& [j,x]:t)x*=mint(j);\n\
    \    poly g(n);g[0]=1;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n   \
    \     for(auto [j,x]:t){if(j>i)break;sum+=x*g[i-j];}\n        g[i]=sum*reciproc[i];\n\
    \    }\n    return g;\n}\n// For g=f^alpha, f Dg=alpha g Df gives at output i\
    \ a term\n// (((alpha+1)*j-i)*f[j]/f[0])*g[i-j]. At i=j the weight is alpha*j*f[j]/f[0];\n\
    // update it by a subtraction per row, instead of multiplying by j inside the\
    \ loop.\ninline poly sparse_power(const terms& terms,usize n,mint alpha,mint scale,mint\
    \ inv_c,const poly& recip) {\n    struct term {usize j;mint x,w;};\n    std::vector<term>\
    \ s;s.reserve(terms.size());\n    for(auto [j,z]:terms){const auto x=z*inv_c;s.push_back({j,x,alpha*mint(j)*x});}\n\
    \    poly g(n);g[0]=scale;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n\
    \        for(auto& v:s){if(v.j>i)break;sum+=v.w*g[i-v.j];v.w-=v.x;}\n        g[i]=sum*recip[i];\n\
    \    }\n    return g;\n}\ninline poly small_product(std::span<const mint> a,std::span<const\
    \ mint> b,usize n){\n    auto r=ntt998::convolution(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \    r.resize(n); return r;\n}\ninline poly exp_with(std::span<const mint> f,usize\
    \ n,const poly& reciproc) {\n    const auto sparse_limit=n<=64?n:sparse_cutoff;\n\
    \    auto s=support(f,sparse_limit);\n    if(s.size()<=sparse_limit)return sparse_exp(s,n,reciproc);\n\
    \    constexpr usize start=64;\n    auto g=sparse_exp(support(f.first(std::min(f.size(),start)),start),start,reciproc);\n\
    \    g.reserve(n);\n    // D=x d/dx. For a Newton lift only [m,m+t) of g*Df is\
    \ needed:\n    // Dg is zero there, and wraps in a length-2m cyclic product land\
    \ below m.\n    poly df(f.size());for(usize j=1;j<f.size();++j)df[j]=f[j]*mint(j);\n\
    \    ntt998::frequency_buffer G,T;\n    workspace iw;\n    for(usize m=start;m<n;m*=2)\
    \ {\n        const usize t=std::min(m,n-m),z=2*m;\n        poly e(t);\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j) {\n                const usize\
    \ v=m+j,hi=std::min(v,df.size()-1);\n                for(usize k=j+1;k<=hi;++k)e[j]+=df[k]*g[v-k];\n\
    \            }\n        } else {\n            ntt998::forward_to(g,G,z);\n   \
    \         ntt998::forward_to(std::span(df).first(std::min(df.size(),m+t)),T,z);\n\
    \            ntt998::pointwise_multiply(T,G);\n            poly full(m+t);ntt998::inverse_to(T,full);\n\
    \            std::copy_n(full.begin()+m,t,e.begin());\n        }\n        // e/g\
    \ = x^{-m}D(f-log(g)); integrate, then apply the high correction.\n        auto\
    \ h=inv(g,t,iw);\n        auto u=small_product(e,h,t);\n        for(usize j=0;j<t;++j)u[j]*=reciproc[m+j];\n\
    \        if(t<=m/2) {\n            auto v=small_product(g,u,t);\n            g.insert(g.end(),v.begin(),v.end());\n\
    \        } else {\n            ntt998::forward_to(u,T,z);\n            ntt998::pointwise_multiply(T,G);\n\
    \            g.resize(m+t);\n            ntt998::inverse_to(T,std::span(g).subspan(m,t));\n\
    \        }\n    }\n    return g;\n}\ninline poly log_with(std::span<const mint>\
    \ f,usize n,const poly& reciproc) {\n    auto s=support(f,n<=64?n:sparse_cutoff);\n\
    \    if(s.size()<=(n<=64?n:sparse_cutoff)){\n        // f D(log f)=Df. Keep coefficients\
    \ of D(log f) until the final division.\n        poly g(n);\n        for(usize\
    \ j=1;j<n;++j){\n            mint v=j<f.size()?mint(j)*f[j]:mint{};\n        \
    \    for(auto [k,x]:s){if(k>=j)break;v-=x*g[j-k];}\n            g[j]=v;\n    \
    \    }\n        for(usize j=1;j<n;++j)g[j]*=reciproc[j];\n        return g;\n\
    \    }\n    poly d(f.size()-1);\n    for(usize j=0;j<d.size();++j)d[j]=mint(j+1)*f[j+1];\n\
    \    auto r=small_product(d,inv(f,n-1),n-1);\n    r.resize(n);\n    for(usize\
    \ j=n-1;j>0;--j)r[j]=r[j-1]*reciproc[j];\n    r[0]=0; return r;\n}\n} // namespace\
    \ analytic_detail\n\n// Modulo 998244353, output exactly n coefficients (read\
    \ missing coefficients as zero).\ninline poly exp(std::span<const mint> f,usize\
    \ n) {\n    analytic_detail::check(n);if(!n)return {};\n    f=f.first(std::min(n,f.size()));\n\
    \    if(!f.empty() && f[0]!=mint{})throw std::invalid_argument(\"exp requires\
    \ constant 0\");\n    f=analytic_detail::trim(f);\n    if(f.empty()){poly r(n);r[0]=1;return\
    \ r;}\n    return analytic_detail::exp_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly log(std::span<const mint> f,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    f=f.first(std::min(n,f.size()));\n    if(f.empty() || f[0]!=mint(1))throw\
    \ std::invalid_argument(\"log requires constant 1\");\n    f=analytic_detail::trim(f);\n\
    \    if(f.size()==1)return poly(n);\n    return analytic_detail::log_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly pow(std::span<const mint> f,std::uint64_t k,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    if(!k){poly r(n);r[0]=1;return r;}\n    f=f.first(std::min(n,f.size()));\n\
    \    usize v=0;while(v<f.size() && f[v]==mint{})++v;\n    if(v==f.size() || (v\
    \ && k>(n-1)/v))return poly(n);\n    if(k==1){poly r(f.begin(),f.end());r.resize(n);return\
    \ r;}\n    const usize shift=v*static_cast<usize>(k),len=n-shift;\n    f=analytic_detail::trim(f.subspan(v,std::min(len,f.size()-v)));\n\
    \    if(f.size()==1 || mint(k)==mint{}){poly r(n);r[shift]=f[0].pow(k);return\
    \ r;}\n    if(k==2){auto r=ntt998::square(f);r.resize(len);r.insert(r.begin(),shift,mint{});return\
    \ r;}\n    const auto alpha=mint(k),scale=f[0].pow(k),inv_c=f[0].inv();\n    auto\
    \ reciproc=analytic_detail::reciprocals(len);\n    const auto cutoff=len<=64?len:analytic_detail::sparse_cutoff;\n\
    \    auto s=analytic_detail::support(f,cutoff);\n    poly g;\n    if(s.size()<=cutoff)\
    \ {\n        g=analytic_detail::sparse_power(s,len,alpha,scale,inv_c,reciproc);\n\
    \    } else {\n        poly a(f.begin(),f.end());\n        for(auto& x:a)x*=inv_c;\n\
    \        auto l=analytic_detail::log_with(a,len,reciproc);\n        for(auto&\
    \ x:l)x*=alpha;\n        g=analytic_detail::exp_with(l,len,reciproc);\n      \
    \  for(auto& x:g)x*=scale;\n    }\n    g.insert(g.begin(),shift,mint{});\n   \
    \ return g;\n}\n// Choose the sign of the first nonzero coefficient via a scalar\
    \ root callback.\ntemplate<class Root>\ninline std::optional<poly> sqrt(std::span<const\
    \ mint> f,usize n,Root root) {\n    analytic_detail::check(n);if(!n)return poly{};\n\
    \    f=analytic_detail::trim(f.first(std::min(n,f.size())));\n    usize v=0;while(v<f.size()\
    \ && f[v]==mint{})++v;\n    if(v==f.size())return poly(n);\n    if(v%2)return\
    \ std::nullopt;\n    auto c=root(f[v]);\n    if(!c || (*c)*(*c)!=f[v])return std::nullopt;\n\
    \    const usize len=n-v;\n    f=f.subspan(v);\n    const mint inv2=mint::raw((mint::MOD+1)/2);\n\
    \    if(f.size()==1){poly g(n);g[v/2]=*c;return g;}\n    if(len>64){\n       \
    \ auto terms=analytic_detail::support(f,analytic_detail::sparse_cutoff);\n   \
    \     if(terms.size()<=analytic_detail::sparse_cutoff){\n            auto g=analytic_detail::sparse_power(terms,len,inv2,*c,f[0].inv(),analytic_detail::reciprocals(len));\n\
    \            g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n        }\n\
    \    }\n    const mint inv2c=inv2*c->inv();\n    const usize base=std::min<usize>(64,len);\n\
    \    poly g;g.reserve(len);g.push_back(*c);\n    for(usize i=1;i<base;++i) {\n\
    \        mint a=i<f.size()?f[i]:mint{};\n        for(usize j=1;j<i;++j)a-=g[j]*g[i-j];\n\
    \        g.push_back(a*inv2c);\n    }\n    workspace iw;\n    while(g.size()<len)\
    \ {\n        const usize m=g.size(),t=std::min(len-m,m);\n        poly e(t);\n\
    \        // Only [m,m+t) of g^2 contributes to the Newton correction.\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j)\n                for(usize\
    \ k=j+1;k<m;++k)e[j]+=g[k]*g[m+j-k];\n        } else {\n            auto sq=ntt998::square(g);\n\
    \            for(usize j=0;j<t && m+j<sq.size();++j)e[j]=sq[m+j];\n        }\n\
    \        for(usize j=0;j<t;++j)e[j]=((m+j<f.size()?f[m+j]:mint{})-e[j])*inv2;\n\
    \        auto b=analytic_detail::small_product(e,inv(g,t,iw),t);\n        g.insert(g.end(),b.begin(),b.end());\n\
    \    }\n    g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n}\n} // namespace\
    \ eez::fps998\n"
  dependsOn:
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/fps/Analytic998.hpp
  requiredBy:
  - fast/fps/MatrixSeries.hpp
  - benchmarks/fps_analytic998.cpp
  - tests/fast_analytic998.cpp
  - tests/fast_matrix_series.cpp
  timestamp: '2026-12-21 21:15:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
documentation_of: fast/fps/Analytic998.hpp
layout: document
title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\u30FB\
  \u51AA\u30FB\u5E73\u65B9\u6839\uFF08fast\uFF09"
---

法 $p=998244353$ の係数列 $f$ と精度 $N$ に対して、
$\exp(f),\log(f),f^k,\sqrt f$ のいずれかを $x^N$ で打ち切って求める。

## API

名前空間は `eez::fps998`。入力は低次から並べた `std::span<const mint>`。
不足する係数は 0 とみなし、結果は常に長さ $N$ とする。

| 関数 | 条件・返り値 |
|:--|:--|
| `exp(f,N)` | $f(0)=0$。指数の係数列を返す。 |
| `log(f,N)` | $f(0)=1$。定数項が $0$ の対数を返す。 |
| `pow(f,k,N)` | `std::uint64_t` の指数 $k$。$k=0$ なら零級数に対しても $1$。 |
| `sqrt(f,N,root)` | $g^2\equiv f\pmod{x^N}$ の解を `std::optional<poly>` で返す。零級数の解には零級数を選ぶ。 |

`root(c)` は最初の非零係数 $c$ の希望する平方根を `std::optional<mint>` で返す関数。根の符号はその指定に従う。先頭次数が奇数、またはスカラーの根を取得・検証できない場合、`sqrt` は `std::nullopt` を返す。不定な高次係数は 0 とする。

$0\le N\le2^{23}$。長さ 0 は定数項を検査せず空の結果を返す。非零長での `exp` / `log` の定数項違反は `std::invalid_argument`、長さ上限を超えると `std::length_error`。
C++20、x86 の AVX2・BMI・BMI2・LZCNT・POPCNT など [fast NTT](../../fast/convolution/ntt998.hpp.html) と同じ命令セット・ビルド条件が必要。移植性が必要なら [daily の FPS](../../daily/fps/FPS.hpp.html) を使う。

~~~cpp
#include "fast/fps/Analytic998.hpp"
using namespace eez::fps998;
auto e = exp(poly{0, 1}, 4);     // [1, 1, 1/2, 1/6] (mod p)
auto l = log(poly{1, 1}, 4);     // [0, 1, -1/2, 1/3]
auto p = pow(poly{0, 1}, 3, 5);  // [0, 0, 0, 1, 0]
auto s = eez::fps998::sqrt(poly{1, 2, 1}, 3, [](mint c) -> std::optional<mint> {
    if (c == mint(1)) return mint(1); // この例では定数項 1 の枝 [1, 1, 0]
    return std::nullopt;
});
~~~

## 計算量と使い分け

$N\ge2$ の密な入力は時間 $O(N\log N)$、領域 $O(N)$。`pow` はさらにスカラー冪の $O(\log k)$（$k\ge2$）、`sqrt` はスカラー平方根 1 回を要する。スカラー冪が不要な場合や零級数は早期に返す。

- `exp` / `log` / `pow`：短い級数と非定数の非零項数 $s\le24$ は係数漸化式で計算する。時間は $s>0$ で $O(Ns)$、$s=0$ で $O(N)$。正の先頭次数をもつ `pow` は、まず次数のずれを取り除く。正規化後の疎な `sqrt` も $2^{-1}$ 乗用の同じ係数漸化式で計算する。
- 密な `exp` は $$D=x\,d/dx$$ として、既知の $g\equiv\exp(f)\pmod{x^m}$ から高次部の $gDf-Dg$ を長さ $2m$ の巡回積で取り出す。$g$ で割って積分し、得られた補正に $g$ を掛ける。倍精度への更新では $g$ の変換結果をこの二つの積で再利用する。
- `sqrt` は $(f-g^2)/(2g)$ の新しい係数だけを計算する。最後の段で追加する係数が 16 個以下なら必要な区間を直接走査し、不要な全長変換を避ける。

## 実測

Xeon Platinum 8573C、GCC 14.2、`-O3 -mavx2`。密な乱数入力、`pow` は $k=117$・定数項 1。3 実装を同じコアで交互に測定し、ウォームアップ後 7 回の中央値を採った。各出力は計測外で全係数を照合した。以下は $N=262144$、単位 ms。

| | fast | 同じ AVX 畳み込みを渡した汎用 FPS | portable daily |
|:--|--:|--:|--:|
| exp | 60.2 | 71.1 | 911.1 |
| log | 35.6 | 57.7 | 752.6 |
| pow | 82.6 | 111.1 | 1491.2 |
| sqrt | 36.4 | 71.4 | 1016.4 |

すべての長さで最速とは限らない。同じ条件の $N=65536$ の `pow` は fast 42.3 ms、同じ AVX 畳み込みの汎用版 34.2 ms、portable daily 539.3 ms だった。この一点を根拠にサイズ専用の分岐は設けていない。[測定コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/fps_analytic998.cpp)・[他の長さの測定値](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/results/fps_analytic998_xeon8573c.csv)。

疎入力は非零項の配置でも変わる。$N=4096$、定数項 1、非定数項 13 個・$k=117$ の交互測定では、密な経路を使った初版に対して、疎な冪の漸化式は 1036 → 162 µs（次数 1～13）、879 → 140 µs（等間隔に配置）。平方根はそれぞれ 393 → 142 µs、309 → 114 µs。疎な経路では、出力次数が一つ増えるごとに各項の重みを減算一回で更新する。測定コードには精度・反復回数・非定数項数・配置を渡せる（例：`./bench 4096 7 13 spread`）。

## Verify

Library Checker の [exp](https://judge.yosupo.jp/problem/exp_of_formal_power_series)、[log](https://judge.yosupo.jp/problem/log_of_formal_power_series)、[pow](https://judge.yosupo.jp/problem/pow_of_formal_power_series)、[sqrt](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) に対応する。平方根には符号の異なる正解がありうるため、例の出力と文字列を比べる代わりに公式 checker で検証できる。
