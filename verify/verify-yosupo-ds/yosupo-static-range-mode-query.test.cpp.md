---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/RollbackMo.hpp
    title: "\u8FFD\u52A0\u30FB\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u3067\u533A\u9593\
      \u30AF\u30A8\u30EA\u3092\u51E6\u7406\u3059\u308B (Rollback Mo)"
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
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_mode_query\"\n\
    #line 2 \"daily/algorithm/RollbackMo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <span>\n\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// State starts empty. answer(id) records the answer without changing the\n\
    // represented sequence; those outputs must survive rollback.\ntemplate<class\
    \ State>\nvoid rollback_mo(int n, std::span<const std::pair<int,int>> ranges,\
    \ State& state) {\n    assert(n >= 0);\n    if (ranges.empty()) return;\n    const\
    \ int width = std::max(1, int(n / std::sqrt(ranges.size())));\n    struct Query\
    \ { int l, r, block; std::size_t id; };\n    std::vector<Query> pending;\n   \
    \ pending.reserve(ranges.size());\n    const auto empty = state.snapshot();\n\
    \    for (std::size_t id = 0; id < ranges.size(); ++id) {\n        const auto\
    \ [l, r] = ranges[id];\n        assert(0 <= l && l <= r && r <= n);\n        if\
    \ (l == r || l / width == (r-1) / width) {\n            for (int i = l; i < r;\
    \ ++i) state.add_right(i);\n            state.answer(id);\n            state.rollback(empty);\n\
    \        } else {\n            pending.push_back({l, r, l / width, id});\n   \
    \     }\n    }\n    std::sort(pending.begin(), pending.end(), [](const Query&\
    \ a, const Query& b) {\n        if (a.block != b.block) return a.block < b.block;\n\
    \        if (a.r != b.r) return a.r < b.r;\n        return a.id < b.id;\n    });\n\
    \    int block = -1, boundary = 0, right = 0;\n    for (const auto& q : pending)\
    \ {\n        if (q.block != block) {\n            state.rollback(empty);\n   \
    \         block = q.block;\n            // A crossing query guarantees that boundary\
    \ <= n.\n            boundary = right = (block + 1) * width;\n        }\n    \
    \    while (right < q.r) state.add_right(right++);\n        const auto suffix\
    \ = state.snapshot();\n        for (int i = boundary; i > q.l;) state.add_left(--i);\n\
    \        state.answer(q.id);\n        state.rollback(suffix);\n    }\n    state.rollback(empty);\n\
    }\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp\"\
    \n\n#include <iostream>\n\nstruct ModeState {\n    const std::vector<int>& a;\n\
    \    std::vector<int> freq;\n    std::vector<std::pair<int,int>> undo;\n    std::vector<std::pair<int,int>>\
    \ answers;\n    int mode = -1;\n\n    std::size_t snapshot() const { return undo.size();\
    \ }\n    void add_right(int i) {\n        int x = a[i];\n        undo.emplace_back(x,\
    \ mode);\n        ++freq[x];\n        if (mode == -1 || freq[x] > freq[mode])\
    \ mode = x;\n    }\n    void add_left(int i) { add_right(i); }\n    void rollback(std::size_t\
    \ k) {\n        while (undo.size() > k) {\n            auto [x, old] = undo.back();\n\
    \            undo.pop_back();\n            --freq[x];\n            mode = old;\n\
    \        }\n    }\n    void answer(std::size_t id) { answers[id] = {mode, freq[mode]};\
    \ }\n};\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int>\
    \ a(n);\n    for (auto& x : a) std::cin >> x;\n    auto keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n\
    \    for (auto& x : a)\n        x = int(std::lower_bound(keys.begin(), keys.end(),\
    \ x)-keys.begin());\n    std::vector<std::pair<int,int>> ranges(q);\n    for (auto&\
    \ [l,r] : ranges) std::cin >> l >> r;\n    ModeState state{a, std::vector<int>(keys.size()),\
    \ {},\n                    std::vector<std::pair<int,int>>(q)};\n    state.undo.reserve(n);\n\
    \    eez::daily::rollback_mo(n, ranges, state);\n    for (auto [x,f] : state.answers)\
    \ std::cout << keys[x] << ' ' << f << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_range_mode_query\"\
    \n#include \"../../daily/algorithm/RollbackMo.hpp\"\n\n#include <iostream>\n\n\
    struct ModeState {\n    const std::vector<int>& a;\n    std::vector<int> freq;\n\
    \    std::vector<std::pair<int,int>> undo;\n    std::vector<std::pair<int,int>>\
    \ answers;\n    int mode = -1;\n\n    std::size_t snapshot() const { return undo.size();\
    \ }\n    void add_right(int i) {\n        int x = a[i];\n        undo.emplace_back(x,\
    \ mode);\n        ++freq[x];\n        if (mode == -1 || freq[x] > freq[mode])\
    \ mode = x;\n    }\n    void add_left(int i) { add_right(i); }\n    void rollback(std::size_t\
    \ k) {\n        while (undo.size() > k) {\n            auto [x, old] = undo.back();\n\
    \            undo.pop_back();\n            --freq[x];\n            mode = old;\n\
    \        }\n    }\n    void answer(std::size_t id) { answers[id] = {mode, freq[mode]};\
    \ }\n};\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<int>\
    \ a(n);\n    for (auto& x : a) std::cin >> x;\n    auto keys = a;\n    std::sort(keys.begin(),\
    \ keys.end());\n    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n\
    \    for (auto& x : a)\n        x = int(std::lower_bound(keys.begin(), keys.end(),\
    \ x)-keys.begin());\n    std::vector<std::pair<int,int>> ranges(q);\n    for (auto&\
    \ [l,r] : ranges) std::cin >> l >> r;\n    ModeState state{a, std::vector<int>(keys.size()),\
    \ {},\n                    std::vector<std::pair<int,int>>(q)};\n    state.undo.reserve(n);\n\
    \    eez::daily::rollback_mo(n, ranges, state);\n    for (auto [x,f] : state.answers)\
    \ std::cout << keys[x] << ' ' << f << '\\n';\n}\n"
  dependsOn:
  - daily/algorithm/RollbackMo.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-static-range-mode-query.test.cpp
---
