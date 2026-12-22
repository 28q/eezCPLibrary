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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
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
    \    return out;\n}\n}\n#line 6 \"fast/convolution/BoundedMonotoneMinPlus.hpp\"\
    \n#include <array>\n#line 14 \"fast/convolution/BoundedMonotoneMinPlus.hpp\"\n\
    #include <utility>\n#line 16 \"fast/convolution/BoundedMonotoneMinPlus.hpp\"\n\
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
    \ a.size());\n    return out;\n}\n\ntemplate<class T>\nstd::vector<T> plateau_product(Span\
    \ a, Span b) {\n    const auto pack = [](Span v) {\n        std::vector<std::pair<int,\
    \ T>> out;\n        for (int i = 0; i < int(v.size()); ++i)\n            if (i\
    \ + 1 == int(v.size()) || v[i] != v[i + 1])\n                out.emplace_back(i,\
    \ T(I(v[i]) - v[0]));\n        return out;\n    };\n    auto x = pack(a), y =\
    \ pack(b);\n    if (x.size() > y.size()) x.swap(y);\n    std::vector<T> c(a.size()\
    \ + b.size() - 1, ~T(0));\n    for (const auto& [i, u] : x) for (const auto& [j,\
    \ v] : y)\n        c[i + j] = std::min(c[i + j], T(u + v));\n    for (int k =\
    \ int(c.size()) - 1; k > 0; --k) c[k - 1] = std::min(c[k - 1], c[k]);\n    return\
    \ c;\n}\n\nstruct Line {\n    I p;\n    std::int64_t q;\n    I alo, ahi, blo,\
    \ bhi;\n    I range() const { return (ahi - alo) + (bhi - blo); }\n};\n\ninline\
    \ Line profile(Span a, Span b, I p, std::int64_t q) {\n    auto band = [=](Span\
    \ x) {\n        I lo = I(x.front()) * q, hi = lo, shift = 0;\n        for (const\
    \ auto v : x) {\n            const I r = I(v) * q - shift;\n            lo = std::min(lo,\
    \ r);\n            hi = std::max(hi, r);\n            shift += p;\n        }\n\
    \        return std::pair{lo, hi};\n    };\n    const auto [al, ah] = band(a);\n\
    \    const auto [bl, bh] = band(b);\n    return {p, q, al, ah, bl, bh};\n}\n\n\
    template<class T>\nstd::vector<T> residual(Span a, I p, std::int64_t q, I lo)\
    \ {\n    std::vector<T> out(a.size());\n    I shift = lo;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n        out[i] = T(I(a[i]) * q - shift);\n    \
    \    shift += p;\n    }\n    return out;\n}\n\ntemplate<class T>\nValues restore(const\
    \ std::vector<T>& c, const Line& s) {\n    Values out(c.size());\n    I base =\
    \ s.alo + s.blo;\n    for (std::size_t k = 0; k < c.size(); ++k) {\n        out[k]\
    \ = (base + I(c[k])) / s.q;\n        base += s.p;\n    }\n    return out;\n}\n\
    \ninline I gcd(I a, I b) {\n    while (b != 0) {\n        const I r = a % b;\n\
    \        a = b;\n        b = r;\n    }\n    return a;\n}\n\ninline I lattice(Span\
    \ a, Span b, const Line& s) {\n    I d = gcd(s.ahi - s.alo, s.bhi - s.blo);\n\
    \    const auto collect = [&](Span x, I lo) {\n        I shift = lo;\n       \
    \ for (const std::int64_t v : x) {\n            if (d == 1) break;\n         \
    \   d = gcd(d, I(v) * s.q - shift);\n            shift += s.p;\n        }\n  \
    \  };\n    if (d) {\n        collect(a, s.alo);\n        collect(b, s.blo);\n\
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
    \ pruned(const std::vector<T>& a, const std::vector<T>& reversed_b) {\n    const\
    \ int n = int(a.size()), m = int(reversed_b.size()), len = n + (m - 1);\n    if\
    \ (std::all_of(a.begin(), a.end(), [](T x) { return x == 0; }))\n        return\
    \ constant_product(reversed_b, a.size(), true);\n    if (std::all_of(reversed_b.begin(),\
    \ reversed_b.end(), [](T x) { return x == 0; }))\n        return constant_product(a,\
    \ reversed_b.size(), false);\n    if (std::min(n, m) <= 48) {\n        auto b\
    \ = reversed_b;\n        std::reverse(b.begin(), b.end());\n        return a.size()\
    \ <= b.size() ? direct(a, b) : direct(b, a);\n    }\n    const auto zero = zero_hits(a,\
    \ reversed_b);\n    const auto [seed, cutoff] = small_band_seed(a, reversed_b,\
    \ !zero.empty());\n    constexpr int log_block = 4;\n    constexpr int block =\
    \ 1 << log_block;\n    const int levels = int(std::bit_width(unsigned(std::min(n,\
    \ m)))) - log_block;\n    using Row = std::vector<T>;\n    std::vector<Row> amin(std::size_t(levels),\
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
    \ zero[k]) continue;\n        if (!seed.empty() && seed[k] <= cutoff) { c[k] =\
    \ seed[k]; continue; }\n        const int offset = m - 1 - k;\n        const int\
    \ lo = std::max(0, -offset), hi = std::min(n, k + 1);\n        int pos = std::clamp(prev,\
    \ lo, hi - 1);\n        const T* br = reversed_b.data() + std::max(0, offset);\n\
    \        const int corr = std::min(0, offset);\n        // Use only valid indexes;\
    \ never form a pointer before the allocation.\n        const auto term = [&](int\
    \ i) { return T(a[i] + br[i + corr]); };\n        T best = term(pos);\n      \
    \  if (!seed.empty()) best = std::min(best, seed[k]);\n        const auto visit\
    \ = [&](int i) {\n            const T d = term(i);\n            if (d < best)\
    \ best = d, pos = i;\n        };\n        if (pos + 1 < hi) visit(pos + 1);\n\
    \        visit(lo);\n        visit(hi - 1);\n\n        const auto lower = [&](int\
    \ level, int i) {\n            return T(amin[level][i >> (log_block + level)]\
    \ + bmin[level][i + offset]);\n        };\n        const auto search = [&](auto&&\
    \ self, int s, int i, T bound) -> void {\n            if (bound >= best) return;\n\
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
    \ i < hi; ++i) visit(i);\n        c[k] = best;\n        prev = pos;\n    }\n \
    \   return c;\n}\n\ntemplate<class T>\nint period(const std::vector<T>& x, int\
    \ cap) {\n    std::vector<int> pi(x.size());\n    for (int i = 1; i < int(x.size());\
    \ ++i) {\n        int j = pi[i - 1];\n        while (j && x[i] != x[j]) j = pi[j\
    \ - 1];\n        pi[i] = j + int(x[i] == x[j]);\n    }\n    const int d = int(x.size())\
    \ - pi.back();\n    return d <= cap ? d : 0;\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ affine_periodic_product(const std::vector<T>& a, const std::vector<T>& b) {\n\
    \    if (std::min(a.size(), b.size()) < 512) return {};\n    const int pa = period(a,\
    \ 512);\n    if (!pa) return {};\n    const int pb = period(b, 512);\n    if (!pb)\
    \ return {};\n    const std::size_t d = std::size_t(std::lcm(pa, pb));\n    if\
    \ (d > 512 || d > std::min(a.size(), b.size())) return {};\n    const std::size_t\
    \ ar = a.size() % d, br = b.size() % d;\n    const std::size_t base = a.size()\
    \ / d + b.size() / d - 1;\n    std::array<T, 6> inf;\n    inf.fill(~T(0));\n \
    \   std::vector<std::array<T, 6>> val(d, inf);\n    for (std::size_t i = 0; i\
    \ < d; ++i) for (std::size_t j = 0; j < d; ++j) {\n        const std::size_t r\
    \ = i + j, extra = std::size_t(i < ar) + std::size_t(j < br);\n        T& u =\
    \ val[r % d][3 * (r / d) + extra];\n        u = std::min(u, T(a[i] + b[j]));\n\
    \    }\n    std::vector<T> out(a.size() + b.size() - 1, ~T(0));\n    for (std::size_t\
    \ k = 0; k < out.size(); ++k)\n        for (std::size_t z = 0; z < 6; ++z)\n \
    \           if (z / 3 <= k / d && k / d < z / 3 + base + z % 3)\n            \
    \    out[k] = std::min(out[k], val[k % d][z]);\n    return out;\n}\n\n// A periodic\
    \ low/high mask is only a dispatch hint, not an assumption. A few\n// mask deviations\
    \ are fine: the residue products still use the original costs.\ntemplate<class\
    \ T>\nint low_period(const std::vector<T>& x) {\n    if (x.size() < 512) return\
    \ 0;\n    constexpr int cap = 64;\n    const T cut = *std::max_element(x.begin(),\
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
    \ a, const std::vector<T>& b) {\n    const int pa = low_period(a);\n    if (!pa)\
    \ return {};\n    const int pb = low_period(b);\n    if (!pb) return {};\n   \
    \ const int d = std::lcm(pa, pb);\n    if (d > 64) return {};\n    std::vector<std::vector<T>>\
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
    \ b0);\n            for (std::size_t k = 0; k < z.size(); ++k) visit(k, t.base\
    \ + z[k]);\n        }\n    }\n    std::vector<T> c(len);\n    for (std::size_t\
    \ k = 0; k < len; ++k) c[k] = rows[k % d][k / d];\n    return c;\n}\n\ntemplate<class\
    \ T>\nValues branch(Span a, Span b, const Line& s) {\n    if (a.size() > b.size())\
    \ {\n        const Line swapped{s.p, s.q, s.blo, s.bhi, s.alo, s.ahi};\n     \
    \   return branch<T>(b, a, swapped);\n    }\n    auto x = residual<T>(a, s.p,\
    \ s.q, s.alo), y = residual<T>(b, s.p, s.q, s.blo);\n    auto split = affine_periodic_product(x,\
    \ y);\n    if (split.empty()) split = periodic_product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    std::reverse(y.begin(), y.end());\n    return\
    \ restore(pruned(x, y), s);\n}\n} // namespace bounded_monotone_min_plus_detail\n\
    \n// Exact min-plus for integer nondecreasing operands. No infinity sentinel.\n\
    inline std::vector<__int128_t> bounded_monotone_min_plus(\n        std::span<const\
    \ std::int64_t> a, std::span<const std::int64_t> b) {\n    using namespace bounded_monotone_min_plus_detail;\n\
    \    if (a.empty() || b.empty()) return {};\n    constexpr auto limit = std::size_t(std::numeric_limits<int>::max());\n\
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
    \       return restore(plateau_product<U>(a, b), natural);\n    }\n\n    Line\
    \ best = natural, packed = natural;\n    const I slope = natural.range(); // sum\
    \ of rises\n    for (const std::int64_t q : {1, 2, 4, 8, 16, 64}) {\n        const\
    \ I den = std::int64_t(n) + m - 2;\n        const I p = (slope * q + den / 2)\
    \ / den;\n        if (p % 2 == 0 && q != 1) continue; // already tried this exact\
    \ line\n        const Line v = profile(a, b, p, q);\n        if (v.range() * best.q\
    \ < best.range() * v.q) best = v;\n        if (v.range() < packed.range()) packed\
    \ = v;\n    }\n    namespace ntt = eez::daily::ntt998;\n    const auto fits =\
    \ [&](I width) {\n        return std::size_t(std::min(n, m)) < ntt::mod &&\n \
    \              width < I(ntt::max_size / std::size_t(len)) && width <= 16;\n \
    \   };\n    if (fits(packed.range())) {\n        if (auto c = dense_zero_band(a,\
    \ b, packed); !c.empty()) return c;\n        return narrow_band(a, b, packed,\
    \ 1);\n    }\n    const I d = lattice(a, b, best);\n    if (d > 1 && fits(best.range()\
    \ / d)) {\n        if (auto c = dense_zero_band(a, b, best); !c.empty()) return\
    \ c;\n        return narrow_band(a, b, best, d);\n    }\n    if (auto c = few_values(a,\
    \ b, best); !c.empty()) return c;\n    if (best.range() <= std::numeric_limits<std::uint32_t>::max())\
    \ return branch<std::uint32_t>(a, b, best);\n    if (best.range() <= std::numeric_limits<std::uint64_t>::max())\
    \ return branch<std::uint64_t>(a, b, best);\n    return branch<U>(a, b, best);\n\
    }\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/BoundedMonotoneMinPlus.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/BoundedMonotoneMinPlus.hpp.html\n\
    #include \"../../daily/convolution/ConvexKernelMin.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    namespace bounded_monotone_min_plus_detail {\n\nusing I = __int128_t;\nusing U\
    \ = __uint128_t;\nusing Span = std::span<const std::int64_t>;\nusing Values =\
    \ std::vector<I>;\n\nstruct Shape {\n    bool convex = true;\n    bool concave\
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
    \  }\n    consume(l, a.size());\n    return out;\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ plateau_product(Span a, Span b) {\n    const auto pack = [](Span v) {\n    \
    \    std::vector<std::pair<int, T>> out;\n        for (int i = 0; i < int(v.size());\
    \ ++i)\n            if (i + 1 == int(v.size()) || v[i] != v[i + 1])\n        \
    \        out.emplace_back(i, T(I(v[i]) - v[0]));\n        return out;\n    };\n\
    \    auto x = pack(a), y = pack(b);\n    if (x.size() > y.size()) x.swap(y);\n\
    \    std::vector<T> c(a.size() + b.size() - 1, ~T(0));\n    for (const auto& [i,\
    \ u] : x) for (const auto& [j, v] : y)\n        c[i + j] = std::min(c[i + j],\
    \ T(u + v));\n    for (int k = int(c.size()) - 1; k > 0; --k) c[k - 1] = std::min(c[k\
    \ - 1], c[k]);\n    return c;\n}\n\nstruct Line {\n    I p;\n    std::int64_t\
    \ q;\n    I alo, ahi, blo, bhi;\n    I range() const { return (ahi - alo) + (bhi\
    \ - blo); }\n};\n\ninline Line profile(Span a, Span b, I p, std::int64_t q) {\n\
    \    auto band = [=](Span x) {\n        I lo = I(x.front()) * q, hi = lo, shift\
    \ = 0;\n        for (const auto v : x) {\n            const I r = I(v) * q - shift;\n\
    \            lo = std::min(lo, r);\n            hi = std::max(hi, r);\n      \
    \      shift += p;\n        }\n        return std::pair{lo, hi};\n    };\n   \
    \ const auto [al, ah] = band(a);\n    const auto [bl, bh] = band(b);\n    return\
    \ {p, q, al, ah, bl, bh};\n}\n\ntemplate<class T>\nstd::vector<T> residual(Span\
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
    \ pruned(const std::vector<T>& a, const std::vector<T>& reversed_b) {\n    const\
    \ int n = int(a.size()), m = int(reversed_b.size()), len = n + (m - 1);\n    if\
    \ (std::all_of(a.begin(), a.end(), [](T x) { return x == 0; }))\n        return\
    \ constant_product(reversed_b, a.size(), true);\n    if (std::all_of(reversed_b.begin(),\
    \ reversed_b.end(), [](T x) { return x == 0; }))\n        return constant_product(a,\
    \ reversed_b.size(), false);\n    if (std::min(n, m) <= 48) {\n        auto b\
    \ = reversed_b;\n        std::reverse(b.begin(), b.end());\n        return a.size()\
    \ <= b.size() ? direct(a, b) : direct(b, a);\n    }\n    const auto zero = zero_hits(a,\
    \ reversed_b);\n    const auto [seed, cutoff] = small_band_seed(a, reversed_b,\
    \ !zero.empty());\n    constexpr int log_block = 4;\n    constexpr int block =\
    \ 1 << log_block;\n    const int levels = int(std::bit_width(unsigned(std::min(n,\
    \ m)))) - log_block;\n    using Row = std::vector<T>;\n    std::vector<Row> amin(std::size_t(levels),\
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
    \ zero[k]) continue;\n        if (!seed.empty() && seed[k] <= cutoff) { c[k] =\
    \ seed[k]; continue; }\n        const int offset = m - 1 - k;\n        const int\
    \ lo = std::max(0, -offset), hi = std::min(n, k + 1);\n        int pos = std::clamp(prev,\
    \ lo, hi - 1);\n        const T* br = reversed_b.data() + std::max(0, offset);\n\
    \        const int corr = std::min(0, offset);\n        // Use only valid indexes;\
    \ never form a pointer before the allocation.\n        const auto term = [&](int\
    \ i) { return T(a[i] + br[i + corr]); };\n        T best = term(pos);\n      \
    \  if (!seed.empty()) best = std::min(best, seed[k]);\n        const auto visit\
    \ = [&](int i) {\n            const T d = term(i);\n            if (d < best)\
    \ best = d, pos = i;\n        };\n        if (pos + 1 < hi) visit(pos + 1);\n\
    \        visit(lo);\n        visit(hi - 1);\n\n        const auto lower = [&](int\
    \ level, int i) {\n            return T(amin[level][i >> (log_block + level)]\
    \ + bmin[level][i + offset]);\n        };\n        const auto search = [&](auto&&\
    \ self, int s, int i, T bound) -> void {\n            if (bound >= best) return;\n\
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
    \ i < hi; ++i) visit(i);\n        c[k] = best;\n        prev = pos;\n    }\n \
    \   return c;\n}\n\ntemplate<class T>\nint period(const std::vector<T>& x, int\
    \ cap) {\n    std::vector<int> pi(x.size());\n    for (int i = 1; i < int(x.size());\
    \ ++i) {\n        int j = pi[i - 1];\n        while (j && x[i] != x[j]) j = pi[j\
    \ - 1];\n        pi[i] = j + int(x[i] == x[j]);\n    }\n    const int d = int(x.size())\
    \ - pi.back();\n    return d <= cap ? d : 0;\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ affine_periodic_product(const std::vector<T>& a, const std::vector<T>& b) {\n\
    \    if (std::min(a.size(), b.size()) < 512) return {};\n    const int pa = period(a,\
    \ 512);\n    if (!pa) return {};\n    const int pb = period(b, 512);\n    if (!pb)\
    \ return {};\n    const std::size_t d = std::size_t(std::lcm(pa, pb));\n    if\
    \ (d > 512 || d > std::min(a.size(), b.size())) return {};\n    const std::size_t\
    \ ar = a.size() % d, br = b.size() % d;\n    const std::size_t base = a.size()\
    \ / d + b.size() / d - 1;\n    std::array<T, 6> inf;\n    inf.fill(~T(0));\n \
    \   std::vector<std::array<T, 6>> val(d, inf);\n    for (std::size_t i = 0; i\
    \ < d; ++i) for (std::size_t j = 0; j < d; ++j) {\n        const std::size_t r\
    \ = i + j, extra = std::size_t(i < ar) + std::size_t(j < br);\n        T& u =\
    \ val[r % d][3 * (r / d) + extra];\n        u = std::min(u, T(a[i] + b[j]));\n\
    \    }\n    std::vector<T> out(a.size() + b.size() - 1, ~T(0));\n    for (std::size_t\
    \ k = 0; k < out.size(); ++k)\n        for (std::size_t z = 0; z < 6; ++z)\n \
    \           if (z / 3 <= k / d && k / d < z / 3 + base + z % 3)\n            \
    \    out[k] = std::min(out[k], val[k % d][z]);\n    return out;\n}\n\n// A periodic\
    \ low/high mask is only a dispatch hint, not an assumption. A few\n// mask deviations\
    \ are fine: the residue products still use the original costs.\ntemplate<class\
    \ T>\nint low_period(const std::vector<T>& x) {\n    if (x.size() < 512) return\
    \ 0;\n    constexpr int cap = 64;\n    const T cut = *std::max_element(x.begin(),\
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
    \ a, const std::vector<T>& b) {\n    const int pa = low_period(a);\n    if (!pa)\
    \ return {};\n    const int pb = low_period(b);\n    if (!pb) return {};\n   \
    \ const int d = std::lcm(pa, pb);\n    if (d > 64) return {};\n    std::vector<std::vector<T>>\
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
    \ b0);\n            for (std::size_t k = 0; k < z.size(); ++k) visit(k, t.base\
    \ + z[k]);\n        }\n    }\n    std::vector<T> c(len);\n    for (std::size_t\
    \ k = 0; k < len; ++k) c[k] = rows[k % d][k / d];\n    return c;\n}\n\ntemplate<class\
    \ T>\nValues branch(Span a, Span b, const Line& s) {\n    if (a.size() > b.size())\
    \ {\n        const Line swapped{s.p, s.q, s.blo, s.bhi, s.alo, s.ahi};\n     \
    \   return branch<T>(b, a, swapped);\n    }\n    auto x = residual<T>(a, s.p,\
    \ s.q, s.alo), y = residual<T>(b, s.p, s.q, s.blo);\n    auto split = affine_periodic_product(x,\
    \ y);\n    if (split.empty()) split = periodic_product(x, y);\n    if (!split.empty())\
    \ return restore(split, s);\n    std::reverse(y.begin(), y.end());\n    return\
    \ restore(pruned(x, y), s);\n}\n} // namespace bounded_monotone_min_plus_detail\n\
    \n// Exact min-plus for integer nondecreasing operands. No infinity sentinel.\n\
    inline std::vector<__int128_t> bounded_monotone_min_plus(\n        std::span<const\
    \ std::int64_t> a, std::span<const std::int64_t> b) {\n    using namespace bounded_monotone_min_plus_detail;\n\
    \    if (a.empty() || b.empty()) return {};\n    constexpr auto limit = std::size_t(std::numeric_limits<int>::max());\n\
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
    \       return restore(plateau_product<U>(a, b), natural);\n    }\n\n    Line\
    \ best = natural, packed = natural;\n    const I slope = natural.range(); // sum\
    \ of rises\n    for (const std::int64_t q : {1, 2, 4, 8, 16, 64}) {\n        const\
    \ I den = std::int64_t(n) + m - 2;\n        const I p = (slope * q + den / 2)\
    \ / den;\n        if (p % 2 == 0 && q != 1) continue; // already tried this exact\
    \ line\n        const Line v = profile(a, b, p, q);\n        if (v.range() * best.q\
    \ < best.range() * v.q) best = v;\n        if (v.range() < packed.range()) packed\
    \ = v;\n    }\n    namespace ntt = eez::daily::ntt998;\n    const auto fits =\
    \ [&](I width) {\n        return std::size_t(std::min(n, m)) < ntt::mod &&\n \
    \              width < I(ntt::max_size / std::size_t(len)) && width <= 16;\n \
    \   };\n    if (fits(packed.range())) {\n        if (auto c = dense_zero_band(a,\
    \ b, packed); !c.empty()) return c;\n        return narrow_band(a, b, packed,\
    \ 1);\n    }\n    const I d = lattice(a, b, best);\n    if (d > 1 && fits(best.range()\
    \ / d)) {\n        if (auto c = dense_zero_band(a, b, best); !c.empty()) return\
    \ c;\n        return narrow_band(a, b, best, d);\n    }\n    if (auto c = few_values(a,\
    \ b, best); !c.empty()) return c;\n    if (best.range() <= std::numeric_limits<std::uint32_t>::max())\
    \ return branch<std::uint32_t>(a, b, best);\n    if (best.range() <= std::numeric_limits<std::uint64_t>::max())\
    \ return branch<std::uint64_t>(a, b, best);\n    return branch<U>(a, b, best);\n\
    }\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/convolution/ConvexKernelMin.hpp
  - daily/algorithm/Smawk.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/convolution/BoundedMonotoneMinPlus.hpp
  requiredBy:
  - benchmarks/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_min_plus.cpp
  timestamp: '2026-12-23 00:54:52+09:00'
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

