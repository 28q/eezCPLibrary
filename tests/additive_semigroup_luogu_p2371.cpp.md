---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/additive_semigroup.hpp
    title: "\u52A0\u6CD5\u534A\u7FA4\uFF08\u4F5C\u308C\u308B\u548C\u306E\u5224\u5B9A\
      \u3068\u533A\u9593\u5185\u306E\u500B\u6570\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://www.luogu.com.cn/problem/P2371.
  bundledCode: "#line 1 \"tests/additive_semigroup_luogu_p2371.cpp\"\n// Local verifier\
    \ for https://www.luogu.com.cn/problem/P2371.\n#line 2 \"daily/math/additive_semigroup.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Distinct sums of arbitrarily many\
    \ copies of nonnegative generators, including 0.\nclass AdditiveSemigroup {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    static constexpr\
    \ U limit = std::numeric_limits<I>::max();\n    static constexpr U inf = std::numeric_limits<U>::max();\n\
    \    U gcd_ = 0, mod_ = 0;\n    std::vector<U> dist_;\n\npublic:\n    // Space\
    \ O(m), where m = min positive generator / gcd of generators.\n    // Choose only\
    \ when m is small enough to allocate arrays of length m.\n    template<std::signed_integral\
    \ T = long long> requires (sizeof(T) <= sizeof(I))\n    explicit AdditiveSemigroup(const\
    \ std::vector<T>& generators) {\n        U smallest = inf;\n        for (I x :\
    \ generators) {\n            if (x < 0) throw std::invalid_argument(\"negative\
    \ generator\");\n            if (!x) continue;\n            gcd_ = std::gcd(gcd_,\
    \ U(x));\n            smallest = std::min(smallest, U(x));\n        }\n      \
    \  if (!gcd_) return;\n        mod_ = smallest / gcd_;\n        if (mod_ > dist_.max_size())\
    \ throw std::length_error(\"modulus too large\");\n        const U cap = limit\
    \ / gcd_;\n        std::vector<U> step(mod_, inf);\n        for (I value : generators)\
    \ if (value) {\n            const U x = U(value) / gcd_;\n            const U\
    \ r = x % mod_;\n            if (r) step[r] = std::min(step[r], x);\n        }\n\
    \        step.erase(std::remove(step.begin(), step.end(), inf), step.end());\n\
    \n        dist_.assign(mod_, inf);\n        dist_[0] = 0;\n        std::set<std::pair<U,\
    \ U>> queue{{0, 0}};\n        while (!queue.empty()) {\n            const U d\
    \ = queue.begin()->first;\n            queue.erase(queue.begin());\n         \
    \   for (U w : step) {\n                if (w > cap - d) continue;\n         \
    \       const U next = d + w, to = next % mod_;\n                if (next >= dist_[to])\
    \ continue;\n                if (dist_[to] != inf) queue.erase({dist_[to], to});\n\
    \                dist_[to] = next;\n                queue.emplace(next, to);\n\
    \            }\n        }\n    }\n\n    bool contains(I x) const {\n        if\
    \ (x < 0) return false;\n        if (!gcd_) return x == 0;\n        if (U(x) %\
    \ gcd_) return false;\n        const U y = U(x) / gcd_;\n        return dist_[y\
    \ % mod_] <= y;\n    }\n\n    U count_leq(I x) const {\n        if (x < 0) return\
    \ 0;\n        if (!gcd_) return 1;\n        const U y = U(x) / gcd_;\n       \
    \ U count = 0;\n        for (U d : dist_) if (d <= y) count += (y - d) / mod_\
    \ + 1;\n        return count;\n    }\n\n    U count_range(I lo, I hi) const {\
    \ // inclusive\n        if (lo > hi) return 0;\n        return count_leq(hi) -\
    \ (lo > 0 ? count_leq(lo - 1) : 0);\n    }\n};\n} // namespace eez::daily\n#line\
    \ 3 \"tests/additive_semigroup_luogu_p2371.cpp\"\n#include <iostream>\n\nint main()\
    \ {\n    int n;\n    std::int64_t lo, hi;\n    if (!(std::cin >> n >> lo >> hi))\
    \ return 0;\n    std::vector<std::int64_t> a(n);\n    for (auto& x : a) std::cin\
    \ >> x;\n    std::cout << eez::daily::AdditiveSemigroup(a).count_range(lo, hi)\
    \ << '\\n';\n}\n"
  code: "// Local verifier for https://www.luogu.com.cn/problem/P2371.\n#include \"\
    ../daily/math/additive_semigroup.hpp\"\n#include <iostream>\n\nint main() {\n\
    \    int n;\n    std::int64_t lo, hi;\n    if (!(std::cin >> n >> lo >> hi)) return\
    \ 0;\n    std::vector<std::int64_t> a(n);\n    for (auto& x : a) std::cin >> x;\n\
    \    std::cout << eez::daily::AdditiveSemigroup(a).count_range(lo, hi) << '\\\
    n';\n}\n"
  dependsOn:
  - daily/math/additive_semigroup.hpp
  isVerificationFile: false
  path: tests/additive_semigroup_luogu_p2371.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/additive_semigroup_luogu_p2371.cpp
layout: document
redirect_from:
- /library/tests/additive_semigroup_luogu_p2371.cpp
- /library/tests/additive_semigroup_luogu_p2371.cpp.html
title: tests/additive_semigroup_luogu_p2371.cpp
---
