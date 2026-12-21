---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/FareyIndex.hpp
    title: "Farey \u6570\u5217\u306E\u9806\u4F4D\u30FB\u9078\u629E\u3068\u539F\u59CB\
      \u683C\u5B50\u70B9\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/FareyIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FareyIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass FareyIndex {\npublic:\n    using U = std::uint64_t;\n    using Wide\
    \ = __uint128_t;\n    struct Fraction {\n        U numerator, denominator;\n \
    \       friend bool operator==(Fraction, Fraction) = default;\n    };\n\nprivate:\n\
    \    using I = __int128_t;\n    U n_, size_ = 0;\n    std::vector<std::int32_t>\
    \ mu_;\n\n    // Sum floor((a*i+b)/m) for i in [0,n). Only n is initially bounded\
    \ by the index.\n    static Wide floor_sum(U n, U m, U a, U b) {\n        Wide\
    \ sum = 0;\n        for (;;) {\n            if (a >= m) { sum += Wide(n) * (n\
    \ - 1) / 2 * (a / m); a %= m; }\n            if (b >= m) { sum += Wide(n) * (b\
    \ / m); b %= m; }\n            const Wide top = Wide(a) * n + b;\n           \
    \ if (top < m) return sum;\n            n = static_cast<U>(top / m);\n       \
    \     b = static_cast<U>(top % m);\n            std::swap(a, m);\n        }\n\
    \    }\n\n    U rank_sum(U p, U q) const {\n        I sum = 1; // 0/1.\n     \
    \   for (U l = 1, r; l <= n_; l = r + 1) {\n            const U blocks = n_ /\
    \ l;\n            r = n_ / blocks;\n            const I weight = I(mu_[r]) - mu_[l\
    \ - 1];\n            if (weight) sum += weight * I(floor_sum(blocks, q, p, p));\n\
    \        }\n        return static_cast<U>(sum);\n    }\n\npublic:\n    explicit\
    \ FareyIndex(U n, std::size_t max_denominator = 4'000'000) : n_(n) {\n       \
    \ if (!n) throw std::invalid_argument(\"Farey denominator bound must be positive\"\
    );\n        if (n > max_denominator || n > static_cast<U>(std::numeric_limits<std::int32_t>::max())\
    \ ||\n            n >= mu_.max_size())\n            throw std::length_error(\"\
    Farey sieve budget exceeded\");\n        mu_.resize(n + 1);\n        mu_[1] =\
    \ 1;\n        std::vector<bool> composite(n + 1);\n        std::vector<std::uint32_t>\
    \ primes;\n        for (U i = 2; i <= n; ++i) {\n            if (!composite[i])\
    \ { primes.push_back(static_cast<std::uint32_t>(i)); mu_[i] = -1; }\n        \
    \    for (U p : primes) {\n                if (p * i > n) break;\n           \
    \     composite[p * i] = true;\n                if (i % p == 0) break;\n     \
    \           mu_[p * i] = -mu_[i];\n            }\n        }\n        for (U i\
    \ = 1; i <= n; ++i) mu_[i] += mu_[i - 1];\n        size_ = rank_sum(1, 1);\n \
    \   }\n\n    U size() const { return size_; }\n\n    U count_leq(U p, U q) const\
    \ {\n        if (!q) throw std::invalid_argument(\"Farey rank needs a nonzero\
    \ denominator\");\n        if (!p) return 1;\n        return p >= q ? size_ :\
    \ rank_sum(p, q);\n    }\n\n    Fraction kth(U k) const {\n        if (k >= size_)\
    \ throw std::out_of_range(\"Farey rank outside sequence\");\n        Fraction\
    \ low{0,1}, high{1,1};\n        if (!k) return low;\n        if (k + 1 == size_)\
    \ return high;\n        for (;;) {\n            const auto move = [](Fraction\
    \ a, Fraction b, U steps) {\n                return Fraction{a.numerator + steps\
    \ * b.numerator, a.denominator + steps * b.denominator};\n            };\n   \
    \         const auto rank = [&](Fraction f) { return count_leq(f.numerator, f.denominator)\
    \ - 1; };\n            if (low.denominator + high.denominator > n_)\n        \
    \        throw std::logic_error(\"no Farey fraction between adjacent bounds\"\
    );\n            const Fraction mid = move(low, high, 1);\n            const U\
    \ at = rank(mid);\n            if (at == k) return mid;\n            const bool\
    \ upward = at < k;\n            auto& base = upward ? low : high;\n          \
    \  const Fraction other = upward ? high : low;\n            const U cap = (n_\
    \ - base.denominator) / other.denominator;\n            const auto same_side =\
    \ [&](U r) { return upward ? r < k : r > k; };\n            U good = 1, stop =\
    \ cap + 1;\n            while (good < cap) {\n                const U j = std::min(cap,\
    \ 2 * good);\n                const Fraction f = move(base, other, j);\n     \
    \           const U r = rank(f);\n                if (r == k) return f;\n    \
    \            if (!same_side(r)) { stop = j; break; }\n                good = j;\n\
    \            }\n            while (stop - good > 1) {\n                const U\
    \ j = good + (stop - good) / 2;\n                const Fraction f = move(base,\
    \ other, j);\n                const U r = rank(f);\n                if (r == k)\
    \ return f;\n                if (same_side(r)) good = j;\n                else\
    \ stop = j;\n            }\n            base = move(base, other, good);\n    \
    \    }\n    }\n\n    Wide primitive_rectangle(U width, U height) const {\n   \
    \     const U limit = std::min(width, height);\n        if (limit > n_) throw\
    \ std::out_of_range(\"primitive rectangle exceeds Farey sieve\");\n        I sum\
    \ = 0;\n        for (U l = 1, r; l <= limit; l = r + 1) {\n            const U\
    \ w = width / l, h = height / l;\n            r = std::min(width / w, height /\
    \ h);\n            sum += (I(mu_[r]) - mu_[l - 1]) * w * h;\n        }\n     \
    \   return static_cast<Wide>(sum);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 3 \"verify/custom/farey_index.cpp\"\n#include <iostream>\n#line 5 \"verify/custom/farey_index.cpp\"\
    \n\nstatic void print(__uint128_t value) {\n    char digits[40];\n    int n =\
    \ 0;\n    do { digits[n++] = '0' + value % 10; value /= 10; } while (value);\n\
    \    while (n) std::cout << digits[--n];\n    std::cout << '\\n';\n}\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    using\
    \ eez::daily::FareyIndex;\n    std::uint64_t n;\n    int queries;\n    while (std::cin\
    \ >> n >> queries) {\n        const FareyIndex index(n);\n        while (queries--)\
    \ {\n            char kind;\n            std::cin >> kind;\n            try {\n\
    \                std::uint64_t a, b;\n                if (kind == 'S') {\n   \
    \                 std::cout << index.size() << '\\n';\n                } else\
    \ if (kind == 'K') {\n                    std::cin >> a;\n                   \
    \ const auto f = index.kth(a);\n                    std::cout << f.numerator <<\
    \ ' ' << f.denominator << '\\n';\n                } else {\n                 \
    \   std::cin >> a >> b;\n                    if (kind == 'R') std::cout << index.count_leq(a,b)\
    \ << '\\n';\n                    else if (kind == 'P') print(index.primitive_rectangle(a,b));\n\
    \                    else throw std::invalid_argument(\"unknown query\");\n  \
    \              }\n            } catch (const std::out_of_range&) {\n         \
    \       std::cout << \"invalid\\n\";\n            } catch (const std::invalid_argument&)\
    \ {\n                std::cout << \"invalid\\n\";\n            }\n        }\n\
    \    }\n}\n"
  code: "#include \"../../daily/math/FareyIndex.hpp\"\n#include <cstdint>\n#include\
    \ <iostream>\n#include <stdexcept>\n\nstatic void print(__uint128_t value) {\n\
    \    char digits[40];\n    int n = 0;\n    do { digits[n++] = '0' + value % 10;\
    \ value /= 10; } while (value);\n    while (n) std::cout << digits[--n];\n   \
    \ std::cout << '\\n';\n}\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using eez::daily::FareyIndex;\n    std::uint64_t\
    \ n;\n    int queries;\n    while (std::cin >> n >> queries) {\n        const\
    \ FareyIndex index(n);\n        while (queries--) {\n            char kind;\n\
    \            std::cin >> kind;\n            try {\n                std::uint64_t\
    \ a, b;\n                if (kind == 'S') {\n                    std::cout <<\
    \ index.size() << '\\n';\n                } else if (kind == 'K') {\n        \
    \            std::cin >> a;\n                    const auto f = index.kth(a);\n\
    \                    std::cout << f.numerator << ' ' << f.denominator << '\\n';\n\
    \                } else {\n                    std::cin >> a >> b;\n         \
    \           if (kind == 'R') std::cout << index.count_leq(a,b) << '\\n';\n   \
    \                 else if (kind == 'P') print(index.primitive_rectangle(a,b));\n\
    \                    else throw std::invalid_argument(\"unknown query\");\n  \
    \              }\n            } catch (const std::out_of_range&) {\n         \
    \       std::cout << \"invalid\\n\";\n            } catch (const std::invalid_argument&)\
    \ {\n                std::cout << \"invalid\\n\";\n            }\n        }\n\
    \    }\n}\n"
  dependsOn:
  - daily/math/FareyIndex.hpp
  isVerificationFile: false
  path: verify/custom/farey_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/farey_index.cpp
layout: document
redirect_from:
- /library/verify/custom/farey_index.cpp
- /library/verify/custom/farey_index.cpp.html
title: verify/custom/farey_index.cpp
---