- `eez::fast::bounded_monotone_min_plus(a, b)`：`std::span<const std::int64_t>` を2本受け取り、全係数を `std::vector<__int128_t>` で返す。一方でも空なら、もう一方を検査せず空を返す。最適な組が複数あっても値だけを返す。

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

$$L=N+M$$ とする。

| 入力の構造 | 時間 |
|---|---:|
| 一方が凸、両方が凹、または一方に隣接差分の減少が4回以下 | $$O(L)$$ |
| 一方が凹 | $$O(L\log L)$$ |
| 同値の連続区間がそれぞれ $$R_a,R_b$$ 個 | 採用時に $$O(L+R_aR_b)$$ |
| 共通の傾きを除いた残差の値域または値の種類が小さい | 採用時に $$O(LW\log(LW))$$ |
| 残差が共通周期 $$D$$ で繰り返す | 採用時に $$O(L+D^2)$$ |
| 上記以外 | 枝刈り付き。最悪 $$O(NM)$$ |

$$W$$ は NTT の1出力添字に割り当てる係数数。残差の幅を使う場合は、共通の格子幅で割った2本の残差の幅の和に1を足したもの。
残差の種類を使う場合は2本の種類数の積。
NTT 経路は $$W\le17$$ とライブラリの変換長上限を満たす場合だけ選ぶ。凸・凹・連続区間・共通周期の経路では、出力を含めて $$O(L)$$ 領域。
NTT は $$O(LW)$$、一般経路は $$O(L\log \min(N,M))$$ 領域（短いほうが48以下なら直接計算し、$$O(L)$$ 領域）。

