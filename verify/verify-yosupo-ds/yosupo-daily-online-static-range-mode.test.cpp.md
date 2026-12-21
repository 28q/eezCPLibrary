---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeModeIndex.hpp
    title: "\u9759\u7684\u533A\u9593\u6700\u983B\u5024\uFF08\u7167\u4F1A\u306E\u4E8B\
      \u524D\u767B\u9332\u4E0D\u8981\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_range_mode_query
    links:
    - https://judge.yosupo.jp/problem/static_range_mode_query
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_mode_query\"\n\
    #line 2 \"daily/data-structure/RangeModeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Less = std::less<T>>\nclass\
    \ RangeModeIndex {\n    using S = std::size_t;\n    Less less_;\n    S width_,\
    \ blocks_;\n    std::vector<T> keys_;\n    std::vector<S> ids_, occurrence_, mode_;\n\
    \    std::vector<std::vector<S>> positions_;\n\npublic:\n    struct Result { T\
    \ value; S frequency; };\n\n    explicit RangeModeIndex(const std::vector<T>&\
    \ a, Less less = {})\n        : less_(std::move(less)), width_(1 + static_cast<S>(std::sqrt(static_cast<long\
    \ double>(a.size())))),\n          blocks_(a.size() / width_), keys_(a), ids_(a.size()),\
    \ occurrence_(a.size()) {\n        std::stable_sort(keys_.begin(), keys_.end(),\
    \ less_);\n        keys_.erase(std::unique(keys_.begin(), keys_.end(),\n     \
    \       [&](const T& a, const T& b) { return !less_(a, b) && !less_(b, a); }),\
    \ keys_.end());\n        positions_.resize(keys_.size());\n        for (S i =\
    \ 0; i < a.size(); ++i) {\n            ids_[i] = static_cast<S>(std::lower_bound(keys_.begin(),\
    \ keys_.end(), a[i], less_) - keys_.begin());\n            occurrence_[i] = positions_[ids_[i]].size();\n\
    \            positions_[ids_[i]].push_back(i);\n        }\n        if (blocks_\
    \ && blocks_ > mode_.max_size() / blocks_) throw std::length_error(\"RangeModeIndex\"\
    );\n        mode_.resize(blocks_ * blocks_);\n        for (S i = 0; i < blocks_;\
    \ ++i) {\n            std::vector<S> counts(keys_.size());\n            S best\
    \ = ids_[i * width_];\n            for (S j = i * width_; j < blocks_ * width_;\
    \ ++j) {\n                S k = ids_[j];\n                ++counts[k];\n     \
    \           if (counts[k] > counts[best] || (counts[k] == counts[best] && k <\
    \ best)) best = k;\n                if (j % width_ == width_ - 1) mode_[i * blocks_\
    \ + j / width_] = best;\n            }\n        }\n    }\n    S size() const {\
    \ return ids_.size(); }\n    std::optional<Result> mode(S l, S r) const {\n  \
    \      if (l > r || r > size()) throw std::out_of_range(\"RangeModeIndex range\"\
    );\n        if (l == r) return std::nullopt;\n        S best = ids_[l], count\
    \ = 0;\n        const auto lo = l / width_ + (l % width_ != 0), hi = r / width_;\n\
    \        if (lo < hi) {\n            best = mode_[lo * blocks_ + hi - 1];\n  \
    \          const auto& p = positions_[best];\n            count = static_cast<S>(std::lower_bound(p.begin(),\
    \ p.end(), r)\n                                  - std::lower_bound(p.begin(),\
    \ p.end(), l));\n        }\n        auto consider = [&](S i, bool from_left) {\n\
    \            const S k = ids_[i], rank = occurrence_[i];\n            const auto&\
    \ p = positions_[k];\n            if (from_left ? (rank && p[rank - 1] >= l)\n\
    \                          : (rank + 1 < p.size() && p[rank + 1] < r)) return;\n\
    \            const S available = from_left ? p.size() - rank : rank + 1;\n   \
    \         auto exists = [&](S offset) {\n                return offset < available\
    \ && (from_left ? p[rank + offset] < r : p[rank - offset] >= l);\n           \
    \ };\n            if (count && !exists(count - 1)) return;\n            S f =\
    \ count;\n            while (exists(f)) ++f;\n            if (f > count || (f\
    \ == count && k < best)) { best = k; count = f; }\n        };\n        if (lo\
    \ < hi) {\n            for (S i = l; i < lo * width_; ++i) consider(i, true);\n\
    \            for (S i = r; i > hi * width_;) consider(--i, false);\n        }\
    \ else {\n            for (S i = l; i < r; ++i) consider(i, true);\n        }\n\
    \        return Result{keys_[best], count};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int>\
    \ a(n);\n    for (auto& x : a) std::cin >> x;\n    eez::daily::RangeModeIndex<int>\
    \ index(a);\n    while (q--) {\n        std::size_t l, r;\n        std::cin >>\
    \ l >> r;\n        auto answer = index.mode(l, r);\n        std::cout << answer->value\
    \ << ' ' << answer->frequency << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_mode_query\"\
    \n#include \"../../daily/data-structure/RangeModeIndex.hpp\"\n#include <iostream>\n\
    #include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int>\
    \ a(n);\n    for (auto& x : a) std::cin >> x;\n    eez::daily::RangeModeIndex<int>\
    \ index(a);\n    while (q--) {\n        std::size_t l, r;\n        std::cin >>\
    \ l >> r;\n        auto answer = index.mode(l, r);\n        std::cout << answer->value\
    \ << ' ' << answer->frequency << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RangeModeIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-online-static-range-mode.test.cpp
---
