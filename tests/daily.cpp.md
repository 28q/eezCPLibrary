---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/fastio.hpp
    title: "\u9AD8\u901F\u5165\u51FA\u529B\u306E\u4E92\u63DB\u30D8\u30C3\u30C0\u30FC"
  - icon: ':heavy_check_mark:'
    path: daily/fps/fps998.hpp
    title: "FPS \u9006\u5143\u3068\u7DDA\u5F62\u6F38\u5316\u5F0F\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/fps998.hpp
    title: "998244353 \u306E\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u4E92\u63DB\
      \u30D8\u30C3\u30C0\u30FC"
  - icon: ':warning:'
    path: daily/io/fastio.hpp
    title: "\u30D0\u30C3\u30D5\u30A1\u4ED8\u304D\u5165\u51FA\u529B\uFF08daily\uFF09"
  - icon: ':warning:'
    path: daily/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08\u65E7 include \u540D\uFF09"
  - icon: ':warning:'
    path: data-structure/UnionFind.hpp
    title: data-structure/UnionFind.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/daily.cpp\"\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <random>\n// Check that the categorized headers and\
    \ former include paths coexist.\n#line 2 \"daily/convolution/ntt998.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n#line\
    \ 8 \"daily/convolution/ntt998.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\n\
    using u64 = std::uint64_t;\nusing usize = std::size_t;\ninline constexpr u32 mod\
    \ = 998244353;\ninline constexpr usize max_size = usize{1} << 23;\n\nclass mint\
    \ {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n    template<std::integral\
    \ T> requires (sizeof(T) <= sizeof(u64))\n    constexpr mint(T v) {\n        if\
    \ constexpr (std::signed_integral<T>) {\n            auto r = static_cast<std::int64_t>(v)\
    \ % mod;\n            x = static_cast<u32>(r < 0 ? r + mod : r);\n        } else\
    \ x = static_cast<u32>(static_cast<u64>(v) % mod);\n    }\n    constexpr u32 val()\
    \ const { return x; }\n    constexpr mint& operator+=(mint b) { x += b.x; if (x\
    \ >= mod) x -= mod; return *this; }\n    constexpr mint& operator-=(mint b) {\
    \ x += mod - b.x; if (x >= mod) x -= mod; return *this; }\n    constexpr mint&\
    \ operator*=(mint b) { x = static_cast<u32>(u64{x} * b.x % mod); return *this;\
    \ }\n    friend constexpr mint operator+(mint a, mint b) { return a += b; }\n\
    \    friend constexpr mint operator-(mint a, mint b) { return a -= b; }\n    friend\
    \ constexpr mint operator*(mint a, mint b) { return a *= b; }\n    friend constexpr\
    \ bool operator==(mint, mint) = default;\n    constexpr mint operator-() const\
    \ { return mint{} - *this; }\n    constexpr mint pow(u64 n) const {\n        mint\
    \ a = *this, r = 1;\n        for (; n; n >>= 1, a *= a) if (n & 1) r *= a;\n \
    \       return r;\n    }\n    constexpr mint inv() const {\n        if (!x) throw\
    \ std::domain_error(\"inverse of zero\");\n        return pow(mod - 2);\n    }\n\
    };\n\nnamespace detail {\n// DIF forward and DIT inverse: internal bit-reversed\
    \ order, no permutation pass.\ntemplate<bool inverse> void transform(std::span<mint>\
    \ a) {\n    const usize n = a.size();\n    for (usize len = inverse ? 2 : n; len\
    \ >= 2 && len <= n; len = inverse ? len * 2 : len / 2) {\n        const usize\
    \ h = len / 2;\n        const mint step = mint{3}.pow(inverse ? mod - 1 - (mod\
    \ - 1) / len : (mod - 1) / len);\n        for (usize i = 0; i < n; i += len) {\n\
    \            mint w = 1;\n            for (usize j = 0; j < h; ++j, w *= step)\
    \ {\n                const mint x = a[i+j], y = a[i+j+h];\n                if\
    \ constexpr (inverse) {\n                    a[i+j] = x + y*w; a[i+j+h] = x -\
    \ y*w;\n                } else {\n                    a[i+j] = x + y; a[i+j+h]\
    \ = (x - y)*w;\n                }\n            }\n        }\n    }\n    if constexpr\
    \ (inverse) {\n        const mint scale = mint{n}.inv();\n        for (auto& x\
    \ : a) x *= scale;\n    }\n}\n}\n\ninline std::vector<mint> convolution(std::span<const\
    \ mint> a, std::span<const mint> b) {\n    if (a.empty() || b.empty()) return\
    \ {};\n    if (b.size() > max_size || a.size() > max_size - b.size() + 1)\n  \
    \      throw std::length_error(\"daily NTT result exceeds 2^23\");\n    const\
    \ usize need = a.size() + b.size() - 1;\n    if (std::min(a.size(), b.size())\
    \ <= 32) {\n        std::vector<mint> c(need);\n        if (a.size() > b.size())\
    \ std::swap(a, b);\n        for (usize i = 0; i < a.size(); ++i)\n           \
    \ for (usize j = 0; j < b.size(); ++j) c[i+j] += a[i] * b[j];\n        return\
    \ c;\n    }\n    const usize n = std::bit_ceil(need);\n    std::vector<mint> x(a.begin(),\
    \ a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n    if (a.data()\
    \ == b.data() && a.size() == b.size()) {\n        for (auto& v : x) v *= v;\n\
    \    } else {\n        std::vector<mint> y(b.begin(), b.end());\n        y.resize(n);\n\
    \        detail::transform<false>(y);\n        for (usize i = 0; i < n; ++i) x[i]\
    \ *= y[i];\n    }\n    detail::transform<true>(x);\n    x.resize(need);\n    return\
    \ x;\n}\n\ninline std::vector<mint> square(std::span<const mint> a) { return convolution(a,\
    \ a); }\n\ntemplate<std::integral T, std::integral U>\nrequires (sizeof(T) <=\
    \ sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int> convolution_mod(const\
    \ std::vector<T>& a, const std::vector<U>& b) {\n    const auto c = convolution(std::vector<mint>(a.begin(),\
    \ a.end()),\n                               std::vector<mint>(b.begin(), b.end()));\n\
    \    std::vector<int> out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n#line 9 \"\
    daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/io/fastio.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/io/fastio.hpp.html\n#include <charconv>\n\
    #line 5 \"daily/io/fastio.hpp\"\n#include <cstdio>\n#include <string>\n#include\
    \ <string_view>\n#include <type_traits>\n\nnamespace eez::daily {\ntemplate<class\
    \ T>\nconcept io_integer = std::integral<T> && sizeof(T) <= sizeof(unsigned long\
    \ long)\n    && !std::same_as<T, char> && requires(char* p, T& x) {\n        std::from_chars(p,\
    \ p, x);\n        std::to_chars(p, p, x);\n    };\n\nclass fastio {\n    static\
    \ constexpr std::size_t block = 1 << 15;\n    std::FILE *in, *out;\n    unsigned\
    \ char ibuf[block];\n    char obuf[block];\n    std::size_t pos = 0, end = 0,\
    \ used = 0;\n    bool good = true;\n    int get() {\n        if (pos == end) {\n\
    \            end = std::fread(ibuf, 1, block, in);\n            pos = 0;\n   \
    \         if (!end) return EOF;\n        }\n        return ibuf[pos++];\n    }\n\
    \    static bool space(int c) { return c == ' ' || (c >= '\\t' && c <= '\\r');\
    \ }\n    int first() { int c; do c = get(); while (space(c)); return c; }\n  \
    \  bool drain() {\n        if (good && used && std::fwrite(obuf, 1, used, out)\
    \ != used) good = false;\n        used = 0;\n        return good;\n    }\npublic:\n\
    \    explicit fastio(std::FILE* input = stdin, std::FILE* output = stdout) : in(input),\
    \ out(output) {}\n    fastio(const fastio&) = delete;\n    fastio& operator=(const\
    \ fastio&) = delete;\n    ~fastio() { drain(); }\n\n    bool read_one(std::string&\
    \ s) {\n        int c = first();\n        if (c == EOF) return false;\n      \
    \  s.clear();\n        do { s.push_back(static_cast<char>(c)); c = get(); } while\
    \ (c != EOF && !space(c));\n        return true;\n    }\n\n    template<io_integer\
    \ T> bool read_one(T& x) {\n        int c = first();\n        if (c == EOF) return\
    \ false;\n        char buf[32];\n        char* p = buf;\n        // Ignore the\
    \ optional '+'; from_chars already checks '-' and integer bounds.\n        if\
    \ (c == '+') {\n            c = get();\n            if (c < '0' || c > '9') {\n\
    \                while (c != EOF && !space(c)) c = get();\n                return\
    \ false;\n            }\n        }\n        bool long_token = false;\n       \
    \ do {\n            if (p != buf + sizeof(buf)) *p++ = static_cast<char>(c);\n\
    \            else long_token = true;\n            c = get();\n        } while\
    \ (c != EOF && !space(c));\n        T value{};\n        const auto r = std::from_chars(buf,\
    \ p, value);\n        if (long_token || r.ec != std::errc{} || r.ptr != p) return\
    \ false;\n        x = value;\n        return true;\n    }\n\n    template<class...\
    \ T> bool read(T&... x) { return (read_one(x) && ...); }\n\n    bool write(char\
    \ c) {\n        if (used == block && !drain()) return false;\n        if (!good)\
    \ return false;\n        obuf[used++] = c;\n        return true;\n    }\n    bool\
    \ write(std::string_view s) { for (char c : s) if (!write(c)) return false; return\
    \ good; }\n\n    template<io_integer T> bool write(T value) {\n        char buf[32];\n\
    \        const auto r = std::to_chars(buf, buf + sizeof(buf), value);\n      \
    \  return r.ec == std::errc{} && write(std::string_view(buf, r.ptr - buf));\n\
    \    }\n\n    template<class... T> bool print(const T&... x) {\n        bool first_item\
    \ = true;\n        return (((first_item ? (first_item = false, true) : write('\
    \ ')) && write(x)) && ...)\n            && write('\\n');\n    }\n    bool flush()\
    \ { return drain() && (good = std::fflush(out) == 0); }\n};\n}\n#line 2 \"daily/fastio.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fastio.hpp.html\n// Compatibility\
    \ include. New code should include \"daily/io/fastio.hpp\" directly.\n#line 2\
    \ \"daily/fps998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps998.hpp.html\n\
    // Compatibility include. New code should include \"daily/fps/fps998.hpp\" directly.\n\
    #line 2 \"daily/fps/fps998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/fps998.hpp.html\n\
    #line 4 \"daily/fps/fps998.hpp\"\n\nnamespace eez::daily::fps998 {\nusing ntt998::mint;\n\
    using ntt998::usize;\nusing ntt998::u64;\nusing poly = std::vector<mint>;\ninline\
    \ constexpr usize max_size = ntt998::max_size / 2;\n\n// Return f^{-1} mod x^n.\
    \ Coefficients beyond f.size() are zero.\ninline poly inv(std::span<const mint>\
    \ f, usize n) {\n    if (!n) return {};\n    if (n > max_size) throw std::length_error(\"\
    daily FPS inverse exceeds 2^22\");\n    if (f.empty() || f[0] == mint{}) throw\
    \ std::invalid_argument(\"nonzero constant term required\");\n    poly g{f[0].inv()};\n\
    \    while (g.size() < n) {\n        const auto next = std::min(n, g.size() *\
    \ 2);\n        auto t = ntt998::convolution(f.first(std::min(next, f.size())),\
    \ g);\n        t.resize(next);\n        for (auto& x : t) x = -x;\n        t[0]\
    \ += 2;\n        g = ntt998::convolution(g, t);\n        g.resize(next);\n   \
    \ }\n    return g;\n}\ninline poly inv(std::span<const mint> f) { return inv(f,\
    \ f.size()); }\n\n// c[0] multiplies a[k-1], c[1] multiplies a[k-2], etc.\ninline\
    \ mint linear_recurrence(std::span<const mint> initial, std::span<const mint>\
    \ c, u64 k) {\n    const usize d = initial.size();\n    if (!d || c.size() !=\
    \ d) throw std::invalid_argument(\"initial and c must have the same positive length\"\
    );\n    if (k < d) return initial[static_cast<usize>(k)];\n    if (d >= max_size)\
    \ throw std::length_error(\"daily recurrence exceeds NTT limit\");\n    poly q(d+1);\n\
    \    q[0] = 1;\n    for (usize i = 0; i < d; ++i) q[i+1] = -c[i];\n    auto p\
    \ = ntt998::convolution(initial, q);\n    p.resize(d);\n    for (; k; k >>= 1)\
    \ {\n        auto neg = q;\n        for (usize i = 1; i < neg.size(); i += 2)\
    \ neg[i] = -neg[i];\n        auto a = ntt998::convolution(p, neg);\n        auto\
    \ b = ntt998::convolution(q, neg);\n        for (usize i = 0; i < d; ++i) p[i]\
    \ = a[2*i + (k & 1)];\n        for (usize i = 0; i <= d; ++i) q[i] = b[2*i];\n\
    \    }\n    return p[0]; // q[0] remains 1.\n}\n}\n#line 2 \"daily/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/ntt998.hpp.html\n// Compatibility\
    \ include. New code should include \"daily/convolution/ntt998.hpp\" directly.\n\
    #line 2 \"data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/data-structure/UnionFind.hpp.html\n\
    // Compatibility include. New code should include \"daily/data-structure/UnionFind.hpp\"\
    \ directly.\n#line 14 \"tests/daily.cpp\"\n\nnamespace nt = eez::daily::ntt998;\n\
    namespace fps = eez::daily::fps998;\nusing nt::mint;\nusing nt::usize;\n\nstatic\
    \ fps::poly naive(std::span<const mint> a, std::span<const mint> b) {\n    if\
    \ (a.empty() || b.empty()) return {};\n    fps::poly r(a.size() + b.size() - 1);\n\
    \    for (usize i = 0; i < a.size(); ++i)\n        for (usize j = 0; j < b.size();\
    \ ++j) r[i+j] += a[i] * b[j];\n    return r;\n}\n\nint main() {\n    UnionFind\
    \ dsu(3);\n    assert(dsu.merge(0,1) && dsu.same(0,1) && !dsu.same(0,2));\n  \
    \  assert(mint{-1}.val() == nt::mod - 1);\n    assert(mint{std::numeric_limits<std::int64_t>::min()}\
    \ == mint{532218398});\n    assert((nt::convolution_mod(std::vector<int>{-1, 2},\
    \ std::vector<unsigned>{3, 5})\n            == std::vector<int>{int(nt::mod -\
    \ 3), 1, 10}));\n    std::mt19937_64 rng(42);\n    for (usize n : {0, 1, 2, 31,\
    \ 32, 33, 63, 64, 65, 129, 257}) {\n        for (usize m : {0, 1, 32, 33, 65,\
    \ 137}) {\n            fps::poly a(n), b(m);\n            for (auto& x : a) x\
    \ = rng();\n            for (auto& x : b) x = rng();\n            assert(nt::convolution(a,\
    \ b) == naive(a, b));\n            assert(nt::square(a) == naive(a, a));\n   \
    \     }\n    }\n    for (usize n : {1, 3, 31, 63, 64, 65, 129, 257, 1000}) {\n\
    \        fps::poly f(n/2+1);\n        f[0] = 7;\n        for (usize i = 1; i <\
    \ f.size(); ++i) f[i] = rng();\n        auto product = naive(f, fps::inv(f, n));\n\
    \        assert(product[0] == 1);\n        for (usize i = 1; i < n; ++i) assert(product[i]\
    \ == 0);\n    }\n    assert(fps::inv({}, 0).empty());\n    try { (void)fps::inv({},\
    \ 1); assert(false); } catch (const std::invalid_argument&) {}\n    for (usize\
    \ d : {1, 2, 7, 33, 74}) {\n        fps::poly a(d+200), c(d);\n        for (usize\
    \ i = 0; i < d; ++i) a[i] = rng(), c[i] = rng();\n        for (usize i = d; i\
    \ < a.size(); ++i)\n            for (usize j = 0; j < d; ++j) a[i] += c[j] * a[i-1-j];\n\
    \        for (usize k : {usize{0}, d-1, d, d+1, d+17, d+199})\n            assert(fps::linear_recurrence(std::span{a}.first(d),\
    \ c, k) == a[k]);\n    }\n    constexpr auto k = std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(fps::linear_recurrence(fps::poly{7}, fps::poly{2}, k) == mint{7} *\
    \ mint{2}.pow(k));\n\n    auto* in = std::tmpfile();\n    auto* out = std::tmpfile();\n\
    \    assert(in && out);\n    const std::string large(40000, 'x');\n    std::fprintf(in,\
    \ \"%s -9223372036854775808 18446744073709551615 +17 2147483648 --1 bad 8\", large.c_str());\n\
    \    std::rewind(in);\n    {\n        eez::daily::fastio io(in, out);\n      \
    \  std::string word;\n        long long lo;\n        unsigned long long hi;\n\
    \        int v;\n        assert(io.read(word, lo, hi, v));\n        assert(word\
    \ == large && lo == std::numeric_limits<long long>::min()\n               && hi\
    \ == std::numeric_limits<unsigned long long>::max() && v == 17);\n        for\
    \ (int i = 0; i < 3; ++i) assert(!io.read(v) && v == 17);\n        assert(io.read(v)\
    \ && v == 8 && !io.read(v));\n        assert(io.print(word, \"ok\", lo, hi, v)\
    \ && io.flush());\n    }\n    std::rewind(out);\n    const std::string expected\
    \ = large + \" ok -9223372036854775808 18446744073709551615 8\\n\";\n    std::string\
    \ actual(expected.size(), '\\0');\n    assert(std::fread(actual.data(), 1, actual.size(),\
    \ out) == actual.size());\n    assert(actual == expected && std::fgetc(out) ==\
    \ EOF);\n    std::fclose(in);\n    std::fclose(out);\n}\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    // Check that the categorized headers and former include paths coexist.\n#include\
    \ \"../daily/convolution/ntt998.hpp\"\n#include \"../daily/data-structure/UnionFind.hpp\"\
    \n#include \"../daily/io/fastio.hpp\"\n#include \"../daily/fastio.hpp\"\n#include\
    \ \"../daily/fps998.hpp\"\n#include \"../daily/ntt998.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include \"../daily/fps/fps998.hpp\"\n\nnamespace nt = eez::daily::ntt998;\n\
    namespace fps = eez::daily::fps998;\nusing nt::mint;\nusing nt::usize;\n\nstatic\
    \ fps::poly naive(std::span<const mint> a, std::span<const mint> b) {\n    if\
    \ (a.empty() || b.empty()) return {};\n    fps::poly r(a.size() + b.size() - 1);\n\
    \    for (usize i = 0; i < a.size(); ++i)\n        for (usize j = 0; j < b.size();\
    \ ++j) r[i+j] += a[i] * b[j];\n    return r;\n}\n\nint main() {\n    UnionFind\
    \ dsu(3);\n    assert(dsu.merge(0,1) && dsu.same(0,1) && !dsu.same(0,2));\n  \
    \  assert(mint{-1}.val() == nt::mod - 1);\n    assert(mint{std::numeric_limits<std::int64_t>::min()}\
    \ == mint{532218398});\n    assert((nt::convolution_mod(std::vector<int>{-1, 2},\
    \ std::vector<unsigned>{3, 5})\n            == std::vector<int>{int(nt::mod -\
    \ 3), 1, 10}));\n    std::mt19937_64 rng(42);\n    for (usize n : {0, 1, 2, 31,\
    \ 32, 33, 63, 64, 65, 129, 257}) {\n        for (usize m : {0, 1, 32, 33, 65,\
    \ 137}) {\n            fps::poly a(n), b(m);\n            for (auto& x : a) x\
    \ = rng();\n            for (auto& x : b) x = rng();\n            assert(nt::convolution(a,\
    \ b) == naive(a, b));\n            assert(nt::square(a) == naive(a, a));\n   \
    \     }\n    }\n    for (usize n : {1, 3, 31, 63, 64, 65, 129, 257, 1000}) {\n\
    \        fps::poly f(n/2+1);\n        f[0] = 7;\n        for (usize i = 1; i <\
    \ f.size(); ++i) f[i] = rng();\n        auto product = naive(f, fps::inv(f, n));\n\
    \        assert(product[0] == 1);\n        for (usize i = 1; i < n; ++i) assert(product[i]\
    \ == 0);\n    }\n    assert(fps::inv({}, 0).empty());\n    try { (void)fps::inv({},\
    \ 1); assert(false); } catch (const std::invalid_argument&) {}\n    for (usize\
    \ d : {1, 2, 7, 33, 74}) {\n        fps::poly a(d+200), c(d);\n        for (usize\
    \ i = 0; i < d; ++i) a[i] = rng(), c[i] = rng();\n        for (usize i = d; i\
    \ < a.size(); ++i)\n            for (usize j = 0; j < d; ++j) a[i] += c[j] * a[i-1-j];\n\
    \        for (usize k : {usize{0}, d-1, d, d+1, d+17, d+199})\n            assert(fps::linear_recurrence(std::span{a}.first(d),\
    \ c, k) == a[k]);\n    }\n    constexpr auto k = std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(fps::linear_recurrence(fps::poly{7}, fps::poly{2}, k) == mint{7} *\
    \ mint{2}.pow(k));\n\n    auto* in = std::tmpfile();\n    auto* out = std::tmpfile();\n\
    \    assert(in && out);\n    const std::string large(40000, 'x');\n    std::fprintf(in,\
    \ \"%s -9223372036854775808 18446744073709551615 +17 2147483648 --1 bad 8\", large.c_str());\n\
    \    std::rewind(in);\n    {\n        eez::daily::fastio io(in, out);\n      \
    \  std::string word;\n        long long lo;\n        unsigned long long hi;\n\
    \        int v;\n        assert(io.read(word, lo, hi, v));\n        assert(word\
    \ == large && lo == std::numeric_limits<long long>::min()\n               && hi\
    \ == std::numeric_limits<unsigned long long>::max() && v == 17);\n        for\
    \ (int i = 0; i < 3; ++i) assert(!io.read(v) && v == 17);\n        assert(io.read(v)\
    \ && v == 8 && !io.read(v));\n        assert(io.print(word, \"ok\", lo, hi, v)\
    \ && io.flush());\n    }\n    std::rewind(out);\n    const std::string expected\
    \ = large + \" ok -9223372036854775808 18446744073709551615 8\\n\";\n    std::string\
    \ actual(expected.size(), '\\0');\n    assert(std::fread(actual.data(), 1, actual.size(),\
    \ out) == actual.size());\n    assert(actual == expected && std::fgetc(out) ==\
    \ EOF);\n    std::fclose(in);\n    std::fclose(out);\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/io/fastio.hpp
  - daily/fastio.hpp
  - daily/fps998.hpp
  - daily/fps/fps998.hpp
  - daily/ntt998.hpp
  - data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/daily.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily.cpp
layout: document
redirect_from:
- /library/tests/daily.cpp
- /library/tests/daily.cpp.html
title: tests/daily.cpp
---