## アルゴリズム

- 同値の連続区間では右端どうしの組だけを記録する。単調性から、添字和が大きい組を小さい添字和へ詰めれば費用は増えない。そのため添字和の右から最小値を取ると元の畳み込みになる。
- 共通の有理傾き $$p/q$$ を引く。$$q(a_i+b_j)-p(i+j)$$ の最小化は固定した添字和で元と同じ。残差が小さければ、添字和と残差和を1本の多項式に符号化して NTT。係数は組数で、法未満の場合だけ使うので、ゼロ判定に衝突はない。値の種類が少ない場合は和ではなく値の組に別々の係数を割り当てる。最小残差の対が多い場合は、まず二値の NTT で確定できる添字を判定し、残りが少なければ直接計算する。
- 一般経路では同じ残差で二分ブロックを作り、各ブロックの両側の残差の最小値の和を下界にする。既知の実行可能値を改善しないブロックだけを飛ばす。残差のゼロ同士の組や、値の小さい候補対だけを先に計算し、最小値を確定できた添字は探索を省く。共通周期が明確なら、剰余類ごとに候補をまとめる。いずれも候補を取りこぼさない。
- 一方が凹なら有効な添字帯の極大な二分行区間を使う。各長方形内では列順を逆にすると Monge。行区間・列区間の長さの総和が $$O(L\log L)$$ になるので、それぞれに SMAWK を適用する。

### 一般の有界単調入力との違い

長さと値域が同程度の一般入力について、[Chi・Duan・Xie・Zhang（STOC 2022）](https://arxiv.org/abs/2204.04500) の期待 $$\widetilde O(L^{1.5})$$ と、
[Jin・Park・Saha・Xu（ICALP 2026）](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ICALP.2026.119) の決定的 $$L^{1.5+o(1)}$$ が報告されている。
この実装はその手法ではない。一般入力での準線形性や1秒以内を保証しない。
Library Checker の凸・凹 min-plus convolution とは入力条件が異なる。
