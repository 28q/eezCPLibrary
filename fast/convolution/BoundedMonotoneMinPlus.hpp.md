---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ConvexKernelMin.hpp
    title: "\u975E\u7B49\u9593\u9694\u5EA7\u6A19\u3067\u306E\u51F8\u30AB\u30FC\u30CD\
      \u30EB\u6700\u5C0F\u5316\u3068 min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
    title: fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
    title: fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneLowBand.hpp
    title: fast/convolution/detail/BoundedMonotoneLowBand.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneLowRuns.hpp
    title: fast/convolution/detail/BoundedMonotoneLowRuns.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneMarginal.hpp
    title: fast/convolution/detail/BoundedMonotoneMarginal.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
    title: fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneOneWidth.hpp
    title: fast/convolution/detail/BoundedMonotoneOneWidth.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
    title: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePaper.hpp
    title: fast/convolution/detail/BoundedMonotonePaper.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
    title: fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneParity.hpp
    title: fast/convolution/detail/BoundedMonotoneParity.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
    title: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
    title: fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneValueDual.hpp
    title: fast/convolution/detail/BoundedMonotoneValueDual.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneWork.hpp
    title: fast/convolution/detail/BoundedMonotoneWork.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/BoundedMonotoneMinPlus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/BoundedMonotoneMinPlus.hpp
  bundledCode: "#line 2 \"fast/convolution/BoundedMonotoneMinPlus.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/BoundedMonotoneMinPlus.hpp.html\n\
    #line 2 \"daily/convolution/ConvexKernelMin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html\n\
    #line 2 \"daily/algorithm/Smawk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// better(row, candidate, incumbent)\
    \ is strict; equal columns favor the earliest.\n// For i<j and a<b, better(i,b,a)\
    \ must imply better(j,b,a).\ntemplate<class Better>\nstd::vector<std::size_t>\
    \ smawk(std::size_t rows, std::size_t cols, Better better) {\n    using Size =\
    \ std::size_t;\n    using List = std::vector<Size>;\n    if (!rows) return {};\n\
    \    if (!cols) throw std::invalid_argument(\"SMAWK needs a column for every row\"\
    );\n    List ans(rows), row_ids(rows), col_ids(cols);\n    std::iota(row_ids.begin(),\
    \ row_ids.end(), Size(0));\n    std::iota(col_ids.begin(), col_ids.end(), Size(0));\n\
    \    const auto solve = [&](const auto& self, const List& rr, const List& cc)\
    \ -> void {\n        if (rr.empty()) return;\n        List keep, odd;\n      \
    \  keep.reserve(std::min(rr.size(), cc.size()));\n        for (Size c : cc) {\n\
    \            while (!keep.empty() && better(rr[keep.size() - 1], c, keep.back()))\
    \ keep.pop_back();\n            if (keep.size() < rr.size()) keep.push_back(c);\n\
    \        }\n        odd.reserve(rr.size() / 2);\n        for (Size i = 1; i <\
    \ rr.size(); i += 2) odd.push_back(rr[i]);\n        self(self, odd, keep);\n \
    \       Size l = 0;\n        for (Size i = 0; i < rr.size(); i += 2) {\n     \
    \       Size r = keep.size() - 1;\n            if (i + 1 < rr.size()) {\n    \
    \            r = l;\n                while (r < keep.size() && keep[r] != ans[rr[i\
    \ + 1]]) ++r;\n                if (r == keep.size()) throw std::logic_error(\"\
    inconsistent SMAWK comparator\");\n            }\n            Size best = l;\n\
    \            for (Size j = l + 1; j <= r; ++j) if (better(rr[i], keep[j], keep[best]))\
    \ best = j;\n            ans[rr[i]] = keep[best];\n            l = r;\n      \
    \  }\n    };\n    solve(solve, row_ids, col_ids);\n    return ans;\n}\n\n} //\
    \ namespace eez::daily\n#line 6 \"daily/convolution/ConvexKernelMin.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#line 12\
    \ \"daily/convolution/ConvexKernelMin.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ ConvexKernelMinimum {\n    __int128_t value;\n    std::size_t source;\n    friend\
    \ bool operator==(const ConvexKernelMinimum&, const ConvexKernelMinimum&) = default;\n\
    };\n\nnamespace convex_kernel_detail {\nusing I = __int128_t;\nusing Size = std::size_t;\n\
    using Span = std::span<const std::int64_t>;\n\ninline void convex(Span kernel)\
    \ {\n    for (Size i = 2; i < kernel.size(); ++i)\n        if (I(kernel[i]) -\
    \ kernel[i - 1] < I(kernel[i - 1]) - kernel[i - 2])\n            throw std::invalid_argument(\"\
    convex kernel differences must be nondecreasing\");\n}\n\ntemplate<class Source,\
    \ class Target, class Output>\nvoid search(Span costs, Span kernel, Size rows,\
    \ I first, Source source, Target target, Output output) {\n    if (!rows || kernel.empty()\
    \ || costs.empty()) return;\n    const auto offset = [&](Size i, Size j) { return\
    \ I(target(i)) - I(source(j)) - first; };\n    const auto category = [&](I v)\
    \ {\n        if (v < 0) return 1;                   // Right of the valid interval.\n\
    \        return v < I(kernel.size()) ? 2 : 0;    // Valid, or left of that interval.\n\
    \    };\n    const auto value = [&](Size j, I v) { return I(costs[j]) + kernel[static_cast<Size>(v)];\
    \ };\n    const auto minima = smawk(rows, costs.size(), [&](Size row, Size a,\
    \ Size b) {\n        const I x = offset(row, a), y = offset(row, b);\n       \
    \ const int xa = category(x), ya = category(y);\n        if (xa != ya) return\
    \ xa > ya;\n        if (xa == 2) return value(a, x) < value(b, y);\n        //\
    \ A rightward preference among left-padding columns survives later rows.\n   \
    \     return xa == 0 && a > b;\n    });\n    for (Size row = 0; row < rows; ++row)\
    \ {\n        const Size j = minima[row];\n        const I x = offset(row, j);\n\
    \        if (category(x) == 2) output(row, ConvexKernelMinimum{value(j, x), j});\n\
    \    }\n}\n} // namespace convex_kernel_detail\n\ninline std::vector<std::optional<ConvexKernelMinimum>>\
    \ convex_kernel_min(\n    std::span<const std::int64_t> sources, std::span<const\
    \ std::int64_t> costs,\n    std::span<const std::int64_t> targets, std::span<const\
    \ std::int64_t> kernel,\n    std::int64_t first_offset) {\n    using namespace\
    \ convex_kernel_detail;\n    if (sources.size() != costs.size()) throw std::invalid_argument(\"\
    source and cost counts differ\");\n    if (!std::is_sorted(sources.begin(), sources.end())\
    \ ||\n        !std::is_sorted(targets.begin(), targets.end()))\n        throw\
    \ std::invalid_argument(\"convex kernel coordinates must be sorted\");\n    convex(kernel);\n\
    \    std::vector<std::optional<ConvexKernelMinimum>> result(targets.size());\n\
    \    search(costs, kernel, targets.size(), first_offset,\n           [&](Size\
    \ j) { return sources[j]; }, [&](Size i) { return targets[i]; },\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x; });\n    return result;\n}\n\ninline\
    \ std::vector<__int128_t> minplus_convex_arbitrary(\n    std::span<const std::int64_t>\
    \ convex_kernel, std::span<const std::int64_t> arbitrary) {\n    using namespace\
    \ convex_kernel_detail;\n    if (convex_kernel.empty() || arbitrary.empty()) return\
    \ {};\n    convex(convex_kernel);\n    if (convex_kernel.size() > std::numeric_limits<Size>::max()\
    \ - (arbitrary.size() - 1))\n        throw std::length_error(\"min-plus result\
    \ is too large\");\n    std::vector<I> result(convex_kernel.size() + (arbitrary.size()\
    \ - 1));\n    const auto coordinate = [](Size i) { return i; };\n    search(arbitrary,\
    \ convex_kernel, result.size(), 0, coordinate, coordinate,\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x.value; });\n    return result;\n}\n\
    \n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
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
    \    return out;\n}\n}\n#line 2 \"fast/convolution/detail/BoundedMonotonePaper.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaper.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneModulusScore.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePaperCounts.hpp.html\n\
    #line 4 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\n#if defined(__AVX2__)\
    \ && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n#include <immintrin.h>\n#endif\n\
    #include <array>\n#line 13 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\
    \n#include <type_traits>\n#line 15 \"fast/convolution/detail/BoundedMonotonePaperCounts.hpp\"\
    \n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus {\nnamespace\
    \ coefficient_detail {\nusing Size = std::size_t;\nusing U32 = std::uint32_t;\n\
    using U64 = std::uint64_t;\nusing Targets = std::vector<std::array<std::int64_t,6>>;\n\
    using Counts = std::vector<std::array<U32,6>>;\n\ntemplate<U64 M, U64 G, class\
    \ F> struct Field {\n    static F add(F x, F y) {\n        if constexpr (sizeof(F)==4)\
    \ {\n            const F s=x+y;\n            return s>=M ? F(s-M) : s;\n     \
    \   } else {\n            return x>=M-y ? F(x-(M-y)) : F(x+y);\n        }\n  \
    \  }\n    static F sub(F x, F y) { return x>=y ? F(x-y) : F(x+(M-y)); }\n    static\
    \ F mul(F x, F y) {\n        if constexpr (sizeof(F)==4) return F(U64(x)*y%M);\n\
    \        else return F(__uint128_t(x)*y%M);\n    }\n    static F power(F a, U64\
    \ e) {\n        F z=1;\n        for (;e;e>>=1,a=mul(a,a)) if(e&1) z=mul(z,a);\n\
    \        return z;\n    }\n    static F inverse_size(Size n) { return power(F(n),M-2);\
    \ }\n    static F root(Size n) { return power(F(G),(M-1)/n); }\n    struct Plan\
    \ {\n        Size n;\n        F scale;\n        std::vector<F> w;\n        explicit\
    \ Plan(Size n_) : n(n_), scale(power(F(n),M-2)), w(n) {\n            if ((M-1)%n)\
    \ throw std::length_error(\"NTT axis too long\");\n            for (Size h=1;h<n;h*=2)\
    \ {\n                const F step=root(2*h);\n                w[h]=1;\n      \
    \          for(Size j=1;j<h;++j) w[h+j]=mul(w[h+j-1],step);\n            }\n \
    \       }\n        // DIF/DIT share the bit-reversed spectrum. Inverse root for\
    \ j>0 is -w[h+(h-j)].\n        void fwd(std::vector<F>& a) const {\n         \
    \   for(Size h=n/2;h;h/=2) for(Size k=0;k<n;k+=2*h) {\n                F x=a[k],\
    \ y=a[k+h]; a[k]=add(x,y); a[k+h]=sub(x,y);\n                for(Size j=1;j<h;++j)\
    \ {\n                    x=a[k+j]; y=a[k+h+j];\n                    a[k+j]=add(x,y);\
    \ a[k+h+j]=mul(sub(x,y),w[h+j]);\n                }\n            }\n        }\n\
    \        void inv(std::vector<F>& a) const {\n            for(Size h=1;h<n;h*=2)\
    \ for(Size k=0;k<n;k+=2*h) {\n                F x=a[k], y=a[k+h]; a[k]=add(x,y);\
    \ a[k+h]=sub(x,y);\n                for(Size j=1;j<h;++j) {\n                \
    \    x=a[k+j]; y=mul(a[k+h+j],F(M-w[2*h-j]));\n                    a[k+j]=add(x,y);\
    \ a[k+h+j]=sub(x,y);\n                }\n            }\n            for(F& x:a)\
    \ x=mul(x,scale);\n        }\n        void product(std::vector<F>& a,std::vector<F>&\
    \ b) const {\n            fwd(a); fwd(b);\n            for(Size i=0;i<n;++i) a[i]=mul(a[i],b[i]);\n\
    \            inv(a);\n        }\n    };\n};\n// 998244353 has 2^23-roots; the\
    \ wider field has 2^32-roots (7 is a generator).\n// Fixed-root multiply: w_sh=floor(w*2^32/p).\
    \  For x<2^32,\n// x*w-floor(x*w_sh/2^32)*p is the exact residue in [0,2p).\n\
    // Store one half-open set of twiddle powers for both transform signs. DIT\n//\
    \ with the forward roots reverses coefficient order; undo that at the end.\nstruct\
    \ F998:Field<998244353ULL,3,U32> {\n    static constexpr U32 p=998244353,two_p=2*p;\n\
    \    static U32 fm(U32 x,U32 w,U32 s) {\n        return x*w-U32(U64(x)*s>>32)*p;\n\
    \    }\n    static U32 reduce(U32 x){return std::min(x,x-two_p);}\n    struct\
    \ Plan{\n        Size n;\n        U32 scale;\n        std::vector<U32> w,sh;\n\
    \        explicit Plan(Size len):n(len),scale(inverse_size(len)),w(n),sh(n){\n\
    \            if(!std::has_single_bit(n)||n>(Size(1)<<23))throw std::length_error(\"\
    NTT axis too long\");\n            for(Size h=1;h<n;h*=2){\n                U32\
    \ root_w=root(2*h);w[h]=1;\n                for(Size j=1;j<h;++j)w[h+j]=mul(w[h+j-1],root_w);\n\
    \                for(Size j=0;j<h;++j)sh[h+j]=U32((U64(w[h+j])<<32)/p);\n    \
    \        }\n        }\n#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \        static __m256i fv(__m256i x,__m256i w,__m256i s){\n            const\
    \ __m256i even=_mm256_mul_epu32(x,s);\n            const __m256i odd=_mm256_mul_epu32(_mm256_srli_epi64(x,32),_mm256_srli_epi64(s,32));\n\
    \            const __m256i hi=_mm256_blend_epi32(_mm256_srli_epi64(even,32),odd,0xaa);\n\
    \            return _mm256_sub_epi32(_mm256_mullo_epi32(x,w),_mm256_mullo_epi32(hi,_mm256_set1_epi32(p)));\n\
    \        }\n#endif\n        template<bool Inverse> void stage(U32* a,Size h) const{\n\
    \            if(h==1){\n                for(Size i=0;i<n;i+=2){U32 x=a[i],y=a[i+1];a[i]=reduce(x+y);a[i+1]=reduce(x+two_p-y);}\n\
    \                return;\n            }\n            for(Size k=0;k<n;k+=2*h){\n\
    \                U32* l=a+k;U32* r=l+h;Size j=0;\n#if defined(__AVX2__) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \                const __m256i P2=_mm256_set1_epi32(two_p);\n                for(;j+8<=h;j+=8){\n\
    \                    auto X=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(l+j));\n\
    \                    auto Y=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(r+j));\n\
    \                    auto W=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(w.data()+h+j));\n\
    \                    auto S=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(sh.data()+h+j));\n\
    \                    if constexpr(Inverse) Y=fv(Y,W,S);\n                    auto\
    \ U=_mm256_add_epi32(X,Y);\n                    auto V=_mm256_sub_epi32(_mm256_add_epi32(X,P2),Y);\n\
    \                    U=_mm256_min_epu32(U,_mm256_sub_epi32(U,P2));\n         \
    \           if constexpr(Inverse)V=_mm256_min_epu32(V,_mm256_sub_epi32(V,P2));else\
    \ V=fv(V,W,S);\n                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(l+j),U);\n\
    \                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(r+j),V);\n\
    \                }\n#endif\n                for(;j<h;++j){\n                 \
    \   U32 X=l[j],Y=r[j];\n                    if constexpr(Inverse)Y=fm(Y,w[h+j],sh[h+j]);\n\
    \                    l[j]=reduce(X+Y);\n                    if constexpr(Inverse)r[j]=reduce(X+two_p-Y);\n\
    \                    else r[j]=fm(X+two_p-Y,w[h+j],sh[h+j]);\n               \
    \ }\n            }\n        }\n        void product(std::vector<U32>& a,std::vector<U32>&\
    \ b) const {\n            for(Size h=n/2;h;h/=2){stage<false>(a.data(),h);stage<false>(b.data(),h);}\n\
    \            for(Size i=0;i<n;++i)a[i]=mul(a[i],b[i]);\n            for(Size h=1;h<n;h*=2)stage<true>(a.data(),h);\n\
    \            for(auto& x:a)x=mul(x,scale);\n            std::reverse(a.begin()+1,a.end());\n\
    \        }\n    };\n};\n\nusing FGold=Field<0xffffffff00000001ULL,7,U64>;\n\n\
    inline Counts direct(const std::vector<U32>& a,const std::vector<U32>& b,const\
    \ Targets& target) {\n    Counts ans(target.size());\n    for(Size i=0;i<a.size();++i)\
    \ for(Size j=0;j<b.size();++j) {\n        const U64 e=U64(a[i])+b[j];\n      \
    \  for(Size t=0;t<6;++t) if(target[i+j][t]>=0 && e==U64(target[i+j][t])) ++ans[i+j][t];\n\
    \    }\n    return ans;\n}\n\ninline Counts flat(const std::vector<U32>& a,const\
    \ std::vector<U32>& b,\n                   const Targets& target,Size width) {\n\
    \    const Size n=std::bit_ceil(target.size()*width);\n    std::vector<U32> x(n),y(n);\n\
    \    for(Size i=0;i<a.size();++i) x[i*width+a[i]]=1;\n    for(Size j=0;j<b.size();++j)\
    \ y[j*width+b[j]]=1;\n    F998::Plan plan(n); plan.product(x,y);\n    Counts ans(target.size());\n\
    \    for(Size k=0;k<target.size();++k) for(Size t=0;t<6;++t)\n        if(target[k][t]>=0\
    \ && U64(target[k][t])<width)\n            ans[k][t]=x[k*width+Size(target[k][t])];\n\
    \    return ans;\n}\n\n// Interpolate only the queried coefficients in the value\
    \ variable. A complete\n// row of the 2-D transform never has to be saved across\
    \ evaluations.\ntemplate<class K,class F>\nCounts streamed(const std::vector<U32>&\
    \ a,const std::vector<U32>& b,const Targets& target,\n                Size width)\
    \ {\n    const Size n=std::bit_ceil(target.size()), d=std::bit_ceil(width), mask=d-1;\n\
    \    typename K::Plan plan(n);\n    std::vector<F> tw(d),x(n),y(n);\n    const\
    \ F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j) tw[j]=K::mul(tw[j-1],root);\n\
    \    std::vector<std::array<F,6>> acc(target.size());\n    for(Size t=0;t<d;++t)\
    \ {\n        for(Size i=0;i<a.size();++i) x[i]=tw[(U64(t)*a[i])&mask];\n     \
    \   for(Size j=0;j<b.size();++j) y[j]=tw[(U64(t)*b[j])&mask];\n        std::fill(x.begin()+a.size(),x.end(),F(0));\n\
    \        std::fill(y.begin()+b.size(),y.end(),F(0));\n        plan.product(x,y);\n\
    \        for(Size k=0;k<target.size();++k) for(Size s=0;s<6;++s) {\n         \
    \   if(target[k][s]<0 || U64(target[k][s])>=width) continue;\n            const\
    \ Size phase=Size((U64(0)-U64(t)*U64(target[k][s]))&mask);\n            acc[k][s]=K::add(acc[k][s],K::mul(x[k],tw[phase]));\n\
    \        }\n    }\n    const F scale_d=K::inverse_size(d);\n    for(auto& row:acc)\
    \ for(F& v:row) v=K::mul(v,scale_d);\n    if constexpr (std::is_same_v<F,U32>)\
    \ return acc;\n    else {\n        Counts ans(target.size());\n        for(Size\
    \ k=0;k<ans.size();++k) for(Size t=0;t<6;++t) ans[k][t]=U32(acc[k][t]);\n    \
    \    return ans;\n    }\n}\n// Refine tests only the consecutive targets 2*prev[k]\
    \ and 2*prev[k]+1\n// modulo q (the third value is automatic). Pack both counts\
    \ per diagonal.\nusing ResidueCounts=std::vector<std::array<U32,2>>;\n#if (defined(__GNUC__)\
    \ || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n#if defined(__AVX512BW__)\
    \ && defined(__AVX512F__)\ninline constexpr Size residue_bytes=64;\n#elif defined(__AVX2__)\n\
    inline constexpr Size residue_bytes=32;\n#else\ninline constexpr Size residue_bytes=16;\n\
    #endif\ntemplate<class T> struct Lane;\n#define EEZ_MINPLUS_LANE(T) template<>\
    \ struct Lane<T> { typedef T V __attribute__((vector_size(residue_bytes))); };\n\
    EEZ_MINPLUS_LANE(std::uint8_t)\nEEZ_MINPLUS_LANE(std::uint16_t)\nEEZ_MINPLUS_LANE(U32)\n\
    #undef EEZ_MINPLUS_LANE\n#endif\n\ntemplate<class T,bool Pow2>\nResidueCounts\
    \ direct_residue2(const std::vector<U32>& a,const std::vector<U32>& b,\n     \
    \                        const std::vector<U64>& prev,U64 q) {\n    const Size\
    \ n=a.size(),m=b.size();\n    std::vector<T> x(a.begin(),a.end()), y(b.rbegin(),b.rend());\n\
    \    ResidueCounts ans(prev.size());\n    const T qm=T(q-1),qt=T(q);\n    for(Size\
    \ k=0;k<prev.size();++k) {\n        const Size lo=k>=m?k-m+1:0, hi=std::min(n,k+1),\
    \ off=m-1+lo-k;\n        const T r=T(Pow2 ? ((2*prev[k])&qm) : U64((__uint128_t(2)*prev[k])%q));\n\
    \        const T s=r==qm ? 0 : T(r+1);\n        Size i=0,len=hi-lo;\n        auto&\
    \ z=ans[k];\n#if (defined(__GNUC__) || defined(__clang__)) && !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\n\
    \        using V=typename Lane<T>::V;\n        constexpr Size w=sizeof(V)/sizeof(T);\n\
    \        while(len-i>=w) {\n            // Never permit a lane to wrap in the\
    \ byte representation.\n            const Size blocks=std::min<Size>((len-i)/w,\
    \ 255);\n            V p{},v{};\n            for(Size h=0;h<blocks;++h,i+=w){\n\
    \                V X,Y; __builtin_memcpy(&X,x.data()+lo+i,sizeof(V)); __builtin_memcpy(&Y,y.data()+off+i,sizeof(V));\n\
    \                V sum=X+Y;\n                if constexpr(Pow2) sum &= qm;\n \
    \               else sum -= V(X>(qm-Y)) & qt; // preserve unsigned lane type on\
    \ Clang\n                p-=V(sum==r);v-=V(sum==s);\n            }\n         \
    \   for(Size h=0;h<w;++h){z[0]+=p[h];z[1]+=v[h];}\n        }\n#endif\n       \
    \ for(;i<len;++i){\n            T X=x[lo+i],Y=y[off+i];\n            T sum=T(X+Y);\n\
    \            if constexpr(Pow2) sum &= qm;\n            else if(X>qm-Y) sum=T(sum-qt);\n\
    \            z[0]+=sum==r; z[1]+=sum==s;\n        }\n    }\n    return ans;\n\
    }\n\n// Evaluate A(z,y)B(z,y) in y^q=1. Each diagonal retains *two* adjacent\n\
    // inverse-DFT coefficients. Only power-of-two q reaches this implementation.\n\
    template<class K,class F>\nResidueCounts cyclic_residue2(const std::vector<U32>&\
    \ a,const std::vector<U32>& b,\n                             const std::vector<U64>&\
    \ prev,Size q) {\n    const Size out=prev.size(),n=std::bit_ceil(out),mask=q-1;\n\
    \    typename K::Plan plan(n);\n    std::vector<F> tw(q),x(n),y(n);\n    tw[0]=1;const\
    \ F g=K::root(q);\n    for(Size i=1;i<q;++i)tw[i]=K::mul(tw[i-1],g);\n    std::vector<std::array<F,2>>\
    \ acc(out);\n    std::vector<U32> r(out);\n    for(Size k=0;k<out;++k)r[k]=U32((U64(0)-2*prev[k])&mask);\n\
    \    // y=1 gives the triangular number of index pairs, no convolution.\n    for(Size\
    \ k=0;k<out;++k) {\n        F len=F(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));\n\
    \        acc[k]={len,len};\n    }\n    for(Size h=1;h<q;++h) {\n        for(Size\
    \ i=0;i<a.size();++i)x[i]=tw[(U64(h)*a[i])&mask];\n        for(Size j=0;j<b.size();++j)y[j]=tw[(U64(h)*b[j])&mask];\n\
    \        std::fill(x.begin()+a.size(),x.end(),F(0)); std::fill(y.begin()+b.size(),y.end(),F(0));\n\
    \        plan.product(x,y);\n        const F step=tw[(-h)&mask];\n        for(Size\
    \ k=0;k<out;++k){\n            F u=K::mul(x[k],tw[(U64(h)*r[k])&mask]);acc[k][0]=K::add(acc[k][0],u);\n\
    \            acc[k][1]=K::add(acc[k][1],K::mul(u,step));\n        }\n    }\n \
    \   const F scale=K::inverse_size(q);\n    ResidueCounts ans(out);\n    for(Size\
    \ k=0;k<out;++k)ans[k]={U32(K::mul(acc[k][0],scale)),U32(K::mul(acc[k][1],scale))};\n\
    \    return ans;\n}\n} // namespace coefficient_detail\n\n// [k][t] counts i+j=k\
    \ with ra[i]+rb[j]=target[k][t]. Negative targets are ignored.\n// Time O~((n+m)(max(ra)+max(rb)+1)),\n\
    // workspace O(n+m+max(ra)+max(rb)); every coefficient is at most min(n,m).\n\
    inline coefficient_detail::Counts count_exact(const std::vector<std::uint32_t>&\
    \ ra,\n        const std::vector<std::uint32_t>& rb,const coefficient_detail::Targets&\
    \ target) {\n    using namespace coefficient_detail;\n    if(ra.empty() || rb.empty())\
    \ {\n        if(!target.empty()) throw std::invalid_argument(\"count_exact shape\"\
    );\n        return {};\n    }\n    constexpr Size limit=Size(std::numeric_limits<int>::max());\n\
    \    if(rb.size()>limit || ra.size()>limit-rb.size()+1)\n        throw std::length_error(\"\
    count_exact result too large\");\n    const Size out=ra.size()+rb.size()-1;\n\
    \    if(target.size()!=out) throw std::invalid_argument(\"count_exact shape\"\
    );\n    const U64 width=U64(*std::max_element(ra.begin(),ra.end()))+\n       \
    \                  *std::max_element(rb.begin(),rb.end())+1;\n    const Size small=std::min(ra.size(),rb.size());\n\
    \    if(small<=8 || small<=width) return direct(ra,rb,target);\n    // Limited\
    \ flattening: linear workspace and no fixed ceiling on the problem.\n    const\
    \ U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(16)*out));\n\
    \    if(width<=flat_limit/out) return flat(ra,rb,target,Size(width));\n    //\
    \ Here width < min(n,m), so both axes fit in the indicated field. Under\n    //\
    \ the 998 path, out<=2^23 also guarantees every count is strictly below 998244353.\n\
    \    if(out<=(Size(1)<<23)) return streamed<F998,U32>(ra,rb,target,Size(width));\n\
    \    return streamed<FGold,U64>(ra,rb,target,Size(width));\n}\n// Internal refine\
    \ kernel. Inputs a,b are canonical residues in [0,q), with\n// n+m-1 <= INT_MAX.\
    \ No retained coefficient ever exceeds min(n,m).\ninline coefficient_detail::ResidueCounts\
    \ count_residue2(const std::vector<std::uint32_t>& a,\n        const std::vector<std::uint32_t>&\
    \ b,const std::vector<std::uint64_t>& prev,std::uint64_t q) {\n    using namespace\
    \ coefficient_detail;\n    if(!q || a.empty() || b.empty() || a.size()+b.size()-1!=prev.size())\n\
    \        throw std::invalid_argument(\"count_residue2 shape\");\n    if(q==1)\
    \ {\n        ResidueCounts ans(prev.size());\n        for(Size k=0;k<prev.size();++k){const\
    \ U32 len=U32(std::min(a.size(),k+1)-(k>=b.size()?k-b.size()+1:0));ans[k]={len,len};}\n\
    \        return ans;\n    }\n    const bool pow2=std::has_single_bit(q);\n   \
    \ const Size small=std::min(a.size(),b.size());\n    // Measured packed scans;\
    \ the explicit budget retains O~((n+m)*q).\n    if(__uint128_t(small)<=__uint128_t(48)*q*std::bit_width(prev.size()))\
    \ {\n        if(q<=256) return pow2?direct_residue2<std::uint8_t,true>(a,b,prev,q):direct_residue2<std::uint8_t,false>(a,b,prev,q);\n\
    \        if(q<=65536)return pow2?direct_residue2<std::uint16_t,true>(a,b,prev,q):direct_residue2<std::uint16_t,false>(a,b,prev,q);\n\
    \        if(q<=(U64(1)<<32))return pow2?direct_residue2<U32,true>(a,b,prev,q):direct_residue2<U32,false>(a,b,prev,q);\n\
    \    }\n    if(pow2 && q<small) {\n        if(prev.size()<=(Size(1)<<23))return\
    \ cyclic_residue2<F998,U32>(a,b,prev,Size(q));\n        return cyclic_residue2<FGold,U64>(a,b,prev,Size(q));\n\
    \    }\n    Targets target(prev.size());\n    for(Size k=0;k<prev.size();++k)\
    \ {\n        target[k].fill(-1);\n        for(Size t=0;t<2;++t) {\n          \
    \  U64 r=U64((__uint128_t(2)*prev[k]+t)%q);\n            constexpr U64 max_sum=2*U64(UINT32_MAX);\n\
    \            if(r<=max_sum){\n                target[k][t]=std::int64_t(r);\n\
    \                if(q<=max_sum-r)target[k][t+2]=std::int64_t(r+q);\n         \
    \   }\n        }\n    }\n    auto dense=count_exact(a,b,target);ResidueCounts\
    \ ans(prev.size());\n    for(Size k=0;k<prev.size();++k)ans[k]={dense[k][0]+dense[k][2],dense[k][1]+dense[k][3]};\n\
    \    return ans;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n\
    #line 9 \"fast/convolution/detail/BoundedMonotoneModulusScore.hpp\"\n#include\
    \ <utility>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nnamespace score_detail {\nusing coefficient_detail::Size;\nusing coefficient_detail::U32;\n\
    using coefficient_detail::U64;\nusing W = __uint128_t;\n\nstruct Data {\n    U64\
    \ q,rem;\n    Size n,m,out;\n    U64 starts;\n    W base;\n    std::vector<U64>\
    \ a,b,l;\n    std::vector<char> fa,fb;\n    std::vector<Size> b_ends;\n    //\
    \ [0,q) residues: overflow-free even for q=UINT64_MAX.\n    static U64 addmod(U64\
    \ x,U64 y,U64 q) { return x>=q-y ? x-(q-y) : x+y; }\n    static U64 submod(U64\
    \ x,U64 y,U64 q) { return x>=y ? x-y : q-(y-x); }\n    Data(const std::vector<U64>&\
    \ A,const std::vector<U64>& B,const std::vector<U64>& prev,\n         U64 modulus,U64\
    \ bucket) :\n        q(modulus), rem(0), n(A.size()), m(B.size()), out(prev.size()),\
    \ starts(0),base(0),\n        a(n),b(m),l(out),fa(n),fb(m) {\n        if(!q ||\
    \ !bucket || !n || !m || n>Size(INT32_MAX) ||\n           m>Size(INT32_MAX)-n+1\
    \ || out!=n+m-1)\n            throw std::invalid_argument(\"modulus_score shape/parameters\"\
    );\n        U64 ac=0,bc=0;\n        for(Size i=0;i<n;++i){a[i]=A[i]%q;fa[i]=(i==0\
    \ || A[i]/bucket!=A[i-1]/bucket);ac+=fa[i];}\n        for(Size j=0;j<m;++j){b[j]=B[j]%q;fb[j]=(j+1==m\
    \ || B[j]/bucket!=B[j+1]/bucket);\n            bc+=fb[j]; if(fb[j])b_ends.push_back(j);}\n\
    \        starts=U64(n)*m-(U64(n)-ac)*(U64(m)-bc);\n        const W radius=W(4)*bucket,\
    \ window=2*radius+1;\n        rem=U64(window%q);\n        base=W(3)*starts*(window/q);\n\
    \        const U64 rad=U64(radius%q);\n        for(Size k=0;k<out;++k) l[k]=submod(U64((W(2)*prev[k])%q),rad,q);\n\
    \    }\n    // Each of the three targets is shifted by c. One extra count for\
    \ every\n    // residue in [L+c,L+c+rem) (circularly); whole periods are already\
    \ in base.\n    U64 direct() const {\n        U64 res=0;\n        auto add=[&](Size\
    \ i,Size j){\n            U64 x=submod(addmod(a[i],b[j],q),l[i+j],q);\n      \
    \      for(int c=0;c<3;++c){res+=x<rem; x=x ? x-1 : q-1;}\n        };\n      \
    \  for(Size i=0;i<n;++i) {\n            if(fa[i]){for(Size j=0;j<m;++j)add(i,j);}\n\
    \            else for(Size j:b_ends)add(i,j);\n        }\n        return res;\n\
    \    }\n};\n\ninline U64 flat_remainder(const Data& v) {\n    using K=coefficient_detail::F998;\n\
    \    const Size q=Size(v.q),s=2*q-1,t=std::bit_ceil(s*v.out);\n    if(!v.rem)return\
    \ 0;\n    const bool subtract=v.starts!=U64(v.n)*v.m;\n    K::Plan plan(t);\n\
    \    std::vector<U32> x(t),y(t),all;\n    for(Size i=0;i<v.n;++i)x[s*i+v.a[i]]=1;\n\
    \    for(Size j=0;j<v.m;++j)y[s*j+v.b[j]]=1;\n    plan.product(x,y);\n    all=std::move(x);\n\
    \    if(subtract) {\n        x.assign(t,0);std::fill(y.begin(),y.end(),0);\n \
    \       for(Size i=0;i<v.n;++i)if(!v.fa[i])x[s*i+v.a[i]]=1;\n        for(Size\
    \ j=0;j<v.m;++j)if(!v.fb[j])y[s*j+v.b[j]]=1;\n        plan.product(x,y);\n   \
    \ }\n    U64 ret=0;\n    std::vector<U32> pref(q+1);\n    for(Size k=0;k<v.out;++k)\
    \ {\n        const Size off=k*s;\n        for(Size e=0;e<q;++e) {\n          \
    \  U32 f=all[off+e]-(subtract?x[off+e]:0);\n            if(e+q<s)f+=all[off+e+q]-(subtract?x[off+e+q]:0);\n\
    \            pref[e+1]=pref[e]+f;\n        }\n        Size L=Size(v.l[k]);\n \
    \       for(int c=0;c<3;++c) {\n            const Size u=L+Size(v.rem);\n    \
    \        ret+=u<=q ? pref[u]-pref[L] : pref[q]-pref[L]+pref[u-q];\n          \
    \  if(++L==q)L=0;\n        }\n    }\n    return ret;\n}\n\n// At a value-axis\
    \ root y, weight[y,L] is the sum of inverse-DFT factors\n// y^(-e) over e with\
    \ e mod q in the three requested intervals starting at\n// L,L+1,L+2. This folds\
    \ the residue axis without requiring a q-th root.\ntemplate<class K,class F> U64\
    \ streamed_remainder(const Data& v) {\n    if(!v.rem)return 0;\n    const bool\
    \ subtract=v.starts!=U64(v.n)*v.m;\n    const Size q=Size(v.q), d=std::bit_ceil(2*q-1),\
    \ mask=d-1;\n    const Size z=std::bit_ceil(v.out);\n    typename K::Plan plan(z);\n\
    \    std::vector<F> tw(d),x(z),y(z),all(subtract?v.out:0),acc(v.out),pref(q+1),weights(q);\n\
    \    const F root=K::root(d);\n    tw[0]=1;\n    for(Size j=1;j<d;++j)tw[j]=K::mul(tw[j-1],root);\n\
    \    for(Size h=0;h<d;++h) {\n        for(Size i=0;i<v.n;++i)x[i]=tw[(h*v.a[i])&mask];\n\
    \        std::fill(x.begin()+v.n,x.end(),F(0));\n        for(Size j=0;j<v.m;++j)y[j]=tw[(h*v.b[j])&mask];\n\
    \        std::fill(y.begin()+v.m,y.end(),F(0));\n        plan.product(x,y);\n\
    \        if(subtract){\n            std::copy_n(x.begin(),v.out,all.begin());\n\
    \            for(Size i=0;i<v.n;++i)x[i]=v.fa[i]?F(0):tw[(h*v.a[i])&mask];\n \
    \           std::fill(x.begin()+v.n,x.end(),F(0));\n            for(Size j=0;j<v.m;++j)y[j]=v.fb[j]?F(0):tw[(h*v.b[j])&mask];\n\
    \            std::fill(y.begin()+v.m,y.end(),F(0));\n            plan.product(x,y);\n\
    \        }\n        for(Size e=0;e<q;++e){\n            F u=tw[(U64(0)-U64(h)*e)&mask];\n\
    \            if(e+q<2*q-1)u=K::add(u,tw[(U64(0)-U64(h)*(e+q))&mask]);\n      \
    \      pref[e+1]=K::add(pref[e],u);\n        }\n        auto window=[&](Size L){\n\
    \            const Size u=L+Size(v.rem);\n            return u<=q ? K::sub(pref[u],pref[L])\
    \ : K::add(K::sub(pref[q],pref[L]),pref[u-q]);\n        };\n        F p0=window(0),\
    \ p1=window(1%q);\n        for(Size L=0;L<q;++L){const F p2=window((L+2)%q);\n\
    \            weights[L]=K::add(K::add(p0,p1),p2);p0=p1;p1=p2;}\n        for(Size\
    \ k=0;k<v.out;++k)\n            acc[k]=K::add(acc[k],K::mul(subtract?K::sub(all[k],x[k]):x[k],weights[Size(v.l[k])]));\n\
    \    }\n    const F scale=K::inverse_size(d);\n    U64 answer=0;\n    for(F s:acc)answer+=U64(K::mul(s,scale));\n\
    \    return answer;\n}\n} // namespace score_detail\n\n// Sum of the congruent-start\
    \ proxy Y over c=0,1,2 at one dyadic bucket b:\n// for every maximal diagonal\
    \ run of constant (A[i]/b,B[k-i]/b) with start i,\n// count all integers r in\
    \ [-4b,4b] satisfying A[i]+B[k-i] == 2*prev[k]+c+r (mod Q).\n// O~((n+m)*Q) time;\
    \ O(n+m+Q) space. Each output's remainder count under the\n// field is at most\
    \ 3*min(n,m); complete periods and the grand total use 128 bits.\ninline __uint128_t\
    \ modulus_score(const std::vector<std::uint64_t>& A,\n        const std::vector<std::uint64_t>&\
    \ B,const std::vector<std::uint64_t>& previous,\n        std::uint64_t Q,std::uint64_t\
    \ b) {\n    using namespace score_detail;\n    const Data s(A,B,previous,Q,b);\n\
    \    if(!s.rem)return s.base;\n    if(W(s.starts)<=W(24)*s.out*Q) return s.base+s.direct();\n\
    \    // Here 24*out*Q < n*m, hence 2Q << out and the axis roots always exist.\n\
    \    const U64 flat_limit=std::min<U64>(U64(1)<<20,std::max<U64>(8192,U64(32)*s.out));\n\
    \    if(2*Q-1<=flat_limit/s.out)return s.base+flat_remainder(s);\n    if(s.out<=(Size(1)<<23))return\
    \ s.base+streamed_remainder<coefficient_detail::F998,U32>(s);\n    return s.base+streamed_remainder<coefficient_detail::FGold,U64>(s);\n\
    }\n\n// Sum modulus_score over buckets 1,2,...,d. Along a diagonal, a pair is\n\
    // a segment start at scale 2^s iff at least one adjacent floor changes:\n// exactly\
    \ s < max(bit_width(A[i]^A[i-1]), bit_width(B[j]^B[j+1])).\n// The endpoint is\
    \ always active. Tabulate the contribution for this prefix\n// of scales and the\
    \ pair's residue, then visit each active pair only once.\ninline __uint128_t modulus_score_all(const\
    \ std::vector<std::uint64_t>& A,\n        const std::vector<std::uint64_t>& B,const\
    \ std::vector<std::uint64_t>& prev,\n        std::uint64_t q,std::uint64_t d)\
    \ {\n    using namespace score_detail;\n    const Size n=A.size(),m=B.size(),out=prev.size();\n\
    \    if(!std::has_single_bit(d)||!q||!n||!m||out!=n+m-1)throw std::invalid_argument(\"\
    modulus_score_all shape\");\n    const unsigned levels=unsigned(std::bit_width(d));\n\
    \    const auto standard=[&] {\n        W x=0; for(unsigned s=0;s<levels;++s)x+=modulus_score(A,B,prev,q,U64(1)<<s);\
    \ return x;\n    };\n    // Cap exact visits by O~((n+m)*q) and table space by\
    \ O(n+m+q).\n    if(W(q)*3*(levels+1)>std::max<W>(4096,W(8)*out+q) ||\n      \
    \ W(q)*3*(levels+1)>W(1)<<22)return standard();\n    std::vector<unsigned char>\
    \ ha(n),hb(m);\n    std::array<U64,66> ca{},cb{};\n    for(Size i=0;i<n;++i){ha[i]=i?std::min<unsigned>(levels,std::bit_width(A[i]^A[i-1])):levels;++ca[ha[i]];}\n\
    \    for(Size j=0;j<m;++j){hb[j]=j+1<m?std::min<unsigned>(levels,std::bit_width(B[j]^B[j+1])):levels;++cb[hb[j]];}\n\
    \    const U64 pairs=U64(n)*m-ca[0]*cb[0];\n    if(W(pairs)>W(64)*q*out*std::bit_width(out))return\
    \ standard();\n    const Size stride=3*Size(q);\n    std::vector<U32> lut(stride*(levels+1));\n\
    \    U64 na=n-ca[0],nb=m-cb[0]; W base=0;\n    for(unsigned s=0;s<levels;++s)\
    \ {\n        const W radius=W(4)<<s,window=2*radius+1;\n        const U64 starts=U64(n)*m-(n-na)*(m-nb);\n\
    \        base+=W(3)*starts*(window/q);\n        const U64 rem=U64(window%q),rad=U64(radius%q);\n\
    \        U32* row=lut.data()+(s+1)*stride;\n        for(Size e=0;e<q;++e){\n \
    \           U64 x=(e+rad)%q;\n            unsigned h=0;\n            for(unsigned\
    \ t=0;t<3;++t){h+=x<rem;x=x?x-1:q-1;}\n            row[e]=row[e+q]=row[e+2*q]=lut[s*stride+e]+h;\n\
    \        }\n        na-=ca[s+1];nb-=cb[s+1];\n    }\n    if(q==1)return base;\n\
    \    std::vector<U32> b(m),l(out),col(m);\n    std::vector<Size> active;\n   \
    \ for(Size j=0;j<m;++j){b[j]=U32(B[j]%q);if(hb[j])active.push_back(j);}\n    for(Size\
    \ k=0;k<out;++k)l[k]=U32(q-U64((W(2)*prev[k])%q));\n    for(unsigned h=0;h<=levels;++h)if(ca[h]){\n\
    \        for(Size j=0;j<m;++j)col[j]=U32(stride*std::max<unsigned>(h,hb[j]))+b[j];\n\
    \        for(Size i=0;i<n;++i)if(ha[i]==h){\n            const U32 a=U32(A[i]%q);\
    \ const U32* t=lut.data()+a;\n            U64 sum=0;const U32* ls=l.data()+i;\n\
    \            if(h || active.size()>m/4)\n                for(Size j=0;j<m;++j)sum+=t[col[j]+ls[j]];\n\
    \            else for(Size j:active)sum+=t[col[j]+ls[j]];\n            base+=sum;\n\
    \        }\n    }\n    return base;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html\n\
    #line 10 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\n#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\
    \ && (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))\n\
    # include <immintrin.h>\n# define EEZ_MONOTONE_TILE_AVX2\n#endif\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\
    \ {\nusing U=std::uint64_t; using V=std::vector<U>; using I=__int128_t;\nconstexpr\
    \ int B=32, W=16;\nusing Kernel=void(*)(const int*,const int*,int*,int,int,int);\n\
    inline void portable(const int* a,const int* b,int* best,int k,int lo,int hi)\
    \ {\n    for(int i=lo;i<hi;++i) {\n        const int x=a[i];const int* row=b+(k-i);\n\
    \        for(int t=0;t<B;++t) best[t]=std::min(best[t],x+row[t]);\n    }\n}\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n__attribute__((target(\"avx2\"))) inline void avx2(const\
    \ int* a,const int* b,int* best,\n                                           \
    \     int k,int lo,int hi) {\n    __m256i c[4];\n    for(int j=0;j<4;++j)c[j]=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(best+8*j));\n    for(int i=lo;i<hi;++i) {\n        const __m256i x=_mm256_set1_epi32(a[i]);\
    \ const int* row=b+(k-i);\n        for(int j=0;j<4;++j) c[j]=_mm256_min_epi32(c[j],_mm256_add_epi32(x,\n\
    \            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row+8*j))));\n\
    \    }\n    for(int j=0;j<4;++j)_mm256_storeu_si256(reinterpret_cast<__m256i*>(best+8*j),c[j]);\n\
    }\n#endif\ninline Kernel kernel() {\n#ifdef EEZ_MONOTONE_TILE_AVX2\n    return\
    \ __builtin_cpu_supports(\"avx2\")?avx2:portable;\n#else\n    return portable;\n\
    #endif\n}\n// Pair i+j=k. Apply the same rational affine slope to both operands\
    \ so all\n// comparisons reduce to exact int32 min/add operations. Refuse wide\
    \ instances\n// rather than narrowing them. The sentinel plus any stored residual\
    \ fits int.\ninline V run(const V& a,const V& b,const V& prev,U work,Kernel update=kernel(),U\
    \ step=2) {\n    constexpr int sentinel=(1<<30)-1; // larger than every feasible\
    \ residual sum\n    if(std::min(a.size(),b.size())<W||step<2||step>1024)return\
    \ {};\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n   \
    \ // Leave room for padded leaf addresses and block arithmetic.\n    if(n>(1<<30)||std::max({n,m,L})>std::numeric_limits<int>::max()-4*B)return\
    \ {};\n    const auto slope=[&](U scale) {\n        // Median of interior secants\
    \ ignores isolated jumps at the end(s).\n        std::array<I,32> slopes{};int\
    \ at=0;\n        for(const V* v:{&a,&b})for(int t=0;t<16;++t) {\n            const\
    \ std::size_t i=std::size_t(t)*(v->size()-1)/16;\n            const std::size_t\
    \ j=std::size_t(t+1)*(v->size()-1)/16;\n            const auto width=j-i;\n  \
    \          if(width)slopes[at++]=(I((*v)[j]-(*v)[i])*scale+width/2)/width;\n \
    \       }\n        std::sort(slopes.begin(),slopes.begin()+at);\n        return\
    \ (slopes[(at-1)/2]+slopes[at/2])/2;\n    };\n    std::vector<int> x(n),pad(std::size_t(m)+2*B,sentinel);\
    \ int* y=pad.data()+B;\n    U Q=128; I p=0,offset=0;\n    for(;;Q/=8) {\n    \
    \    if(!Q)return {};\n        p=slope(Q);\n        const auto transform=[&](const\
    \ V& v,int* output,I& translate)->I {\n            I mn=0,mx=0;\n            for(std::size_t\
    \ i=0;i<v.size();++i) {const I z=I(Q)*v[i]-p*i;\n                mn=std::min(mn,z);mx=std::max(mx,z);}\n\
    \            translate=mn;\n            if(mx-mn<=sentinel-1024)for(std::size_t\
    \ i=0;i<v.size();++i)\n                output[i]=int(I(Q)*v[i]-p*i-mn);\n    \
    \        return mx-mn;\n        };\n        I ax,by;const I wx=transform(a,x.data(),ax),wy=transform(b,y,by);\n\
    \        if(wx+wy<=sentinel-1024){offset=ax+by;break;}\n    }\n    const int na=(n+W-1)/W,nb=(m+W-1)/W,sz=int(std::bit_ceil(unsigned(na)));\n\
    \    std::vector<int> tree(2*sz,sentinel);\n    for(int i=0;i<n;++i)tree[sz+i/W]=std::min(tree[sz+i/W],x[i]);\n\
    \    for(int i=sz;i-->1;) tree[i]=std::min(tree[2*i],tree[2*i+1]);\n    std::vector<std::vector<int>>\
    \ tab(1,std::vector<int>(nb,sentinel));\n    for(int i=0;i<m;++i)tab[0][i/W]=std::min(tab[0][i/W],y[i]);\n\
    \    for(int h=1;h<=nb/2;h*=2) {\n        const auto& last=tab.back();auto next=std::vector<int>(nb-2*h+1);\n\
    \        for(int i=0;i<int(next.size());++i)next[i]=std::min(last[i],last[i+h]);\n\
    \        tab.push_back(std::move(next));\n    }\n    const auto lower_b=[&](int\
    \ l,int r) {\n        // Expanding to covering W-aligned cells only weakens the\
    \ bound.\n        l=std::max(0,l)/W;r=std::min(m-1,r)/W;\n        int s=std::bit_width(unsigned(r-l+1))-1;\n\
    \        return std::min(tab[s][l],tab[s][r-(1<<s)+1]);\n    };\n    const int\
    \ xa=int(std::min_element(x.begin(),x.end())-x.begin());\n    const int ya=int(std::min_element(y,y+m)-y);\n\
    \    V out(L);\n    for(int k=0;k<L;k+=B) {\n        const int count=std::min(B,L-k);\n\
    \        int best[B],floor[B];\n        for(int t=0;t<count;++t) {\n         \
    \   // Each operand's discarded part lies in [0,step-1].\n            // Thus\
    \ step*prev .. step*prev+2*(step-1) brackets the true\n            // optimum,\
    \ even when neither endpoint is attained.\n            const int kt=k+t;\n   \
    \         floor[t]=int(I(step*Q)*prev[kt]-p*kt-offset);\n            best[t]=floor[t]+int(2*(step-1)*Q);\n\
    \            const int l=std::max(0,kt-m+1),r=std::min(kt,n-1);\n            const\
    \ auto try_i=[&](int i){best[t]=std::min(best[t],x[i]+y[kt-i]);};\n          \
    \  try_i(l);try_i(r);try_i(std::clamp(xa,l,r));try_i(std::clamp(kt-ya,l,r));\n\
    \            if(step>2)for(int h=1;h<8;++h)try_i(l+int((std::int64_t(r-l)*h)/8));\n\
    \        }\n        for(int t=count;t<B;++t)floor[t]=best[t]=-(1<<29);\n     \
    \   const auto threshold=[&]() {\n            int z=-(1<<29);\n            for(int\
    \ t=0;t<B;++t)if(best[t]>floor[t])z=std::max(z,best[t]);\n            return z;\n\
    \        };\n        int lim=threshold();\n        const int il=std::max(0,k-m+1),ir=std::min(n,k+count);\n\
    \        const auto visit=[&](auto&& self,int node,int l,int r)->bool {\n    \
    \        if(!work)return false;\n            --work;\n            if(lim==-(1<<29)||l>=ir||r<=il)return\
    \ true;\n            const int l0=std::max(l,il),r0=std::min(r,ir);\n        \
    \    if(tree[node]+lower_b(k-(r0-1),k+count-1-l0)>=lim)return true;\n        \
    \    if(r-l==W) {\n                const U rows=U(r0-l0);if(rows>work)return false;\n\
    \                work-=rows;update(x.data(),y,best,k,l0,r0);lim=threshold();return\
    \ true;\n            }\n            const int mid=l+(r-l)/2;\n            // Smaller\
    \ first (an inexpensive witness search, never a prune).\n            if(tree[2*node]<=tree[2*node+1])\n\
    \                return self(self,2*node,l,mid)&&self(self,2*node+1,mid,r);\n\
    \            return self(self,2*node+1,mid,r)&&self(self,2*node,l,mid);\n    \
    \    };\n        if(!visit(visit,1,0,sz*W))return {};\n        for(int t=0;t<count;++t)out[k+t]=step*prev[k+t]+U(best[t]-floor[t])/Q;\n\
    \    }\n    return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n# undef EEZ_MONOTONE_TILE_AVX2\n#endif\n#line 14\
    \ \"fast/convolution/detail/BoundedMonotonePaper.hpp\"\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing u128 = __uint128_t;\n\
    using i128 = __int128_t;\nusing IntSpan = std::span<const std::int64_t>;\nusing\
    \ Vec = std::vector<u64>;\n\ninline u64 root_scale(u64 value) {\n    return u64(1)\
    \ << ((std::bit_width(value) + 1) / 2);\n}\ninline std::vector<i128> direct_signed(IntSpan\
    \ a,IntSpan b) {\n    std::vector<i128> z(a.size()+b.size()-1,i128(1)<<100);\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],i128(a[i])+b[j]);\n    return z;\n}\ninline Vec\
    \ direct_unsigned(const Vec& a,const Vec& b) {\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)\n\
    \        z[i+j]=std::min(z[i+j],a[i]+b[j]);\n    return z;\n}\n\nstruct Statistics\
    \ {\n    u64 run_levels=0, fixed_levels=0, selected_levels=0, direct_levels=0;\n\
    \    u64 candidates_scored=0, nodes=0, fixed_aborts=0, tile_levels=0, tile_aborts=0;\n\
    };\n\n// Internal test seam. The public functions always use adaptive, which retains\n\
    // the worst-case bound. Tests can also force the composite construction.\nenum\
    \ class Plan {adaptive, force_selected};\n\ninline Vec run_product(const Vec&\
    \ a,const Vec& b,u64 work) {\n    using Last=std::pair<std::size_t,u64>;\n   \
    \ const auto pack=[](const Vec& v) {\n        std::vector<Last> z;\n        for\
    \ (std::size_t i=0;i<v.size();++i)\n            if(i+1==v.size()||v[i+1]!=v[i])\
    \ z.emplace_back(i,v[i]);\n        return z;\n    };\n    auto x=pack(a),y=pack(b);\n\
    \    if(u128(x.size())*y.size()>work) return {};\n    Vec z(a.size()+b.size()-1,std::numeric_limits<u64>::max());\n\
    \    for(auto [i,u]:x) for(auto [j,v]:y) z[i+j]=std::min(z[i+j],u+v);\n    for(std::size_t\
    \ k=z.size()-1;k>0;--k) z[k-1]=std::min(z[k-1],z[k]);\n    return z;\n}\n\ninline\
    \ unsigned prime_scale(u64 v) {\n    unsigned s=2, bits=std::bit_width(v);\n \
    \   while(s*s<bits) ++s;\n    return 1U<<s;\n}\ninline std::vector<unsigned> small_primes(unsigned\
    \ r) {\n    std::vector<unsigned> result;\n    for(unsigned p=r;p<=2*r;++p) {\n\
    \        bool ok=p>=2;\n        for(unsigned d=2;d*d<=p;++d) if(p%d==0) {ok=false;break;}\n\
    \        if(ok) result.push_back(p);\n    }\n    return result;\n}\n\n// S(Q)\
    \ counts (segment start, output target, error r) for which Q divides\n// delta-r.\
    \ The unknown delta=r contributes the SAME constant at every Q.\n// Therefore\
    \ minimizing this computable score also minimizes its false part.\ninline u64\
    \ good_modulus(const Vec& a,const Vec& b,const Vec& prev,\n                  \
    \      u64 d,u64 v,Statistics& stats) {\n    const unsigned r=prime_scale(v);\n\
    \    auto primes=small_primes(r);\n    u64 q=1;\n    while(q <= d/(2*r)) {\n \
    \       u128 best=~u128(0);\n        u64 next=q;\n        for(unsigned p:primes)\
    \ {\n            const u64 mod=q*p;\n            const u128 score=modulus_score_all(a,b,prev,mod,d);\n\
    \            if(score<best) {best=score;next=mod;}\n            ++stats.candidates_scored;\n\
    \        }\n        q=next;\n    }\n    return q; // d/(2r) < q <= d (including\
    \ d < 2r).\n}\n\n// For every bit width, jump to the end of the constant dyadic\
    \ cell of\n// floor(A[i]/2^s) going right, or its start going left for B. No scanning\n\
    // through all indices in a long constant cell.\nstruct Partitions {\n    std::vector<std::vector<int>>\
    \ right,left;\n    Partitions(const Vec& a,const Vec& b,int top) : right(top+1),left(top+1)\
    \ {\n        for(int s=0;s<=top;++s) {\n            auto& x=right[s]; x.resize(a.size());\n\
    \            auto& y=left[s]; y.resize(b.size());\n            for(int i=int(a.size())-1;i>=0;--i)\n\
    \                x[i]=i+1==int(a.size())||(a[i]>>s)!=(a[i+1]>>s)?i+1:x[i+1];\n\
    \            for(int j=0;j<int(b.size());++j)\n                y[j]=j==0||(b[j]>>s)!=(b[j-1]>>s)?j:y[j-1];\n\
    \        }\n    }\n    int end(int s,int k,int i,int hi)const {\n        // Use\
    \ 64-bit for k-left+1 at the public output length limit.\n        return int(std::min<std::int64_t>(std::min(hi,right[s][i]),\n\
    \                    std::int64_t(k)-left[s][k-i]+1));\n    }\n};\n\n// q is constant\
    \ throughout a refinement: a mask or one high multiplication\n// computes each\
    \ residue exactly. floor(2^64/q) underestimates its quotient\n// by at most one\
    \ for every uint64 input.\nstruct Reducer {\n    u64 q,magic;bool power;\n   \
    \ explicit Reducer(u64 mod):q(mod),magic(mod==1?0:u64((u128(1)<<64)/mod)),\n \
    \                             power(std::has_single_bit(mod)){}\n    u64 rem(u64\
    \ x)const {\n        if(power)return x&(q-1);\n        const u64 r=x-u64((u128(x)*magic)>>64)*q;\n\
    \        return r<q?r:r-q;\n    }\n    bool near(u64 gap,u64 radius)const {\n\
    \        if(gap<q) return q-gap<=radius;\n        const u64 r=rem(gap);return\
    \ std::min(r,q-r)<=radius;\n    }\n};\n\n// For each k, the exact value is 2*prev[k],\
    \ +1 or +2. Count witnesses\n// modulo q, then remove whole constant intervals\
    \ whose sum is a false alias.\n// Traversal with a small speculative budget may\
    \ abort; no partial result is\n// returned. With the chosen composite modulus\
    \ the audited traversal finishes.\ninline Vec refine(const Vec& a,const Vec& b,const\
    \ Vec& prev,\n                  const Partitions& parts,int top,u64 q,u64 limit,Statistics&\
    \ st) {\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n \
    \   const Reducer mod(q);\n    std::vector<u32> x(n),y(m);\n    for(int i=0;i<n;++i)\
    \ x[i]=u32(mod.rem(a[i]));\n    for(int j=0;j<m;++j) y[j]=u32(mod.rem(b[j]));\n\
    \    const auto all=count_residue2(x,y,prev,q);\n    u64 seen=0;\n    Vec out(L);\n\
    \    for(int k=0;k<L;++k) {\n        const u64 base=2*prev[k];\n        std::array<u64,2>\
    \ c{all[k][0],all[k][1]};\n        const int lo=std::max(0,k-(m-1)),hi=std::min(n-1,k)+1;\n\
    \        // The endpoint is a genuine witness and supplies a free upper bound.\n\
    \        u64 upper=std::min(a[lo]+b[k-lo],a[hi-1]+b[k-hi+1]);\n        int active=0;\n\
    \        for(int t=0;t<2;++t) if(c[t]&&base+t<upper) active|=1<<t;\n        const\
    \ auto walk=[&](auto&& self,int s,int l,int h,int mask)->bool {\n            if(++seen>limit)return\
    \ false;\n            const u64 sum=a[l]+b[k-l],radius=u64(4)<<s;\n          \
    \  // This pair is real, not just a modular witness. If it\n            // reaches\
    \ the certified floor we need no further corrections.\n            upper=std::min(upper,sum);\n\
    \            if(upper==base)return true;\n            if(upper==base+1)mask&=1;\n\
    \            int next=0;\n            for(int t=0;t<2;++t) if(mask>>t&1) {\n \
    \               const u64 T=base+t;\n                const u64 gap=sum>=T?sum-T:T-sum;\n\
    \                if(!s) {\n                    if(gap&&mod.rem(gap)==0) c[t]-=u64(h-l);\n\
    \                } else if(mod.near(gap,radius)) next|=1<<t;\n            }\n\
    \            if(next) for(int i=l;i<h&&upper!=base;) {\n                const\
    \ int j=parts.end(s-1,k,i,h);\n                if(!self(self,s-1,i,j,next)) return\
    \ false;\n                i=j;\n            }\n            return true;\n    \
    \    };\n        if(active) for(int i=lo;i<hi&&upper!=base;) {\n            const\
    \ int j=parts.end(top,k,i,hi);\n            if(!walk(walk,top,i,j,active)) {st.nodes+=seen;return\
    \ {};}\n            i=j;\n        }\n        int t=0;\n        while(t<2&&base+t<upper&&!c[t])\
    \ ++t;\n        out[k]=base+t;\n    }\n    st.nodes+=seen;\n    return out;\n\
    }\n\n// Preconditions: nonempty, sorted; the public signed wrapper checks sizes,\n\
    // input monotonicity and the safe normalized range first.\ninline Vec solve_normalized(const\
    \ Vec& original_a,const Vec& original_b,\n                            Plan plan,Statistics&\
    \ st) {\n    const u64 v=std::max(original_a.back(),original_b.back());\n    const\
    \ u64 L=original_a.size()+original_b.size()-1;\n    Vec prev(L,0),a(original_a.size()),b(original_b.size());\n\
    \    const u64 pairs=u64(a.size())*b.size();\n    bool tried_full=false;\n   \
    \ for(int bit=int(std::bit_width(v))-1;bit>=0;--bit) {\n        for(std::size_t\
    \ i=0;i<a.size();++i)a[i]=original_a[i]>>bit;\n        for(std::size_t j=0;j<b.size();++j)b[j]=original_b[j]>>bit;\n\
    \        const u64 level_v=v>>bit,d=root_scale(level_v);\n        if(plan==Plan::adaptive)\
    \ {\n            // At the high bits the number of distinct levels is often tiny.\n\
    \            if(auto res=run_product(a,b,std::min(2*L*d,12*L));!res.empty()) {\n\
    \                ++st.run_levels;prev=std::move(res);continue;\n            }\n\
    \            if(!tried_full && bit>0 && bit<=9) {\n                tried_full=true;\n\
    \                if(auto res=tile_detail::run(original_a,original_b,prev,160*L,\n\
    \                                             tile_detail::kernel(),u64(2)<<bit);!res.empty())\
    \ {\n                    ++st.tile_levels;return res;\n                }\n   \
    \         }\n            if(auto res=tile_detail::run(a,b,prev,96*L);!res.empty())\
    \ {\n                ++st.tile_levels;prev=std::move(res);continue;\n        \
    \    }\n            ++st.tile_aborts;\n            if(auto res=run_product(a,b,2*L*d);!res.empty())\
    \ {\n                ++st.run_levels;prev=std::move(res);continue;\n         \
    \   }\n        }\n        const int top=std::countr_zero(d);\n        const Partitions\
    \ parts(a,b,top);\n        if(plan==Plan::adaptive) {\n            auto z=refine(a,b,prev,parts,top,d,4*L*d,st);\n\
    \            if(!z.empty()) {++st.fixed_levels;prev=std::move(z);continue;}\n\
    \            ++st.fixed_aborts;\n            // For this finite size direct computation\
    \ can beat enumerating\n            // even the small-prime candidates. The inequality\
    \ itself keeps\n            // direct work within L*sqrt(V)*V^o(1), not an unbounded\
    \ fallback.\n            if(u128(pairs)<=u128(L)*d*prime_scale(level_v)*std::bit_width(L))\
    \ {\n                ++st.direct_levels;prev=direct_unsigned(a,b);continue;\n\
    \            }\n        }\n        const u64 q=good_modulus(a,b,prev,d,level_v,st);\n\
    \        prev=refine(a,b,prev,parts,top,q,std::numeric_limits<u64>::max(),st);\n\
    \        ++st.selected_levels;\n    }\n    return prev;\n}\n\n// The endpoint\
    \ slope used by the general branch-and-bound search can be\n// misleading after\
    \ an isolated jump. A handful of cheap secants supplies\n// a candidate; accept\
    \ ONLY when both entire operands consist of <=4 narrow\n// affine strips separated\
    \ by large jumps. This is a routing hint, not proof\n// of coefficient values.\
    \ The general exact solver still certifies each one.\ninline bool prefer_tiled_strips(IntSpan\
    \ a,IntSpan b,u64 v) {\n    if(std::min(a.size(),b.size())<1024 || v>16*(a.size()+b.size()))return\
    \ false;\n    constexpr int den=16;\n    std::array<i128,16> slopes{};unsigned\
    \ pos=0;\n    for(const auto h:{a,b})for(unsigned t=0;t<8;++t) {\n        const\
    \ auto i=std::size_t(t)*(h.size()-1)/8,j=std::size_t(t+1)*(h.size()-1)/8;\n  \
    \      slopes[pos++]=((i128(h[j])-h[i])*den+(j-i)/2)/(j-i);\n    }\n    std::sort(slopes.begin(),slopes.end());const\
    \ i128 slope=(slopes[7]+slopes[8])/2;\n    const auto strips=[&](IntSpan h,bool\
    \ sample) {\n        i128 mn=0,mx=0;int count=1;\n        const auto add=[&](std::size_t\
    \ i) {\n            const i128 r=(i128(h[i])-h.front())*den-i128(i)*slope;\n \
    \           const i128 low=std::min(mn,r),high=std::max(mx,r);\n            if(high-low<=8*den){mn=low;mx=high;return\
    \ true;}\n            if(r>mn-64*den&&r<mx+64*den)return false;\n            mn=mx=r;return\
    \ ++count<=4;\n        };\n        if(sample){for(unsigned t=1;t<=32;++t)if(!add(std::size_t(t)*(h.size()-1)/32))return\
    \ 0;}\n        else for(std::size_t i=1;i<h.size();++i)if(!add(i))return 0;\n\
    \        return count;\n    };\n    const int x=strips(a,true),y=strips(b,true);\n\
    \    return x&&y&&x+y>2&&strips(a,false)&&strips(b,false);\n}\n\ninline std::vector<i128>\
    \ solve(IntSpan a,IntSpan b,Plan plan=Plan::adaptive,\n                      \
    \         Statistics* counters=nullptr) {\n    if(a.empty()||b.empty()) return\
    \ {};\n    const std::size_t cap=std::size_t(std::numeric_limits<int>::max());\n\
    \    if(a.size()>cap||b.size()>cap-a.size()+1) throw std::length_error(\"min-plus\
    \ result too long\");\n    if(!std::is_sorted(a.begin(),a.end())||!std::is_sorted(b.begin(),b.end()))\n\
    \        throw std::invalid_argument(\"min-plus operands must be nondecreasing\"\
    );\n    const u64 v=std::max(u64(a.back())-u64(a.front()),u64(b.back())-u64(b.front()));\n\
    \    // This test also bounds all normalized intermediate sums by 2^62.\n    if(std::min(a.size(),b.size())<=root_scale(v))\
    \ return direct_signed(a,b);\n    Vec x(a.size()),y(b.size());\n    for(std::size_t\
    \ i=0;i<a.size();++i)x[i]=u64(a[i])-u64(a.front());\n    for(std::size_t j=0;j<b.size();++j)y[j]=u64(b[j])-u64(b.front());\n\
    \    Statistics local;\n    const auto z=solve_normalized(x,y,plan,counters?*counters:local);\n\
    \    std::vector<i128> result(z.size());\n    const i128 offset=i128(a.front())+b.front();\n\
    \    for(std::size_t i=0;i<z.size();++i) result[i]=offset+z[i];\n    return result;\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneWork.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html\n\
    #line 4 \"fast/convolution/detail/BoundedMonotoneWork.hpp\"\n\nnamespace eez::fast::bounded_monotone_min_plus_detail\
    \ {\n// Per-call watchdog for heuristic tree searches. Charge expanded dyadic\n\
    // nodes once per completed diagonal (or a fixed-size SIMD packet). Every\n//\
    \ internal node has two children, every leaf tests a fixed number of pairs,\n\
    // and root/edge work is O(log L) per output. The last group's overshoot is\n\
    // O(min(n,m)). No partial output is usable; the public caller starts a fresh\n\
    // exact computation if this particular signal is raised.\nstruct TreeBudgetExceeded\
    \ {};\nstruct TreeBudget {\n    std::uint64_t remaining;\n    void charge(std::uint64_t\
    \ expanded) {\n        if (expanded > remaining) throw TreeBudgetExceeded{};\n\
    \        remaining -= expanded;\n    }\n};\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html\n\
    \n#line 13 \"fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::affine_periods {\nusing I=__int128_t;\n\
    using u64=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\ninline constexpr\
    \ I inf=I(1)<<110;\n\nstruct Period { int step; I rise; };\n\n// A d-period of\
    \ the 2*cap prefix also leaves its shortest p-period block\n// invariant under\
    \ cycle shift d: x[i+d]==x[i] for all i<p. Therefore gcd(p,d)\n// would itself\
    \ be a prefix period, so p divides d. If the repeating\n// p-pattern fails later,\
    \ every candidate d<=cap fails.\ninline Period detect(Span x,int cap) {\n    const\
    \ int n=int(x.size()),len=n-1, sample=int(std::min<std::int64_t>(len,2LL*cap));\n\
    \    if(sample<=0)return {n,0};\n    const auto value=[&](int i){return u64(x[i+1])-u64(x[i]);};\n\
    \    // A short prefix of the differences must reappear at the true period.\n\
    \    // Reject generic inputs without allocation when no shift can match.\n  \
    \  constexpr int probe=8;\n    if(std::int64_t(cap)+probe<=len) {\n        std::array<u64,probe>\
    \ initial{};\n        for(int i=0;i<probe;++i)initial[i]=value(i);\n        bool\
    \ possible=false;\n        for(int d=1;d<=cap && !possible;++d) {\n          \
    \  int i=0;\n            while(i<probe && initial[i]==value(i+d))++i;\n      \
    \      possible=i==probe;\n        }\n        if(!possible)return {n,0};\n   \
    \ }\n    std::vector<int> pi(sample);\n    for(int i=1;i<sample;++i) {\n     \
    \   const u64 v=value(i);\n        int j=pi[i-1];\n        while(j && v!=value(j))j=pi[j-1];\n\
    \        pi[i]=j+int(v==value(j));\n    }\n    const int p=sample-pi.back();\n\
    \    if(p>cap)return {n,0};\n    for(int i=sample;i<len;++i)\n        if(value(i)!=value(i-p))return\
    \ {n,0};\n    return {p,I(x[p])-x[0]};\n}\n\nenum class Middle { none, cyclic,\
    \ sliding };\nstruct Plan { Period a,b; int modulus; Middle method; u64 work;\
    \ };\ninline Plan plan(Span a,Span b,u64 budget,int cap) {\n    const int n=int(a.size()),m=int(b.size());\n\
    \    if(!n || !m || n>m)return {};\n    const auto pa=detect(a,cap),pb=detect(b,cap);\n\
    \    const int p=pa.step,q=pb.step,mid=m-n-1;\n    if(p==n && q==m)return {};\n\
    \    const auto prefix=2*u64(p)*std::min(q,n);\n    if(prefix>budget)return {};\n\
    \    Plan out{pa,pb,0,Middle::none,prefix};\n    if(mid<=0)return out;\n    const\
    \ int g=std::gcd(p,q);\n    const bool covered_common=p<n && q<m && pa.rise*q==pb.rise*p\
    \ && u64(p/g)*q<=u64(n);\n    const int mod=covered_common?g:q;\n    const auto\
    \ cyclic=q<m?u64(std::min(n,mod))*mod:std::numeric_limits<u64>::max();\n    const\
    \ auto sliding=p<n?u64(p)*mid+2*u64(m):std::numeric_limits<u64>::max();\n    if(std::min(cyclic,sliding)>budget-prefix)return\
    \ {};\n    if(cyclic<=sliding) {\n        out.modulus=mod;out.method=Middle::cyclic;out.work+=cyclic;\n\
    \    } else {\n        out.method=Middle::sliding;out.work+=sliding;\n    }\n\
    \    return out;\n}\n\ninline void prefix(Span a,Span b,Period p,Period q,std::span<I>\
    \ z,bool rev) {\n    const int n=int(a.size()),m=int(b.size()),l=int(z.size());\n\
    \    // Every prefix diagonal k<n is unbounded above in each operand.\n    //\
    \ An index >= its step can be reduced once with the known rise;\n    // either\
    \ the remaining pair lies in the base rectangle or one term\n    // of this recurrence\
    \ is tight.\n    const auto ax=[&](int i){return a[rev?n-1-i:i];};\n    const\
    \ auto bx=[&](int i){return b[rev?m-1-i:i];};\n    const auto y=[&](int k)->I&{return\
    \ z[rev?l-1-k:k];};\n    if(rev){p.rise=-p.rise;q.rise=-q.rise;}\n    for(int\
    \ k=0;k<n;++k)y(k)=inf;\n    for(int i=0;i<p.step;++i) {\n        const auto v=I(ax(i));\n\
    \        const int stop=std::min(q.step,n-i);\n        for(int j=0;j<stop;++j)y(i+j)=std::min(y(i+j),v+bx(j));\n\
    \    }\n    for(int k=std::min(p.step,q.step);k<n;++k) {\n        I best=y(k);\n\
    \        if(k>=p.step)best=std::min(best,y(k-p.step)+p.rise);\n        if(k>=q.step)best=std::min(best,y(k-q.step)+q.rise);\n\
    \        y(k)=best;\n    }\n}\n\ninline std::vector<I> sliding_residue(std::span<const\
    \ I> x,int p,int w) {\n    const int m=int(x.size());\n    std::vector<I> low(m);\n\
    \    std::vector<int> que((m-1)/p+1);\n    const auto memory=std::int64_t(p)*w;\n\
    \    for(int r=0;r<p;++r) {\n        int head=0,tail=0;\n        for(std::int64_t\
    \ j=r;j<m;j+=p) {\n            while(head!=tail && que[head]<=j-memory)++head;\n\
    \            while(head!=tail && x[que[tail-1]]>=x[std::size_t(j)])--tail;\n \
    \           que[tail++]=int(j);\n            low[std::size_t(j)]=x[que[head]];\n\
    \        }\n    }\n    return low;\n}\n\n// Nondecreasing signed-64 inputs and\
    \ <=INT_MAX output length, as already\n// enforced by the public wrapper. There\
    \ is no infinity input or output.\ninline std::vector<I> product(Span a,Span b,u64\
    \ budget,int cap=4096) {\n    if(a.size()>b.size())std::swap(a,b);\n    const\
    \ int n=int(a.size()),m=int(b.size());\n    const auto pl=plan(a,b,budget,cap);\n\
    \    if(!pl.a.step)return {};\n    std::vector<I> z(n+(m-1));\n    prefix(a,b,pl.a,pl.b,z,false);\n\
    \    prefix(a,b,pl.a,pl.b,z,true);\n    if(pl.method==Middle::cyclic) {\n    \
    \    // In the middle all A positions are feasible. Remove the longer\n      \
    \  // operand's slope with exact integer scaling, then compress A phases\n   \
    \     // and perform one cyclic min-plus of the now-periodic B phases.\n     \
    \   const int q=pl.b.step,d=pl.modulus;\n        const I rise=pl.b.rise;\n   \
    \     std::vector<I> aa(d,inf),bb(d,inf),c(d,inf);\n        const int asize=d<q?pl.a.step:n;\n\
    \        for(int i=0;i<asize;++i)aa[i%d]=std::min(aa[i%d],I(a[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<q;++i)bb[i%d]=std::min(bb[i%d],I(b[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<std::min(n,d);++i) {\n            int k=i;\n          \
    \  for(int j=0;j<d;++j) {\n                c[k]=std::min(c[k],aa[i]+bb[j]);\n\
    \                if(++k==d)k=0;\n            }\n        }\n        for(int k=n;k<m-1;++k)z[k]=(c[k%d]+I(k)*rise)/q;\n\
    \    } else if(pl.method==Middle::sliding) {\n        // Instead remove the smaller\
    \ operand's slope. A phase r contributes\n        // A[r]+the sliding minimum\
    \ of the same residue of transformed B;\n        // the phase window lengths differ\
    \ by at most one.\n        const int p=pl.a.step,small=n/p,extra=n%p;\n      \
    \  const I rise=pl.a.rise;\n        std::vector<I> aphase(p),transformed(m);\n\
    \        for(int i=0;i<p;++i)aphase[i]=I(a[i])*p-I(i)*rise;\n        for(int j=0;j<m;++j)transformed[j]=I(b[j])*p-I(j)*rise;\n\
    \        const auto low=sliding_residue(transformed,p,small);\n        const auto\
    \ high=extra?sliding_residue(transformed,p,small+1):std::vector<I>{};\n      \
    \  for(int k=n;k<m-1;++k) {\n            I v=inf;\n            for(int i=0;i<extra;++i)v=std::min(v,aphase[i]+high[k-i]);\n\
    \            for(int i=extra;i<p;++i)v=std::min(v,aphase[i]+low[k-i]);\n     \
    \       z[k]=(v+I(k)*rise)/p;\n        }\n    }\n    return z;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::affine_periods\n#line 2 \"fast/convolution/detail/BoundedMonotoneAffinePieces.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html\n\
    \n#line 10 \"fast/convolution/detail/BoundedMonotoneAffinePieces.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::affine_pieces {\nusing I=__int128_t;\n\
    using Span=std::span<const std::int64_t>;\ninline constexpr I inf=I(1)<<115;\n\
    struct Piece {int l,r; I slope;};\nstruct Line {I slope,intercept;};\n\ninline\
    \ std::vector<Piece> pieces(Span a,int cap){\n    const int n=int(a.size());\n\
    \    std::vector<Piece> out;\n    for(int at=0;at<n;){\n        const int l=at;\n\
    \        if(at+1==n){\n            out.push_back({at,at,0});\n            break;\n\
    \        }\n        const I d=I(a[at+1])-a[at];\n        at+=2;\n        while(at<n\
    \ && I(a[at])-a[at-1]==d)++at;\n        out.push_back({l,at-1,d});\n        if(int(out.size())>cap)return\
    \ {};\n    }\n    if(int(out.size())>cap)return {};\n    return out;\n}\n\ninline\
    \ bool plausible(Span a){\n    if(a.size()<3)return true;\n    int ok=0;\n   \
    \ for(int t=1;t<=64;++t){\n        const int i=1+int(std::int64_t(t)*(a.size()-3)/64);\n\
    \        ok+=I(a[i])-a[i-1]==I(a[i+1])-a[i];\n    }\n    return ok>=48;\n}\n\n\
    // Minimum affine segments on the implicit integer output coordinates.\nstruct\
    \ Envelope {\n    std::vector<int> slots;\n    std::vector<Line> lines{{0,0}};\n\
    \    explicit Envelope(int n):slots(4*std::size_t(n)){}\n    I at(int id,int x)const{return\
    \ lines[id].slope*x+lines[id].intercept;}\n    void insert(int u,int l,int r,int\
    \ id){\n        if(!slots[u]){slots[u]=id;return;}\n        const int m=l+(r-l)/2;\n\
    \        if(at(id,m)<at(slots[u],m))std::swap(id,slots[u]);\n        if(r-l<=1)return;\n\
    \        if(at(id,l)<at(slots[u],l))insert(2*u,l,m,id);\n        else if(at(id,r-1)<at(slots[u],r-1))insert(2*u+1,m,r,id);\n\
    \    }\n    void segment(int u,int l,int r,int ql,int qr,int id){\n        if(ql<=l\
    \ && r<=qr){insert(u,l,r,id);return;}\n        const int m=l+(r-l)/2;\n      \
    \  if(ql<m)segment(2*u,l,m,ql,qr,id);\n        if(m<qr)segment(2*u+1,m,r,ql,qr,id);\n\
    \    }\n    void add(int len,int l,int r,I slope,int anchor,I exact){\n      \
    \  if(l>=r)return;\n        const int id=int(lines.size());\n        lines.push_back({slope,exact-slope*anchor});\n\
    \        segment(1,0,len,l,r,id);\n    }\n    void emit(int u,int l,int r,std::vector<I>&\
    \ out)const{\n        if(slots[u]){\n            const I d=lines[slots[u]].slope;\n\
    \            I v=at(slots[u],l);\n            for(int i=l;i<r;++i,v+=d)out[i]=std::min(out[i],v);\n\
    \        }\n        if(r-l>1){\n            const int m=l+(r-l)/2;\n         \
    \   emit(2*u,l,m,out);emit(2*u+1,m,r,out);\n        }\n    }\n};\n\nstruct Statistics\
    \ {int a=0,b=0,segments=0;};\n\ninline std::vector<I> product(Span a,Span b,int\
    \ cap=60000,int floor=1024,bool sample=true,Statistics* stat=nullptr){\n    if(a.empty()||b.empty()||std::min(a.size(),b.size())<std::size_t(floor))return\
    \ {};\n    const int len=int(a.size()+b.size()-1);\n    if(len>2'000'000 || (sample\
    \ && (!plausible(a)||!plausible(b))))return {};\n    const int budget=std::min(cap,std::max(64,len/3));\n\
    \    auto p=pieces(a,budget);\n    if(p.empty())return {};\n    auto q=pieces(b,budget/int(p.size()));\n\
    \    if(q.empty())return {};\n    Envelope env(len);\n    env.lines.reserve(1+2*p.size()*q.size());\n\
    \    for(const auto& x:p)for(const auto& y:q){\n        const int l=x.l+y.l,r=x.r+y.r+1;\n\
    \        const I v=I(a[x.l])+b[y.l];\n        const bool a_first=x.slope<=y.slope;\n\
    \        const I lo=a_first?x.slope:y.slope,hi=a_first?y.slope:x.slope;\n    \
    \    // Allocate index increments to the cheaper slope first.\n        const int\
    \ t=l+(a_first?x.r-x.l:y.r-y.l);\n        if(lo==hi)env.add(len,l,r,lo,l,v);\n\
    \        else{\n            env.add(len,l,t+1,lo,l,v);\n            env.add(len,t+1,r,hi,t,v+lo*(t-l));\n\
    \        }\n    }\n    std::vector<I> out(len,inf);\n    env.emit(1,0,len,out);\n\
    \    if(stat)*stat={int(p.size()),int(q.size()),int(env.lines.size())-1};\n  \
    \  return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneLowBand.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowBand.hpp.html\n\
    #line 9 \"fast/convolution/detail/BoundedMonotoneLowBand.hpp\"\n\nnamespace eez::fast::bounded_monotone_min_plus_detail\
    \ {\n\ntemplate<class T>\nstruct TiledBand {\n    static constexpr int log_width\
    \ = 11;\n    static constexpr int width = 1 << log_width;\n    std::vector<T>\
    \ best;\n    std::vector<int> cap;\n\n    bool has(int k) const {\n        const\
    \ int threshold = cap[k >> log_width];\n        return threshold >= 0 && best[k]\
    \ <= T(threshold);\n    }\n};\n\n// The score cutoff is chosen separately for\
    \ each output tile. A candidate\n// belonging to a tile arrives from one of two\
    \ adjacent input-block sums.\n// Counting the full block rectangle for both possible\
    \ tiles deliberately\n// overestimates work. Enumerating every pair below its\
    \ actual tile's cutoff\n// makes each returned finite score exact. Other rows\
    \ need a separate solve.\ntemplate<class T>\nTiledBand<T> tiled_band(const std::vector<T>&\
    \ a, const std::vector<T>& rb, bool zeros) {\n    using R=TiledBand<T>;\n    if\
    \ (zeros || std::min(a.size(),rb.size())<64 || a.size()+rb.size()<16384)\n   \
    \     return {};\n    const T ma=*std::max_element(a.begin(),a.end()), mb=*std::max_element(rb.begin(),rb.end());\n\
    \    if (ma>384 || mb>384 || ma+mb>512) return {};\n    // Flat noise is already\
    \ wide in a short window. A wandering trend\n    // usually has a much smaller\
    \ short-window span: let the old tree handle it.\n    const auto flat = [](const\
    \ std::vector<T>& x, T range) {\n        constexpr int samples = 16;\n       \
    \ const std::size_t width = std::min<std::size_t>(512, x.size());\n        std::array<T,\
    \ samples> spans{};\n        for (int i = 0; i < samples; ++i) {\n           \
    \ const auto l = std::size_t(std::uint64_t(i) * (x.size()-width) / (samples-1));\n\
    \            const auto [lo, hi] = std::minmax_element(x.begin()+l, x.begin()+l+width);\n\
    \            spans[i] = *hi - *lo;\n        }\n        auto mid = spans.begin()\
    \ + samples/2;\n        std::nth_element(spans.begin(), mid, spans.end());\n \
    \       return 4 * (*mid) >= range;\n    };\n    if (!flat(a, ma) || !flat(rb,\
    \ mb)) return {};\n    const int width=R::width, lev=int(ma+mb)+1;\n    const\
    \ int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n    using Entry=std::pair<unsigned,std::vector<int>>;\n\
    \    using Block=std::vector<Entry>;\n    const auto partition=[&](const std::vector<T>&\
    \ x,int xmax,bool rev){\n        std::vector<Block> blocks((x.size()+width-1)>>R::log_width);\n\
    \        std::vector<std::vector<int>> vals(xmax+1);\n        for(int l=0;l<int(x.size());)\
    \ {\n            const int r=l+std::min(width,int(x.size())-l);\n            for(int\
    \ i=l;i<r;++i) {\n                const auto v=x[rev?int(x.size())-1-i:i];\n \
    \               vals[std::size_t(v)].push_back(i);\n            }\n          \
    \  auto& b=blocks[l>>R::log_width];\n            for(unsigned v=0;v<vals.size();++v)\
    \ if(!vals[v].empty()) {\n                b.emplace_back(v,std::move(vals[v]));\n\
    \                vals[v].clear();\n            }\n            l=r;\n        }\n\
    \        return blocks;\n    };\n    const auto x=partition(a,int(ma),false),\
    \ y=partition(rb,int(mb),true);\n    std::uint64_t X=0,Y=0;\n    for(const auto&\
    \ b:x)X+=b.size();\n    for(const auto& b:y)Y+=b.size();\n    if(X*Y>std::min<std::uint64_t>(18'000'000,48*std::uint64_t(len)))\
    \ return {};\n    const int out_tiles=((len-1)>>R::log_width)+1;\n    std::vector<std::uint64_t>\
    \ counts(std::size_t(out_tiles+1)*lev);\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        auto* c=counts.data()+std::size_t(i+j)*lev;\n\
    \        for(const auto& [u,xs]:x[i])for(const auto& [v,ys]:y[j]){\n         \
    \   const auto w=std::uint64_t(xs.size())*ys.size();\n            c[u+v]+=w;c[lev+u+v]+=w;\n\
    \        }\n    }\n    std::vector<int> cap(out_tiles+1,-1);\n    constexpr unsigned\
    \ pairs_per_output=56;\n    std::uint64_t work=0;\n    for(int i=0;i<out_tiles;++i){\n\
    \        std::uint64_t sofar=0;\n        const auto* c=counts.data()+std::size_t(i)*lev;\n\
    \        const auto budget=unsigned(std::min(width,len-i*width))*pairs_per_output;\n\
    \        for(int v=0;v<lev && sofar+c[v]<=budget;++v){\n            sofar+=c[v];\n\
    \            cap[i]=v;\n        }\n        work+=sofar;\n    }\n    if(work<std::uint64_t(len)/4)return\
    \ {};\n    std::vector<T> best(len,~T(0));\n    for(int i=0;i<int(x.size());++i)for(int\
    \ j=0;j<int(y.size());++j){\n        const int ca=cap[i+j],cb=cap[i+j+1],c=std::max(ca,cb);\n\
    \        if(c<0)continue;\n        for(const auto& [u,xs]:x[i]) {\n          \
    \  if(int(u)>c)break;\n            for(const auto& [v,ys]:y[j]){\n           \
    \     const int score=int(u+v);\n                if(score>c)break;\n         \
    \       if(score<=ca && score<=cb) {\n                    for(const int xi:xs)for(const\
    \ int yi:ys) {\n                        const int k=xi+yi;best[k]=std::min(best[k],T(score));\n\
    \                    }\n                } else {\n                    for(const\
    \ int xi:xs)for(const int yi:ys) {\n                        const int k=xi+yi;if(score<=cap[k>>R::log_width])best[k]=std::min(best[k],T(score));\n\
    \                    }\n                }\n            }\n        }\n    }\n \
    \   return {std::move(best), std::move(cap)};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneLowRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneLowRuns.hpp.html\n\
    \n#line 7 \"fast/convolution/detail/BoundedMonotoneLowRuns.hpp\"\n#include <cassert>\n\
    #line 13 \"fast/convolution/detail/BoundedMonotoneLowRuns.hpp\"\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\
    \ {\n\nusing u64 = std::uint64_t;\n\nstruct Statistics {\n    int pa=0,pb=0,groups_a=0,groups_b=0,unresolved=0;\n\
    \    u64 window_work=0,remaining_work=0,repair_queries=0;\n    int holes_a=0,holes_b=0;\n\
    \    u64 single_pairs=0,single_visits=0;\n    bool isolated=false;\n    u64 sparse_one_side_pairs=0;\n\
    };\n\ntemplate<class T> struct Run { int first,count; T value; };\ntemplate<class\
    \ T> struct HoleRun {\n    Run<T> stem;\n    std::vector<unsigned char> allowed;\n\
    };\ntemplate<class T> struct Plan {\n    int period=0;\n    T high{};\n    u64\
    \ work=0;\n    std::vector<Run<T>> runs;\n    std::vector<HoleRun<T>> holes;\n\
    };\n\ninline u64 next_sample(u64& x) {\n    x^=x<<13;\n    x^=x>>7;\n    x^=x<<17;\n\
    \    return x;\n}\n\ntemplate<class T>\nT pilot_cut(const std::vector<T>& x) {\n\
    \    constexpr int samples=512;\n    std::array<T,samples> v;\n    u64 rng=0x8a016443a1cd82cfULL;\n\
    \    for(T& e:v)e=x[next_sample(rng)%x.size()];\n    auto d=v.begin()+samples*9/10;\n\
    \    std::nth_element(v.begin(),d,v.end());\n    return *d/4;\n}\n\ninline int\
    \ exact_period(const std::vector<unsigned char>& a) {\n    std::vector<int> prefix(a.size());\n\
    \    for(int i=1;i<int(a.size());++i){\n        int j=prefix[i-1];\n        while(j&&a[i]!=a[j])j=prefix[j-1];\n\
    \        prefix[i]=j+int(a[i]==a[j]);\n    }\n    return int(a.size())-prefix.back();\n\
    }\n\n// Sampling is solely a dispatch hint. Any proposed positive period works.\n\
    template<bool Secondary=false>\ninline std::vector<int> proposed_periods(const\
    \ std::vector<unsigned char>& a,const std::vector<int>& low,int max_d) {\n   \
    \ if(const int d=exact_period(a);d<=max_d)return {d};\n    // A second probe keeps\
    \ exact periods at any accepted density, but\n    // does not scan for approximate\
    \ recurrence in broad flat noise.\n    if constexpr(Secondary)if(low.size()>a.size()/8)return\
    \ {};\n    max_d=std::min(max_d,8192);\n    if(max_d<2)return {};\n    constexpr\
    \ int cap=144;\n    const int size=int(a.size()),count=std::min(cap,int(low.size()));\n\
    \    std::array<int,cap> sample;\n    // Spread sampled low occurrences throughout\
    \ the entire sequence.\n    for(int i=0;i<count;++i)sample[i]=low[std::size_t(i)*(low.size()-1)/std::max(1,count-1)];\n\
    \    struct Candidate {int score,d;};\n    std::vector<Candidate> candidates;\n\
    \    for(int d=2;d<=max_d;++d){\n        int yes=0,total=0;\n        for(int j=0;j<count;++j){\n\
    \            const int p=sample[j];\n            if(p>=d){yes+=a[p-d];++total;}\n\
    \            if(p<size-d){yes+=a[p+d];++total;}\n        }\n        if(100*yes>=58*total)candidates.push_back({100000*yes/total,d});\n\
    \    }\n    std::sort(candidates.begin(),candidates.end(),[](auto x,auto y){\n\
    \        return x.score!=y.score?x.score>y.score:x.d<y.d;\n    });\n    std::vector<int>\
    \ result;\n    if(candidates.empty())return result;\n    int smallest=candidates[0].d;\n\
    \    for(const auto& c:candidates)\n        if(c.score+8000>=candidates[0].score)smallest=std::min(smallest,c.d);\n\
    \    result.push_back(smallest);\n    for(const auto& c:candidates){\n       \
    \ if(result.size()==8)break;\n        if(c.d!=smallest)result.push_back(c.d);\n\
    \    }\n    return result;\n}\n\ntemplate<class T>\nu64 window_work(const std::vector<T>&\
    \ a,const std::vector<int>& low,int d,int other){\n    u64 starts=0;\n    for(int\
    \ i:low)starts+=i<d||a[i-d]!=a[i];\n    return starts*u64(other)+(u64(low.size())-starts)*u64(d);\n\
    }\n\ntemplate<class T>\nPlan<T> canonical_plan(const std::vector<T>& a,const std::vector<int>&\
    \ low,int d,T high,u64 work){\n    const int n=int(a.size());\n    Plan<T> p;\n\
    \    p.period=d;p.high=high;p.work=work;\n    for(int i:low)if(i<d||a[i-d]!=a[i]){\n\
    \        int end=i;\n        while(end<n-d&&a[end+d]==a[i])end+=d;\n        p.runs.push_back({i,(end-i)/d+1,a[i]});\n\
    \    }\n    return p;\n}\n\n// Compress a strict majority of the identical low-value\
    \ positions of a\n// residue into one progression hull, while retaining an exact\
    \ hole mask.\ntemplate<class T>\nvoid fold_holes(const std::vector<T>& a,Plan<T>&\
    \ p,int other){\n    const int d=p.period;\n    if(p.runs.size()<4)return;\n \
    \   struct Pivot { T value{};int votes=0,count=0,runs=0,first=0,last=0;bool used=false;\
    \ };\n    std::vector<Pivot> majority(d);\n    for(const auto& s:p.runs){\n  \
    \      auto& m=majority[s.first%d];\n        if(!m.votes){m.value=s.value;m.votes=s.count;}\n\
    \        else if(m.value==s.value)m.votes+=s.count;\n        else if(m.votes>=s.count)m.votes-=s.count;\n\
    \        else{m.value=s.value;m.votes=s.count-m.votes;}\n    }\n    for(const\
    \ auto& s:p.runs){\n        auto& m=majority[s.first%d];\n        if(m.value!=s.value)continue;\n\
    \        if(!m.runs)m.first=s.first;\n        m.last=s.first+(s.count-1)*d;\n\
    \        m.count+=s.count;++m.runs;\n    }\n    for(auto& m:majority)if(m.runs>=4&&m.count>=32){\n\
    \        const int width=(m.last-m.first)/d+1;\n        if(3*u64(m.count)<2*u64(width))continue;\n\
    \        const u64 old=u64(m.runs)*other+u64(m.count-m.runs)*d;\n        const\
    \ u64 now=u64(other)+u64(width-1)*d;\n        if(old<=now)continue;\n        HoleRun<T>\
    \ saved{{m.first,width,m.value},std::vector<unsigned char>(width)};\n        for(int\
    \ j=0;j<width;++j)saved.allowed[j]=a[m.first+j*d]==m.value;\n        p.holes.push_back(std::move(saved));\n\
    \        m.used=true;p.work-=old-now;\n    }\n    if(p.holes.empty())return;\n\
    \    p.runs.erase(std::remove_if(p.runs.begin(),p.runs.end(),[&](const auto& s){\n\
    \        const auto& m=majority[s.first%d];return m.used&&s.value==m.value;\n\
    \    }),p.runs.end());\n}\n\ntemplate<bool Secondary=false,class T>\nstd::optional<Plan<T>>\
    \ make_plan(const std::vector<T>& a,int other,u64 max_work){\n    const int n=int(a.size()),max_d=std::min(65536,std::min(n,other)/8);\n\
    \    if(max_d<2)return {};\n    const T cut=pilot_cut(a);\n    T high=~T(0);\n\
    \    std::vector<unsigned char> mask(a.size());\n    std::vector<int> low;\n \
    \   for(int i=0;i<n;++i){\n        if((mask[i]=a[i]<=cut)!=0)low.push_back(i);\n\
    \        else high=std::min(high,a[i]);\n    }\n    // Do not spend time looking\
    \ for periodicity in broadly mixed residuals.\n    if(low.size()<16||low.size()>a.size()/3)return\
    \ {};\n    std::array<int,8> spread{};\n    for(const int i:low)++spread[u64(8)*i/n];\n\
    \    if(*std::min_element(spread.begin(),spread.end())<int(std::max<std::size_t>(1,low.size()/128)))return\
    \ {};\n    const auto periods=proposed_periods<Secondary>(mask,low,max_d);\n \
    \   std::optional<Plan<T>> best;\n    for(const int candidate:periods){\n    \
    \    const u64 cost=window_work(a,low,candidate,other);\n        if(cost>4*max_work)continue;\
    \ // Limit planning on dense nonperiodic noise.\n        auto plan=canonical_plan(a,low,candidate,high,cost);\n\
    \        fold_holes(a,plan,other);\n        if(plan.work<=max_work&&(!best||plan.work<best->work))best=std::move(plan);\n\
    \    }\n    return best;\n}\n\ninline std::vector<int> offsets(int size,int d){\n\
    \    std::vector<int> start(std::size_t(d)+1);\n    for(int r=0;r<d;++r)start[r+1]=start[r]+size/d+int(r<size%d);\n\
    \    return start;\n}\n\n// Argmin on contiguous slices of packed B. Prefix/suffix\
    \ minima per\n// fixed block plus a sparse table of block minima use O(M) words\
    \ here\n// (machine-word sized indices, fixed domain and block width).\ntemplate<class\
    \ T> class Blocks {\n    const std::vector<T>& values;\n    static constexpr int\
    \ width=16;\n    std::vector<int> prefix,suffix;\n    std::vector<std::vector<int>>\
    \ levels;\n    int pick(int a,int b)const{return values[a]<values[b]?a:b;}\npublic:\n\
    \    explicit Blocks(const std::vector<T>& v):values(v),prefix(v.size()),suffix(v.size()){\n\
    \        const int n=int(v.size()),nb=n/width+int(n%width!=0);\n        levels.emplace_back(nb);\n\
    \        for(int i=0;i<n;++i){\n            prefix[i]=i%width?pick(prefix[i-1],i):i;\n\
    \            levels[0][i/width]=prefix[i];\n        }\n        for(int i=n;i-->0;)suffix[i]=i==n-1||i%width==width-1?i:pick(i,suffix[i+1]);\n\
    \        for(int h=1;(unsigned(1)<<h)<=unsigned(nb);++h){\n            const int\
    \ step=1<<(h-1),size=nb-(step<<1)+1;\n            const auto& prev=levels.back();\n\
    \            std::vector<int> next(size);\n            for(int i=0;i<size;++i)next[i]=pick(prev[i],prev[i+step]);\n\
    \            levels.push_back(std::move(next));\n        }\n    }\n    int min_pos(int\
    \ l,int r)const{\n        assert(0<=l&&l<r&&r<=int(values.size()));\n        const\
    \ int first=l/width,last=(r-1)/width;\n        if(first==last){\n            int\
    \ answer=l;\n            for(int i=l+1;i<r;++i)answer=pick(answer,i);\n      \
    \      return answer;\n        }\n        int answer=pick(suffix[l],prefix[r-1]);\n\
    \        const int middle=last-first-1;\n        if(middle){\n            const\
    \ int level=int(std::bit_width(unsigned(middle)))-1;\n            answer=pick(answer,pick(levels[level][first+1],levels[level][last-(1<<level)]));\n\
    \        }\n        return answer;\n    }\n};\n\n// Exact products with the union\
    \ of constant runs and hole-masked\n// progression hulls. Residue rows are contiguous\
    \ during all updates.\ntemplate<bool SkipSingletons=false,class T>\nbool apply_runs(const\
    \ Plan<T>& plan,const std::vector<T>& b,std::vector<T>& answer,\n            \
    \    u64& repairs,u64 repair_cap){\n    const int d=plan.period,m=int(b.size()),len=int(answer.size());\n\
    \    bool long_run=!plan.holes.empty();\n    for(const auto& s:plan.runs)if(s.count==1){\n\
    \        if constexpr(!SkipSingletons){\n            T* dst=answer.data()+s.first;\n\
    \            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],T(s.value+b[j]));\n  \
    \      }\n    }else long_run=true;\n    if(!long_run)return true;\n    const auto\
    \ bi=offsets(m,d),ci=offsets(len,d);\n    std::vector<T> packed_b(b.size()),packed_c(answer.size(),~T(0));\n\
    \    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(bi[r]);k<std::size_t(bi[r+1]);j+=d,++k)packed_b[k]=b[j];\n\
    \    std::vector<int> queue(std::size_t(m/d)+1);\n    struct Part{int lo,hi,arg;};\n\
    \    std::vector<Part> pending;\n    std::optional<Blocks<T>> rmq;\n    if(!plan.holes.empty())rmq.emplace(packed_b);\n\
    \    const auto consume=[&]<bool HasHoles>(const Run<T>& s,const unsigned char*\
    \ allowed){\n        const int h=s.count,r0=s.first%d,q0=s.first/d;\n        for(int\
    \ r=0;r<d;++r){\n            const int n=bi[r+1]-bi[r];\n            if(!n)continue;\n\
    \            const int mod=r+r0,start=q0+int(mod>=d);\n            T* const dst=packed_c.data()+ci[mod>=d?mod-d:mod]+start;\n\
    \            const T* vals=packed_b.data()+bi[r];\n            int head=0,tail=0;\n\
    \            for(int k=0;k<n+(h-1);++k){\n                if(k<n){\n         \
    \           while(head!=tail&&vals[queue[tail-1]]>=vals[k])--tail;\n         \
    \           queue[tail++]=k;\n                }\n                if(queue[head]<=k-h)++head;\n\
    \                assert(head<tail);\n                const int j=queue[head];\n\
    \                const T score=T(s.value+vals[j]);\n                if(score>=dst[k])continue;\n\
    \                if constexpr(!HasHoles){\n                    dst[k]=score;continue;\n\
    \                }else if(allowed[k-j]){dst[k]=score;continue;}\n            \
    \    // The deque witness was a hole. Split out that point,\n                //\
    \ then repair only intervals that can still improve.\n                pending.clear();\n\
    \                const auto add=[&](int lo,int hi){\n                    if(lo>=hi)return\
    \ true;\n                    if(++repairs>repair_cap)return false;\n         \
    \           const int arg=rmq->min_pos(bi[r]+lo,bi[r]+hi)-bi[r];\n           \
    \         if(T(s.value+vals[arg])<dst[k])pending.push_back({lo,hi,arg});\n   \
    \                 return true;\n                };\n                const auto\
    \ split=[&](int lo,int hi,int arg){\n                    const auto before=pending.size();\n\
    \                    if(!add(lo,arg)||!add(arg+1,hi))return false;\n         \
    \           if(pending.size()==before+2&&vals[pending.back().arg]>vals[pending[before].arg])\n\
    \                        std::swap(pending.back(),pending[before]);\n        \
    \            return true;\n                };\n                if(!split(std::max(0,k-h+1),std::min(n,k+1),j))return\
    \ false;\n                while(!pending.empty()){\n                    const\
    \ auto part=pending.back();pending.pop_back();\n                    const T value=T(s.value+vals[part.arg]);\n\
    \                    if(value>=dst[k])continue;\n                    if(allowed[k-part.arg])dst[k]=value;\n\
    \                    else if(!split(part.lo,part.hi,part.arg))return false;\n\
    \                }\n            }\n        }\n        return true;\n    };\n \
    \   for(const auto& s:plan.runs)if(s.count>1&&!consume.template operator()<false>(s,nullptr))return\
    \ false;\n    for(const auto& s:plan.holes)if(!consume.template operator()<true>(s.stem,s.allowed.data()))return\
    \ false;\n    for(int r=0;r<d;++r)\n        for(std::size_t j=std::size_t(r),k=std::size_t(ci[r]);k<std::size_t(ci[r+1]);j+=d,++k)answer[j]=std::min(answer[j],packed_c[k]);\n\
    \    return true;\n}\n\n// After doing both non-singleton orientations, the only\
    \ missed low-low\n// pairs are singleton x singleton. Any remaining omitted pair\
    \ incident to\n// isolated low x must meet a high value on the other side.\ntemplate<class\
    \ T>\nvoid finish_isolated(const Plan<T>& pa,const Plan<T>& pb,const std::vector<T>&\
    \ a,\n                     const std::vector<T>& b,std::vector<T>& c,Statistics*\
    \ stats){\n    std::vector<const Run<T>*> as,bs;\n    for(const auto& s:pa.runs)if(s.count==1)as.push_back(&s);\n\
    \    for(const auto& s:pb.runs)if(s.count==1)bs.push_back(&s);\n    if(stats)stats->single_pairs=u64(as.size())*bs.size();\n\
    \    for(const auto* x:as)for(const auto* y:bs)\n        c[x->first+y->first]=std::min(c[x->first+y->first],T(x->value+y->value));\n\
    \n    const auto shifts=[&](const auto& singles,const std::vector<T>& opposite,T\
    \ high){\n        if(singles.empty())return;\n        const int n=int(opposite.size()),cap=n/4;\n\
    \        T low=~T(0);\n        for(const auto* s:singles)low=std::min(low,s->value);\n\
    \        const T floor=T(low+high);\n        std::vector<int> live;\n        live.reserve(std::min(65'536,cap));\n\
    \        for(int k=0;k<int(c.size());++k)if(c[k]>floor){\n            live.push_back(k);\n\
    \            if(int(live.size())>cap)break;\n        }\n        if(int(live.size())>cap){\n\
    \            if(stats)stats->single_visits+=u64(n)*singles.size();\n         \
    \   for(const auto* s:singles){\n                T* dst=c.data()+s->first;\n \
    \               for(int i=0;i<n;++i)dst[i]=std::min(dst[i],T(s->value+opposite[i]));\n\
    \            }\n        }else{\n            for(const auto* s:singles){\n    \
    \            auto it=std::lower_bound(live.begin(),live.end(),s->first);\n   \
    \             const int end=s->first+n;\n                if(stats){\n        \
    \            auto last=std::lower_bound(it,live.end(),end);\n                \
    \    stats->single_visits+=u64(last-it);\n                }\n                for(;it!=live.end()&&*it<end;++it){\n\
    \                    const int k=*it;\n                    c[k]=std::min(c[k],T(s->value+opposite[k-s->first]));\n\
    \                }\n            }\n        }\n    };\n    shifts(as,b,pb.high);\n\
    \    shifts(bs,a,pa.high);\n}\n\ntemplate<class T>\nstd::vector<T> certified_tail(const\
    \ std::vector<T>& a,const std::vector<T>& b,std::vector<T> c,\n              \
    \                T threshold,u64 tail_cap,Statistics* stats){\n    const int n=int(a.size()),m=int(b.size()),len=int(c.size());\n\
    \    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n\
    \        if(stats)++stats->unresolved;\n        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return\
    \ {};}\n    }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n\
    \    std::vector<T> reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With only one low cover, all\
    \ candidates at/below threshold must use a\n// covered index AND an other-side\
    \ value <=threshold-minimumCovered.\n// Exhaust this rectangle first when small.\
    \ An engaged empty vector means\n// the exact uncovered workload exceeded its\
    \ cap (do not try the deques);\n// nullopt just means sparse enumeration itself\
    \ was not suitable.\ntemplate<class T>\nstd::optional<std::vector<T>> sparse_one_side(\n\
    \        const std::vector<T>& a,const std::vector<T>& b,const Plan<T>& p,T other_floor,\n\
    \        u64 tail_cap,Statistics* stats){\n    const int len=int(a.size())+(int(b.size())-1);\n\
    \    u64 low_count=0;\n    T low_min=~T(0);\n    for(const auto& run:p.runs){low_count+=u64(run.count);low_min=std::min(low_min,run.value);}\n\
    \    for(const auto& run:p.holes){\n        low_count+=u64(std::count(run.allowed.begin(),run.allowed.end(),1));\n\
    \        low_min=std::min(low_min,run.stem.value);\n    }\n    assert(low_count>0);\n\
    \    const u64 eligible_cap=std::min<u64>(16'000'000,4*u64(len))/low_count;\n\
    \    if(!eligible_cap)return {};\n    const T threshold=T(p.high+other_floor),max_other=threshold-low_min;\n\
    \    std::vector<int> eligible;\n    eligible.reserve(std::min<u64>(64,eligible_cap));\n\
    \    for(int j=0;j<int(b.size());++j)if(b[j]<=max_other){\n        if(eligible.size()==eligible_cap)return\
    \ {};\n        eligible.push_back(j);\n    }\n    if(stats)stats->sparse_one_side_pairs=low_count*eligible.size();\n\
    \    std::vector<T> c(len,~T(0));\n    const auto cross=[&](int i,T weight){\n\
    \        for(int j:eligible){\n            const T score=T(weight+b[j]);\n   \
    \         if(score<=threshold)c[i+j]=std::min(c[i+j],score);\n        }\n    };\n\
    \    for(const auto& run:p.runs)for(int t=0;t<run.count;++t)\n        cross(run.first+t*p.period,run.value);\n\
    \    for(const auto& run:p.holes)for(int t=0;t<run.stem.count;++t)if(run.allowed[t])\n\
    \        cross(run.stem.first+t*p.period,run.stem.value);\n    return certified_tail(a,b,std::move(c),threshold,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> solve_with_plans(const std::vector<T>&\
    \ a,const std::vector<T>& b,\n                                const Plan<T>& pa,const\
    \ Plan<T>& pb,u64 tail_cap,\n                                Statistics* stats=nullptr){\n\
    \    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n    std::vector<T>\
    \ c(len,~T(0));\n    u64 repairs=0;\n    const u64 repair_cap=std::min<u64>(16'000'000,24*u64(len));\n\
    \    const auto count_isolated=[](const Plan<T>& p){\n        return std::count_if(p.runs.begin(),p.runs.end(),[](const\
    \ auto& s){return s.count==1;});\n    };\n    const bool defer=(!pa.holes.empty()||!pb.holes.empty())&&count_isolated(pa)+count_isolated(pb)>=24;\n\
    \    const bool ok=defer?\n        apply_runs<true>(pa,b,c,repairs,repair_cap)&&apply_runs<true>(pb,a,c,repairs,repair_cap):\n\
    \        apply_runs(pa,b,c,repairs,repair_cap)&&apply_runs(pb,a,c,repairs,repair_cap);\n\
    \    if(stats)stats->repair_queries=repairs;\n    if(!ok)return {};\n    if(defer){\n\
    \        if(stats)stats->isolated=true;\n        finish_isolated(pa,pb,a,b,c,stats);\n\
    \    }\n    // Any missed pair is high on BOTH operands, independent of the periods.\n\
    \    const T threshold=T(pa.high+pb.high);\n    u64 tail=0;\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        tail+=std::min(n,k+1)-std::max(0,k+1-m);\n        if(stats)++stats->unresolved;\n\
    \        if(tail>tail_cap){if(stats)stats->remaining_work=tail;return {};}\n \
    \   }\n    if(stats)stats->remaining_work=tail;\n    if(!tail)return c;\n    std::vector<T>\
    \ reversed(b.rbegin(),b.rend());\n    for(int k=0;k<len;++k)if(c[k]>threshold){\n\
    \        const int from=std::max(0,k+1-m),to=std::min(n,k+1),shift=m-1-k;\n  \
    \      T score=c[k];\n        for(int i=from;i<to;++i)score=std::min(score,T(a[i]+reversed[i+shift]));\n\
    \        c[k]=score;\n    }\n    return c;\n}\n\n// With no periodic plan on this\
    \ side, optionally keep a very short\n// minimum-value support. Otherwise no values\
    \ are covered here, so the\n// true global minimum is the correct omitted-side\
    \ floor.\ntemplate<class T>\nPlan<T> sparse_or_empty(const std::vector<T>& a,int\
    \ other,u64 work){\n    const T min=*std::min_element(a.begin(),a.end());\n  \
    \  Plan<T> empty;\n    empty.high=min;\n    const u64 cap=std::min<u64>(48,work/u64(other));\n\
    \    if(!cap)return empty;\n    Plan<T> p;\n    p.period=1;\n    p.high=~T(0);\n\
    \    for(int i=0;i<int(a.size());++i){\n        if(a[i]!=min)p.high=std::min(p.high,a[i]);\n\
    \        else{\n            if(p.runs.size()==cap)return empty;\n            p.runs.push_back({i,1,min});\n\
    \        }\n    }\n    p.work=u64(other)*p.runs.size();\n    return p;\n}\n\n\
    // Cold exact one-sided continuation. Keep the original two-sided plan\n// construction\
    \ and its tight solve separate from these fallback choices.\ntemplate<bool Mirrored,class\
    \ T>\nstd::vector<T> solve_one_side(const std::vector<T>& patterned,const std::vector<T>&\
    \ arbitrary,\n                              const Plan<T>& p,u64 work,Statistics*\
    \ stats){\n    const int n=int(patterned.size()),m=int(arbitrary.size());\n  \
    \  const u64 tail_cap=std::min<u64>(16'000'000,14*(u64(n)+m-1));\n    const auto\
    \ other=sparse_or_empty(arbitrary,n,work-p.work);\n    if(stats){\n        stats->pa=Mirrored?other.period:p.period;\n\
    \        stats->pb=Mirrored?p.period:other.period;\n        stats->groups_a=int((Mirrored?other.runs:p.runs).size());\n\
    \        stats->groups_b=int((Mirrored?p.runs:other.runs).size());\n        stats->window_work=p.work+other.work;\n\
    \        stats->holes_a=int((Mirrored?other.holes:p.holes).size());\n        stats->holes_b=int((Mirrored?p.holes:other.holes).size());\n\
    \    }\n    if(!other.period)\n        if(auto result=sparse_one_side(patterned,arbitrary,p,other.high,tail_cap,stats))\n\
    \            return std::move(*result);\n    return solve_with_plans(patterned,arbitrary,p,other,tail_cap,stats);\n\
    }\n\ntemplate<class T>\nstd::vector<T> product(const std::vector<T>& a,const std::vector<T>&\
    \ b,Statistics* stats=nullptr){\n    const int n=int(a.size()),m=int(b.size()),len=n+(m-1);\n\
    \    if(std::min(n,m)<8192)return {};\n    const u64 max_work=std::min<u64>(260'000'000,512*u64(len));\n\
    \    const auto pa=make_plan(a,m,max_work);\n    if(!pa){\n        if(const auto\
    \ secondary=make_plan<true>(b,n,max_work))\n            return solve_one_side<true>(b,a,*secondary,max_work,stats);\n\
    \        return {};\n    }\n    const auto pb=make_plan(b,n,max_work-pa->work);\n\
    \    if(!pb)return solve_one_side<false>(a,b,*pa,max_work,stats);\n    if(stats){\n\
    \        stats->pa=pa->period;stats->pb=pb->period;\n        stats->groups_a=int(pa->runs.size());stats->groups_b=int(pb->runs.size());\n\
    \        stats->window_work=pa->work+pb->work;\n        stats->holes_a=int(pa->holes.size());stats->holes_b=int(pb->holes.size());\n\
    \    }\n    return solve_with_plans(a,b,*pa,*pb,std::min<u64>(16'000'000,14*u64(len)),stats);\n\
    }\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::periodic_low_runs\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneMarginal.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html\n\
    \n#line 11 \"fast/convolution/detail/BoundedMonotoneMarginal.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::marginal_band {\n\nusing I=__int128_t;\n\
    using U=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\n\nstruct Work\
    \ {\n    U rows=0,columns=0,cells=0;\n    bool reversed=false;\n    int stride=1;\n\
    };\n\n// Input is a nondecreasing signed sequence. The true difference is in\n\
    // [0,2^64-1], including the pair {INT64_MIN,INT64_MAX}.\ninline U delta(Span\
    \ a,int i,int stride){\n    return U(a[i+stride])-U(a[i]);\n}\n\nstruct Extremes\
    \ { U low,high; };\ninline Extremes sampled(Span a,int stride){\n    constexpr\
    \ int size=24;\n    const int d=int(a.size())-stride, count=std::min(d,size);\n\
    \    std::array<U,size> values{};\n    for(int k=0;k<count;++k){\n        const\
    \ U center=U(2*k+1)*unsigned(d)/unsigned(2*count);\n        // A small stagger\
    \ prevents short alternating phases from always\n        // projecting to the\
    \ same sampled residue. Dispatch hint only.\n        const int i=int(std::min(U(d-1),center+unsigned(stride==1?0:k%5)));\n\
    \        values[k]=delta(a,i,stride);\n    }\n    std::sort(values.begin(),values.begin()+count);\n\
    \    const int inset=count>=12?1:0;\n    return {values[inset],values[count-1-inset]};\n\
    }\n\n// Given a candidate threshold, all possible decreases when i increases\n\
    // on a diagonal must land on a marked row or column. Sampled thresholds\n// have\
    \ no role in this certificate; every step is verified here.\ninline std::vector<I>\
    \ oriented_hop(Span a,Span b,U split,int stride,U cap,Work* work=nullptr){\n \
    \   if(stride<1||a.size()<unsigned(stride)||b.size()<unsigned(stride))return {};\n\
    \    const int n=int(a.size()),m=int(b.size()),length=n+(m-1);\n    std::vector<int>\
    \ rows,columns;\n    U visited=U(stride-1)*(U(n)+m);\n    if(visited>cap)return\
    \ {};\n    // The first admissible point of each stride residue is in the first\n\
    \    // stride rows or last stride columns. The endpoint loop supplies row\n \
    \   // zero and the last column; ordinary relaxations supply the rest.\n    for(int\
    \ i=1;i<stride;++i)rows.push_back(i);\n    for(int j=m-stride;j<m-1;++j)columns.push_back(j);\n\
    \    for(int i=0;i<n-stride;++i)if(delta(a,i,stride)<split){\n        if(U(m)>cap-visited)return\
    \ {};\n        visited+=m;rows.push_back(i+stride);\n    }\n    for(int j=0;j<m-stride;++j)if(delta(b,j,stride)>split){\n\
    \        if(U(n)>cap-visited)return {};\n        visited+=n;columns.push_back(j);\n\
    \    }\n    if(work){\n        work->rows=rows.size()-unsigned(stride-1);\n  \
    \      work->columns=columns.size()-unsigned(stride-1);\n        work->cells=visited;work->stride=stride;\n\
    \    }\n    std::vector<I> result(length);\n    if(rows.empty()&&columns.empty()){\n\
    \        std::transform(b.begin(),b.end(),result.begin(),[&](auto y){return I(a.front())+y;});\n\
    \        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto x){return\
    \ I(x)+b.back();});\n        return result;\n    }\n    const I wa=I(a.back())-a.front(),wb=I(b.back())-b.front();\n\
    \    if(wa+wb<=std::numeric_limits<std::uint32_t>::max()){\n        using Z=std::uint32_t;\n\
    \        std::vector<Z> x(n),y(m),z(length);\n        for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a.front());\n\
    \        for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b.front());\n        std::copy(y.begin(),y.end(),z.begin());\n\
    \        for(int i=1;i<n;++i)z[(m-1)+i]=x[i]+y.back();\n        for(int i:rows){\n\
    \            Z* const dst=z.data()+i;\n            const Z v=x[i];\n         \
    \   for(int j=0;j<m;++j)dst[j]=std::min(dst[j],Z(v+y[j]));\n        }\n      \
    \  for(int j:columns){\n            Z* const dst=z.data()+j;\n            const\
    \ Z v=y[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],Z(x[i]+v));\n\
    \        }\n        const I base=I(a.front())+b.front();\n        for(int k=0;k<length;++k)result[k]=base+z[k];\n\
    \    } else {\n        std::transform(b.begin(),b.end(),result.begin(),[&](auto\
    \ y){return I(a.front())+y;});\n        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto\
    \ x){return I(x)+b.back();});\n        for(int i:rows){\n            I* const\
    \ dst=result.data()+i;\n            const I v=a[i];\n            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],v+b[j]);\n\
    \        }\n        for(int j:columns){\n            I* const dst=result.data()+j;\n\
    \            const I v=b[j];\n            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],I(a[i])+v);\n\
    \        }\n    }\n    return result;\n}\n\ninline std::vector<I> oriented(Span\
    \ a,Span b,U split,U cap,Work* work=nullptr){\n    return oriented_hop(a,b,split,1,cap,work);\n\
    }\n\ninline std::vector<I> product(Span a,Span b,Work* work=nullptr,U max_work=24'000'000,int\
    \ max_stride=4){\n    if(a.size()<512||b.size()<512)return {};\n    // Skip the\
    \ sampler on nearly equal mean slopes. This is only a\n    // dispatch hint; oriented_hop\
    \ still checks every marginal it uses.\n    const I pa=(I(a.back())-a.front())*I(b.size()-1);\n\
    \    const I pb=(I(b.back())-b.front())*I(a.size()-1);\n    const I gap=pa>=pb?pa-pb:pb-pa;\n\
    \    if(64*gap<std::max(pa,pb))return {};\n    if(work)*work={};\n    const U\
    \ cap=std::min(max_work,32*U(a.size()+b.size()));\n    for(int stride:{1,2,4}){\n\
    \        if(stride>max_stride)break;\n        const auto x=sampled(a,stride),y=sampled(b,stride);\n\
    \        if(x.low>=y.high){\n            const U t=y.high+(x.low-y.high)/2;\n\
    \            if(auto ans=oriented_hop(a,b,t,stride,cap,work);!ans.empty())return\
    \ ans;\n        }\n        if(y.low>=x.high){\n            const U t=x.high+(y.low-x.high)/2;\n\
    \            if(auto ans=oriented_hop(b,a,t,stride,cap,work);!ans.empty()){\n\
    \                if(work)work->reversed=true;\n                return ans;\n \
    \           }\n        }\n    }\n    return {};\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::marginal_band\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneOneWidth.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html\n\
    \n#line 10 \"fast/convolution/detail/BoundedMonotoneOneWidth.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::one_width {\n\nusing U64=std::uint64_t;\n\
    \nstruct Work {\n    U64 direct=0, packed=0;\n    U64 direct_stripes=0,packed_stripes=0,visited_stripes=0;\n\
    };\nenum class Strategy { adaptive, direct, packed };\n\n// Integer residual convolution;\
    \ input maxima sums must fit T. A later\n// integration stage chooses the common\
    \ affine profile; this internal helper\n// requires the bounded-width operand\
    \ to have finite entries everywhere.\ntemplate<class T>\nstd::vector<T> product(const\
    \ std::vector<T>& x,const std::vector<T>& y,\n                       Work* stat=nullptr,Strategy\
    \ strategy=Strategy::adaptive,\n                       U64 max_width=96,U64 cap_direct=96'000'000,U64\
    \ cap_packed=128'000'000){\n    if(x.empty()||y.empty())return {};\n    auto [xl,xh]=std::minmax_element(x.begin(),x.end());\n\
    \    auto [yl,yh]=std::minmax_element(y.begin(),y.end());\n    T wx=*xh-*xl,wy=*yh-*yl;\n\
    \    if(wy<wx||(wy==wx&&y.size()<x.size()))\n        return product(y,x,stat,strategy,max_width,cap_direct,cap_packed);\n\
    \    if(wx>max_width||wx>8192)return {};\n    const int n=int(x.size()),m=int(y.size()),len=n+(m-1);\n\
    \    if(wx==0){\n        std::vector<T> out(len);\n        std::vector<int> queue(m);\n\
    \        int head=0,tail=0;\n        for(int k=0;k<len;++k){\n            if(k<m){\n\
    \                while(head<tail&&y[queue[tail-1]]>=y[k])--tail;\n           \
    \     queue[tail++]=k;\n            }\n            if(queue[head]<=k-n)++head;\n\
    \            assert(head<tail);\n            out[k]=T(x[0]+y[queue[head]]);\n\
    \        }\n        return out;\n    }\n\n    namespace ntt=eez::daily::ntt998;\n\
    \    const T width=wx;\n    std::vector<T> out(len,~T(0));\n    std::vector<int>\
    \ eligible;\n    Work measured;\n    struct Level {\n        int from=0,to=0;\n\
    \        T id{},hi{},lo{};\n    };\n    const auto process=[&](int chunk,int blen,int\
    \ d){\n        const int count=d?blen-1:n;\n        if(!count)return true;\n \
    \       const auto a=[&](int i){return x[d?n-1-i:i];};\n        const auto b=[&](int\
    \ j){return y[d?chunk+blen-1-j:chunk+j];};\n        const auto write=[&](int k,T\
    \ z){\n            const int p=d?chunk+n+(blen-2-k):chunk+k;\n            out[p]=std::min(out[p],z);\n\
    \        };\n        Level prev;\n        T origin=b(0),min_pref=origin;\n   \
    \     Level cur{0,0,T(0),origin,origin};\n        const auto stripe=[&](const\
    \ Level& level){\n            ++measured.visited_stripes;\n            const int\
    \ s=(prev.to==level.from&&prev.to&&level.id-prev.id==1)?prev.from:level.from;\n\
    \            const int bend=std::min(blen,level.to);\n            assert(0<=s&&s<bend&&0<level.to-s&&level.to-s<=n);\n\
    \            const T low_allowed=level.lo,hi_allowed=T(level.hi+width);\n    \
    \        eligible.clear();\n            T vlo=~T(0),vhi=0;\n            U64 brute_work=0;\n\
    \            for(int j=s;j<bend;++j){\n                const T v=b(j);\n     \
    \           if(low_allowed<=v&&v<=hi_allowed){\n                    eligible.push_back(j);\n\
    \                    vlo=std::min(vlo,v);vhi=std::max(vhi,v);\n              \
    \      brute_work+=U64(level.to-std::max(level.from,j));\n                }\n\
    \            }\n            assert(!eligible.empty());\n            const int\
    \ first=eligible.front(),last=eligible.back();\n            // No contributing\
    \ pair in this output interval uses an A index\n            // outside [first_a,last_a).\
    \ This also avoids retaining four\n            // whole prefix-min/max arrays\
    \ for the forward/reverse passes.\n            const int first_a=std::max(0,level.from-last),last_a=level.to-first;\n\
    \            assert(first_a<last_a&&last_a<=level.to-s);\n            T alo=a(first_a),ahi=alo;\n\
    \            for(int i=first_a+1;i<last_a;++i){\n                const T z=a(i);\n\
    \                alo=std::min(alo,z);ahi=std::max(ahi,z);\n            }\n   \
    \         const U64 aw=U64(ahi-alo),bw=U64(vhi-vlo),stride=aw+bw+1;\n        \
    \    const U64 la=U64(last_a-first_a-1)*stride+aw+1,lb=U64(last-first)*stride+bw+1;\n\
    \            const U64 pack=la+lb-1;\n            const U64 pad=pack<=ntt::max_size?std::bit_ceil(pack):0;\n\
    \            const U64 pack_work=pad?pad*std::max(1,int(std::bit_width(pad))-1):0;\n\
    \            const bool direct_ok=brute_work<=cap_direct-measured.direct;\n  \
    \          const bool packed_ok=pack_work&&pack_work<=cap_packed-measured.packed;\n\
    \            const bool use_direct=strategy==Strategy::direct ||\n           \
    \     (strategy==Strategy::adaptive&&direct_ok&&(!packed_ok||brute_work<=3*pack_work));\n\
    \            if(use_direct){\n                if(!direct_ok)return false;\n  \
    \              measured.direct+=brute_work;++measured.direct_stripes;\n      \
    \          for(int j:eligible){\n                    const T z=b(j);\n       \
    \             for(int k=std::max(level.from,j);k<level.to;++k)write(k,T(z+a(k-j)));\n\
    \                }\n            }else{\n                if(!packed_ok)return false;\n\
    \                measured.packed+=pack_work;++measured.packed_stripes;\n     \
    \           std::vector<ntt::mint> aa(la),bb(lb);\n                for(int i=first_a;i<last_a;++i)aa[U64(i-first_a)*stride+U64(a(i)-alo)]=1;\n\
    \                for(int j:eligible)bb[U64(j-first)*stride+U64(b(j)-vlo)]=1;\n\
    \                const auto v=ntt::convolution(aa,bb);\n                for(int\
    \ k=level.from;k<level.to;++k){\n                    const U64 p=U64(k-first-first_a)*stride;\n\
    \                    if(p>=v.size())return false;\n                    U64 off=0,lim=std::min<U64>(stride,v.size()-p);\n\
    \                    while(off<lim&&!v[p+off].val())++off;\n                 \
    \   if(off==lim)return false; // Refuse an inconsistent stripe rather than using\
    \ a candidate.\n                    write(k,T(alo+vlo+T(off)));\n            \
    \    }\n            }\n            return true;\n        };\n        for(int k=1;k<count;++k){\n\
    \            if(k<blen)min_pref=std::min(min_pref,b(k));\n            const T\
    \ id=(origin-min_pref)/width;\n            if(id!=cur.id){\n                cur.to=k;\n\
    \                if(!stripe(cur))return false;\n                prev=cur;cur={k,0,id,min_pref,min_pref};\n\
    \            }else cur.lo=min_pref;\n        }\n        cur.to=count;\n      \
    \  return stripe(cur);\n    };\n    for(int start=0;start<m;){\n        const\
    \ int blen=std::min(n,m-start);\n        if(!process(start,blen,0)||!process(start,blen,1)){\n\
    \            if(stat)*stat=measured;\n            return {};\n        }\n    \
    \    start+=blen;\n    }\n    if(stat)*stat=measured;\n    return out;\n}\n\n\
    } // namespace eez::fast::bounded_monotone_min_plus_detail::one_width\n#line 2\
    \ \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html\n\
    #line 4 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\n#if defined(__SSE2__)\n\
    #line 10 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\n#include\
    \ <immintrin.h>\n#line 13 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\
    \n\nnamespace eez::fast::bounded_monotone_min_plus_detail::packed_search {\n\n\
    using Z = std::uint16_t;\ninline constexpr Z inf = std::numeric_limits<std::int16_t>::max();\n\
    \n#if defined(__AVX512BW__)\ninline constexpr int lane_count=32;\nusing Vec=__m512i;\n\
    using Mask=__mmask32;\ninline Vec fill(Z x){return _mm512_set1_epi16(short(x));}\n\
    inline Vec load(const Z* x){return _mm512_loadu_si512(x);}\ninline void store(Z*\
    \ x,Vec v){_mm512_storeu_si512(x,v);}\ninline Vec add(Vec x,Vec y){return _mm512_add_epi16(x,y);}\n\
    inline Vec minimum(Vec x,Vec y){return _mm512_min_epi16(x,y);}\ninline Mask less(Vec\
    \ x,Vec y){return _mm512_cmplt_epi16_mask(x,y);}\ninline bool any(Mask c){return\
    \ c!=0;}\ninline Mask allowed(Vec x){return _mm512_cmpneq_epi16_mask(x,fill(0));}\n\
    inline Mask both(Mask x,Mask y){return x&y;}\ninline Vec blend(Vec x,Vec y,Mask\
    \ m){return _mm512_mask_blend_epi16(m,x,y);}\ninline Z mid(Vec x){return Z(_mm_cvtsi128_si32(_mm512_extracti32x4_epi32(x,2)));}\n\
    #elif defined(__AVX2__)\ninline constexpr int lane_count=16;\nusing Vec=__m256i;\n\
    inline Vec fill(Z x) {return _mm256_set1_epi16(short(x));}\ninline Vec load(const\
    \ Z* x){return _mm256_loadu_si256(reinterpret_cast<const Vec*>(x));}\ninline void\
    \ store(Z* x,Vec v){_mm256_storeu_si256(reinterpret_cast<Vec*>(x),v);}\ninline\
    \ Vec add(Vec x,Vec y){return _mm256_add_epi16(x,y);}\ninline Vec minimum(Vec\
    \ x,Vec y){return _mm256_min_epi16(x,y);}\ninline Vec less(Vec x, Vec y) {\n \
    \   return _mm256_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm256_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm256_and_si256(x,y);}\n\
    inline Vec blend(Vec x, Vec y, Vec mask){return _mm256_blendv_epi8(x,y,mask);}\n\
    inline Z mid(Vec x){return Z(_mm256_extract_epi16(x,7));}\n#elif defined(__SSE2__)\n\
    inline constexpr int lane_count=8;\nusing Vec=__m128i;\ninline Vec fill(Z x){return\
    \ _mm_set1_epi16(short(x));}\ninline Vec load(const Z* x){return _mm_loadu_si128(reinterpret_cast<const\
    \ Vec*>(x));}\ninline void store(Z* x,Vec v){_mm_storeu_si128(reinterpret_cast<Vec*>(x),v);}\n\
    inline Vec add(Vec x,Vec y){return _mm_add_epi16(x,y);}\ninline Vec less(Vec x,Vec\
    \ y){\n    return _mm_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm_and_si128(x,y);}\n\
    inline Vec blend(Vec x,Vec y,Vec mask){return _mm_or_si128(_mm_and_si128(mask,y),_mm_andnot_si128(mask,x));}\n\
    inline Vec minimum(Vec x,Vec y){return _mm_min_epi16(x,y);}\ninline Z mid(Vec\
    \ x){return Z(_mm_cvtsi128_si32(_mm_srli_si128(x,4)));}\n#endif\n\n// The input\
    \ scores are residuals (already nonnegative), and b is reversed.\n// init(k) returns\
    \ {certified, feasible upper score}; an unknown upper bound\n// may be UINT32_MAX.\
    \ A hint within a preceding winner's block need not win.\n// It only chooses a\
    \ real pair to test; all pruning depends on exact bounds.\ntemplate<class Init>\n\
    std::vector<std::uint32_t> product(const std::vector<std::uint32_t>& a,\n    \
    \                               const std::vector<std::uint32_t>& rb, Init init,\n\
    \                                   std::size_t minimum_side=8192, TreeBudget*\
    \ budget=nullptr) {\n    const auto shorter=std::min(a.size(),rb.size()),longer=std::max(a.size(),rb.size());\n\
    \    if(shorter<std::max<std::size_t>(16,minimum_side)||longer>1'000'000||longer>8*shorter)return\
    \ {};\n    constexpr int W=lane_count, B=16, base=4;\n    const int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n\
    \    const auto am=*std::max_element(a.begin(),a.end()),bm=*std::max_element(rb.begin(),rb.end());\n\
    \    if(std::uint64_t(am)+bm>=inf) return {};\n    // Keep the low-band shortcuts\
    \ dominant when they already cover most\n    // outputs; an inexact sampling estimate\
    \ may only decline the fast path.\n    int certified=0;\n    for(int i=0;i<64;++i)\
    \ certified+=init(int(std::int64_t(i)*(len-1)/63)).first;\n    if(certified>=48)\
    \ return {};\n    const std::vector<Z> a0(a.begin(),a.end()), b0(rb.begin(),rb.end());\n\
    \    const int lv=int(std::bit_width(unsigned(std::min(n,m))))-base;\n    std::vector<std::vector<Z>>\
    \ amin(lv),bmin(lv);\n    amin[0].resize(n/B); bmin[0].resize(m-B+1);\n    std::vector<Z>\
    \ prefix(m);\n    for(int i=0;i<n/B;++i)amin[0][i]=*std::min_element(a0.begin()+i*B,a0.begin()+(i+1)*B);\n\
    \    Z u=inf;\n    for(int j=0;j<m;++j) {\n        if(j%B==0)u=inf;\n        prefix[j]=u=std::min(u,b0[j]);\n\
    \    }\n    for(int j=m-1;j>=0;--j) {\n        if(j==m-1||(j+1)%B==0)u=inf;\n\
    \        u=std::min(u,b0[j]);\n        if(j<=m-B)bmin[0][j]=std::min(u,prefix[j+B-1]);\n\
    \    }\n    for(int d=1;d<lv;++d) {\n        const int h=B<<(d-1),D=2*h;\n   \
    \     amin[d].resize(n/D);bmin[d].resize(m-D+1);\n        for(int i=0;i<n/D;++i)amin[d][i]=std::min(amin[d-1][i*2],amin[d-1][i*2+1]);\n\
    \        for(int j=0;j<=m-D;++j)bmin[d][j]=std::min(bmin[d-1][j],bmin[d-1][j+h]);\n\
    \    }\n\n    std::vector<std::uint32_t> out(len);\n    std::array<Z,W> best{},where{},need{};\n\
    \    for(int k=0;k<len;k+=W){\n        const int K=std::min(W,len-k);\n      \
    \  // Lane q is output k+K-1-q. Thus b0[rr+i+q] is contiguous by lane.\n     \
    \   const int rr=m-K-k;\n        const int L=std::max(0,-rr),R=std::min(n,k+1);\n\
    \        int unresolved=0;\n        for(int q=0;q<K;++q){\n            const auto\
    \ [known,upper]=init(k+K-1-q);\n            need[q]=known?Z(0):std::numeric_limits<Z>::max();\n\
    \            best[q]=Z(std::min(upper,std::uint32_t(inf)));\n            if(known)\
    \ continue;\n            ++unresolved;\n            const int d=rr+q,l=std::max(0,-d),r=std::min(n,m-d);\n\
    \            const auto direct=[&](int i){\n                const Z v=Z(a0[i]+b0[d+i]);\n\
    \                if(v<best[q]){best[q]=v;where[q]=Z(i/B);}\n            };\n \
    \           const int hint=std::clamp(int(where[q])*B+B/2,l,r-1);\n          \
    \  direct(hint);direct(std::min(r-1,hint+W));direct(l);direct(r-1);\n        \
    \    // Only these O(W) pairs lie outside the common feasible interval.\n    \
    \        for(int i=l;i<std::min(L,r);++i)direct(i);\n            for(int i=std::max(R,L);i<r;++i)direct(i);\n\
    \            if(K!=W)\n                for(int i=std::max(L,l);i<std::min(R,r);++i)direct(i);\n\
    \        }\n        if(K==W && unresolved && L<R){\n            unsigned expanded=0;\n\
    \            Vec vv=load(best.data()),pp=load(where.data());\n            const\
    \ auto live=allowed(load(need.data()));\n            const auto lower=[&](int\
    \ d,int i){\n                return add(fill(amin[d][i>>(base+d)]),load(bmin[d].data()+(rr+i)));\n\
    \            };\n            const auto search=[&](auto&& self,int d,int i,Vec\
    \ lb)->void{\n                if(!any(both(less(lb,vv),live)))return;\n      \
    \          ++expanded;\n                if(!d){\n                    Vec now=vv;\n\
    \                    for(int j=i;j<i+B;++j)\n                        now=minimum(now,add(fill(a0[j]),load(b0.data()+(rr+j))));\n\
    \                    pp=blend(pp,fill(Z(i/B)),less(now,vv));\n               \
    \     vv=now;\n                }else{\n                    const int h=i+(B<<(d-1));\n\
    \                    const Vec x=lower(d-1,i),y=lower(d-1,h);\n              \
    \      if(mid(x)<=mid(y)){self(self,d-1,i,x);self(self,d-1,h,y);}\n          \
    \          else {self(self,d-1,h,y);self(self,d-1,i,x);}\n                }\n\
    \            };\n            const auto thin=[&](int i){\n                const\
    \ auto t=add(fill(a0[i]),load(b0.data()+(rr+i)));\n                const auto\
    \ c=less(t,vv);\n                vv=blend(vv,t,c);pp=blend(pp,fill(Z(i/B)),c);\n\
    \            };\n            int i=L;\n            for(;i<R&&(i%B);++i)thin(i);\n\
    \            while(R-i>=B){\n                const int lg=int(std::bit_width(unsigned(R-i)))-1;\n\
    \                const int align=i?int(std::countr_zero(unsigned(i))):lg;\n  \
    \              const int d=std::min(align,lg)-base;\n                search(search,d,i,lower(d,i));\n\
    \                i+=B<<d;\n            }\n            for(;i<R;++i)thin(i);\n\
    \            store(best.data(),vv);store(where.data(),pp);\n            if(budget)budget->charge(expanded);\n\
    \        }\n        for(int q=0;q<K;++q)out[k+K-1-q]=best[q];\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::packed_search\n\
    #endif // defined(__SSE2__)\n#line 2 \"fast/convolution/detail/BoundedMonotoneParity.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneParity.hpp.html\n\
    \n#line 13 \"fast/convolution/detail/BoundedMonotoneParity.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::parity_band {\nusing I=__int128_t;\n\
    using U=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\nstruct Shape\
    \ { U lower_high=std::numeric_limits<U>::max(),upper_low=0; };\ninline Shape phase(Span\
    \ x) {\n    Shape out;\n    for(std::size_t i=1;i<x.size();++i){\n        const\
    \ U delta=U(x[i])-U(x[i-1]);\n        if(i&1)out.lower_high=std::min(out.lower_high,delta);\n\
    \        else out.upper_low=std::max(out.upper_low,delta);\n    }\n    return\
    \ out;\n}\n\ninline Shape phase_sample(Span a){\n    const int hi=int(a.size()/2),lo=int((a.size()-1)/2);\n\
    \    Shape w;\n    constexpr int probes=12;\n    for(int i=0;i<probes;++i){\n\
    \        const int x=2*int(std::int64_t(i)*(hi-1)/(probes-1))+1;\n        w.lower_high=std::min(w.lower_high,U(a[x])-U(a[x-1]));\n\
    \        if(lo){\n            const int y=2*int(std::int64_t(i)*(lo-1)/(probes-1))+2;\n\
    \            w.upper_low=std::max(w.upper_low,U(a[y])-U(a[y-1]));\n        }\n\
    \    }\n    return w;\n}\n\ninline std::vector<I> product(Span a,Span b,int floor=8192,TreeBudget*\
    \ budget=nullptr){\n    if(std::min(a.size(),b.size())<std::size_t(std::max(floor,2)))return\
    \ {};\n    const auto ap=phase_sample(a),bp=phase_sample(b);\n    if(ap.lower_high<bp.upper_low\
    \ || bp.lower_high<ap.upper_low)return {};\n    // An odd/odd pair can move the\
    \ coordinate with a successor\n    // forward to its next even index and the other\
    \ one backward.\n    // Only the double odd terminal pair has neither move available.\n\
    \    const auto sa=phase(a),sb=phase(b);\n    if(sa.lower_high<sb.upper_low ||\
    \ sb.lower_high<sa.upper_low)return {};\n    const int n=int((a.size()+1)/2),m=int((b.size()+1)/2);\n\
    \    if(std::min(n,m)<16)return {};\n    const int original=int(a.size()+b.size()-1),odd_n=original/2;\n\
    \    const I den=n+(m-2);\n    const I p=(I(a[2*(n-1)])-a[0]+I(b[2*(m-1)])-b[0]+den/2)/den;\n\
    \    const auto bounds=[&](Span x,int len){\n        I lo=x[0],hi=lo;\n      \
    \  for(int i=1;i<len;++i) {\n            const I value=I(x[2*i])-p*i;\n      \
    \      lo=std::min(lo,value);hi=std::max(hi,value);\n        }\n        return\
    \ std::pair{lo,hi};\n    };\n    const auto [alo,ahi]=bounds(a,n);\n    const\
    \ auto [blo,bhi]=bounds(b,m);\n    const U low=std::min(sa.lower_high,sb.lower_high);\n\
    \    U high=low;\n    for(std::size_t i=1;i<a.size();i+=2)high=std::max(high,U(a[i])-U(a[i-1]));\n\
    \    for(std::size_t j=1;j<b.size();j+=2)high=std::max(high,U(b[j])-U(b[j-1]));\n\
    \    using T=std::uint32_t;\n    constexpr T missing=std::numeric_limits<T>::max();\n\
    \    if(ahi-alo+bhi-blo+I(high-low)>=missing)return {};\n    std::vector<T> a0(n),b0(m),ea(n,missing),eb(m,missing);\n\
    \    for(int i=0;i<n;++i){\n        a0[i]=T(I(a[2*i])-p*i-alo);\n        if(2*std::size_t(i)+1<a.size())ea[i]=T(U(a[2*i+1])-U(a[2*i])-low);\n\
    \    }\n    for(int j=0;j<m;++j){\n        b0[m-1-j]=T(I(b[2*j])-p*j-blo);\n \
    \       if(2*std::size_t(j)+1<b.size())eb[m-1-j]=T(U(b[2*j+1])-U(b[2*j])-low);\n\
    \    }\n    constexpr int lg=4,W=1<<lg;\n    const int levels=int(std::bit_width(unsigned(std::min(n,m))))-lg;\n\
    \    std::vector<std::vector<T>> am(levels),bm(levels);\n    am[0].resize(n/W);bm[0].resize(m-W+1);\n\
    \    for(int i=0;i<n/W;++i)am[0][i]=*std::min_element(a0.begin()+i*W,a0.begin()+(i+1)*W);\n\
    \    std::vector<T> tmp(m);\n    T v=missing;\n    for(int j=0;j<m;++j){\n   \
    \     if(j%W==0)v=missing;\n        tmp[j]=v=std::min(v,b0[j]);\n    }\n    for(int\
    \ j=m-1;j>=0;--j){\n        if(j==m-1 || j%W==W-1)v=missing;\n        v=std::min(v,b0[j]);\n\
    \        if(j<=m-W)bm[0][j]=std::min(v,tmp[j+W-1]);\n    }\n    for(int t=1;t<levels;++t){\n\
    \        const int width=W<<t,half=width/2;\n        am[t].resize(n/width);bm[t].resize(m-width+1);\n\
    \        for(int i=0;i<n/width;++i)am[t][i]=std::min(am[t-1][2*i],am[t-1][2*i+1]);\n\
    \        for(int j=0;j<=m-width;++j)bm[t][j]=std::min(bm[t-1][j],bm[t-1][j+half]);\n\
    \    }\n    std::vector<I> out(original);\n    if(a.size()%2==0 && b.size()%2==0)out.back()=I(a.back())+b.back();\n\
    \    int prev_even=0,prev_odd=0;\n    for(int k=0;k<n+(m-1);++k){\n        const\
    \ int offset=m-1-k,l=std::max(0,-offset),r=std::min(n,k+1);\n        const bool\
    \ odd=k<odd_n;\n        const I base=alo+blo+p*k;\n        T ev=missing,od=missing;\n\
    \        int ei=std::clamp(prev_even,l,r-1),oi=std::clamp(prev_odd,l,r-1);\n \
    \       const auto even_term=[&](int i){return T(a0[i]+b0[i+offset]);};\n    \
    \    // On any real odd diagonal, at least one odd variant exists\n        //\
    \ for every pair; the only double-missing pair is the final\n        // even diagonal\
    \ in the both-odd case, which is not visited here.\n        const auto odd_term=[&](int\
    \ i){return T(even_term(i)+std::min(ea[i],eb[i+offset]));};\n        const auto\
    \ visit=[&](int i) {\n            const T x=even_term(i);\n            if(x<ev){ev=x;ei=i;}\n\
    \            if(odd){\n                const T y=T(x+std::min(ea[i],eb[i+offset]));\n\
    \                if(y<od){od=y;oi=i;}\n            }\n        };\n        visit(ei);visit(oi);visit(l);visit(r-1);\n\
    \        if(ei+1<r)visit(ei+1);\n        unsigned expanded=0;\n        const auto\
    \ lower=[&](int t,int i){return T(am[t][i>>(lg+t)]+bm[t][i+offset]);};\n     \
    \   const auto search=[&](auto&& self,int t,int i,T bound)->void {\n         \
    \   if(bound>=ev && (!odd || bound>=od))return;\n            ++expanded;\n   \
    \         if(t==0) {\n                T ne=ev,no=od;\n                if(!odd\
    \ || bound>=od) {\n                    for(int x=i;x<i+W;++x)ne=std::min(ne,even_term(x));\n\
    \                }else if(bound>=ev){\n                    for(int x=i;x<i+W;++x)no=std::min(no,odd_term(x));\n\
    \                }else{\n                    for(int x=i;x<i+W;++x){\n       \
    \                 const T v=even_term(x);\n                        ne=std::min(ne,v);\n\
    \                        no=std::min(no,T(v+std::min(ea[x],eb[x+offset])));\n\
    \                    }\n                }\n                if(ne<ev){\n      \
    \              ev=ne;int j=i;while(even_term(j)!=ne)++j;ei=j;\n              \
    \  }\n                if(no<od){\n                    od=no;int j=i;while(odd_term(j)!=no)++j;oi=j;\n\
    \                }\n                return;\n            }\n            const\
    \ int j=i+(W<<(t-1));\n            const T a_bound=lower(t-1,i),b_bound=lower(t-1,j);\n\
    \            if(a_bound<=b_bound){self(self,t-1,i,a_bound);self(self,t-1,j,b_bound);}\n\
    \            else{self(self,t-1,j,b_bound);self(self,t-1,i,a_bound);}\n      \
    \  };\n        int i=l;\n        for(;i<r && i%W!=0;++i)visit(i);\n        while(r-i>=W){\n\
    \            const int lg_width=int(std::bit_width(unsigned(r-i)))-1;\n      \
    \      const int align=i?int(std::countr_zero(unsigned(i))):lg_width;\n      \
    \      const int t=std::min(align,lg_width)-lg;\n            search(search,t,i,lower(t,i));\n\
    \            i+=W<<t;\n        }\n        for(;i<r;++i)visit(i);\n        prev_even=ei;prev_odd=oi;\n\
    \        if(budget)budget->charge(expanded);\n        out[2*k]=base+ev;\n    \
    \    if(odd)out[2*k+1]=base+I(low)+od;\n    }\n    return out;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::parity_band\n#line 2 \"fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html\n\
    \n#line 9 \"fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::sparse_curvature {\nusing I=__int128_t;\n\
    using U64=std::uint64_t;\nusing Span=std::span<const std::int64_t>;\n\nstruct\
    \ Work { U64 rows=0,cols=0,cells=0; bool capped=false; };\n\ninline I second(Span\
    \ a,int i){return I(a[i-1])+a[i+1]-2*I(a[i]);}\n\ninline I sampled_upper(Span\
    \ a){\n    constexpr int samples=24;\n    const int range=int(a.size())-2;\n \
    \   constexpr I none=-(I(1)<<100);\n    I high=none,next=none;\n    for(int i=0;i<samples;++i){\n\
    \        const I v=second(a,1+int(U64(2*i+1)*unsigned(range)/(2*samples)));\n\
    \        if(v>=high){next=high;high=v;}\n        else if(v>next)next=v;\n    }\n\
    \    return next;\n}\n\ntemplate<class Out,class Data>\nstd::vector<Out> relax(std::span<const\
    \ Data> a,std::span<const Data> b,\n                       const std::vector<int>&\
    \ rows,const std::vector<int>& cols){\n    const int n=int(a.size()),m=int(b.size());\n\
    \    std::vector<Out> z(n+(m-1));\n    for(int j=0;j<m;++j)z[j]=Out(a[0])+Out(b[j]);\n\
    \    for(int i=1;i<n;++i)z[m-1+i]=Out(a[i])+Out(b[m-1]);\n    for(int i=0;i<n;++i)z[i]=std::min(z[i],Out(a[i])+Out(b[0]));\n\
    \    for(int j=1;j<m;++j)z[n-1+j]=std::min(z[n-1+j],Out(a[n-1])+Out(b[j]));\n\
    \    for(int i:rows){\n        Out* const q=z.data()+i;\n        const Out x=a[i];\n\
    \        for(int j=0;j<m;++j)q[j]=std::min(q[j],Out(x+Out(b[j])));\n    }\n  \
    \  for(int j:cols){\n        Out* const q=z.data()+j;\n        const Out y=b[j];\n\
    \        for(int i=0;i<n;++i)q[i]=std::min(q[i],Out(Out(a[i])+y));\n    }\n  \
    \  return z;\n}\n\n// An interior leftmost minimum on a diagonal has strictly\
    \ positive\n// second difference: its predecessor is larger, its successor no\n\
    // smaller. If both marked tests fail, the sum of second differences\n// is nonpositive.\
    \ Endpoints and all marked rows/columns therefore\n// contain a true minimizer;\
    \ the choice of tau cannot affect validity.\ninline std::vector<I> with_threshold(Span\
    \ a,Span b,I tau,U64 cap,Work* work=nullptr){\n    if(a.empty()||b.empty())return\
    \ {};\n    const int n=int(a.size()),m=int(b.size());\n    std::vector<int> rows,cols;\n\
    \    U64 cells=0;\n    const auto refuse=[&](){\n        if(work)*work={rows.size(),cols.size(),cells,true};\n\
    \        return std::vector<I>{};\n    };\n    for(int i=1;i+1<n;++i)if(second(a,i)>tau){\n\
    \        if(U64(m)>cap-cells)return refuse();\n        cells+=m;rows.push_back(i);\n\
    \    }\n    for(int j=1;j+1<m;++j)if(-second(b,j)<tau){\n        if(U64(n)>cap-cells)return\
    \ refuse();\n        cells+=n;cols.push_back(j);\n    }\n    if(work)*work={rows.size(),cols.size(),cells,false};\n\
    \    if(cells==0)return relax<I>(a,b,rows,cols);\n    // The actual inputs are\
    \ nondecreasing; a full-width score is\n    // reduced to uint32 only after checking\
    \ the combined value range.\n    const I wa=I(a.back())-a[0],wb=I(b.back())-b[0],total=wa+wb;\n\
    \    if(total>std::numeric_limits<std::uint32_t>::max())return relax<I>(a,b,rows,cols);\n\
    \    using Z=std::uint32_t;\n    std::vector<Z> x(n),y(m);\n    for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a[0]);\n\
    \    for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b[0]);\n    const auto z=relax<Z,Z>(x,y,rows,cols);\n\
    \    const I base=I(a[0])+b[0];\n    std::vector<I> out(z.size());\n    for(std::size_t\
    \ k=0;k<z.size();++k)out[k]=base+z[k];\n    return out;\n}\n\ninline std::vector<I>\
    \ product(Span a,Span b,Work* work=nullptr,U64 max_work=24'000'000){\n    if(work)*work={};\n\
    \    if(a.size()<512||b.size()<512)return {};\n    const I x=sampled_upper(a),y=sampled_upper(b);\n\
    \    if(x+y>0)return {};\n    const I tau=x+(-y-x)/2;\n    return with_threshold(a,b,tau,std::min(max_work,32*U64(a.size()+b.size())),work);\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneValueDual.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html\n\
    \n#line 8 \"fast/convolution/detail/BoundedMonotoneValueDual.hpp\"\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::value_dual_detail {\nusing I =\
    \ __int128_t;\nusing Span = std::span<const std::int64_t>;\n\n// The differences\
    \ of the reversed, complemented cumulative counts are the\n// value frequencies\
    \ in descending order; a gap contributes a run of zeros.\ninline int inverse_drops(Span\
    \ a) {\n    int prev=-1,drops=0;\n    const auto add=[&](int x) {\n        drops+=prev>=0\
    \ && prev<x;\n        prev=x;\n    };\n    for(int i=0,n=int(a.size());i<n;){\n\
    \        int j=i+1;\n        while(j<n && a[j]==a[i])++j;\n        if(i) {\n \
    \           if(I(a[i])-a[i-1]>1)add(0);\n            add(j-i);\n            if(drops>4)return\
    \ 5;\n        }\n        i=j;\n    }\n    return drops;\n}\n\ninline std::vector<std::int64_t>\
    \ inverse_curve(Span a,int scale) {\n    std::vector<std::int64_t> g(scale+1);\n\
    \    int j=int(a.size())-1;\n    for(int v=scale;v>=0;--v) {\n        const auto\
    \ t=std::int64_t(I(a.front())+v);\n        while(a[j]>t)--j;\n        g[scale-v]=int(a.size())-1-j;\n\
    \    }\n    return g;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail\n\
    #line 29 \"fast/convolution/BoundedMonotoneMinPlus.hpp\"\n\nnamespace eez::fast\
    \ {\nnamespace bounded_monotone_min_plus_detail {\n\nusing I = __int128_t;\nusing\
    \ U = __uint128_t;\nusing Span = std::span<const std::int64_t>;\nusing Values\
    \ = std::vector<I>;\n\nstruct Shape {\n    bool convex = true;\n    bool concave\
    \ = true;\n    int runs = 1;\n    int drops = 0;\n};\n\ninline Shape shape(Span\
    \ a) {\n    Shape out;\n    I prev = 0;\n    for (std::size_t i = 1; i < a.size();\
    \ ++i) {\n        const I d = I(a[i]) - a[i - 1];\n        if (d < 0) throw std::invalid_argument(\"\
    min-plus operands must be nondecreasing\");\n        out.runs += d != 0;\n   \
    \     if (i != 1) {\n            out.convex &= prev <= d;\n            out.drops\
    \ += prev > d;\n            out.concave &= prev >= d;\n        }\n        prev\
    \ = d;\n    }\n    return out;\n}\n\ninline Values convex_both(Span a, Span b)\
    \ {\n    Values c(a.size() + b.size() - 1);\n    std::size_t i = 1, j = 1;\n \
    \   c[0] = I(a[0]) + b[0];\n    for (std::size_t k = 1; k < c.size(); ++k) {\n\
    \        if (j == b.size() || (i != a.size() && I(a[i]) - a[i - 1] <= I(b[j])\
    \ - b[j - 1])) {\n            c[k] = c[k - 1] + (I(a[i]) - a[i - 1]);\n      \
    \      ++i;\n        } else {\n            c[k] = c[k - 1] + (I(b[j]) - b[j -\
    \ 1]);\n            ++j;\n        }\n    }\n    return c;\n}\n\ninline Values\
    \ concave_both(Span a, Span b) {\n    Values c(a.size() + b.size() - 1);\n   \
    \ const int n = int(a.size()), m = int(b.size());\n    for (int k = 0; k < int(c.size());\
    \ ++k) {\n        const int l = std::max(0, k - m + 1), h = std::min(n - 1, k);\n\
    \        c[k] = std::min(I(a[l]) + b[k - l], I(a[h]) + b[k - h]);\n    }\n   \
    \ return c;\n}\n\n// A valid band splits into maximal dyadic row rectangles. Reversing\
    \ columns\n// makes every wholly valid rectangle Monge for a concave kernel.\n\
    inline Values concave_arbitrary(Span kernel, Span other) {\n    const std::size_t\
    \ L = kernel.size() + (other.size() - 1);\n    Values out(L, I(1) << 100);\n \
    \   const auto rows = [&](auto&& self, std::size_t l, std::size_t r,\n       \
    \                   std::size_t bl, std::size_t br) -> void {\n        const std::size_t\
    \ lo = r > kernel.size() ? r - kernel.size() : 0;\n        const std::size_t hi\
    \ = std::min(other.size(), l + 1);\n        const std::size_t a = std::max(lo,\
    \ bl), b = std::min(hi, br);\n        if (a < b) {\n            const auto cost\
    \ = [&](std::size_t i, std::size_t col) {\n                const std::size_t j\
    \ = b - 1 - col;\n                return I(other[j]) + kernel[l + i - j];\n  \
    \          };\n            if (r - l <= 12 || b - a <= 4) {\n                for\
    \ (std::size_t i = 0; i < r - l; ++i)\n                    for (std::size_t j\
    \ = 0; j < b - a; ++j)\n                        out[l + i] = std::min(out[l +\
    \ i], cost(i, j));\n            } else {\n                const auto best = eez::daily::smawk(r\
    \ - l, b - a,\n                    [&](std::size_t i, std::size_t x, std::size_t\
    \ y) {\n                        return cost(i, x) < cost(i, y);\n            \
    \        });\n                for (std::size_t i = 0; i < r - l; ++i)\n      \
    \              out[l + i] = std::min(out[l + i], cost(i, best[i]));\n        \
    \    }\n        }\n        if (r - l > 1) {\n            const std::size_t mid\
    \ = l + (r - l) / 2;\n            self(self, l, mid, 0, lo);\n            self(self,\
    \ mid, r, hi, other.size());\n        }\n    };\n    rows(rows, 0, L, 0, other.size());\n\
    \    return out;\n}\n\ninline Values convex_pieces(Span a, Span b) {\n    Values\
    \ out(a.size() + (b.size() - 1), I(1) << 100);\n    const auto consume = [&](std::size_t\
    \ l, std::size_t r) {\n        const auto part = eez::daily::minplus_convex_arbitrary(a.subspan(l,\
    \ r - l), b);\n        for (std::size_t j = 0; j < part.size(); ++j) out[l + j]\
    \ = std::min(out[l + j], part[j]);\n    };\n    std::size_t l = 0;\n    for (std::size_t\
    \ i = 2; i < a.size(); ++i)\n        if (i >= l + 2 && I(a[i]) - a[i - 1] < I(a[i\
    \ - 1]) - a[i - 2]) {\n            consume(l, i);\n            l = i;\n      \
    \  }\n    consume(l, a.size());\n    return out;\n}\n\ninline Values value_dual(Span\
    \ a,Span b,int maximum=1'200'000) {\n    if(a.empty()||b.empty())return {};\n\
    \    const I va=I(a.back())-a.front(),vb=I(b.back())-b.front();\n    if(va+vb>std::min<std::int64_t>(maximum,2*std::int64_t(a.size()+b.size())))return\
    \ {};\n    int da=value_dual_detail::inverse_drops(a),db=value_dual_detail::inverse_drops(b);\n\
    \    if(da>4&&db>4)return {};\n    const int sum=int(va+vb),out=int(a.size()+(b.size()-1));\n\
    \    const I shift=I(a.front())+b.front();\n    auto x=value_dual_detail::inverse_curve(a,int(va)),y=value_dual_detail::inverse_curve(b,int(vb));\n\
    \    if(db<da){x.swap(y);std::swap(da,db);}\n    const auto dual=da==0 && db==0?convex_both(x,y):\n\
    \        da==0?eez::daily::minplus_convex_arbitrary(x,y):convex_pieces(x,y);\n\
    \    Values result(out);\n    for(int k=0,t=0;k<out;++k) {\n        // Reachable\
    \ index sums are downward closed, by monotonicity.\n        while(dual[sum-t]>out-1-k)++t;\n\
    \        result[k]=shift+t;\n    }\n    return result;\n}\n\ntemplate<class T>\n\
    std::vector<T> plateau_product(Span a, Span b) {\n    const auto pack = [](Span\
    \ v) {\n        std::vector<std::pair<int, T>> out;\n        for (int i = 0; i\
    \ < int(v.size()); ++i)\n            if (i + 1 == int(v.size()) || v[i] != v[i\
    \ + 1])\n                out.emplace_back(i, T(I(v[i]) - v[0]));\n        return\
    \ out;\n    };\n    auto x = pack(a), y = pack(b);\n    if (x.size() > y.size())\
    \ x.swap(y);\n    std::vector<T> c(a.size() + b.size() - 1, ~T(0));\n    for (const\
    \ auto& [i, u] : x) for (const auto& [j, v] : y)\n        c[i + j] = std::min(c[i\
    \ + j], T(u + v));\n    for (int k = int(c.size()) - 1; k > 0; --k) c[k - 1] =\
    \ std::min(c[k - 1], c[k]);\n    return c;\n}\n\nstruct Line {\n    I p;\n   \
    \ std::int64_t q;\n    I alo, ahi, blo, bhi;\n    I range() const { return (ahi\
    \ - alo) + (bhi - blo); }\n};\n\ninline Line profile(Span a, Span b, I p, std::int64_t\
    \ q) {\n    auto band = [=](Span x) {\n        I lo = I(x.front()) * q, hi = lo,\
    \ shift = 0;\n        for (const auto v : x) {\n            const I r = I(v) *\
    \ q - shift;\n            lo = std::min(lo, r);\n            hi = std::max(hi,\
    \ r);\n            shift += p;\n        }\n        return std::pair{lo, hi};\n\
    \    };\n    const auto [al, ah] = band(a);\n    const auto [bl, bh] = band(b);\n\
    \    return {p, q, al, ah, bl, bh};\n}\n\ntemplate<class T>\nstd::vector<T> residual(Span\
    \ a, I p, std::int64_t q, I lo) {\n    std::vector<T> out(a.size());\n    I shift\
    \ = lo;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        out[i] = T(I(a[i])\
    \ * q - shift);\n        shift += p;\n    }\n    return out;\n}\n\ntemplate<class\
    \ T>\nValues restore(const std::vector<T>& c, const Line& s) {\n    Values out(c.size());\n\
    \    I base = s.alo + s.blo;\n    for (std::size_t k = 0; k < c.size(); ++k) {\n\
    \        out[k] = (base + I(c[k])) / s.q;\n        base += s.p;\n    }\n    return\
    \ out;\n}\n\ninline I gcd(I a, I b) {\n    while (b != 0) {\n        const I r\
    \ = a % b;\n        a = b;\n        b = r;\n    }\n    return a;\n}\n\ninline\
    \ I lattice(Span a, Span b, const Line& s) {\n    I d = gcd(s.ahi - s.alo, s.bhi\
    \ - s.blo);\n    const auto collect = [&](Span x, I lo) {\n        I shift = lo;\n\
    \        for (const std::int64_t v : x) {\n            if (d == 1) break;\n  \
    \          d = gcd(d, I(v) * s.q - shift);\n            shift += s.p;\n      \
    \  }\n    };\n    if (d) {\n        collect(a, s.alo);\n        collect(b, s.blo);\n\
    \    }\n    return d == 0 ? 1 : d;\n}\n\ninline Values narrow_band(Span a, Span\
    \ b, const Line& s, I step) {\n    namespace ntt = eez::daily::ntt998;\n    const\
    \ std::size_t w = std::size_t(s.range() / step) + 1;\n    auto poly = [&](Span\
    \ x, I lo, I hi) {\n        std::vector<ntt::mint> out((x.size() - 1) * w + std::size_t((hi\
    \ - lo) / step) + 1);\n        I shift = lo;\n        for (std::size_t i = 0;\
    \ i < x.size(); ++i) {\n            out[i * w + std::size_t((I(x[i]) * s.q - shift)\
    \ / step)] = 1;\n            shift += s.p;\n        }\n        return out;\n \
    \   };\n    const auto x = poly(a, s.alo, s.ahi), y = poly(b, s.blo, s.bhi);\n\
    \    const auto z = ntt::convolution(x, y);\n    Values answer(a.size() + b.size()\
    \ - 1);\n    I base = s.alo + s.blo;\n    for (std::size_t i = 0; i < answer.size();\
    \ ++i) {\n        std::size_t d = 0;\n        while (!z[i * w + d].val()) ++d;\
    \ // at least one pair; coefficient < modulus\n        answer[i] = (base + I(d)\
    \ * step) / s.q;\n        base += s.p;\n    }\n    return answer;\n}\n\n// Encode\
    \ each pair of residual values by a unique exponent instead of their\n// possibly\
    \ huge sum. This is useful for small alphabets with incommensurate gaps.\ninline\
    \ std::vector<I> few_values(Span a, Span b, const Line& s) {\n    namespace ntt\
    \ = eez::daily::ntt998;\n    const std::size_t len = a.size() + (b.size() - 1),\
    \ cap = ntt::max_size / len;\n    if (cap < 4 || std::min(a.size(), b.size())\
    \ >= ntt::mod) return {};\n    constexpr std::size_t max_values = 5;\n    const\
    \ auto ids = [&](Span x, I lo, std::vector<unsigned char>& id) {\n        std::vector<I>\
    \ vals;\n        I shift = lo;\n        for (std::size_t i = 0; i < x.size();\
    \ ++i) {\n            const I v = I(x[i]) * s.q - shift;\n            shift +=\
    \ s.p;\n            const auto it = std::find(vals.begin(), vals.end(), v);\n\
    \            const std::size_t pos = std::size_t(it - vals.begin());\n       \
    \     if (pos == vals.size()) {\n                if (pos == max_values) return\
    \ std::vector<I>{};\n                vals.push_back(v);\n            }\n     \
    \       id[i] = static_cast<unsigned char>(pos);\n        }\n        return vals;\n\
    \    };\n    std::vector<unsigned char> ai(a.size()), bi(b.size());\n    const\
    \ auto va = ids(a, s.alo, ai);\n    if (va.empty()) return {};\n    const auto\
    \ vb = ids(b, s.blo, bi);\n    if (vb.empty()) return {};\n    const std::size_t\
    \ w = va.size() * vb.size();\n    if (w > cap || w > 16) return {};\n    std::vector<ntt::mint>\
    \ x((a.size() - 1) * w + (va.size() - 1) * vb.size() + 1);\n    std::vector<ntt::mint>\
    \ y((b.size() - 1) * w + vb.size());\n    for (std::size_t i = 0; i < ai.size();\
    \ ++i) x[i * w + ai[i] * vb.size()] = 1;\n    for (std::size_t i = 0; i < bi.size();\
    \ ++i) y[i * w + bi[i]] = 1;\n    std::vector<std::pair<I, std::size_t>> order;\n\
    \    for (std::size_t i = 0; i < va.size(); ++i)\n        for (std::size_t j =\
    \ 0; j < vb.size(); ++j)\n            order.emplace_back(va[i] + vb[j], i * vb.size()\
    \ + j);\n    std::sort(order.begin(), order.end());\n    const auto z = ntt::convolution(x,\
    \ y);\n    Values answer(len);\n    I base = s.alo + s.blo;\n    for (std::size_t\
    \ k = 0; k < len; ++k) {\n        for (const auto& [score, index] : order) if\
    \ (z[k * w + index].val()) {\n            answer[k] = (base + score) / s.q;\n\
    \            break;\n        }\n        base += s.p;\n    }\n    return answer;\n\
    }\n\ntemplate<class T>\nstd::vector<unsigned char> zero_hits(const std::vector<T>&\
    \ a, const std::vector<T>& rb) {\n    namespace ntt = eez::daily::ntt998;\n  \
    \  const std::size_t len = a.size() + (rb.size() - 1);\n    const auto ca = std::count(a.begin(),\
    \ a.end(), T(0));\n    const auto cb = std::count(rb.begin(), rb.end(), T(0));\n\
    \    const std::int64_t pairs = std::int64_t(ca) * cb;\n    if (pairs < std::int64_t(len))\
    \ return {};\n    std::vector<unsigned char> yes(len);\n    if (pairs <= 8 * std::int64_t(len))\
    \ {\n        std::vector<int> bj;\n        for (int j = 0; j < int(rb.size());\
    \ ++j) if (rb[j] == 0)\n            bj.push_back(int(rb.size()) - 1 - j);\n  \
    \      for (int i = 0; i < int(a.size()); ++i) if (a[i] == 0)\n            for\
    \ (const int j : bj) yes[i + j] = 1;\n    } else {\n        if (len > ntt::max_size\
    \ || std::min(a.size(), rb.size()) >= ntt::mod) return {};\n        std::vector<ntt::mint>\
    \ x(a.size()), y(rb.size());\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ x[i] = int(a[i] == 0);\n        for (std::size_t j = 0; j < rb.size(); ++j)\
    \ y[rb.size() - 1 - j] = int(rb[j] == 0);\n        const auto z = ntt::convolution(x,\
    \ y);\n        for (std::size_t k = 0; k < len; ++k) yes[k] = z[k].val() != 0;\n\
    \    }\n    return yes;\n}\n\n// If zeros are abundant, certify all such diagonals\
    \ with a single narrow\n// ordinary convolution. The samples only decide whether\
    \ it is worth trying.\n// Nonzero diagonals are solved directly only under a proven\
    \ work cap.\ninline Values dense_zero_band(Span a, Span b, const Line& s) {\n\
    \    if (std::min(a.size(), b.size()) < 128 || a.size() + b.size() < 16384 ||\n\
    \        s.range() > std::numeric_limits<std::uint32_t>::max()) return {};\n \
    \   const auto x = residual<std::uint32_t>(a, s.p, s.q, s.alo);\n    auto rev\
    \ = residual<std::uint32_t>(b, s.p, s.q, s.blo);\n    std::reverse(rev.begin(),\
    \ rev.end());\n    const int n = int(a.size()), m = int(b.size()), len = n + (m\
    \ - 1);\n    int misses = 0;\n    for (int p = 1; p <= 32; ++p) {\n        const\
    \ int k = int(std::int64_t(p) * (len - 1) / 33);\n        const int l = std::max(0,\
    \ k + 1 - m), r = std::min(n, k + 1);\n        bool ok = false;\n        for (int\
    \ j = 0; j < 49; ++j) {\n            const int i = l + int(std::int64_t(j) * (r\
    \ - l - 1) / 48);\n            if (x[i] == 0 && rev[m - 1 - (k - i)] == 0) { ok\
    \ = true; break; }\n        }\n        if (!ok && ++misses > 1) return {};\n \
    \   }\n    const auto known = zero_hits(x, rev);\n    if (known.empty()) return\
    \ {};\n    std::uint64_t work = 0;\n    for (int k = 0; k < len; ++k) if (!known[k])\
    \ {\n        work += std::min(n, k + 1) - std::max(0, k + 1 - m);\n        if\
    \ (work > 12 * std::uint64_t(len)) return {};\n    }\n    std::vector<std::uint32_t>\
    \ c(len);\n    for (int k = 0; k < len; ++k) if (!known[k]) {\n        const int\
    \ l = std::max(0, k + 1 - m), r = std::min(n, k + 1);\n        std::uint32_t best\
    \ = ~std::uint32_t(0);\n        for (int i = l; i < r; ++i) best = std::min(best,\
    \ x[i] + rev[m - 1 - (k - i)]);\n        c[k] = best;\n    }\n    return restore(c,\
    \ s);\n}\n\ntemplate<class T>\nstd::vector<T> direct(const std::vector<T>& a,\
    \ const std::vector<T>& b) {\n    std::vector<T> c(a.size() + b.size() - 1, ~T(0));\n\
    \    for (std::size_t i = 0; i < a.size(); ++i)\n        for (std::size_t j =\
    \ 0; j < b.size(); ++j)\n            c[i + j] = std::min(c[i + j], T(a[i] + b[j]));\n\
    \    return c;\n}\n\n// Minimum of the arbitrary operand in the sliding window\
    \ generated\n// by a zero constant operand. The input may be physically reversed.\n\
    template<class T>\nstd::vector<T> constant_product(const std::vector<T>& a, std::size_t\
    \ width, bool reversed) {\n    std::vector<T> c(a.size() + (width - 1));\n   \
    \ std::vector<std::size_t> deque(a.size());\n    const auto value = [&](std::size_t\
    \ i) { return a[reversed ? a.size() - 1 - i : i]; };\n    std::size_t begin =\
    \ 0, end = 0;\n    for (std::size_t k = 0; k < c.size(); ++k) {\n        if (k\
    \ < a.size()) {\n            while (begin != end && value(deque[end - 1]) >= value(k))\
    \ --end;\n            deque[end++] = k;\n        }\n        if (k >= width &&\
    \ deque[begin] == k - width) ++begin;\n        c[k] = value(deque[begin]);\n \
    \   }\n    return c;\n}\n\n// Cheap convolution of sparse, low residual values.\
    \ A found score <= cut\n// is final: any omitted operand already exceeds cut,\
    \ and neither is negative.\ntemplate<class T>\nstd::pair<std::vector<T>, T> small_band_seed(const\
    \ std::vector<T>& a,\n                                              const std::vector<T>&\
    \ rb, bool has_zero) {\n    const std::size_t len = a.size() + rb.size() - 1;\n\
    \    if (has_zero || len < 16384 ||\n        *std::max_element(a.begin(), a.end())\
    \ > 4096 ||\n        *std::max_element(rb.begin(), rb.end()) > 4096) return {};\n\
    \    constexpr int cap = 96;\n    std::array<int, cap + 1> ac{}, bc{};\n    for\
    \ (const T x : a) if (x <= cap) ++ac[std::size_t(x)];\n    for (const T x : rb)\
    \ if (x <= cap) ++bc[std::size_t(x)];\n    std::int64_t x = 0, y = 0, count =\
    \ 0;\n    int cut = 0;\n    for (int j = 0; j <= cap; ++j) {\n        x += ac[j];\
    \ y += bc[j];\n        if (x * y > std::min<std::int64_t>(20'000'000, 56 * std::int64_t(len)))\
    \ break;\n        count = x * y;\n        cut = j;\n    }\n    if (cut == 0 ||\
    \ count < std::int64_t(len) / 2) return {};\n    std::vector<std::pair<int, T>>\
    \ u, v;\n    for (int i = 0; i < int(a.size()); ++i) if (a[i] <= T(cut)) u.emplace_back(i,\
    \ a[i]);\n    for (int j = 0; j < int(rb.size()); ++j) if (rb[j] <= T(cut))\n\
    \        v.emplace_back(int(rb.size()) - 1 - j, rb[j]);\n    if (u.size() > v.size())\
    \ u.swap(v);\n    std::vector<T> out(len, ~T(0));\n    for (const auto& [i, p]\
    \ : u) for (const auto& [j, q] : v)\n        out[i + j] = std::min(out[i + j],\
    \ T(p + q));\n    return {std::move(out), T(cut)};\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ pruned(const std::vector<T>& a, const std::vector<T>& reversed_b,\n        \
    \              bool allow_tiled = false, bool allow_packet = false, TreeBudget*\
    \ budget = nullptr) {\n    const int n = int(a.size()), m = int(reversed_b.size()),\
    \ len = n + (m - 1);\n    if (std::all_of(a.begin(), a.end(), [](T x) { return\
    \ x == 0; }))\n        return constant_product(reversed_b, a.size(), true);\n\
    \    if (std::all_of(reversed_b.begin(), reversed_b.end(), [](T x) { return x\
    \ == 0; }))\n        return constant_product(a, reversed_b.size(), false);\n \
    \   if (std::min(n, m) <= 48) {\n        auto b = reversed_b;\n        std::reverse(b.begin(),\
    \ b.end());\n        return a.size() <= b.size() ? direct(a, b) : direct(b, a);\n\
    \    }\n    const auto zero = zero_hits(a, reversed_b);\n    const auto tiled\
    \ = allow_tiled ? tiled_band(a, reversed_b, !zero.empty()) : TiledBand<T>{};\n\
    \    const auto [seed, cutoff] = tiled.best.empty()\n        ? small_band_seed(a,\
    \ reversed_b, !zero.empty()) : std::pair<std::vector<T>, T>{};\n#if defined(__SSE2__)\n\
    \    if constexpr (std::is_same_v<T, std::uint32_t>) {\n        if (allow_packet)\
    \ {\n            const auto init = [&](int k) -> std::pair<bool,T> {\n       \
    \         if (!zero.empty() && zero[k]) return {true, 0};\n                if\
    \ (!tiled.best.empty() && tiled.has(k)) return {true, tiled.best[k]};\n      \
    \          if (!seed.empty()) return {seed[k] <= cutoff, seed[k]};\n         \
    \       return {false, ~T(0)};\n            };\n            if (auto packet =\
    \ packed_search::product(a, reversed_b, init, 8192, budget); !packet.empty())\
    \ return packet;\n        }\n    }\n#else\n    (void)allow_packet;\n#endif\n \
    \   constexpr int log_block = 4;\n    constexpr int block = 1 << log_block;\n\
    \    const int levels = int(std::bit_width(unsigned(std::min(n, m)))) - log_block;\n\
    \    using Row = std::vector<T>;\n    std::vector<Row> amin(std::size_t(levels),\
    \ Row{}), bmin(std::size_t(levels), Row{});\n\n    amin[0].resize(n / block);\n\
    \    for (int i = 0; i < int(amin[0].size()); ++i)\n        amin[0][i] = *std::min_element(a.begin()\
    \ + i * block, a.begin() + (i + 1) * block);\n    bmin[0].resize(m - block + 1);\n\
    \    // Sliding block minima, in two passes without a deque.\n    T v = ~T(0);\n\
    \    std::vector<T> pre(m);\n    for (int i = 0; i < m; ++i) {\n        if (!(i\
    \ & (block - 1))) v = ~T(0);\n        pre[i] = v = std::min(v, reversed_b[i]);\n\
    \    }\n    for (int i = m - 1; i >= 0; --i) {\n        if (i == m - 1 || (i &\
    \ (block - 1)) == block - 1) v = ~T(0);\n        v = std::min(v, reversed_b[i]);\n\
    \        if (i <= m - block) bmin[0][i] = std::min(v, pre[i + block - 1]);\n \
    \   }\n    for (int s = 1; s < levels; ++s) {\n        const int half = block\
    \ << (s - 1), dx = half * 2;\n        amin[s].resize(n / dx);\n        bmin[s].resize(m\
    \ - dx + 1);\n        for (int i = 0; i < int(amin[s].size()); ++i)\n        \
    \    amin[s][i] = std::min(amin[s - 1][i * 2], amin[s - 1][i * 2 + 1]);\n    \
    \    for (int i = 0; i < int(bmin[s].size()); ++i)\n            bmin[s][i] = std::min(bmin[s\
    \ - 1][i], bmin[s - 1][i + half]);\n    }\n    std::vector<T> c(len);\n    int\
    \ prev = 0;\n    for (int k = 0; k < len; ++k) {\n        if (!zero.empty() &&\
    \ zero[k]) continue;\n        if (!tiled.best.empty() && tiled.has(k)) { c[k]\
    \ = tiled.best[k]; continue; }\n        if (!seed.empty() && seed[k] <= cutoff)\
    \ { c[k] = seed[k]; continue; }\n        const int offset = m - 1 - k;\n     \
    \   const int lo = std::max(0, -offset), hi = std::min(n, k + 1);\n        int\
    \ pos = std::clamp(prev, lo, hi - 1);\n        const T* br = reversed_b.data()\
    \ + std::max(0, offset);\n        const int corr = std::min(0, offset);\n    \
    \    // Use only valid indexes; never form a pointer before the allocation.\n\
    \        const auto term = [&](int i) { return T(a[i] + br[i + corr]); };\n  \
    \      T best = term(pos);\n        if (!seed.empty()) best = std::min(best, seed[k]);\n\
    \        const auto visit = [&](int i) {\n            const T d = term(i);\n \
    \           if (d < best) best = d, pos = i;\n        };\n        if (pos + 1\
    \ < hi) visit(pos + 1);\n        visit(lo);\n        visit(hi - 1);\n\n      \
    \  const auto lower = [&](int level, int i) {\n            return T(amin[level][i\
    \ >> (log_block + level)] + bmin[level][i + offset]);\n        };\n        unsigned\
    \ expanded = 0;\n        const auto search = [&](auto&& self, int s, int i, T\
    \ bound) -> void {\n            if (bound >= best) return;\n            ++expanded;\n\
    \            if (s == 0) {\n                T v = term(i);\n                for\
    \ (int j = i + 1; j < i + block; ++j) v = std::min(v, term(j));\n            \
    \    if (v < best) {\n                    int j = i;\n                    while\
    \ (term(j) != v) ++j;\n                    best = v;\n                    pos\
    \ = j;\n                }\n                return;\n            }\n          \
    \  const int t = i + (block << (s - 1));\n            const T x = lower(s - 1,\
    \ i), y = lower(s - 1, t);\n            if (x <= y) {\n                self(self,\
    \ s - 1, i, x);\n                self(self, s - 1, t, y);\n            } else\
    \ {\n                self(self, s - 1, t, y);\n                self(self, s -\
    \ 1, i, x);\n            }\n        };\n\n        int i = lo;\n        for (;\
    \ i < hi && (i & (block - 1)); ++i) visit(i);\n        while (hi - i >= block)\
    \ {\n            const int lg = int(std::bit_width(unsigned(hi - i))) - 1;\n \
    \           const int align = i ? int(std::countr_zero(unsigned(i))) : lg;\n \
    \           const int s = std::min(align, lg) - log_block;\n            search(search,\
    \ s, i, lower(s, i));\n            i += block << s;\n        }\n        for (;\
    \ i < hi; ++i) visit(i);\n        if (budget) budget->charge(expanded);\n    \
    \    c[k] = best;\n        prev = pos;\n    }\n    return c;\n}\n\ntemplate<class\
    \ T>\nint period(const std::vector<T>& x, int cap) {\n    std::vector<int> pi(x.size());\n\
    \    for (int i = 1; i < int(x.size()); ++i) {\n        int j = pi[i - 1];\n \
    \       while (j && x[i] != x[j]) j = pi[j - 1];\n        pi[i] = j + int(x[i]\
    \ == x[j]);\n    }\n    const int d = int(x.size()) - pi.back();\n    return d\
    \ <= cap ? d : 0;\n}\n\ntemplate<class T>\nstd::vector<T> affine_periodic_product(const\
    \ std::vector<T>& a, const std::vector<T>& b) {\n    if (std::min(a.size(), b.size())\
    \ < 512) return {};\n    const int pa = period(a, 512);\n    if (!pa) return {};\n\
    \    const int pb = period(b, 512);\n    if (!pb) return {};\n    const std::size_t\
    \ d = std::size_t(std::lcm(pa, pb));\n    if (d > 512 || d > std::min(a.size(),\
    \ b.size())) return {};\n    const std::size_t ar = a.size() % d, br = b.size()\
    \ % d;\n    const std::size_t base = a.size() / d + b.size() / d - 1;\n    std::array<T,\
    \ 6> inf;\n    inf.fill(~T(0));\n    std::vector<std::array<T, 6>> val(d, inf);\n\
    \    for (std::size_t i = 0; i < d; ++i) for (std::size_t j = 0; j < d; ++j) {\n\
    \        const std::size_t r = i + j, extra = std::size_t(i < ar) + std::size_t(j\
    \ < br);\n        T& u = val[r % d][3 * (r / d) + extra];\n        u = std::min(u,\
    \ T(a[i] + b[j]));\n    }\n    std::vector<T> out(a.size() + b.size() - 1, ~T(0));\n\
    \    for (std::size_t k = 0; k < out.size(); ++k)\n        for (std::size_t z\
    \ = 0; z < 6; ++z)\n            if (z / 3 <= k / d && k / d < z / 3 + base + z\
    \ % 3)\n                out[k] = std::min(out[k], val[k % d][z]);\n    return\
    \ out;\n}\n\n// A periodic low/high mask is only a dispatch hint, not an assumption.\
    \ A few\n// mask deviations are fine: the residue products still use the original\
    \ costs.\ntemplate<class T>\nint low_period(const std::vector<T>& x) {\n    if\
    \ (x.size() < 512) return 0;\n    constexpr int cap = 64;\n    const T cut = *std::max_element(x.begin(),\
    \ x.end()) / 4;\n    int ones = 0;\n    std::vector<unsigned char> mask(x.size());\n\
    \    for (std::size_t i = 0; i < x.size(); ++i) ones += (mask[i] = x[i] <= cut);\n\
    \    if (ones == 0 || ones == int(x.size())) return 0;\n    if (const int d =\
    \ period(mask, cap)) return d;\n    for (int d = 2; d <= cap; ++d) {\n       \
    \ int loss = 0, low = 0, high = 0;\n        for (int r = 0; r < d; ++r) {\n  \
    \          int yes = 0, no = 0;\n            for (int i = r; i < std::min(2048,\
    \ int(x.size())); i += d)\n                (mask[i] ? yes : no)++;\n         \
    \   low += yes; high += no;\n            loss += std::min(yes, no);\n        }\n\
    \        if (4 * loss < std::min(low, high)) return d;\n    }\n    return 0;\n\
    }\n\ntemplate<class T>\nstd::vector<T> periodic_product(const std::vector<T>&\
    \ a, const std::vector<T>& b,\n                                TreeBudget* budget\
    \ = nullptr) {\n    const int pa = low_period(a);\n    if (!pa) return {};\n \
    \   const int pb = low_period(b);\n    if (!pb) return {};\n    const int d =\
    \ std::lcm(pa, pb);\n    if (d > 64) return {};\n    std::vector<std::vector<T>>\
    \ x(d), y(d);\n    const auto slice = [&](const std::vector<T>& in, std::vector<std::vector<T>>&\
    \ out) {\n        std::vector<T> base(d, ~T(0));\n        for (int r = 0; r <\
    \ d; ++r) {\n            out[r].reserve((in.size() - 1 - std::size_t(r)) / d +\
    \ 1);\n            for (std::size_t i = r; i < in.size(); i += std::size_t(d))\
    \ {\n                out[r].push_back(in[i]);\n                base[r] = std::min(base[r],\
    \ in[i]);\n            }\n        }\n        return base;\n    };\n    const auto\
    \ al = slice(a, x), bl = slice(b, y);\n    struct Task { T base; int i, j; };\n\
    \    std::vector<Task> tasks;\n    for (int i = 0; i < d; ++i) for (int j = 0;\
    \ j < d; ++j)\n        tasks.push_back({T(al[i] + bl[j]), i, j});\n    std::sort(tasks.begin(),\
    \ tasks.end(), [](const Task& x, const Task& y) { return x.base < y.base; });\n\
    \    const std::size_t len = a.size() + (b.size() - 1);\n    std::vector<std::vector<T>>\
    \ rows(d);\n    for (int r = 0; r < d; ++r) rows[r].assign((len - 1 - std::size_t(r))\
    \ / d + 1, ~T(0));\n    for (const auto& t : tasks) {\n        const auto& u =\
    \ x[t.i];\n        const auto& v = y[t.j];\n        const std::size_t n = u.size(),\
    \ m = v.size(), size = n + (m - 1);\n        const std::size_t shift = (t.i +\
    \ t.j) / d;\n        auto& row = rows[(t.i + t.j) % d];\n        std::uint64_t\
    \ work = 0;\n        for (std::size_t k = 0; k < size; ++k) if (row[k + shift]\
    \ > t.base) {\n            work += std::min(n, k + 1) - (k >= m ? k - m + 1 :\
    \ 0);\n            if (work > 12 * std::uint64_t(size)) break;\n        }\n  \
    \      if (!work) continue;\n        const auto visit = [&](std::size_t k, T val)\
    \ { row[k + shift] = std::min(row[k + shift], val); };\n        if (work <= 12\
    \ * std::uint64_t(size)) {\n            for (std::size_t k = 0; k < size; ++k)\
    \ if (row[k + shift] > t.base) {\n                const std::size_t lo = k >=\
    \ m ? k - m + 1 : 0, hi = std::min(n, k + 1);\n                T best = row[k\
    \ + shift];\n                for (std::size_t i = lo; i < hi; ++i) best = std::min(best,\
    \ T(u[i] + v[k - i]));\n                visit(k, best);\n            }\n     \
    \   } else {\n            std::vector<T> a0(n), b0(m);\n            for (std::size_t\
    \ i = 0; i < n; ++i) a0[i] = u[i] - al[t.i];\n            for (std::size_t j =\
    \ 0; j < m; ++j) b0[m - 1 - j] = v[j] - bl[t.j];\n            const auto z = pruned(a0,\
    \ b0, false, false, budget);\n            for (std::size_t k = 0; k < z.size();\
    \ ++k) visit(k, t.base + z[k]);\n        }\n    }\n    std::vector<T> c(len);\n\
    \    for (std::size_t k = 0; k < len; ++k) c[k] = rows[k % d][k / d];\n    return\
    \ c;\n}\n\ntemplate<class T>\nValues branch(Span a, Span b, const Line& s, TreeBudget*\
    \ budget = nullptr) {\n    if (a.size() > b.size()) {\n        const Line swapped{s.p,\
    \ s.q, s.blo, s.bhi, s.alo, s.ahi};\n        return branch<T>(b, a, swapped, budget);\n\
    \    }\n    auto x = residual<T>(a, s.p, s.q, s.alo), y = residual<T>(b, s.p,\
    \ s.q, s.blo);\n    auto split = affine_periodic_product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    if (a.size() >= 1024) {\n        const auto width\
    \ = std::uint64_t(a.size() + b.size());\n        auto independent = affine_periods::product(a,\
    \ b, std::min<std::uint64_t>(24'000'000, 16 * width));\n        if (!independent.empty())\
    \ return independent;\n    }\n    split = periodic_product(x, y, budget);\n  \
    \  if (split.empty()) split = periodic_low_runs::product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    const I w1=s.ahi-s.alo,w2=s.bhi-s.blo;\n    if(std::min(x.size(),y.size())>=512&&std::max(w1,w2)>384){\n\
    \        // If the wider operand spends most of its time already near its\n  \
    \      // global floor, long dense strips (and isolated upward outliers)\n   \
    \     // favor the incumbent tree. Use this only as a dispatch hint.\n       \
    \ const auto allow_stripes=[&](const Line& line,I aw,I bw){\n            const\
    \ bool first_is_wider=aw>bw;\n            const Span wide=first_is_wider?a:b;\n\
    \            const I base=first_is_wider?line.alo:line.blo;\n            const\
    \ I w=std::min(aw,bw);\n            int nearby=0;\n            for(int h=0;h<64;++h){\n\
    \                const auto i=std::size_t(I(h)*(wide.size()-1)/63);\n        \
    \        nearby+=I(wide[i])*line.q-line.p*i-base<=w;\n            }\n        \
    \    return nearby<=48;\n        };\n        if(std::min(w1,w2)>0&&std::min(w1,w2)<=96&&allow_stripes(s,w1,w2)){\n\
    \            if(auto stripe=one_width::product(x,y);!stripe.empty())return restore(stripe,s);\n\
    \        }else if(std::min(w1,w2)>96){\n            // The best shared fit can\
    \ hide a narrow individual operand.\n            // Probe each integer endpoint\
    \ slope cheaply, then verify the\n            // actual widths before selecting\
    \ any exact stripe computation.\n            const auto probe=[&](Span z)->Values\
    \ {\n                const I den=I(z.size()-1);\n                const I p=((I(z.back())-z.front())+den/2)/den;\n\
    \                if(p*s.q==s.p)return {};\n                I lo=z.front(),hi=lo;\n\
    \                for(int h=1;h<=48;++h){\n                    const auto i=std::size_t(I(h)*den/48);\n\
    \                    const I u=I(z[i])-p*i;\n                    lo=std::min(lo,u);hi=std::max(hi,u);\n\
    \                    if(hi-lo>96)return {};\n                }\n             \
    \   const auto v=profile(a,b,p,1);\n                const I u1=v.ahi-v.alo,u2=v.bhi-v.blo;\n\
    \                if(std::min(u1,u2)==0||std::min(u1,u2)>96||std::max(u1,u2)<=384||\n\
    \                   !allow_stripes(v,u1,u2))return {};\n                const\
    \ auto run=[&]<class Z>()->Values{\n                    const auto left=residual<Z>(a,v.p,v.q,v.alo),right=residual<Z>(b,v.p,v.q,v.blo);\n\
    \                    auto stripe=one_width::product(left,right);\n           \
    \         return stripe.empty()?Values{}:restore(stripe,v);\n                };\n\
    \                if(v.range()<=std::numeric_limits<std::uint32_t>::max())\n  \
    \                  return run.template operator()<std::uint32_t>();\n        \
    \        if(v.range()<=std::numeric_limits<std::uint64_t>::max())\n          \
    \          return run.template operator()<std::uint64_t>();\n                return\
    \ run.template operator()<U>();\n            };\n            if(auto stripe=probe(a);!stripe.empty())return\
    \ stripe;\n            if(auto stripe=probe(b);!stripe.empty())return stripe;\n\
    \        }\n    }\n    std::reverse(y.begin(), y.end());\n    return restore(pruned(x,\
    \ y, true, s.range() < 32767, budget), s);\n}\n} // namespace bounded_monotone_min_plus_detail\n\
    \n// Guaranteed deterministic fallback, also callable without practical front-end\
    \ probes.\ninline std::vector<__int128_t> bounded_monotone_min_plus_paper(\n \
    \       std::span<const std::int64_t> a, std::span<const std::int64_t> b) {\n\
    \    return bounded_monotone_min_plus_detail::paper_minplus::solve(a,b);\n}\n\n\
    namespace bounded_monotone_min_plus_detail {\ninline Values dispatch(Span a, Span\
    \ b, std::uint64_t max_nodes, bool* used_paper=nullptr) {\n    if (a.empty() ||\
    \ b.empty()) return {};\n    constexpr auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (a.size() > limit || b.size() > limit - a.size() + 1)\n        throw std::length_error(\"\
    min-plus result too long\");\n    const int n = int(a.size()), m = int(b.size()),\
    \ len = n + (m - 1);\n    const auto sa = shape(a), sb = shape(b);\n    if (sa.convex\
    \ && sb.convex) return convex_both(a, b);\n    if (sa.concave && sb.concave) return\
    \ concave_both(a, b);\n    if (sa.convex) return eez::daily::minplus_convex_arbitrary(a,\
    \ b);\n    if (sb.convex) return eez::daily::minplus_convex_arbitrary(b, a);\n\
    \    if (sa.drops <= 4 && sa.drops <= sb.drops) return convex_pieces(a, b);\n\
    \    if (sb.drops <= 4) return convex_pieces(b, a);\n    if (sa.concave) return\
    \ concave_arbitrary(a, b);\n    if (sb.concave) return concave_arbitrary(b, a);\n\
    \n    const Line natural{0, 1, a.front(), a.back(), b.front(), b.back()};\n  \
    \  if (std::int64_t(sa.runs) * sb.runs <= std::min<std::int64_t>(16'000'000, 32LL\
    \ * len)) {\n        if (natural.range() <= std::numeric_limits<std::uint32_t>::max())\n\
    \            return restore(plateau_product<std::uint32_t>(a, b), natural);\n\
    \        if (natural.range() <= std::numeric_limits<std::uint64_t>::max())\n \
    \           return restore(plateau_product<std::uint64_t>(a, b), natural);\n \
    \       return restore(plateau_product<U>(a, b), natural);\n    }\n\n    if (auto\
    \ z = value_dual(a, b); !z.empty()) return z;\n    if (auto z = marginal_band::product(a,\
    \ b); !z.empty()) return z;\n    // Limit data-dependent tree work across all\
    \ routes, including nested calls.\n    const auto span = std::max(std::uint64_t(a.back())-std::uint64_t(a.front()),\n\
    \                               std::uint64_t(b.back())-std::uint64_t(b.front()));\n\
    \    // Do not spend the old tree budget on endpoint-slope outliers when the\n\
    \    // deterministic tiled refinement can consume verified narrow strips.\n \
    \   if (paper_minplus::prefer_tiled_strips(a,b,span)) {\n        if (used_paper)\
    \ *used_paper=true;\n        return bounded_monotone_min_plus_paper(a,b);\n  \
    \  }\n    const auto scale = std::max<std::uint64_t>(256, paper_minplus::root_scale(span));\n\
    \    TreeBudget budget{std::min({max_nodes,std::uint64_t(n)*m,std::uint64_t(len)*scale})};\n\
    \    try {\n        if (auto z = parity_band::product(a, b, 8192, &budget); !z.empty())\
    \ return z;\n        if (auto z = affine_pieces::product(a, b); !z.empty()) return\
    \ z;\n        if (auto z = sparse_curvature::product(a, b); !z.empty()) return\
    \ z;\n\n        Line best = natural, packed = natural;\n        const I slope\
    \ = natural.range(); // sum of rises\n        for (const std::int64_t q : {1,\
    \ 2, 4, 8, 16, 64}) {\n            const I den = std::int64_t(n) + m - 2;\n  \
    \          const I p = (slope * q + den / 2) / den;\n            if (p % 2 ==\
    \ 0 && q != 1) continue; // already tried this exact line\n            const Line\
    \ v = profile(a, b, p, q);\n            if (v.range() * best.q < best.range()\
    \ * v.q) best = v;\n            if (v.range() < packed.range()) packed = v;\n\
    \        }\n        namespace ntt = eez::daily::ntt998;\n        const auto fits\
    \ = [&](I width) {\n            return std::size_t(std::min(n, m)) < ntt::mod\
    \ &&\n                   width < I(ntt::max_size / std::size_t(len)) && width\
    \ <= 16;\n        };\n        if (fits(packed.range())) {\n            if (auto\
    \ c = dense_zero_band(a, b, packed); !c.empty()) return c;\n            return\
    \ narrow_band(a, b, packed, 1);\n        }\n        const I d = lattice(a, b,\
    \ best);\n        if (d > 1 && fits(best.range() / d)) {\n            if (auto\
    \ c = dense_zero_band(a, b, best); !c.empty()) return c;\n            return narrow_band(a,\
    \ b, best, d);\n        }\n        if (auto c = few_values(a, b, best); !c.empty())\
    \ return c;\n        if (best.range() <= std::numeric_limits<std::uint32_t>::max())\
    \ return branch<std::uint32_t>(a, b, best, &budget);\n        if (best.range()\
    \ <= std::numeric_limits<std::uint64_t>::max()) return branch<std::uint64_t>(a,\
    \ b, best, &budget);\n        return branch<U>(a, b, best, &budget);\n    } catch\
    \ (const TreeBudgetExceeded&) {\n        if (used_paper) *used_paper=true;\n \
    \       return bounded_monotone_min_plus_paper(a, b);\n    }\n}\n\n} // namespace\
    \ bounded_monotone_min_plus_detail\n\n// Exact min-plus for integer nondecreasing\
    \ operands. No infinity sentinel.\ninline std::vector<__int128_t> bounded_monotone_min_plus(\n\
    \        std::span<const std::int64_t> a, std::span<const std::int64_t> b) {\n\
    \    return bounded_monotone_min_plus_detail::dispatch(a,b,std::numeric_limits<std::uint64_t>::max());\n\
    }\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/BoundedMonotoneMinPlus.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/BoundedMonotoneMinPlus.hpp.html\n\
    #include \"../../daily/convolution/ConvexKernelMin.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include \"detail/BoundedMonotonePaper.hpp\"\n#include \"detail/BoundedMonotoneWork.hpp\"\
    \n#include \"detail/BoundedMonotoneAffinePeriods.hpp\"\n#include \"detail/BoundedMonotoneAffinePieces.hpp\"\
    \n#include \"detail/BoundedMonotoneLowBand.hpp\"\n#include \"detail/BoundedMonotoneLowRuns.hpp\"\
    \n#include \"detail/BoundedMonotoneMarginal.hpp\"\n#include \"detail/BoundedMonotoneOneWidth.hpp\"\
    \n#include \"detail/BoundedMonotonePackedSearch.hpp\"\n#include \"detail/BoundedMonotoneParity.hpp\"\
    \n#include \"detail/BoundedMonotoneSparseCurvature.hpp\"\n#include \"detail/BoundedMonotoneValueDual.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\nnamespace bounded_monotone_min_plus_detail {\n\nusing\
    \ I = __int128_t;\nusing U = __uint128_t;\nusing Span = std::span<const std::int64_t>;\n\
    using Values = std::vector<I>;\n\nstruct Shape {\n    bool convex = true;\n  \
    \  bool concave = true;\n    int runs = 1;\n    int drops = 0;\n};\n\ninline Shape\
    \ shape(Span a) {\n    Shape out;\n    I prev = 0;\n    for (std::size_t i = 1;\
    \ i < a.size(); ++i) {\n        const I d = I(a[i]) - a[i - 1];\n        if (d\
    \ < 0) throw std::invalid_argument(\"min-plus operands must be nondecreasing\"\
    );\n        out.runs += d != 0;\n        if (i != 1) {\n            out.convex\
    \ &= prev <= d;\n            out.drops += prev > d;\n            out.concave &=\
    \ prev >= d;\n        }\n        prev = d;\n    }\n    return out;\n}\n\ninline\
    \ Values convex_both(Span a, Span b) {\n    Values c(a.size() + b.size() - 1);\n\
    \    std::size_t i = 1, j = 1;\n    c[0] = I(a[0]) + b[0];\n    for (std::size_t\
    \ k = 1; k < c.size(); ++k) {\n        if (j == b.size() || (i != a.size() &&\
    \ I(a[i]) - a[i - 1] <= I(b[j]) - b[j - 1])) {\n            c[k] = c[k - 1] +\
    \ (I(a[i]) - a[i - 1]);\n            ++i;\n        } else {\n            c[k]\
    \ = c[k - 1] + (I(b[j]) - b[j - 1]);\n            ++j;\n        }\n    }\n   \
    \ return c;\n}\n\ninline Values concave_both(Span a, Span b) {\n    Values c(a.size()\
    \ + b.size() - 1);\n    const int n = int(a.size()), m = int(b.size());\n    for\
    \ (int k = 0; k < int(c.size()); ++k) {\n        const int l = std::max(0, k -\
    \ m + 1), h = std::min(n - 1, k);\n        c[k] = std::min(I(a[l]) + b[k - l],\
    \ I(a[h]) + b[k - h]);\n    }\n    return c;\n}\n\n// A valid band splits into\
    \ maximal dyadic row rectangles. Reversing columns\n// makes every wholly valid\
    \ rectangle Monge for a concave kernel.\ninline Values concave_arbitrary(Span\
    \ kernel, Span other) {\n    const std::size_t L = kernel.size() + (other.size()\
    \ - 1);\n    Values out(L, I(1) << 100);\n    const auto rows = [&](auto&& self,\
    \ std::size_t l, std::size_t r,\n                          std::size_t bl, std::size_t\
    \ br) -> void {\n        const std::size_t lo = r > kernel.size() ? r - kernel.size()\
    \ : 0;\n        const std::size_t hi = std::min(other.size(), l + 1);\n      \
    \  const std::size_t a = std::max(lo, bl), b = std::min(hi, br);\n        if (a\
    \ < b) {\n            const auto cost = [&](std::size_t i, std::size_t col) {\n\
    \                const std::size_t j = b - 1 - col;\n                return I(other[j])\
    \ + kernel[l + i - j];\n            };\n            if (r - l <= 12 || b - a <=\
    \ 4) {\n                for (std::size_t i = 0; i < r - l; ++i)\n            \
    \        for (std::size_t j = 0; j < b - a; ++j)\n                        out[l\
    \ + i] = std::min(out[l + i], cost(i, j));\n            } else {\n           \
    \     const auto best = eez::daily::smawk(r - l, b - a,\n                    [&](std::size_t\
    \ i, std::size_t x, std::size_t y) {\n                        return cost(i, x)\
    \ < cost(i, y);\n                    });\n                for (std::size_t i =\
    \ 0; i < r - l; ++i)\n                    out[l + i] = std::min(out[l + i], cost(i,\
    \ best[i]));\n            }\n        }\n        if (r - l > 1) {\n           \
    \ const std::size_t mid = l + (r - l) / 2;\n            self(self, l, mid, 0,\
    \ lo);\n            self(self, mid, r, hi, other.size());\n        }\n    };\n\
    \    rows(rows, 0, L, 0, other.size());\n    return out;\n}\n\ninline Values convex_pieces(Span\
    \ a, Span b) {\n    Values out(a.size() + (b.size() - 1), I(1) << 100);\n    const\
    \ auto consume = [&](std::size_t l, std::size_t r) {\n        const auto part\
    \ = eez::daily::minplus_convex_arbitrary(a.subspan(l, r - l), b);\n        for\
    \ (std::size_t j = 0; j < part.size(); ++j) out[l + j] = std::min(out[l + j],\
    \ part[j]);\n    };\n    std::size_t l = 0;\n    for (std::size_t i = 2; i < a.size();\
    \ ++i)\n        if (i >= l + 2 && I(a[i]) - a[i - 1] < I(a[i - 1]) - a[i - 2])\
    \ {\n            consume(l, i);\n            l = i;\n        }\n    consume(l,\
    \ a.size());\n    return out;\n}\n\ninline Values value_dual(Span a,Span b,int\
    \ maximum=1'200'000) {\n    if(a.empty()||b.empty())return {};\n    const I va=I(a.back())-a.front(),vb=I(b.back())-b.front();\n\
    \    if(va+vb>std::min<std::int64_t>(maximum,2*std::int64_t(a.size()+b.size())))return\
    \ {};\n    int da=value_dual_detail::inverse_drops(a),db=value_dual_detail::inverse_drops(b);\n\
    \    if(da>4&&db>4)return {};\n    const int sum=int(va+vb),out=int(a.size()+(b.size()-1));\n\
    \    const I shift=I(a.front())+b.front();\n    auto x=value_dual_detail::inverse_curve(a,int(va)),y=value_dual_detail::inverse_curve(b,int(vb));\n\
    \    if(db<da){x.swap(y);std::swap(da,db);}\n    const auto dual=da==0 && db==0?convex_both(x,y):\n\
    \        da==0?eez::daily::minplus_convex_arbitrary(x,y):convex_pieces(x,y);\n\
    \    Values result(out);\n    for(int k=0,t=0;k<out;++k) {\n        // Reachable\
    \ index sums are downward closed, by monotonicity.\n        while(dual[sum-t]>out-1-k)++t;\n\
    \        result[k]=shift+t;\n    }\n    return result;\n}\n\ntemplate<class T>\n\
    std::vector<T> plateau_product(Span a, Span b) {\n    const auto pack = [](Span\
    \ v) {\n        std::vector<std::pair<int, T>> out;\n        for (int i = 0; i\
    \ < int(v.size()); ++i)\n            if (i + 1 == int(v.size()) || v[i] != v[i\
    \ + 1])\n                out.emplace_back(i, T(I(v[i]) - v[0]));\n        return\
    \ out;\n    };\n    auto x = pack(a), y = pack(b);\n    if (x.size() > y.size())\
    \ x.swap(y);\n    std::vector<T> c(a.size() + b.size() - 1, ~T(0));\n    for (const\
    \ auto& [i, u] : x) for (const auto& [j, v] : y)\n        c[i + j] = std::min(c[i\
    \ + j], T(u + v));\n    for (int k = int(c.size()) - 1; k > 0; --k) c[k - 1] =\
    \ std::min(c[k - 1], c[k]);\n    return c;\n}\n\nstruct Line {\n    I p;\n   \
    \ std::int64_t q;\n    I alo, ahi, blo, bhi;\n    I range() const { return (ahi\
    \ - alo) + (bhi - blo); }\n};\n\ninline Line profile(Span a, Span b, I p, std::int64_t\
    \ q) {\n    auto band = [=](Span x) {\n        I lo = I(x.front()) * q, hi = lo,\
    \ shift = 0;\n        for (const auto v : x) {\n            const I r = I(v) *\
    \ q - shift;\n            lo = std::min(lo, r);\n            hi = std::max(hi,\
    \ r);\n            shift += p;\n        }\n        return std::pair{lo, hi};\n\
    \    };\n    const auto [al, ah] = band(a);\n    const auto [bl, bh] = band(b);\n\
    \    return {p, q, al, ah, bl, bh};\n}\n\ntemplate<class T>\nstd::vector<T> residual(Span\
    \ a, I p, std::int64_t q, I lo) {\n    std::vector<T> out(a.size());\n    I shift\
    \ = lo;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        out[i] = T(I(a[i])\
    \ * q - shift);\n        shift += p;\n    }\n    return out;\n}\n\ntemplate<class\
    \ T>\nValues restore(const std::vector<T>& c, const Line& s) {\n    Values out(c.size());\n\
    \    I base = s.alo + s.blo;\n    for (std::size_t k = 0; k < c.size(); ++k) {\n\
    \        out[k] = (base + I(c[k])) / s.q;\n        base += s.p;\n    }\n    return\
    \ out;\n}\n\ninline I gcd(I a, I b) {\n    while (b != 0) {\n        const I r\
    \ = a % b;\n        a = b;\n        b = r;\n    }\n    return a;\n}\n\ninline\
    \ I lattice(Span a, Span b, const Line& s) {\n    I d = gcd(s.ahi - s.alo, s.bhi\
    \ - s.blo);\n    const auto collect = [&](Span x, I lo) {\n        I shift = lo;\n\
    \        for (const std::int64_t v : x) {\n            if (d == 1) break;\n  \
    \          d = gcd(d, I(v) * s.q - shift);\n            shift += s.p;\n      \
    \  }\n    };\n    if (d) {\n        collect(a, s.alo);\n        collect(b, s.blo);\n\
    \    }\n    return d == 0 ? 1 : d;\n}\n\ninline Values narrow_band(Span a, Span\
    \ b, const Line& s, I step) {\n    namespace ntt = eez::daily::ntt998;\n    const\
    \ std::size_t w = std::size_t(s.range() / step) + 1;\n    auto poly = [&](Span\
    \ x, I lo, I hi) {\n        std::vector<ntt::mint> out((x.size() - 1) * w + std::size_t((hi\
    \ - lo) / step) + 1);\n        I shift = lo;\n        for (std::size_t i = 0;\
    \ i < x.size(); ++i) {\n            out[i * w + std::size_t((I(x[i]) * s.q - shift)\
    \ / step)] = 1;\n            shift += s.p;\n        }\n        return out;\n \
    \   };\n    const auto x = poly(a, s.alo, s.ahi), y = poly(b, s.blo, s.bhi);\n\
    \    const auto z = ntt::convolution(x, y);\n    Values answer(a.size() + b.size()\
    \ - 1);\n    I base = s.alo + s.blo;\n    for (std::size_t i = 0; i < answer.size();\
    \ ++i) {\n        std::size_t d = 0;\n        while (!z[i * w + d].val()) ++d;\
    \ // at least one pair; coefficient < modulus\n        answer[i] = (base + I(d)\
    \ * step) / s.q;\n        base += s.p;\n    }\n    return answer;\n}\n\n// Encode\
    \ each pair of residual values by a unique exponent instead of their\n// possibly\
    \ huge sum. This is useful for small alphabets with incommensurate gaps.\ninline\
    \ std::vector<I> few_values(Span a, Span b, const Line& s) {\n    namespace ntt\
    \ = eez::daily::ntt998;\n    const std::size_t len = a.size() + (b.size() - 1),\
    \ cap = ntt::max_size / len;\n    if (cap < 4 || std::min(a.size(), b.size())\
    \ >= ntt::mod) return {};\n    constexpr std::size_t max_values = 5;\n    const\
    \ auto ids = [&](Span x, I lo, std::vector<unsigned char>& id) {\n        std::vector<I>\
    \ vals;\n        I shift = lo;\n        for (std::size_t i = 0; i < x.size();\
    \ ++i) {\n            const I v = I(x[i]) * s.q - shift;\n            shift +=\
    \ s.p;\n            const auto it = std::find(vals.begin(), vals.end(), v);\n\
    \            const std::size_t pos = std::size_t(it - vals.begin());\n       \
    \     if (pos == vals.size()) {\n                if (pos == max_values) return\
    \ std::vector<I>{};\n                vals.push_back(v);\n            }\n     \
    \       id[i] = static_cast<unsigned char>(pos);\n        }\n        return vals;\n\
    \    };\n    std::vector<unsigned char> ai(a.size()), bi(b.size());\n    const\
    \ auto va = ids(a, s.alo, ai);\n    if (va.empty()) return {};\n    const auto\
    \ vb = ids(b, s.blo, bi);\n    if (vb.empty()) return {};\n    const std::size_t\
    \ w = va.size() * vb.size();\n    if (w > cap || w > 16) return {};\n    std::vector<ntt::mint>\
    \ x((a.size() - 1) * w + (va.size() - 1) * vb.size() + 1);\n    std::vector<ntt::mint>\
    \ y((b.size() - 1) * w + vb.size());\n    for (std::size_t i = 0; i < ai.size();\
    \ ++i) x[i * w + ai[i] * vb.size()] = 1;\n    for (std::size_t i = 0; i < bi.size();\
    \ ++i) y[i * w + bi[i]] = 1;\n    std::vector<std::pair<I, std::size_t>> order;\n\
    \    for (std::size_t i = 0; i < va.size(); ++i)\n        for (std::size_t j =\
    \ 0; j < vb.size(); ++j)\n            order.emplace_back(va[i] + vb[j], i * vb.size()\
    \ + j);\n    std::sort(order.begin(), order.end());\n    const auto z = ntt::convolution(x,\
    \ y);\n    Values answer(len);\n    I base = s.alo + s.blo;\n    for (std::size_t\
    \ k = 0; k < len; ++k) {\n        for (const auto& [score, index] : order) if\
    \ (z[k * w + index].val()) {\n            answer[k] = (base + score) / s.q;\n\
    \            break;\n        }\n        base += s.p;\n    }\n    return answer;\n\
    }\n\ntemplate<class T>\nstd::vector<unsigned char> zero_hits(const std::vector<T>&\
    \ a, const std::vector<T>& rb) {\n    namespace ntt = eez::daily::ntt998;\n  \
    \  const std::size_t len = a.size() + (rb.size() - 1);\n    const auto ca = std::count(a.begin(),\
    \ a.end(), T(0));\n    const auto cb = std::count(rb.begin(), rb.end(), T(0));\n\
    \    const std::int64_t pairs = std::int64_t(ca) * cb;\n    if (pairs < std::int64_t(len))\
    \ return {};\n    std::vector<unsigned char> yes(len);\n    if (pairs <= 8 * std::int64_t(len))\
    \ {\n        std::vector<int> bj;\n        for (int j = 0; j < int(rb.size());\
    \ ++j) if (rb[j] == 0)\n            bj.push_back(int(rb.size()) - 1 - j);\n  \
    \      for (int i = 0; i < int(a.size()); ++i) if (a[i] == 0)\n            for\
    \ (const int j : bj) yes[i + j] = 1;\n    } else {\n        if (len > ntt::max_size\
    \ || std::min(a.size(), rb.size()) >= ntt::mod) return {};\n        std::vector<ntt::mint>\
    \ x(a.size()), y(rb.size());\n        for (std::size_t i = 0; i < a.size(); ++i)\
    \ x[i] = int(a[i] == 0);\n        for (std::size_t j = 0; j < rb.size(); ++j)\
    \ y[rb.size() - 1 - j] = int(rb[j] == 0);\n        const auto z = ntt::convolution(x,\
    \ y);\n        for (std::size_t k = 0; k < len; ++k) yes[k] = z[k].val() != 0;\n\
    \    }\n    return yes;\n}\n\n// If zeros are abundant, certify all such diagonals\
    \ with a single narrow\n// ordinary convolution. The samples only decide whether\
    \ it is worth trying.\n// Nonzero diagonals are solved directly only under a proven\
    \ work cap.\ninline Values dense_zero_band(Span a, Span b, const Line& s) {\n\
    \    if (std::min(a.size(), b.size()) < 128 || a.size() + b.size() < 16384 ||\n\
    \        s.range() > std::numeric_limits<std::uint32_t>::max()) return {};\n \
    \   const auto x = residual<std::uint32_t>(a, s.p, s.q, s.alo);\n    auto rev\
    \ = residual<std::uint32_t>(b, s.p, s.q, s.blo);\n    std::reverse(rev.begin(),\
    \ rev.end());\n    const int n = int(a.size()), m = int(b.size()), len = n + (m\
    \ - 1);\n    int misses = 0;\n    for (int p = 1; p <= 32; ++p) {\n        const\
    \ int k = int(std::int64_t(p) * (len - 1) / 33);\n        const int l = std::max(0,\
    \ k + 1 - m), r = std::min(n, k + 1);\n        bool ok = false;\n        for (int\
    \ j = 0; j < 49; ++j) {\n            const int i = l + int(std::int64_t(j) * (r\
    \ - l - 1) / 48);\n            if (x[i] == 0 && rev[m - 1 - (k - i)] == 0) { ok\
    \ = true; break; }\n        }\n        if (!ok && ++misses > 1) return {};\n \
    \   }\n    const auto known = zero_hits(x, rev);\n    if (known.empty()) return\
    \ {};\n    std::uint64_t work = 0;\n    for (int k = 0; k < len; ++k) if (!known[k])\
    \ {\n        work += std::min(n, k + 1) - std::max(0, k + 1 - m);\n        if\
    \ (work > 12 * std::uint64_t(len)) return {};\n    }\n    std::vector<std::uint32_t>\
    \ c(len);\n    for (int k = 0; k < len; ++k) if (!known[k]) {\n        const int\
    \ l = std::max(0, k + 1 - m), r = std::min(n, k + 1);\n        std::uint32_t best\
    \ = ~std::uint32_t(0);\n        for (int i = l; i < r; ++i) best = std::min(best,\
    \ x[i] + rev[m - 1 - (k - i)]);\n        c[k] = best;\n    }\n    return restore(c,\
    \ s);\n}\n\ntemplate<class T>\nstd::vector<T> direct(const std::vector<T>& a,\
    \ const std::vector<T>& b) {\n    std::vector<T> c(a.size() + b.size() - 1, ~T(0));\n\
    \    for (std::size_t i = 0; i < a.size(); ++i)\n        for (std::size_t j =\
    \ 0; j < b.size(); ++j)\n            c[i + j] = std::min(c[i + j], T(a[i] + b[j]));\n\
    \    return c;\n}\n\n// Minimum of the arbitrary operand in the sliding window\
    \ generated\n// by a zero constant operand. The input may be physically reversed.\n\
    template<class T>\nstd::vector<T> constant_product(const std::vector<T>& a, std::size_t\
    \ width, bool reversed) {\n    std::vector<T> c(a.size() + (width - 1));\n   \
    \ std::vector<std::size_t> deque(a.size());\n    const auto value = [&](std::size_t\
    \ i) { return a[reversed ? a.size() - 1 - i : i]; };\n    std::size_t begin =\
    \ 0, end = 0;\n    for (std::size_t k = 0; k < c.size(); ++k) {\n        if (k\
    \ < a.size()) {\n            while (begin != end && value(deque[end - 1]) >= value(k))\
    \ --end;\n            deque[end++] = k;\n        }\n        if (k >= width &&\
    \ deque[begin] == k - width) ++begin;\n        c[k] = value(deque[begin]);\n \
    \   }\n    return c;\n}\n\n// Cheap convolution of sparse, low residual values.\
    \ A found score <= cut\n// is final: any omitted operand already exceeds cut,\
    \ and neither is negative.\ntemplate<class T>\nstd::pair<std::vector<T>, T> small_band_seed(const\
    \ std::vector<T>& a,\n                                              const std::vector<T>&\
    \ rb, bool has_zero) {\n    const std::size_t len = a.size() + rb.size() - 1;\n\
    \    if (has_zero || len < 16384 ||\n        *std::max_element(a.begin(), a.end())\
    \ > 4096 ||\n        *std::max_element(rb.begin(), rb.end()) > 4096) return {};\n\
    \    constexpr int cap = 96;\n    std::array<int, cap + 1> ac{}, bc{};\n    for\
    \ (const T x : a) if (x <= cap) ++ac[std::size_t(x)];\n    for (const T x : rb)\
    \ if (x <= cap) ++bc[std::size_t(x)];\n    std::int64_t x = 0, y = 0, count =\
    \ 0;\n    int cut = 0;\n    for (int j = 0; j <= cap; ++j) {\n        x += ac[j];\
    \ y += bc[j];\n        if (x * y > std::min<std::int64_t>(20'000'000, 56 * std::int64_t(len)))\
    \ break;\n        count = x * y;\n        cut = j;\n    }\n    if (cut == 0 ||\
    \ count < std::int64_t(len) / 2) return {};\n    std::vector<std::pair<int, T>>\
    \ u, v;\n    for (int i = 0; i < int(a.size()); ++i) if (a[i] <= T(cut)) u.emplace_back(i,\
    \ a[i]);\n    for (int j = 0; j < int(rb.size()); ++j) if (rb[j] <= T(cut))\n\
    \        v.emplace_back(int(rb.size()) - 1 - j, rb[j]);\n    if (u.size() > v.size())\
    \ u.swap(v);\n    std::vector<T> out(len, ~T(0));\n    for (const auto& [i, p]\
    \ : u) for (const auto& [j, q] : v)\n        out[i + j] = std::min(out[i + j],\
    \ T(p + q));\n    return {std::move(out), T(cut)};\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ pruned(const std::vector<T>& a, const std::vector<T>& reversed_b,\n        \
    \              bool allow_tiled = false, bool allow_packet = false, TreeBudget*\
    \ budget = nullptr) {\n    const int n = int(a.size()), m = int(reversed_b.size()),\
    \ len = n + (m - 1);\n    if (std::all_of(a.begin(), a.end(), [](T x) { return\
    \ x == 0; }))\n        return constant_product(reversed_b, a.size(), true);\n\
    \    if (std::all_of(reversed_b.begin(), reversed_b.end(), [](T x) { return x\
    \ == 0; }))\n        return constant_product(a, reversed_b.size(), false);\n \
    \   if (std::min(n, m) <= 48) {\n        auto b = reversed_b;\n        std::reverse(b.begin(),\
    \ b.end());\n        return a.size() <= b.size() ? direct(a, b) : direct(b, a);\n\
    \    }\n    const auto zero = zero_hits(a, reversed_b);\n    const auto tiled\
    \ = allow_tiled ? tiled_band(a, reversed_b, !zero.empty()) : TiledBand<T>{};\n\
    \    const auto [seed, cutoff] = tiled.best.empty()\n        ? small_band_seed(a,\
    \ reversed_b, !zero.empty()) : std::pair<std::vector<T>, T>{};\n#if defined(__SSE2__)\n\
    \    if constexpr (std::is_same_v<T, std::uint32_t>) {\n        if (allow_packet)\
    \ {\n            const auto init = [&](int k) -> std::pair<bool,T> {\n       \
    \         if (!zero.empty() && zero[k]) return {true, 0};\n                if\
    \ (!tiled.best.empty() && tiled.has(k)) return {true, tiled.best[k]};\n      \
    \          if (!seed.empty()) return {seed[k] <= cutoff, seed[k]};\n         \
    \       return {false, ~T(0)};\n            };\n            if (auto packet =\
    \ packed_search::product(a, reversed_b, init, 8192, budget); !packet.empty())\
    \ return packet;\n        }\n    }\n#else\n    (void)allow_packet;\n#endif\n \
    \   constexpr int log_block = 4;\n    constexpr int block = 1 << log_block;\n\
    \    const int levels = int(std::bit_width(unsigned(std::min(n, m)))) - log_block;\n\
    \    using Row = std::vector<T>;\n    std::vector<Row> amin(std::size_t(levels),\
    \ Row{}), bmin(std::size_t(levels), Row{});\n\n    amin[0].resize(n / block);\n\
    \    for (int i = 0; i < int(amin[0].size()); ++i)\n        amin[0][i] = *std::min_element(a.begin()\
    \ + i * block, a.begin() + (i + 1) * block);\n    bmin[0].resize(m - block + 1);\n\
    \    // Sliding block minima, in two passes without a deque.\n    T v = ~T(0);\n\
    \    std::vector<T> pre(m);\n    for (int i = 0; i < m; ++i) {\n        if (!(i\
    \ & (block - 1))) v = ~T(0);\n        pre[i] = v = std::min(v, reversed_b[i]);\n\
    \    }\n    for (int i = m - 1; i >= 0; --i) {\n        if (i == m - 1 || (i &\
    \ (block - 1)) == block - 1) v = ~T(0);\n        v = std::min(v, reversed_b[i]);\n\
    \        if (i <= m - block) bmin[0][i] = std::min(v, pre[i + block - 1]);\n \
    \   }\n    for (int s = 1; s < levels; ++s) {\n        const int half = block\
    \ << (s - 1), dx = half * 2;\n        amin[s].resize(n / dx);\n        bmin[s].resize(m\
    \ - dx + 1);\n        for (int i = 0; i < int(amin[s].size()); ++i)\n        \
    \    amin[s][i] = std::min(amin[s - 1][i * 2], amin[s - 1][i * 2 + 1]);\n    \
    \    for (int i = 0; i < int(bmin[s].size()); ++i)\n            bmin[s][i] = std::min(bmin[s\
    \ - 1][i], bmin[s - 1][i + half]);\n    }\n    std::vector<T> c(len);\n    int\
    \ prev = 0;\n    for (int k = 0; k < len; ++k) {\n        if (!zero.empty() &&\
    \ zero[k]) continue;\n        if (!tiled.best.empty() && tiled.has(k)) { c[k]\
    \ = tiled.best[k]; continue; }\n        if (!seed.empty() && seed[k] <= cutoff)\
    \ { c[k] = seed[k]; continue; }\n        const int offset = m - 1 - k;\n     \
    \   const int lo = std::max(0, -offset), hi = std::min(n, k + 1);\n        int\
    \ pos = std::clamp(prev, lo, hi - 1);\n        const T* br = reversed_b.data()\
    \ + std::max(0, offset);\n        const int corr = std::min(0, offset);\n    \
    \    // Use only valid indexes; never form a pointer before the allocation.\n\
    \        const auto term = [&](int i) { return T(a[i] + br[i + corr]); };\n  \
    \      T best = term(pos);\n        if (!seed.empty()) best = std::min(best, seed[k]);\n\
    \        const auto visit = [&](int i) {\n            const T d = term(i);\n \
    \           if (d < best) best = d, pos = i;\n        };\n        if (pos + 1\
    \ < hi) visit(pos + 1);\n        visit(lo);\n        visit(hi - 1);\n\n      \
    \  const auto lower = [&](int level, int i) {\n            return T(amin[level][i\
    \ >> (log_block + level)] + bmin[level][i + offset]);\n        };\n        unsigned\
    \ expanded = 0;\n        const auto search = [&](auto&& self, int s, int i, T\
    \ bound) -> void {\n            if (bound >= best) return;\n            ++expanded;\n\
    \            if (s == 0) {\n                T v = term(i);\n                for\
    \ (int j = i + 1; j < i + block; ++j) v = std::min(v, term(j));\n            \
    \    if (v < best) {\n                    int j = i;\n                    while\
    \ (term(j) != v) ++j;\n                    best = v;\n                    pos\
    \ = j;\n                }\n                return;\n            }\n          \
    \  const int t = i + (block << (s - 1));\n            const T x = lower(s - 1,\
    \ i), y = lower(s - 1, t);\n            if (x <= y) {\n                self(self,\
    \ s - 1, i, x);\n                self(self, s - 1, t, y);\n            } else\
    \ {\n                self(self, s - 1, t, y);\n                self(self, s -\
    \ 1, i, x);\n            }\n        };\n\n        int i = lo;\n        for (;\
    \ i < hi && (i & (block - 1)); ++i) visit(i);\n        while (hi - i >= block)\
    \ {\n            const int lg = int(std::bit_width(unsigned(hi - i))) - 1;\n \
    \           const int align = i ? int(std::countr_zero(unsigned(i))) : lg;\n \
    \           const int s = std::min(align, lg) - log_block;\n            search(search,\
    \ s, i, lower(s, i));\n            i += block << s;\n        }\n        for (;\
    \ i < hi; ++i) visit(i);\n        if (budget) budget->charge(expanded);\n    \
    \    c[k] = best;\n        prev = pos;\n    }\n    return c;\n}\n\ntemplate<class\
    \ T>\nint period(const std::vector<T>& x, int cap) {\n    std::vector<int> pi(x.size());\n\
    \    for (int i = 1; i < int(x.size()); ++i) {\n        int j = pi[i - 1];\n \
    \       while (j && x[i] != x[j]) j = pi[j - 1];\n        pi[i] = j + int(x[i]\
    \ == x[j]);\n    }\n    const int d = int(x.size()) - pi.back();\n    return d\
    \ <= cap ? d : 0;\n}\n\ntemplate<class T>\nstd::vector<T> affine_periodic_product(const\
    \ std::vector<T>& a, const std::vector<T>& b) {\n    if (std::min(a.size(), b.size())\
    \ < 512) return {};\n    const int pa = period(a, 512);\n    if (!pa) return {};\n\
    \    const int pb = period(b, 512);\n    if (!pb) return {};\n    const std::size_t\
    \ d = std::size_t(std::lcm(pa, pb));\n    if (d > 512 || d > std::min(a.size(),\
    \ b.size())) return {};\n    const std::size_t ar = a.size() % d, br = b.size()\
    \ % d;\n    const std::size_t base = a.size() / d + b.size() / d - 1;\n    std::array<T,\
    \ 6> inf;\n    inf.fill(~T(0));\n    std::vector<std::array<T, 6>> val(d, inf);\n\
    \    for (std::size_t i = 0; i < d; ++i) for (std::size_t j = 0; j < d; ++j) {\n\
    \        const std::size_t r = i + j, extra = std::size_t(i < ar) + std::size_t(j\
    \ < br);\n        T& u = val[r % d][3 * (r / d) + extra];\n        u = std::min(u,\
    \ T(a[i] + b[j]));\n    }\n    std::vector<T> out(a.size() + b.size() - 1, ~T(0));\n\
    \    for (std::size_t k = 0; k < out.size(); ++k)\n        for (std::size_t z\
    \ = 0; z < 6; ++z)\n            if (z / 3 <= k / d && k / d < z / 3 + base + z\
    \ % 3)\n                out[k] = std::min(out[k], val[k % d][z]);\n    return\
    \ out;\n}\n\n// A periodic low/high mask is only a dispatch hint, not an assumption.\
    \ A few\n// mask deviations are fine: the residue products still use the original\
    \ costs.\ntemplate<class T>\nint low_period(const std::vector<T>& x) {\n    if\
    \ (x.size() < 512) return 0;\n    constexpr int cap = 64;\n    const T cut = *std::max_element(x.begin(),\
    \ x.end()) / 4;\n    int ones = 0;\n    std::vector<unsigned char> mask(x.size());\n\
    \    for (std::size_t i = 0; i < x.size(); ++i) ones += (mask[i] = x[i] <= cut);\n\
    \    if (ones == 0 || ones == int(x.size())) return 0;\n    if (const int d =\
    \ period(mask, cap)) return d;\n    for (int d = 2; d <= cap; ++d) {\n       \
    \ int loss = 0, low = 0, high = 0;\n        for (int r = 0; r < d; ++r) {\n  \
    \          int yes = 0, no = 0;\n            for (int i = r; i < std::min(2048,\
    \ int(x.size())); i += d)\n                (mask[i] ? yes : no)++;\n         \
    \   low += yes; high += no;\n            loss += std::min(yes, no);\n        }\n\
    \        if (4 * loss < std::min(low, high)) return d;\n    }\n    return 0;\n\
    }\n\ntemplate<class T>\nstd::vector<T> periodic_product(const std::vector<T>&\
    \ a, const std::vector<T>& b,\n                                TreeBudget* budget\
    \ = nullptr) {\n    const int pa = low_period(a);\n    if (!pa) return {};\n \
    \   const int pb = low_period(b);\n    if (!pb) return {};\n    const int d =\
    \ std::lcm(pa, pb);\n    if (d > 64) return {};\n    std::vector<std::vector<T>>\
    \ x(d), y(d);\n    const auto slice = [&](const std::vector<T>& in, std::vector<std::vector<T>>&\
    \ out) {\n        std::vector<T> base(d, ~T(0));\n        for (int r = 0; r <\
    \ d; ++r) {\n            out[r].reserve((in.size() - 1 - std::size_t(r)) / d +\
    \ 1);\n            for (std::size_t i = r; i < in.size(); i += std::size_t(d))\
    \ {\n                out[r].push_back(in[i]);\n                base[r] = std::min(base[r],\
    \ in[i]);\n            }\n        }\n        return base;\n    };\n    const auto\
    \ al = slice(a, x), bl = slice(b, y);\n    struct Task { T base; int i, j; };\n\
    \    std::vector<Task> tasks;\n    for (int i = 0; i < d; ++i) for (int j = 0;\
    \ j < d; ++j)\n        tasks.push_back({T(al[i] + bl[j]), i, j});\n    std::sort(tasks.begin(),\
    \ tasks.end(), [](const Task& x, const Task& y) { return x.base < y.base; });\n\
    \    const std::size_t len = a.size() + (b.size() - 1);\n    std::vector<std::vector<T>>\
    \ rows(d);\n    for (int r = 0; r < d; ++r) rows[r].assign((len - 1 - std::size_t(r))\
    \ / d + 1, ~T(0));\n    for (const auto& t : tasks) {\n        const auto& u =\
    \ x[t.i];\n        const auto& v = y[t.j];\n        const std::size_t n = u.size(),\
    \ m = v.size(), size = n + (m - 1);\n        const std::size_t shift = (t.i +\
    \ t.j) / d;\n        auto& row = rows[(t.i + t.j) % d];\n        std::uint64_t\
    \ work = 0;\n        for (std::size_t k = 0; k < size; ++k) if (row[k + shift]\
    \ > t.base) {\n            work += std::min(n, k + 1) - (k >= m ? k - m + 1 :\
    \ 0);\n            if (work > 12 * std::uint64_t(size)) break;\n        }\n  \
    \      if (!work) continue;\n        const auto visit = [&](std::size_t k, T val)\
    \ { row[k + shift] = std::min(row[k + shift], val); };\n        if (work <= 12\
    \ * std::uint64_t(size)) {\n            for (std::size_t k = 0; k < size; ++k)\
    \ if (row[k + shift] > t.base) {\n                const std::size_t lo = k >=\
    \ m ? k - m + 1 : 0, hi = std::min(n, k + 1);\n                T best = row[k\
    \ + shift];\n                for (std::size_t i = lo; i < hi; ++i) best = std::min(best,\
    \ T(u[i] + v[k - i]));\n                visit(k, best);\n            }\n     \
    \   } else {\n            std::vector<T> a0(n), b0(m);\n            for (std::size_t\
    \ i = 0; i < n; ++i) a0[i] = u[i] - al[t.i];\n            for (std::size_t j =\
    \ 0; j < m; ++j) b0[m - 1 - j] = v[j] - bl[t.j];\n            const auto z = pruned(a0,\
    \ b0, false, false, budget);\n            for (std::size_t k = 0; k < z.size();\
    \ ++k) visit(k, t.base + z[k]);\n        }\n    }\n    std::vector<T> c(len);\n\
    \    for (std::size_t k = 0; k < len; ++k) c[k] = rows[k % d][k / d];\n    return\
    \ c;\n}\n\ntemplate<class T>\nValues branch(Span a, Span b, const Line& s, TreeBudget*\
    \ budget = nullptr) {\n    if (a.size() > b.size()) {\n        const Line swapped{s.p,\
    \ s.q, s.blo, s.bhi, s.alo, s.ahi};\n        return branch<T>(b, a, swapped, budget);\n\
    \    }\n    auto x = residual<T>(a, s.p, s.q, s.alo), y = residual<T>(b, s.p,\
    \ s.q, s.blo);\n    auto split = affine_periodic_product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    if (a.size() >= 1024) {\n        const auto width\
    \ = std::uint64_t(a.size() + b.size());\n        auto independent = affine_periods::product(a,\
    \ b, std::min<std::uint64_t>(24'000'000, 16 * width));\n        if (!independent.empty())\
    \ return independent;\n    }\n    split = periodic_product(x, y, budget);\n  \
    \  if (split.empty()) split = periodic_low_runs::product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    const I w1=s.ahi-s.alo,w2=s.bhi-s.blo;\n    if(std::min(x.size(),y.size())>=512&&std::max(w1,w2)>384){\n\
    \        // If the wider operand spends most of its time already near its\n  \
    \      // global floor, long dense strips (and isolated upward outliers)\n   \
    \     // favor the incumbent tree. Use this only as a dispatch hint.\n       \
    \ const auto allow_stripes=[&](const Line& line,I aw,I bw){\n            const\
    \ bool first_is_wider=aw>bw;\n            const Span wide=first_is_wider?a:b;\n\
    \            const I base=first_is_wider?line.alo:line.blo;\n            const\
    \ I w=std::min(aw,bw);\n            int nearby=0;\n            for(int h=0;h<64;++h){\n\
    \                const auto i=std::size_t(I(h)*(wide.size()-1)/63);\n        \
    \        nearby+=I(wide[i])*line.q-line.p*i-base<=w;\n            }\n        \
    \    return nearby<=48;\n        };\n        if(std::min(w1,w2)>0&&std::min(w1,w2)<=96&&allow_stripes(s,w1,w2)){\n\
    \            if(auto stripe=one_width::product(x,y);!stripe.empty())return restore(stripe,s);\n\
    \        }else if(std::min(w1,w2)>96){\n            // The best shared fit can\
    \ hide a narrow individual operand.\n            // Probe each integer endpoint\
    \ slope cheaply, then verify the\n            // actual widths before selecting\
    \ any exact stripe computation.\n            const auto probe=[&](Span z)->Values\
    \ {\n                const I den=I(z.size()-1);\n                const I p=((I(z.back())-z.front())+den/2)/den;\n\
    \                if(p*s.q==s.p)return {};\n                I lo=z.front(),hi=lo;\n\
    \                for(int h=1;h<=48;++h){\n                    const auto i=std::size_t(I(h)*den/48);\n\
    \                    const I u=I(z[i])-p*i;\n                    lo=std::min(lo,u);hi=std::max(hi,u);\n\
    \                    if(hi-lo>96)return {};\n                }\n             \
    \   const auto v=profile(a,b,p,1);\n                const I u1=v.ahi-v.alo,u2=v.bhi-v.blo;\n\
    \                if(std::min(u1,u2)==0||std::min(u1,u2)>96||std::max(u1,u2)<=384||\n\
    \                   !allow_stripes(v,u1,u2))return {};\n                const\
    \ auto run=[&]<class Z>()->Values{\n                    const auto left=residual<Z>(a,v.p,v.q,v.alo),right=residual<Z>(b,v.p,v.q,v.blo);\n\
    \                    auto stripe=one_width::product(left,right);\n           \
    \         return stripe.empty()?Values{}:restore(stripe,v);\n                };\n\
    \                if(v.range()<=std::numeric_limits<std::uint32_t>::max())\n  \
    \                  return run.template operator()<std::uint32_t>();\n        \
    \        if(v.range()<=std::numeric_limits<std::uint64_t>::max())\n          \
    \          return run.template operator()<std::uint64_t>();\n                return\
    \ run.template operator()<U>();\n            };\n            if(auto stripe=probe(a);!stripe.empty())return\
    \ stripe;\n            if(auto stripe=probe(b);!stripe.empty())return stripe;\n\
    \        }\n    }\n    std::reverse(y.begin(), y.end());\n    return restore(pruned(x,\
    \ y, true, s.range() < 32767, budget), s);\n}\n} // namespace bounded_monotone_min_plus_detail\n\
    \n// Guaranteed deterministic fallback, also callable without practical front-end\
    \ probes.\ninline std::vector<__int128_t> bounded_monotone_min_plus_paper(\n \
    \       std::span<const std::int64_t> a, std::span<const std::int64_t> b) {\n\
    \    return bounded_monotone_min_plus_detail::paper_minplus::solve(a,b);\n}\n\n\
    namespace bounded_monotone_min_plus_detail {\ninline Values dispatch(Span a, Span\
    \ b, std::uint64_t max_nodes, bool* used_paper=nullptr) {\n    if (a.empty() ||\
    \ b.empty()) return {};\n    constexpr auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (a.size() > limit || b.size() > limit - a.size() + 1)\n        throw std::length_error(\"\
    min-plus result too long\");\n    const int n = int(a.size()), m = int(b.size()),\
    \ len = n + (m - 1);\n    const auto sa = shape(a), sb = shape(b);\n    if (sa.convex\
    \ && sb.convex) return convex_both(a, b);\n    if (sa.concave && sb.concave) return\
    \ concave_both(a, b);\n    if (sa.convex) return eez::daily::minplus_convex_arbitrary(a,\
    \ b);\n    if (sb.convex) return eez::daily::minplus_convex_arbitrary(b, a);\n\
    \    if (sa.drops <= 4 && sa.drops <= sb.drops) return convex_pieces(a, b);\n\
    \    if (sb.drops <= 4) return convex_pieces(b, a);\n    if (sa.concave) return\
    \ concave_arbitrary(a, b);\n    if (sb.concave) return concave_arbitrary(b, a);\n\
    \n    const Line natural{0, 1, a.front(), a.back(), b.front(), b.back()};\n  \
    \  if (std::int64_t(sa.runs) * sb.runs <= std::min<std::int64_t>(16'000'000, 32LL\
    \ * len)) {\n        if (natural.range() <= std::numeric_limits<std::uint32_t>::max())\n\
    \            return restore(plateau_product<std::uint32_t>(a, b), natural);\n\
    \        if (natural.range() <= std::numeric_limits<std::uint64_t>::max())\n \
    \           return restore(plateau_product<std::uint64_t>(a, b), natural);\n \
    \       return restore(plateau_product<U>(a, b), natural);\n    }\n\n    if (auto\
    \ z = value_dual(a, b); !z.empty()) return z;\n    if (auto z = marginal_band::product(a,\
    \ b); !z.empty()) return z;\n    // Limit data-dependent tree work across all\
    \ routes, including nested calls.\n    const auto span = std::max(std::uint64_t(a.back())-std::uint64_t(a.front()),\n\
    \                               std::uint64_t(b.back())-std::uint64_t(b.front()));\n\
    \    // Do not spend the old tree budget on endpoint-slope outliers when the\n\
    \    // deterministic tiled refinement can consume verified narrow strips.\n \
    \   if (paper_minplus::prefer_tiled_strips(a,b,span)) {\n        if (used_paper)\
    \ *used_paper=true;\n        return bounded_monotone_min_plus_paper(a,b);\n  \
    \  }\n    const auto scale = std::max<std::uint64_t>(256, paper_minplus::root_scale(span));\n\
    \    TreeBudget budget{std::min({max_nodes,std::uint64_t(n)*m,std::uint64_t(len)*scale})};\n\
    \    try {\n        if (auto z = parity_band::product(a, b, 8192, &budget); !z.empty())\
    \ return z;\n        if (auto z = affine_pieces::product(a, b); !z.empty()) return\
    \ z;\n        if (auto z = sparse_curvature::product(a, b); !z.empty()) return\
    \ z;\n\n        Line best = natural, packed = natural;\n        const I slope\
    \ = natural.range(); // sum of rises\n        for (const std::int64_t q : {1,\
    \ 2, 4, 8, 16, 64}) {\n            const I den = std::int64_t(n) + m - 2;\n  \
    \          const I p = (slope * q + den / 2) / den;\n            if (p % 2 ==\
    \ 0 && q != 1) continue; // already tried this exact line\n            const Line\
    \ v = profile(a, b, p, q);\n            if (v.range() * best.q < best.range()\
    \ * v.q) best = v;\n            if (v.range() < packed.range()) packed = v;\n\
    \        }\n        namespace ntt = eez::daily::ntt998;\n        const auto fits\
    \ = [&](I width) {\n            return std::size_t(std::min(n, m)) < ntt::mod\
    \ &&\n                   width < I(ntt::max_size / std::size_t(len)) && width\
    \ <= 16;\n        };\n        if (fits(packed.range())) {\n            if (auto\
    \ c = dense_zero_band(a, b, packed); !c.empty()) return c;\n            return\
    \ narrow_band(a, b, packed, 1);\n        }\n        const I d = lattice(a, b,\
    \ best);\n        if (d > 1 && fits(best.range() / d)) {\n            if (auto\
    \ c = dense_zero_band(a, b, best); !c.empty()) return c;\n            return narrow_band(a,\
    \ b, best, d);\n        }\n        if (auto c = few_values(a, b, best); !c.empty())\
    \ return c;\n        if (best.range() <= std::numeric_limits<std::uint32_t>::max())\
    \ return branch<std::uint32_t>(a, b, best, &budget);\n        if (best.range()\
    \ <= std::numeric_limits<std::uint64_t>::max()) return branch<std::uint64_t>(a,\
    \ b, best, &budget);\n        return branch<U>(a, b, best, &budget);\n    } catch\
    \ (const TreeBudgetExceeded&) {\n        if (used_paper) *used_paper=true;\n \
    \       return bounded_monotone_min_plus_paper(a, b);\n    }\n}\n\n} // namespace\
    \ bounded_monotone_min_plus_detail\n\n// Exact min-plus for integer nondecreasing\
    \ operands. No infinity sentinel.\ninline std::vector<__int128_t> bounded_monotone_min_plus(\n\
    \        std::span<const std::int64_t> a, std::span<const std::int64_t> b) {\n\
    \    return bounded_monotone_min_plus_detail::dispatch(a,b,std::numeric_limits<std::uint64_t>::max());\n\
    }\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/convolution/ConvexKernelMin.hpp
  - daily/algorithm/Smawk.hpp
  - daily/convolution/ntt998.hpp
  - fast/convolution/detail/BoundedMonotonePaper.hpp
  - fast/convolution/detail/BoundedMonotoneModulusScore.hpp
  - fast/convolution/detail/BoundedMonotonePaperCounts.hpp
  - fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  - fast/convolution/detail/BoundedMonotoneWork.hpp
  - fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
  - fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
  - fast/convolution/detail/BoundedMonotoneLowBand.hpp
  - fast/convolution/detail/BoundedMonotoneLowRuns.hpp
  - fast/convolution/detail/BoundedMonotoneMarginal.hpp
  - fast/convolution/detail/BoundedMonotoneOneWidth.hpp
  - fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  - fast/convolution/detail/BoundedMonotoneParity.hpp
  - fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
  - fast/convolution/detail/BoundedMonotoneValueDual.hpp
  isVerificationFile: false
  path: fast/convolution/BoundedMonotoneMinPlus.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 22:44:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/BoundedMonotoneMinPlus.hpp
layout: document
title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
---

<!-- eez:problem-statement -->
## 問題

非減少な整数列 $$a=(a_0,\ldots,a_{N-1})$$, $$b=(b_0,\ldots,b_{M-1})$$ が与えられる。
$$k=0,\ldots,N+M-2$$ について、添字和が $$k$$ となる組の値の和の最小値を求める。

$$c_k=\min_{\substack{0\le i<N,\ 0\le j<M\\ i+j=k}}(a_i+b_j).$$

例えば、2種類の予算に対する最小費用の列を、合計予算ごとの最小費用へまとめられる。
入力が非減少であっても、隣接差分が非減少（凸）とは限らない。

## 制約（適用条件）

- 要素は符号付き64ビット整数。負値・同じ値の繰り返しを許す。無限大に予約された特別な値はない。
- 両方が非空なら、出力長は符号付き32ビットの最大値以下。入力順を検査し、違反時は `std::invalid_argument`、長さの違反は `std::length_error`。
- 「有界」は主に値域が列長程度の競プロ向け入力を指す。API は値域の上限を仮定せず、全加算を厳密に扱う。
- GCC / Clang の符号付き128ビット整数拡張を使用する。AVX2 は不要。

## API

- `eez::fast::bounded_monotone_min_plus(a, b)`：`std::span<const std::int64_t>` を2本受け取り、全係数を `std::vector<__int128_t>` で返す。一方でも空なら、もう一方を検査せず空を返す。最適な組が複数あっても値だけを返す。通常はこちらを使う。
- `eez::fast::bounded_monotone_min_plus_paper(a, b)`：入力・返り値は同じ。通常 API の凸性・周期性などの特殊処理を通さず、予算付きの厳密な細分化を含む決定的な一般解法を使う。

```cpp
#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    const std::vector<std::int64_t> a{0, 2, 2, 5}, b{-1, 2, 3};
    const auto c = eez::fast::bounded_monotone_min_plus(a, b);
    assert((c == std::vector<__int128_t>{-1, 1, 1, 4, 5, 8}));
}
```

## 計算量

$$L=N+M$$、$$V=\max(a_{N-1}-a_0,b_{M-1}-b_0)$$ とする（非空の場合）。

| 入力の構造 | 時間 |
|---|---:|
| 一方が凸、両方が凹、または一方に隣接差分の減少が4回以下 | $$O(L)$$ |
| 一方が凹 | $$O(L\log L)$$ |
| 同値の連続区間がそれぞれ $$R_a,R_b$$ 個 | 採用時に $$O(L+R_aR_b)$$ |
| 値の幅が小さく、片側の値ごとの出現回数が増える箇所が4か所以下 | 採用時に $$O(L+V_a+V_b)$$ |
| 共通の傾きを除いた残差の値域または値の種類が小さい | 採用時に $$O(LW\log(LW))$$ |
| 残差が共通周期 $$D$$ で繰り返す | 採用時に $$O(L+D^2)$$ |
| 隣接差分がそれぞれ周期 $$P,Q$$ で繰り返す（$$N=M$$） | 採用時に $$O(L+PQ)$$ |
| 等差な区間がそれぞれ $$P_a,P_b$$ 個 | 採用時に $$O(L\log L+P_aP_b\log^2 L)$$ |
| 一般の非減少列 | 決定的 $$\widetilde O(L\sqrt{V+1}\,(V+2)^{o(1)})$$ |
| 特に $$V=O(L)$$ | 決定的 $$L^{3/2+o(1)}$$ |

$$W$$ は NTT の1出力添字に割り当てる係数数。残差の幅を使う場合は、共通の格子幅で割った2本の残差の幅の和に1を足したもの。
残差の種類を使う場合は2本の種類数の積。
NTT 経路は $$W\le17$$ とライブラリの変換長上限を満たす場合だけ選ぶ。凸・凹・連続区間・共通周期の経路では、出力を含めて $$O(L)$$ 領域。
隣接差分の周期を使う場合も、出力を含めて $$O(L)$$ 領域。長さが異なるときは $$N\le M$$ として、
両端の計算 $$O(L+P\min(Q,N))$$ に加え、中央で長い側の周期を使うなら $$O(\min(N,Q)Q)$$、
短い側の周期を使うなら $$O(P(M-N))$$。片側だけ周期がある場合は、もう片方の周期に列長を代入し、周期がある側の中央の方法だけを使う。
$$V_a,V_b$$ はそれぞれの最大値と最小値の差。出現回数の経路は、各最小値の回数を除いて値の昇順に並べ、途中の欠けた値は0回として調べる。採用時は $$O(L+V_a+V_b)$$ 領域。
狭い残差の NTT は $$O(LW)$$、枝刈り木は $$O(L\log \min(N,M))$$、一般解法は $$O(L\log(V+2))$$ 領域。先に試す特殊経路にも作業量の上限があり、木の探索予算を使い切れば途中結果を捨てて一般解法へ切り替える。

## アルゴリズム

- 同値の連続区間では右端どうしの組だけを記録する。単調性から、添字和が大きい組を小さい添字和へ詰めれば費用は増えない。そのため添字和の右から最小値を取ると元の畳み込みになる。
- 共通の有理傾き $$p/q$$ を引く。$$q(a_i+b_j)-p(i+j)$$ の最小化は固定した添字和で元と同じ。残差が小さければ、添字和と残差和を1本の多項式に符号化して NTT。係数は組数で、法未満の場合だけ使うので、ゼロ判定に衝突はない。値の種類が少ない場合は和ではなく値の組に別々の係数を割り当てる。最小残差の対が多い場合は、まず二値の NTT で確定できる添字を判定し、残りが少なければ直接計算する。
- 一般経路では同じ残差で二分ブロックを作り、各ブロックの両側の残差の最小値の和を下界にする。既知の実行可能値を改善しないブロックだけを飛ばす。残差のゼロ同士の組や、値の小さい候補対だけを先に計算し、最小値を確定できた添字は探索を省く。共通周期が明確なら、剰余類ごとに候補をまとめる。いずれも候補を取りこぼさない。
- 一方が凹なら有効な添字帯の極大な二分行区間を使う。各長方形内では列順を逆にすると Monge。行区間・列区間の長さの総和が $$O(L\log L)$$ になるので、それぞれに SMAWK を適用する。

### 値の出現回数が偏る入力

値の上限から選べる最大の添字を使う。例えば $$a_i-a_0\le x$$ を満たす最大の添字を $$u_a(x)$$ とすると、合計予算 $$t$$ で選べる最大の添字和は $$\max_{x+y=t}(u_a(x)+u_b(y))$$。さらに小さい添字和にも、使った添字を小さくすれば到達できる。各添字和に必要な最小の予算を逆に求めると、元の畳み込みになる。

$$u_a,u_b$$ を逆順にして引き算で補うと、最大化を min-plus に直せる。この列の隣接差分は、値ごとの出現回数を逆順に並べたもの。片方が凸、または少数の凸区間に分かれる場合は、既存の凸 min-plus を使う。値域が大きい場合や形状が合わない場合は、従来の方法を使う。

### 小さい残差・周期のある入力

- 隣接差分自体が周期的なら、2本の傾きは異なってもよい。周期 $$P,Q$$ に対する増分を $$u,v$$ とすると、両端では最初の周期内にある組と、既知の係数から $$P$$ 添字進めて $$u$$ を足す組、または $$Q$$ 添字進めて $$v$$ を足す組の最小値を取る。後ろ側では列を逆にする。長さが異なるときの中央では、短い側の全添字が使える。片側の傾きを除いて、周期上の巡回畳み込みか剰余類ごとの区間最小値を使う。周期は全体で確認し、見積もった仕事量が大きければ従来経路に戻す。
- 出力添字を連続区間に分け、各区間で列挙する残差和の上限を決める。入力の同じ幅の2区間から出る添字和は、高々2個の出力区間にまたがる。値ごとの出現回数を使って両区間の候補数を多めに数え、列挙の上限を超えないようにする。上限以下の組をすべて調べて値が見つかった添字は、その値で確定する。他の添字は従来の枝刈りでも調べる。
- 同じ小さな残差が等間隔の添字に現れる場合は、反対側の列を剰余類に分け、区間最小値で候補を求める。2本の周期が異なっても最小公倍数で分割する必要はない。抜けた添字は候補にしない。両方とも大きい残差の組で改善し得る添字だけ最後に調べる。追加の計算が設定した上限を超える場合は、従来の厳密経路へ戻る。
- 片側だけにこの構造がある場合も、相手に周期を仮定せず処理できる。相手の最小値を取る添字が少なければ、それらの組も先に確認する。残りの候補の下界で答えが確定しない場合は、計算量の上限つきで元の組を調べる。

### 2本の増分の範囲がほぼ分かれる入力

ある出力添字 $$k$$ について、$$i+j=k$$ を保って $$i$$ を $$d$$ 増やし、$$j$$ を $$d$$ 減らす。値が下がるには、左の $$d$$ 個分の増分が右より小さい必要がある。そこで境界値を一つ選び、左の増分が境界値未満の箇所と、右の増分が境界値を超える箇所だけを調べる。各剰余類の最初の組も含めると、この候補の集合に必ず最小値を与える組がある。$$d=1,2,4$$ を試すため、隣接差分の範囲が重なっていても、複数個分の増分で分かれていれば高速化できる。

例外がそれぞれ $$E_a,E_b$$ 箇所なら、採用時は $$O(L+E_aM+E_bN)$$ 時間・$$O(L)$$ 領域。平均の傾きが近い場合や、例外が多く計算量の上限を超える場合は、従来の厳密経路を使う。

### 片方の残差の値域だけが狭い入力

同じ傾きを引いたあとの残差の幅が、片方だけで $$W_s$$ 以下のときは、もう片方の周期を仮定せず高速化できる。もう片方の接頭最小値で候補を区間に分け、各区間を直接走査するか、残差和を符号化して NTT で求める。[Hajiaghayi・Mittal・Seddighin（§5.2）](https://arxiv.org/html/2610.10503v1#S5.SS2) に基づく。採用した区間法の計算量は $$O(L(W_s+1)\log L)$$。NTT の長さや計算量の上限を超える場合は、従来の厳密経路を使う。

### 大小の増分が交互に並ぶ入力

2本とも、偶数添字から奇数添字への増分が、相手の奇数添字から次の偶数添字への増分以上とする。添字和が偶数のとき、奇数同士の組は、一方を次の偶数、もう一方を前の偶数に動かしても値が増えない。末尾同士で動かせない組だけは直接処理する。

添字和が奇数のときは、偶数同士の組からどちらか一方を次の奇数に進める。選べる増分のうち小さいものを使えばよい。偶数・奇数の答えを同じ探索で更新し、両方を改善できないブロックを省く。増分の条件は全体で確かめ、狭い型に安全に収まらない場合は従来の方法を使う。一般の最悪計算量は変わらない。

### 等差な区間が少ない入力

各列を、隣接差分が一定の区間に分ける。二区間を固定すると、添字和が増える際は、傾きの小さい方の添字を先に進めるのが最適。各区間対から得られる高々2本の直線を、使える添字和の範囲にだけ登録する。全区間対の最小値を区間 Li Chao 木で求める。採用時の領域は $$O(L+P_aP_b)$$。区間対が多い場合は従来の方法に戻す。

### 2階差分の例外が少ない入力

添字和 $$i+j=k$$ を固定する。両端以外で最小値を与える最も左の組では、一つ前の値が真に大きく、一つ後の値も小さくない。したがって、その点での2階差分 $$\Delta^2 a_i+\Delta^2 b_j$$ は正になる。

境界値 $$t$$ を選び、$$\Delta^2 a_i>t$$ となる左の添字と、$$\Delta^2 b_j>-t$$ となる右の添字を集める。両端と、集めた添字を片方に持つ組だけで厳密な最小値が求まる。該当箇所がそれぞれ $$E_a,E_b$$ 個なら、採用時は $$O(L+E_aM+E_bN)$$ 時間・$$O(L)$$ 領域。例外が多い場合は、列挙を始めず従来の厳密経路に戻る。

### 残差の和が狭い入力

2本に共通の一次式を引くと、添字和が同じ組の大小関係は変わらない。残差をそれぞれ非負にしたあと、2本の残差の上端の和が $$2^{15}-1$$ 未満なら、両列の長さが8192以上100万以下で、長い方が短い方の8倍以下なら、SSE2 を有効にした場合に、残差と探索表を16ビットで保持する探索を選べる。AVX2 や AVX-512BW が有効なら、さらに多くの出力を同時に処理する。

近接する添字和について、全出力で有効な添字区間を一緒に探索する。区間の下界が、その出力の現在の候補を改善できない場合だけ省く。区間の端、先に確定した答え、16ビットに収まらない場合も従来と同じ厳密解を返す。定数倍と領域使用量を減らす経路で、一般の最悪計算量は変わらない。

### 一般の有界単調入力：決定的フォールバック

各列から先頭の値を引き、非負にしてから上位ビットから順に畳み込みを求める。両列を2で切り捨て除算したときの結果を $$C'$$ とすると、新しい答えは $$2C'_k, 2C'_k+1, 2C'_k+2$$ のいずれかである。

**数ビットをまとめて確定する。** 両列を $$h$$ で切り捨て除算したときの答えが $$C'$$ なら、元の答えは $$hC'_k\le C_k\le hC'_k+2(h-1)$$ を満たす。ここで $$h$$ は2の冪。32個の連続出力をまとめ、各入力から共通の有理傾きを引いた整数残差で比較する。ある区間での左残差の最小値と、対応し得る右残差の最小値の和は、全候補の下界になる。どの未確定出力も改善できない区間だけ飛ばし、葉では候補の加算と最小値を一括計算する。下界に達した出力はその場で確定する。

32ビット加算の安全性は符号付き128ビットで先に検査する。x86 は実行時に AVX2 と移植用ループを選択。範囲外・予算超過ではこの経路の途中結果を使わず、下の合同式の検査へ進む。入力末尾などに少数の大きな段差がある場合、通常 API も、両列の全体が少数の細い一次式の帯に入ることを確認すればこちらを先に試す。

**候補の検査。** 候補値を $$T_k$$ とする。法 $$Q$$ で $$a_i+b_j\equiv T_k$$ となる組を数え、そのうち実際の和が違う組を引く。残りが正なら、その値を与える組が存在する。係数は組数の上限より大きい法で扱い、大きい変換では値方向を一周波数ずつ処理する。乱数・ハッシュ衝突による誤答はない。2候補の個数だけ求めれば3番目は自動的に決まる。組数が予算内なら小整数の剰余を複数レーンで走査し、多い場合は巡回 NTT などでまとめて数える。998244353 上の NTT は回転因子用の乗算定数を前計算する。

**偽の組をまとめる。** 添字和 $$k$$ を固定し、$$\lfloor a_i/b\rfloor$$ と $$\lfloor b_{k-i}/b\rfloor$$ が両方とも一定な区間に分割する（ここで $$b$$ は2の冪の区間幅）。区間の先頭での差を $$\Delta=a_i+b_{k-i}-T_k$$ とする。$$\Delta$$ が0でない $$Q$$ の倍数から $$4b$$ より離れていれば、その区間内には偽の組はない。残った区間だけを半分の幅で細分する。子は3区間以下で、幅1では全要素が同じ値の和を持つため、偽の組を区間長だけまとめて引ける。

**法の選び方と上界。** 値域を $$v$$、$$D=\Theta(\sqrt{v+1})$$ とする。まず固定の法を仕事量 $$O(LD)$$ の区間探索予算で試す。超過時は、[Jin・Park・Saha・Xu（ICALP 2026）](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ICALP.2026.119) の「小さい素数を一つずつ選んで法を作る」手法を、上の二進細分に適用する。

- 幅 $$b\le D$$ の各区間の先頭・各候補について、$$|r|\le4b$$ かつ $$Q\mid(\Delta-r)$$ となる整数 $$r$$ の個数を合計し、$$S(Q)$$ とする。先頭は「左列の区間の始点、または右列の区間の終点」であり、2回の多項式積でまとめて数えられる（全組から、どちらにも該当しない組を引く）。
- $$\Delta=r$$ の寄与 $$Z$$ は $$Q$$ によらない。偽の候補を含み得る区間の個数は $$S(Q)-Z$$ 以下。$$Q=1$$ のとき、幅 $$b$$ の区間は対角線ごとに $$O(1+v/b)$$ 個なので、$$S(1)=O(L(v+1)\log(v+2))$$。
- $$R=2^{\Theta(\sqrt{\log(v+2)})}$$ として、候補素数 $$p\in[R,2R]$$ のうち $$S(Qp)$$ が最小のものを選ぶ。生き残った非零整数 $$(\Delta-r)/Q$$ の大きさは $$O(v+1)$$ で、この区間内の素因数は $$O(\log(v+2)/\log R)$$ 個に限られる。したがって平均値から、偽の寄与は各回 $$O(\log(v+2)/R)$$ 倍以下となる。同じ素数を再び選んでもこの議論は変わらない。
- 積が $$D/(2R)$$ を超えたら終了する（積は $$D$$ 以下）。反復回数は $$O(\sqrt{\log(v+2)})$$。最終的な偽の寄与と法選択コストはともに、対数因子を除き $$L\sqrt{v+1}\exp(O(\sqrt{\log(v+2)}\log\log(v+3)))$$ 以下。粗い初期区間は $$O(L(1+v/D))$$ 個である。入力の上位ビットごとの反復も対数因子に収まる。

値域に比べて片側が短い場合と、全組の直接計算がこの上界内に収まる場合は、乗数の大きい法選択をせずに直接計算できる。任意の符号付き64ビット入力で $$L^{3/2+o(1)}$$ を保証するのではなく、**これは値域が $$O(L)$$ のときの決定的最悪計算量**である。両方が非減少という条件だけで準線形、あるいは20万要素で常に1秒以内、という意味ではない。既知の [Chi・Duan・Xie・Zhang（STOC 2022）](https://arxiv.org/abs/2204.04500) や [Bringmann・Dürr・Polak（ESA 2024）](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ESA.2024.33) の乱択**期待**時間とは区別する。Library Checker の凸・凹 min-plus convolution とも入力条件が異なる。

### 実測上の使い分け

元の大きさ・API ごとに分けて測る。下表は CPU 1 コア、GCC `-O2`。秒数は関数本体の CPU 時間で、出力の検算は含めない。

| 入力 | API | 変更前 (#422) | 変更後 |
|---|---|---:|---:|
| 不規則な増分、2,048 × 2,048 | `_paper` | 0.170 秒 | 0.0018 秒 |
| 同じ生成法、4,096 × 4,096 | `_paper` | 0.487 秒 | 0.0051 秒 |
| 同じ生成法、8,192 × 8,192 | `_paper` | 1.92 秒 | 0.013 秒 |
| 末尾 1/8 に大きな段差、16,384 × 16,384 | 通常 API | 21.7 秒 | 0.033 秒 |
| 不規則な増分、200,000 × 199,997、各列の値域 200,000 | `_paper` | 12 秒の実時間上限で打ち切り | 0.15 秒の計測例 |
| 末尾 1/8 に大きな段差、200,000 × 200,000 | 通常 API | このサイズの比較値なし | 0.11 秒の計測例 |

小さい3例は同じ CPU・入力での中央値。16,384 の段差の例は明示的に SIMD を無効化し、変更前1回・変更後3回の中央値で比較した。20万の2行は実行時 AVX2 が利用可能な環境での別計測。

追試には [ベンチマーク](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/bounded_monotone_paper.cpp) を同じコンパイラ・フラグで新旧ヘッダに対してビルドする。`200000 199997 irregular 278351 paper` と `200000 200000 jump 278351 default` が表の入力。各実行で137本の対角線を直接計算し、32個の値の境界も独立に検算する。入力形状に依存した実測であり、任意の20万要素での1秒保証ではない。
