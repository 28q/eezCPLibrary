---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/DirectionalTokenSlide.hpp
    title: "L \u306E\u5DE6\u79FB\u52D5\u30FBR \u306E\u53F3\u79FB\u52D5\u306B\u3088\
      \u308B\u7A7A\u6B04\u4ED8\u304D\u6587\u5B57\u5217\u306E\u6700\u5C0F\u5909\u63DB\
      \u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DirectionalTokenSlide.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <string_view>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// A token walks from 'from' to 'to', one cell at a time, in the current\
    \ board.\nstruct DirectionalTokenSlideRun {\n    std::size_t from, to;\n};\nstruct\
    \ DirectionalTokenSlidePlan {\n    std::uint64_t moves;\n    std::vector<DirectionalTokenSlideRun>\
    \ runs;\n};\n\nnamespace directional_token_slide_detail {\ntemplate<class OnMove>\n\
    inline std::optional<std::uint64_t> scan(std::string_view p, std::string_view\
    \ q, OnMove on_move) {\n    if (p.size() != q.size()) return std::nullopt;\n \
    \   const std::size_t n = p.size();\n    std::uint64_t moves = 0;\n    bool overflow\
    \ = false;\n    std::size_t i = 0, j = 0;\n    for (;;) {\n        while (i <\
    \ n && p[i] == '_') ++i;\n        while (j < n && q[j] == '_') ++j;\n        if\
    \ (i == n || j == n) {\n            if (i != j) return std::nullopt;\n       \
    \     if (overflow) throw std::overflow_error(\"directional token slide count\"\
    );\n            return moves;\n        }\n        const char t = p[i];\n     \
    \   if ((t != 'L' && t != 'R') || t != q[j]) return std::nullopt;\n        if\
    \ ((t == 'L' && j > i) || (t == 'R' && j < i)) return std::nullopt;\n        if\
    \ (i != j) {\n            const std::size_t d = i < j ? j - i : i - j;\n     \
    \       if (d > std::numeric_limits<std::uint64_t>::max() - moves) overflow =\
    \ true;\n            else moves += static_cast<std::uint64_t>(d);\n          \
    \  on_move(DirectionalTokenSlideRun{i, j});\n        }\n        ++i;\n       \
    \ ++j;\n    }\n}\n} // namespace directional_token_slide_detail\n\n// Exactly\
    \ the two unit moves \"_L\" -> \"L_\" and \"R_\" -> \"_R\" are allowed.\ninline\
    \ std::optional<std::uint64_t> directional_token_slide_distance(\n    std::string_view\
    \ source, std::string_view target) {\n    return directional_token_slide_detail::scan(source,\
    \ target, [](DirectionalTokenSlideRun) {});\n}\n\ninline std::optional<DirectionalTokenSlidePlan>\
    \ directional_token_slide_plan(\n    std::string_view source, std::string_view\
    \ target) {\n    DirectionalTokenSlidePlan plan{};\n    std::vector<DirectionalTokenSlideRun>\
    \ right;\n    const auto distance = directional_token_slide_detail::scan(source,\
    \ target, [&](auto run) {\n        (run.from > run.to ? plan.runs : right).push_back(run);\n\
    \    });\n    if (!distance) return std::nullopt;\n    plan.moves = *distance;\n\
    \    // Left movers first, left to right. Right movers next, right to left.\n\
    \    plan.runs.insert(plan.runs.end(), right.rbegin(), right.rend());\n    return\
    \ plan;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_directional_token_slide.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 5 \"tests/daily_directional_token_slide.cpp\"\
    \n#include <iostream>\n#include <queue>\n#include <string>\n#line 9 \"tests/daily_directional_token_slide.cpp\"\
    \n\nnamespace {\nint code(const std::string& s) {\n    int v = 0;\n    for (char\
    \ c : s) v = v * 3 + (c == '_' ? 0 : (c == 'L' ? 1 : 2));\n    return v;\n}\n\
    void replay(std::string cur, const std::string& dst, const eez::daily::DirectionalTokenSlidePlan&\
    \ p) {\n    std::uint64_t units = 0;\n    std::vector<int> ids(cur.size());\n\
    \    std::vector<bool> used(cur.size());\n    for (int i = 0; i < int(cur.size());\
    \ ++i) ids[i] = i;\n    for (auto [pos,to] : p.runs) {\n        assert(pos < cur.size()\
    \ && to < cur.size() && pos != to);\n        assert(!used[ids[pos]]);\n      \
    \  used[ids[pos]] = true;\n        while (pos != to) {\n            auto next\
    \ = pos < to ? pos + 1 : pos - 1;\n            assert(cur[next] == '_' && cur[pos]\
    \ == (pos < to ? 'R' : 'L'));\n            std::swap(cur[pos], cur[next]);\n \
    \           std::swap(ids[pos], ids[next]);\n            pos = next;\n       \
    \     ++units;\n        }\n    }\n    assert(cur == dst && units == p.moves);\n\
    }\n}\nint main() {\n    using namespace eez::daily;\n    std::uint64_t checked\
    \ = 0;\n    for (int n = 0, count = 1; n <= 6; ++n, count *= 3) {\n        std::vector<std::string>\
    \ s(count, std::string(n, '_'));\n        std::vector<std::vector<int>> edges(count);\n\
    \        for (int v = 0; v < count; ++v) {\n            int t = v;\n         \
    \   for (int j = n; j-- > 0;) {\n                s[v][j] = \"_LR\"[t % 3];\n \
    \               t /= 3;\n            }\n            for (int j = 1; j < n; ++j)\
    \ {\n                std::string tmp = s[v];\n                auto adjacent =\
    \ tmp.substr(j-1, 2);\n                if (adjacent != \"_L\" && adjacent != \"\
    R_\") continue;\n                std::swap(tmp[j-1], tmp[j]);\n              \
    \  edges[v].push_back(code(tmp));\n            }\n        }\n        for (int\
    \ a = 0; a < count; ++a) {\n            std::vector<int> dist(count, -1);\n  \
    \          std::queue<int> q;\n            q.push(a);\n            dist[a] = 0;\n\
    \            while (!q.empty()) {\n                auto v = q.front(); q.pop();\n\
    \                for (auto z : edges[v]) if (dist[z] < 0) {\n                \
    \    dist[z] = dist[v] + 1;\n                    q.push(z);\n                }\n\
    \            }\n            for (int b = 0; b < count; ++b) {\n              \
    \  const auto d = directional_token_slide_distance(s[a],s[b]);\n             \
    \   const auto p = directional_token_slide_plan(s[a],s[b]);\n                assert(d.has_value()\
    \ == (dist[b] >= 0) && p.has_value() == d.has_value());\n                if (d)\
    \ {\n                    assert(*d == static_cast<std::uint64_t>(dist[b]) && p->moves\
    \ == *d);\n                    replay(s[a],s[b],*p);\n                }\n    \
    \            ++checked;\n            }\n        }\n    }\n    assert(checked ==\
    \ 597871);\n    assert(!directional_token_slide_plan(\"R_\", \"R\"));\n    assert(!directional_token_slide_distance(\"\
    L?\", \"L?\"));\n    assert(!directional_token_slide_plan(\"_\", \"?\"));\n  \
    \  assert(!directional_token_slide_plan(\"?\", \"_\"));\n    // The uncompressed\
    \ witness would contain ten billion steps.\n    std::string r(100000, 'R'), holes(100000,\
    \ '_');\n    const auto large = directional_token_slide_plan(r + holes, holes\
    \ + r);\n    assert(large && large->moves == UINT64_C(10000000000) && large->runs.size()\
    \ == r.size());\n    assert(large->runs.front().from == 99999 && large->runs.front().to\
    \ == 199999);\n    assert(large->runs.back().from == 0 && large->runs.back().to\
    \ == 100000);\n    assert(directional_token_slide_distance(r + holes, holes +\
    \ r) == large->moves);\n    std::cout << checked << \" exhaustive source/target\
    \ pairs, all reachable witnesses replayed\\n\";\n}\n"
  code: "#include \"../daily/string/DirectionalTokenSlide.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <queue>\n\
    #include <string>\n#include <vector>\n\nnamespace {\nint code(const std::string&\
    \ s) {\n    int v = 0;\n    for (char c : s) v = v * 3 + (c == '_' ? 0 : (c ==\
    \ 'L' ? 1 : 2));\n    return v;\n}\nvoid replay(std::string cur, const std::string&\
    \ dst, const eez::daily::DirectionalTokenSlidePlan& p) {\n    std::uint64_t units\
    \ = 0;\n    std::vector<int> ids(cur.size());\n    std::vector<bool> used(cur.size());\n\
    \    for (int i = 0; i < int(cur.size()); ++i) ids[i] = i;\n    for (auto [pos,to]\
    \ : p.runs) {\n        assert(pos < cur.size() && to < cur.size() && pos != to);\n\
    \        assert(!used[ids[pos]]);\n        used[ids[pos]] = true;\n        while\
    \ (pos != to) {\n            auto next = pos < to ? pos + 1 : pos - 1;\n     \
    \       assert(cur[next] == '_' && cur[pos] == (pos < to ? 'R' : 'L'));\n    \
    \        std::swap(cur[pos], cur[next]);\n            std::swap(ids[pos], ids[next]);\n\
    \            pos = next;\n            ++units;\n        }\n    }\n    assert(cur\
    \ == dst && units == p.moves);\n}\n}\nint main() {\n    using namespace eez::daily;\n\
    \    std::uint64_t checked = 0;\n    for (int n = 0, count = 1; n <= 6; ++n, count\
    \ *= 3) {\n        std::vector<std::string> s(count, std::string(n, '_'));\n \
    \       std::vector<std::vector<int>> edges(count);\n        for (int v = 0; v\
    \ < count; ++v) {\n            int t = v;\n            for (int j = n; j-- > 0;)\
    \ {\n                s[v][j] = \"_LR\"[t % 3];\n                t /= 3;\n    \
    \        }\n            for (int j = 1; j < n; ++j) {\n                std::string\
    \ tmp = s[v];\n                auto adjacent = tmp.substr(j-1, 2);\n         \
    \       if (adjacent != \"_L\" && adjacent != \"R_\") continue;\n            \
    \    std::swap(tmp[j-1], tmp[j]);\n                edges[v].push_back(code(tmp));\n\
    \            }\n        }\n        for (int a = 0; a < count; ++a) {\n       \
    \     std::vector<int> dist(count, -1);\n            std::queue<int> q;\n    \
    \        q.push(a);\n            dist[a] = 0;\n            while (!q.empty())\
    \ {\n                auto v = q.front(); q.pop();\n                for (auto z\
    \ : edges[v]) if (dist[z] < 0) {\n                    dist[z] = dist[v] + 1;\n\
    \                    q.push(z);\n                }\n            }\n          \
    \  for (int b = 0; b < count; ++b) {\n                const auto d = directional_token_slide_distance(s[a],s[b]);\n\
    \                const auto p = directional_token_slide_plan(s[a],s[b]);\n   \
    \             assert(d.has_value() == (dist[b] >= 0) && p.has_value() == d.has_value());\n\
    \                if (d) {\n                    assert(*d == static_cast<std::uint64_t>(dist[b])\
    \ && p->moves == *d);\n                    replay(s[a],s[b],*p);\n           \
    \     }\n                ++checked;\n            }\n        }\n    }\n    assert(checked\
    \ == 597871);\n    assert(!directional_token_slide_plan(\"R_\", \"R\"));\n   \
    \ assert(!directional_token_slide_distance(\"L?\", \"L?\"));\n    assert(!directional_token_slide_plan(\"\
    _\", \"?\"));\n    assert(!directional_token_slide_plan(\"?\", \"_\"));\n    //\
    \ The uncompressed witness would contain ten billion steps.\n    std::string r(100000,\
    \ 'R'), holes(100000, '_');\n    const auto large = directional_token_slide_plan(r\
    \ + holes, holes + r);\n    assert(large && large->moves == UINT64_C(10000000000)\
    \ && large->runs.size() == r.size());\n    assert(large->runs.front().from ==\
    \ 99999 && large->runs.front().to == 199999);\n    assert(large->runs.back().from\
    \ == 0 && large->runs.back().to == 100000);\n    assert(directional_token_slide_distance(r\
    \ + holes, holes + r) == large->moves);\n    std::cout << checked << \" exhaustive\
    \ source/target pairs, all reachable witnesses replayed\\n\";\n}\n"
  dependsOn:
  - daily/string/DirectionalTokenSlide.hpp
  isVerificationFile: false
  path: tests/daily_directional_token_slide.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:28:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_directional_token_slide.cpp
layout: document
redirect_from:
- /library/tests/daily_directional_token_slide.cpp
- /library/tests/daily_directional_token_slide.cpp.html
title: tests/daily_directional_token_slide.cpp
---
