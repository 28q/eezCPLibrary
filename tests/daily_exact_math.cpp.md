---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/dp/BitsetSubsetSum.hpp
    title: "\u30D3\u30C3\u30C8\u96C6\u5408\u3092\u4F7F\u3063\u305F\u90E8\u5206\u548C"
  - icon: ':warning:'
    path: daily/linear-algebra/BareissDeterminant.hpp
    title: "\u5206\u6570\u3092\u4F7F\u308F\u306A\u3044\u6574\u6570\u884C\u5217\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':warning:'
    path: daily/math/FiniteDifferenceSum.hpp
    title: "\u6709\u9650\u5DEE\u5206\u306B\u3088\u308B\u591A\u9805\u5F0F\u306E\u533A\
      \u9593\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularOrder.hpp
    title: "\u4E57\u6CD5\u4F4D\u6570\u30FB\u539F\u59CB\u6839"
  - icon: ':warning:'
    path: daily/math/QuadraticSymbol.hpp
    title: "\u30E4\u30B3\u30D3\u8A18\u53F7\u30FB\u30AF\u30ED\u30CD\u30C3\u30AB\u30FC\
      \u8A18\u53F7"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/FiniteDifferenceSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FiniteDifferenceSum.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass FiniteDifferenceSum {\n \
    \   std::vector<T> delta_, inverse_;\npublic:\n    explicit FiniteDifferenceSum(std::vector<T>\
    \ samples) {\n        const auto n = samples.size();\n        delta_.reserve(n);\n\
    \        for (std::size_t left = n; left > 0; --left) {\n            delta_.push_back(samples[0]);\n\
    \            for (std::size_t i = 1; i < left; ++i) samples[i - 1] = samples[i]\
    \ - samples[i - 1];\n        }\n        if (n >= inverse_.max_size()) throw std::length_error(\"\
    too many finite differences\");\n        inverse_.assign(n + 1, T{1});\n     \
    \   for (std::size_t i = 1; i <= n; ++i) inverse_[i] = inverse_[i - 1] * static_cast<T>(i);\n\
    \        const T fact = inverse_[n];\n        if (fact == T{}) throw std::invalid_argument(\"\
    sample count reaches field characteristic\");\n        T f;\n        if constexpr\
    \ (requires { fact.inv(); }) f = fact.inv();\n        else f = T{1} / fact;\n\
    \        for (std::size_t i = n; i > 0; --i) {\n            inverse_[i] = f *\
    \ inverse_[i - 1];\n            f = f * static_cast<T>(i);\n        }\n    }\n\
    \n    const std::vector<T>& differences() const { return delta_; }\n\n    T prefix(std::uint64_t\
    \ n) const {\n        T result{}, choose{1};\n        for (std::size_t i = 0;\
    \ i < delta_.size() && i < n; ++i) {\n            choose = choose * static_cast<T>(n\
    \ - i) * inverse_[i + 1];\n            result = result + delta_[i] * choose;\n\
    \        }\n        return result;\n    }\n\n    T sum(std::uint64_t l, std::uint64_t\
    \ r) const {\n        if (l > r) throw std::invalid_argument(\"reversed sum range\"\
    );\n        return prefix(r) - prefix(l);\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/QuadraticSymbol.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSymbol.hpp.html\n\
    \n#include <bit>\n#include <concepts>\n#line 8 \"daily/math/QuadraticSymbol.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\n// The denominator is positive\
    \ and odd. Negative numerators are allowed.\ntemplate<std::integral I>\nint jacobi_symbol(I\
    \ numerator, std::uint64_t n) {\n    using U = std::uint64_t;\n    if (!(n & 1))\
    \ throw std::invalid_argument(\"Jacobi denominator must be positive odd\");\n\
    \    U a = static_cast<U>(numerator) % n;\n    if constexpr (std::signed_integral<I>)\
    \ if (numerator < 0) {\n        const U r = (U{0} - static_cast<U>(numerator))\
    \ % n;\n        a = r ? n - r : 0;\n    }\n    int sign = 1;\n    while (a) {\n\
    \        const auto z = std::countr_zero(a);\n        a >>= z;\n        if ((z\
    \ & 1) && ((n & 7) == 3 || (n & 7) == 5)) sign = -sign;\n        if ((a & 3) ==\
    \ 3 && (n & 3) == 3) sign = -sign;\n        std::swap(a, n);\n        a %= n;\n\
    \    }\n    return n == 1 ? sign : 0;\n}\n\ninline int kronecker_symbol(std::int64_t\
    \ a, std::int64_t denominator) {\n    using U = std::uint64_t;\n    if (!denominator)\
    \ return a == 1 || a == -1;\n    U n = static_cast<U>(denominator);\n    int sign\
    \ = 1;\n    if (denominator < 0) {\n        n = U{0} - n;\n        if (a < 0)\
    \ sign = -sign;\n    }\n    const auto z = std::countr_zero(n);\n    n >>= z;\n\
    \    if (z) {\n        const U r = static_cast<U>(a) & 7;\n        if (!(r & 1))\
    \ return 0;\n        if ((z & 1) && (r == 3 || r == 5)) sign = -sign;\n    }\n\
    \    return sign * jacobi_symbol(a, n);\n}\n\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/math/ModularOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html\n\
    \n#include <algorithm>\n#line 6 \"daily/math/ModularOrder.hpp\"\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#line 12 \"daily/math/ModularOrder.hpp\"\
    \n\nnamespace eez::daily {\n\nclass ModularOrder {\n    using U = std::uint64_t;\n\
    \    U m_ = 1, phi_ = 1;\n    std::vector<U> phi_factors_;\n    bool cyclic_ =\
    \ true;\n\n    static U mul(U a, U b, U m) {\n        if (!a || b <= std::numeric_limits<U>::max()\
    \ / a) return a * b % m;\n        const auto add = [m](U x, U y) { return x <\
    \ m - y ? x + y : x - (m - y); };\n        U r = 0;\n        for (; b; b >>= 1,\
    \ a = add(a, a)) if (b & 1) r = add(r, a);\n        return r;\n    }\n\n    U\
    \ power(U a, U k) const {\n        U r = 1 % m_;\n        for (; k; k >>= 1, a\
    \ = mul(a, a, m_)) if (k & 1) r = mul(r, a, m_);\n        return r;\n    }\n\n\
    \    static std::vector<U> trial(U n) {\n        std::vector<U> f;\n        for\
    \ (U p = 2; p <= n / p; ++p) if (n % p == 0) {\n            f.push_back(p);\n\
    \            do { n /= p; } while (n % p == 0);\n        }\n        if (n > 1)\
    \ f.push_back(n);\n        return f;\n    }\n\n    static void normalize(std::vector<U>&\
    \ f, U n) {\n        std::sort(f.begin(), f.end());\n        f.erase(std::unique(f.begin(),\
    \ f.end()), f.end());\n        for (const auto p : f) {\n            if (p < 2\
    \ || n % p) throw std::invalid_argument(\"invalid factor list\");\n          \
    \  do { n /= p; } while (n % p == 0);\n        }\n        if (n != 1) throw std::invalid_argument(\"\
    incomplete factor list\");\n    }\n\n    void setup(std::vector<U> f) {\n    \
    \    if (!m_) throw std::invalid_argument(\"zero modulus\");\n        normalize(f,\
    \ m_);\n        phi_ = m_;\n        for (U p : f) phi_ -= phi_ / p;\n        cyclic_\
    \ = m_ <= 2 || m_ == 4\n               || (f.size() == 1 && f[0] != 2)\n     \
    \          || (f.size() == 2 && f[0] == 2 && m_ % 4 == 2);\n    }\n\npublic:\n\
    \    // Trial division; this overload covers the standard 32-bit use case.\n \
    \   explicit ModularOrder(U modulus) : m_(modulus) {\n        if (m_ > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::invalid_argument(\"supply factors for a modulus larger\
    \ than uint32_t\");\n        setup(trial(m_));\n        phi_factors_ = trial(phi_);\n\
    \    }\n\n    // Lists must consist of primes and may contain repetitions.\n \
    \   ModularOrder(U modulus, std::vector<U> factors, std::vector<U> phi_factors)\
    \ : m_(modulus) {\n        setup(std::move(factors));\n        normalize(phi_factors,\
    \ phi_);\n        phi_factors_ = std::move(phi_factors);\n    }\n\n    U modulus()\
    \ const { return m_; }\n    U totient() const { return phi_; }\n\n    std::optional<U>\
    \ order(U a) const {\n        a %= m_;\n        if (std::gcd(a, m_) != 1) return\
    \ std::nullopt;\n        U k = phi_;\n        for (U p : phi_factors_)\n     \
    \       while (k % p == 0 && power(a, k / p) == 1) k /= p;\n        return k;\n\
    \    }\n\n    std::optional<U> primitive_root() const {\n        if (!cyclic_)\
    \ return std::nullopt;\n        if (m_ <= 2) return m_ - 1;\n        for (U a\
    \ = 2; a < m_; ++a) if (order(a) == phi_) return a;\n        return std::nullopt;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/Factor64.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n#line 4 \"\
    daily/math/Factor64.hpp\"\n#include <array>\n#line 11 \"daily/math/Factor64.hpp\"\
    \n\nnamespace eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\n\
    inline constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31,\
    \ 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U\
    \ a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U\
    \ pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n\
    \        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U&\
    \ s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 2 \"daily/linear-algebra/BareissDeterminant.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BareissDeterminant.hpp.html\n\
    \n#line 8 \"daily/linear-algebra/BareissDeterminant.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Exact integer determinant; intermediate multiply/subtract must fit T.\n\
    template<class T>\nT bareiss_determinant(std::vector<std::vector<T>> a) {\n  \
    \  const auto n = a.size();\n    for (const auto& row : a)\n        if (row.size()\
    \ != n) throw std::invalid_argument(\"determinant needs square matrix\");\n  \
    \  if (!n) return T{1};\n    bool negate = false;\n    T previous{1};\n    for\
    \ (std::size_t k = 0; k + 1 < n; ++k) {\n        auto p = k;\n        while (p\
    \ < n && a[p][k] == T{}) ++p;\n        if (p == n) return T{};\n        if (p\
    \ != k) {\n            std::swap(a[p], a[k]);\n            negate = !negate;\n\
    \        }\n        const T pivot = a[k][k];\n        for (std::size_t i = k +\
    \ 1; i < n; ++i) {\n            for (std::size_t j = k + 1; j < n; ++j)\n    \
    \            a[i][j] = (a[i][j] * pivot - a[i][k] * a[k][j]) / previous;\n   \
    \         a[i][k] = T{};\n        }\n        previous = pivot;\n    }\n    return\
    \ negate ? T{} - a.back().back() : a.back().back();\n}\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/dp/BitsetSubsetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BitsetSubsetSum.hpp.html\n\
    \n#line 12 \"daily/dp/BitsetSubsetSum.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ BitsetSubsetSum {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n\
    \    struct Step { Size from, id; };\n    Size limit_, count_ = 0;\n    std::vector<U>\
    \ bits_;\n    std::vector<Step> via_;\n\npublic:\n    explicit BitsetSubsetSum(Size\
    \ limit, bool keep_witness = false)\n        : limit_(limit), bits_(limit / 64\
    \ + 1) {\n        if (keep_witness) {\n            if (limit >= via_.max_size())\
    \ throw std::length_error(\"subset-sum witness table too large\");\n         \
    \   via_.resize(limit + 1);\n        }\n        bits_[0] = 1;\n    }\n\n    Size\
    \ limit() const { return limit_; }\n    bool possible(Size sum) const { return\
    \ sum <= limit_ && (bits_[sum / 64] >> (sum % 64) & 1); }\n\n    Size add(Size\
    \ weight) {\n        if (count_ == std::numeric_limits<Size>::max()) throw std::length_error(\"\
    too many weights\");\n        const auto id = count_++;\n        if (!weight ||\
    \ weight > limit_) return id;\n        const Size whole = weight / 64, rem = weight\
    \ % 64;\n        for (Size j = bits_.size(); j > whole;) {\n            --j;\n\
    \            U shift = bits_[j - whole] << rem;\n            if (rem && j > whole)\
    \ shift |= bits_[j - whole - 1] >> (64 - rem);\n            if (j + 1 == bits_.size())\
    \ shift &= ~U{0} >> (63 - limit_ % 64);\n            if (!via_.empty()) for (U\
    \ x = shift & ~bits_[j]; x; x &= x - 1) {\n                const Size sum = 64\
    \ * j + std::countr_zero(x);\n                via_[sum] = {sum - weight, id};\n\
    \            }\n            bits_[j] |= shift;\n        }\n        return id;\n\
    \    }\n\n    std::optional<std::vector<Size>> witness(Size sum) const {\n   \
    \     if (via_.empty()) throw std::logic_error(\"witness storage is disabled\"\
    );\n        if (!possible(sum)) return std::nullopt;\n        std::vector<Size>\
    \ ids;\n        while (sum) {\n            ids.push_back(via_[sum].id);\n    \
    \        sum = via_[sum].from;\n        }\n        // Each predecessor existed\
    \ before its successor's item was inserted.\n        std::reverse(ids.begin(),\
    \ ids.end());\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 8 \"tests/daily_exact_math.cpp\"\n\n#line 10 \"\
    tests/daily_exact_math.cpp\"\n#include <cassert>\n#line 14 \"tests/daily_exact_math.cpp\"\
    \n#include <random>\n#line 17 \"tests/daily_exact_math.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing I=std::int64_t;\n\nstatic void differences()\
    \ {\n    using M=ntt998::mint;\n    std::mt19937 rng(441);\n    for(int t=0;t<160;++t)\
    \ {\n        const std::size_t d=rng()%24;\n        std::vector<M> c(d),a(d);\n\
    \        for(auto& x:c) x=rng();\n        auto value=[&](M x) {\n            M\
    \ ans{};\n            for(std::size_t j=c.size();j>0;--j) ans=ans*x+c[j-1];\n\
    \            return ans;\n        };\n        for(std::size_t i=0;i<d;++i) a[i]=value(i);\n\
    \        auto f=FiniteDifferenceSum(a);\n        M run{};\n        for(U i=0;i<600;++i)\
    \ {\n            assert(f.prefix(i)==run);\n            run+=value(i);\n     \
    \   }\n        assert(f.sum(590,600)==run-f.prefix(590));\n        auto n=std::numeric_limits<U>::max();\n\
    \        if (d>=1) {\n            // Sum over one complete characteristic is zero\
    \ (degree < P-1).\n            assert(f.prefix(n)==f.prefix(n%ntt998::mod));\n\
    \        }\n    }\n    const FiniteDifferenceSum square(std::vector<M>{0,1,4});\n\
    \    U n=std::numeric_limits<U>::max();\n    assert(square.prefix(n)==M(n)*M(n-1)*(M(n)*2-1)*M(6).inv());\n\
    \    assert(square.differences()==(std::vector<M>{0,1,2}));\n}\n\nstatic int ref_symbol(I\
    \ a,I n) {\n    if(!n) return a==1 || a==-1;\n    int result=1;\n    if(n<0) {\
    \ n=-n;if(a<0) result=-1; }\n    for(I p=2;p<=n;++p) if(n%p==0) {\n        auto\
    \ x=(a%p+p)%p;\n        int v=0;\n        if(p==2) {\n            I r=(a%8+8)%8;\n\
    \            if(r&1) v=(r==1 || r==7) ? 1 : -1;\n        } else if(x) {\n    \
    \        v=-1;\n            for(I y=1;y<p;++y) if((y*y)%p==x) {v=1;break;}\n \
    \       }\n        do { n/=p;result*=v; } while(n%p==0);\n    }\n    return result;\n\
    }\n\nstatic void symbols() {\n    for(I a=-130;a<=130;++a) for(I b=-211;b<=211;++b)\
    \ {\n        auto want=ref_symbol(a,b);\n        assert(kronecker_symbol(a,b)==want);\n\
    \        if(b>0 && b%2) assert(jacobi_symbol(a,b)==want);\n    }\n    const I\
    \ min=std::numeric_limits<I>::min();\n    const U max=std::numeric_limits<U>::max();\n\
    \    assert(jacobi_symbol(min,3)==1);\n    assert(kronecker_symbol(3,min)==-1);\n\
    \    assert(kronecker_symbol(-3,min)==1);\n    assert(jacobi_symbol(max-1,max)==-1);\n\
    \    assert(jacobi_symbol(max,max)==0);\n    assert(jacobi_symbol(0,1)==1);\n\
    \    bool bad=false;\n    try { (void)jacobi_symbol(1,0); } catch(const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad);\n}\n\nstatic U ref_power(U a,U k,U m) {\n  \
    \  U r=1%m;\n    for(;k;k>>=1,a=U(__uint128_t(a)*a%m)) if(k&1) r=U(__uint128_t(r)*a%m);\n\
    \    return r;\n}\n\nstatic void orders() {\n    for(std::uint32_t m=1;m<=170;++m)\
    \ {\n        const ModularOrder plan(m);\n        U phi=0;\n        for(U a=0;a<m;++a)\
    \ phi+=std::gcd(a,U(m))==1;\n        assert(plan.totient()==phi);\n        std::optional<U>\
    \ first;\n        for(U a=0;a<m;++a) {\n            auto r=plan.order(a);\n  \
    \          if(std::gcd(a,U(m))!=1) { assert(!r);continue; }\n            U cur=a,k=1;\n\
    \            while(cur!=U(1%m)) { cur=cur*a%m;++k; }\n            assert(r==k);\n\
    \            if(!first && k==phi) first=a;\n        }\n        assert(plan.primitive_root()==first);\n\
    \    }\n    constexpr U p=(U{1}<<61)-1;\n    const auto f=factorize_64(p-1);\n\
    \    const ModularOrder wide(p,{p},f);\n    auto g=wide.primitive_root();\n  \
    \  assert(g && wide.order(*g)==p-1);\n    for(U q:f) assert(ref_power(*g,(p-1)/q,p)!=1);\n\
    \    assert(wide.order(p-1)==2);\n    bool bad=false;\n    try {(void)ModularOrder(100,{2},{2,5});}\
    \ catch(const std::invalid_argument&) {bad=true;}\n    assert(bad);\n    bad =\
    \ false;\n    try { (void)ModularOrder(p); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n}\n\nstatic I ref_det(const std::vector<std::vector<I>>&\
    \ a) {\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),p.end(),0);\n\
    \    I answer=0;\n    do {\n        I term=1;\n        for(std::size_t i=0;i<a.size();++i)\
    \ {\n            term*=a[i][p[i]];\n            for(std::size_t j=0;j<i;++j) if(p[j]>p[i])\
    \ term=-term;\n        }\n        answer+=term;\n    } while(std::next_permutation(p.begin(),p.end()));\n\
    \    return answer;\n}\n\nstatic void determinants() {\n    std::mt19937 rng(313);\n\
    \    for(int t=0;t<3000;++t) {\n        const std::size_t n=rng()%7;\n       \
    \ std::vector<std::vector<I>> a(n,std::vector<I>(n));\n        for(auto& r:a)\
    \ for(auto& x:r) x=I(rng()%15)-7;\n        if(n>=2 && t%3==0) a[n-1]=a[0];\n \
    \       if(n>=2 && t%5==0) a[0][0]=0;\n        assert(bareiss_determinant(a)==ref_det(a));\n\
    \    }\n    assert(bareiss_determinant(std::vector<std::vector<I>>{{0,2},{3,5}})==-6);\n\
    \    assert(bareiss_determinant(std::vector<std::vector<I>>{{1'000'000,1},{2,-1'000'000}})==-1'000'000'000'002LL);\n\
    \    bool bad=false;\n    try { (void)bareiss_determinant(std::vector<std::vector<I>>{{1,2}});\
    \ } catch(const std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\n\n\
    static void sums() {\n    std::mt19937 rng(519);\n    for(int t=0;t<300;++t) {\n\
    \        const std::size_t cap=t%5==0 ? std::size_t(64*(t%10+1)-1) : rng()%600;\n\
    \        BitsetSubsetSum p(cap,true), light(cap);\n        std::vector<char> want(cap+1);\n\
    \        want[0]=1;\n        std::vector<std::size_t> weight;\n        for(int\
    \ i=0;i<30;++i) {\n            auto w=i%5==0 ? std::size_t(64*(i%4)) : i%3==0\
    \ ? rng()%700 : rng()%20;\n            assert(p.add(w)==weight.size() && light.add(w)==weight.size());\n\
    \            weight.push_back(w);\n            if(w<=cap) for(std::size_t s=cap+1;s>w;--s)\
    \ want[s-1]|=want[s-1-w];\n            assert(!p.possible(cap+1));\n         \
    \   for(std::size_t s=0;s<=cap;++s) {\n                assert(p.possible(s)==bool(want[s])\
    \ && p.possible(s)==light.possible(s));\n                if ((s+i)%7 != 0) continue;\n\
    \                auto got=p.witness(s);\n                assert(bool(got)==bool(want[s]));\n\
    \                if(got) {\n                    std::size_t sum=0;\n         \
    \           for(std::size_t j=0;j<got->size();++j) {\n                       \
    \ auto k=(*got)[j];\n                        assert(k<weight.size() && (!j ||\
    \ (*got)[j-1]<k));\n                        sum+=weight[k];\n                \
    \    }\n                    assert(sum==s);\n                }\n            }\n\
    \        }\n    }\n    bool failed=false;\n    try {(void)BitsetSubsetSum(0).witness(0);}\
    \ catch(const std::logic_error&) {failed=true;}\n    assert(failed);\n}\n\nint\
    \ main() {\n    differences();\n    symbols();\n    orders();\n    determinants();\n\
    \    sums();\n}\n"
  code: "#include \"../daily/math/FiniteDifferenceSum.hpp\"\n#include \"../daily/math/QuadraticSymbol.hpp\"\
    \n#include \"../daily/math/ModularOrder.hpp\"\n#include \"../daily/math/Factor64.hpp\"\
    \n#include \"../daily/linear-algebra/BareissDeterminant.hpp\"\n#include \"../daily/dp/BitsetSubsetSum.hpp\"\
    \n#include \"../daily/convolution/ntt998.hpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing I=std::int64_t;\n\nstatic void differences() {\n\
    \    using M=ntt998::mint;\n    std::mt19937 rng(441);\n    for(int t=0;t<160;++t)\
    \ {\n        const std::size_t d=rng()%24;\n        std::vector<M> c(d),a(d);\n\
    \        for(auto& x:c) x=rng();\n        auto value=[&](M x) {\n            M\
    \ ans{};\n            for(std::size_t j=c.size();j>0;--j) ans=ans*x+c[j-1];\n\
    \            return ans;\n        };\n        for(std::size_t i=0;i<d;++i) a[i]=value(i);\n\
    \        auto f=FiniteDifferenceSum(a);\n        M run{};\n        for(U i=0;i<600;++i)\
    \ {\n            assert(f.prefix(i)==run);\n            run+=value(i);\n     \
    \   }\n        assert(f.sum(590,600)==run-f.prefix(590));\n        auto n=std::numeric_limits<U>::max();\n\
    \        if (d>=1) {\n            // Sum over one complete characteristic is zero\
    \ (degree < P-1).\n            assert(f.prefix(n)==f.prefix(n%ntt998::mod));\n\
    \        }\n    }\n    const FiniteDifferenceSum square(std::vector<M>{0,1,4});\n\
    \    U n=std::numeric_limits<U>::max();\n    assert(square.prefix(n)==M(n)*M(n-1)*(M(n)*2-1)*M(6).inv());\n\
    \    assert(square.differences()==(std::vector<M>{0,1,2}));\n}\n\nstatic int ref_symbol(I\
    \ a,I n) {\n    if(!n) return a==1 || a==-1;\n    int result=1;\n    if(n<0) {\
    \ n=-n;if(a<0) result=-1; }\n    for(I p=2;p<=n;++p) if(n%p==0) {\n        auto\
    \ x=(a%p+p)%p;\n        int v=0;\n        if(p==2) {\n            I r=(a%8+8)%8;\n\
    \            if(r&1) v=(r==1 || r==7) ? 1 : -1;\n        } else if(x) {\n    \
    \        v=-1;\n            for(I y=1;y<p;++y) if((y*y)%p==x) {v=1;break;}\n \
    \       }\n        do { n/=p;result*=v; } while(n%p==0);\n    }\n    return result;\n\
    }\n\nstatic void symbols() {\n    for(I a=-130;a<=130;++a) for(I b=-211;b<=211;++b)\
    \ {\n        auto want=ref_symbol(a,b);\n        assert(kronecker_symbol(a,b)==want);\n\
    \        if(b>0 && b%2) assert(jacobi_symbol(a,b)==want);\n    }\n    const I\
    \ min=std::numeric_limits<I>::min();\n    const U max=std::numeric_limits<U>::max();\n\
    \    assert(jacobi_symbol(min,3)==1);\n    assert(kronecker_symbol(3,min)==-1);\n\
    \    assert(kronecker_symbol(-3,min)==1);\n    assert(jacobi_symbol(max-1,max)==-1);\n\
    \    assert(jacobi_symbol(max,max)==0);\n    assert(jacobi_symbol(0,1)==1);\n\
    \    bool bad=false;\n    try { (void)jacobi_symbol(1,0); } catch(const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad);\n}\n\nstatic U ref_power(U a,U k,U m) {\n  \
    \  U r=1%m;\n    for(;k;k>>=1,a=U(__uint128_t(a)*a%m)) if(k&1) r=U(__uint128_t(r)*a%m);\n\
    \    return r;\n}\n\nstatic void orders() {\n    for(std::uint32_t m=1;m<=170;++m)\
    \ {\n        const ModularOrder plan(m);\n        U phi=0;\n        for(U a=0;a<m;++a)\
    \ phi+=std::gcd(a,U(m))==1;\n        assert(plan.totient()==phi);\n        std::optional<U>\
    \ first;\n        for(U a=0;a<m;++a) {\n            auto r=plan.order(a);\n  \
    \          if(std::gcd(a,U(m))!=1) { assert(!r);continue; }\n            U cur=a,k=1;\n\
    \            while(cur!=U(1%m)) { cur=cur*a%m;++k; }\n            assert(r==k);\n\
    \            if(!first && k==phi) first=a;\n        }\n        assert(plan.primitive_root()==first);\n\
    \    }\n    constexpr U p=(U{1}<<61)-1;\n    const auto f=factorize_64(p-1);\n\
    \    const ModularOrder wide(p,{p},f);\n    auto g=wide.primitive_root();\n  \
    \  assert(g && wide.order(*g)==p-1);\n    for(U q:f) assert(ref_power(*g,(p-1)/q,p)!=1);\n\
    \    assert(wide.order(p-1)==2);\n    bool bad=false;\n    try {(void)ModularOrder(100,{2},{2,5});}\
    \ catch(const std::invalid_argument&) {bad=true;}\n    assert(bad);\n    bad =\
    \ false;\n    try { (void)ModularOrder(p); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n}\n\nstatic I ref_det(const std::vector<std::vector<I>>&\
    \ a) {\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),p.end(),0);\n\
    \    I answer=0;\n    do {\n        I term=1;\n        for(std::size_t i=0;i<a.size();++i)\
    \ {\n            term*=a[i][p[i]];\n            for(std::size_t j=0;j<i;++j) if(p[j]>p[i])\
    \ term=-term;\n        }\n        answer+=term;\n    } while(std::next_permutation(p.begin(),p.end()));\n\
    \    return answer;\n}\n\nstatic void determinants() {\n    std::mt19937 rng(313);\n\
    \    for(int t=0;t<3000;++t) {\n        const std::size_t n=rng()%7;\n       \
    \ std::vector<std::vector<I>> a(n,std::vector<I>(n));\n        for(auto& r:a)\
    \ for(auto& x:r) x=I(rng()%15)-7;\n        if(n>=2 && t%3==0) a[n-1]=a[0];\n \
    \       if(n>=2 && t%5==0) a[0][0]=0;\n        assert(bareiss_determinant(a)==ref_det(a));\n\
    \    }\n    assert(bareiss_determinant(std::vector<std::vector<I>>{{0,2},{3,5}})==-6);\n\
    \    assert(bareiss_determinant(std::vector<std::vector<I>>{{1'000'000,1},{2,-1'000'000}})==-1'000'000'000'002LL);\n\
    \    bool bad=false;\n    try { (void)bareiss_determinant(std::vector<std::vector<I>>{{1,2}});\
    \ } catch(const std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\n\n\
    static void sums() {\n    std::mt19937 rng(519);\n    for(int t=0;t<300;++t) {\n\
    \        const std::size_t cap=t%5==0 ? std::size_t(64*(t%10+1)-1) : rng()%600;\n\
    \        BitsetSubsetSum p(cap,true), light(cap);\n        std::vector<char> want(cap+1);\n\
    \        want[0]=1;\n        std::vector<std::size_t> weight;\n        for(int\
    \ i=0;i<30;++i) {\n            auto w=i%5==0 ? std::size_t(64*(i%4)) : i%3==0\
    \ ? rng()%700 : rng()%20;\n            assert(p.add(w)==weight.size() && light.add(w)==weight.size());\n\
    \            weight.push_back(w);\n            if(w<=cap) for(std::size_t s=cap+1;s>w;--s)\
    \ want[s-1]|=want[s-1-w];\n            assert(!p.possible(cap+1));\n         \
    \   for(std::size_t s=0;s<=cap;++s) {\n                assert(p.possible(s)==bool(want[s])\
    \ && p.possible(s)==light.possible(s));\n                if ((s+i)%7 != 0) continue;\n\
    \                auto got=p.witness(s);\n                assert(bool(got)==bool(want[s]));\n\
    \                if(got) {\n                    std::size_t sum=0;\n         \
    \           for(std::size_t j=0;j<got->size();++j) {\n                       \
    \ auto k=(*got)[j];\n                        assert(k<weight.size() && (!j ||\
    \ (*got)[j-1]<k));\n                        sum+=weight[k];\n                \
    \    }\n                    assert(sum==s);\n                }\n            }\n\
    \        }\n    }\n    bool failed=false;\n    try {(void)BitsetSubsetSum(0).witness(0);}\
    \ catch(const std::logic_error&) {failed=true;}\n    assert(failed);\n}\n\nint\
    \ main() {\n    differences();\n    symbols();\n    orders();\n    determinants();\n\
    \    sums();\n}\n"
  dependsOn:
  - daily/math/FiniteDifferenceSum.hpp
  - daily/math/QuadraticSymbol.hpp
  - daily/math/ModularOrder.hpp
  - daily/math/Factor64.hpp
  - daily/linear-algebra/BareissDeterminant.hpp
  - daily/dp/BitsetSubsetSum.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/daily_exact_math.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_math.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_math.cpp
- /library/tests/daily_exact_math.cpp.html
title: tests/daily_exact_math.cpp
---
