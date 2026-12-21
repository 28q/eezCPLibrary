---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_frequency
    links:
    - https://judge.yosupo.jp/problem/static_range_frequency
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\n\
    #line 2 \"daily/data-structure/WaveletMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct Level {\n        std::vector<std::size_t>\
    \ zeros;\n        std::size_t split;\n    };\n    std::vector<T> values_;\n  \
    \  std::vector<Level> levels_;\n    std::size_t n_;\n\n    std::size_t id(const\
    \ T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n\n    void validate(std::size_t l, std::size_t\
    \ r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n        (void)r;\n\
    \    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>& a) : values_(a),\
    \ n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n       \
    \ values_.erase(std::unique(values_.begin(), values_.end(),\n                \
    \                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),\n\
    \                      values_.end());\n        if (values_.size() <= 1) return;\n\
    \        std::vector<std::size_t> ids(n_), next(n_);\n        for (std::size_t\
    \ i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit = std::bit_width(values_.size()\
    \ - 1); bit-- > 0;) {\n            std::vector<std::size_t> z(n_ + 1);\n     \
    \       for (std::size_t i = 0; i < n_; ++i)\n                z[i + 1] = z[i]\
    \ + (((ids[i] >> bit) & 1) == 0);\n            const auto split = z.back();\n\
    \            std::size_t lo = 0, hi = split;\n            for (auto x : ids) next[((x\
    \ >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n            levels_.push_back({std::move(z),\
    \ split});\n        }\n    }\n\n    std::size_t size() const noexcept { return\
    \ n_; }\n\n    T kth(std::size_t l, std::size_t r, std::size_t k) const {\n  \
    \      validate(l, r);\n        assert(k < r - l);\n        std::size_t code =\
    \ 0;\n        for (const auto& [z, split] : levels_) {\n            const auto\
    \ zl = z[l], zr = z[r], count = zr - zl;\n            code <<= 1;\n          \
    \  if (k < count) {\n                l = zl;\n                r = zr;\n      \
    \      } else {\n                k -= count;\n                code |= 1;\n   \
    \             l = split + (l - zl);\n                r = split + (r - zr);\n \
    \           }\n        }\n        return values_[code];\n    }\n\nprivate:\n \
    \   std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const\
    \ {\n        if (bound >= values_.size()) return r - l;\n        std::size_t answer\
    \ = 0, bit = levels_.size();\n        for (const auto& [z, split] : levels_) {\n\
    \            const auto zl = z[l], zr = z[r];\n            if ((bound >> --bit)\
    \ & 1) {\n                answer += zr - zl;\n                l = split + (l -\
    \ zl);\n                r = split + (r - zr);\n            } else {\n        \
    \        l = zl;\n                r = zr;\n            }\n        }\n        return\
    \ answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        return less_id(l, r,\
    \ id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t r, const\
    \ T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n    \
    \    if (b == values_.size() || x < values_[b]) return 0;\n        return less_id(l,\
    \ r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t l,\
    \ std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int>\
    \ a(n);\n    for (auto& v : a) std::cin >> v;\n    const eez::daily::WaveletMatrix\
    \ wm(a);\n    while (q--) {\n        std::size_t l, r;\n        int x;\n     \
    \   std::cin >> l >> r >> x;\n        std::cout << wm.count(l, r, x) << '\\n';\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_frequency\"\
    \n#include \"../../daily/data-structure/WaveletMatrix.hpp\"\n#include <cstddef>\n\
    #include <iostream>\n#include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n, q;\n    if (!(std::cin >> n >>\
    \ q)) return 0;\n    std::vector<int> a(n);\n    for (auto& v : a) std::cin >>\
    \ v;\n    const eez::daily::WaveletMatrix wm(a);\n    while (q--) {\n        std::size_t\
    \ l, r;\n        int x;\n        std::cin >> l >> r >> x;\n        std::cout <<\
    \ wm.count(l, r, x) << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/WaveletMatrix.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-static-range-frequency.test.cpp
---
