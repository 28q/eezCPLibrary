---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/StrictNeighborAbsorption.hpp
    title: "\u5927\u5C0F\u306E\u7570\u306A\u308B\u96A3\u63A5\u5BFE\u306E\u548C\u3078\
      \u306E\u7E2E\u7D04\u306B\u3088\u308B\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"verification/cf733c_strict_absorption.cpp\"\n// Codeforces\
    \ 733C (local fixture driver, not an online judge verdict).\n#line 2 \"daily/algorithm/StrictNeighborAbsorption.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One step: a strictly larger positive weight absorbs a smaller neighbor.\n\
    struct StrictNeighborAbsorptionPlan {\n    struct Block {\n        std::size_t\
    \ first, last, pivot; // original half-open [first,last)\n        std::size_t\
    \ target;            // index of this block in Q\n        bool left_first;\n \
    \   };\n    struct Step {\n        std::size_t eater_index; // index in the CURRENT\
    \ sequence, zero-based\n        std::size_t eater_id, eaten_id; // indices in\
    \ the ORIGINAL sequence\n        char direction; // 'L' or 'R' relative to the\
    \ eater\n    };\n    std::size_t count = 0; // N-M, forced for every witness\n\
    \    std::vector<Block> blocks; // only nonsingleton blocks, left to right\n\n\
    \    template<class Visit>\n    void for_each_step(Visit visit) const {\n    \
    \    for (const auto& b : blocks) {\n            auto index = b.target + (b.pivot\
    \ - b.first);\n            auto left = [&] {\n                for (auto victim\
    \ = b.pivot; victim > b.first;) {\n                    visit(Step{index, b.pivot,\
    \ --victim, 'L'});\n                    --index;\n                }\n        \
    \    };\n            auto right = [&] {\n                for (auto victim = b.pivot\
    \ + 1; victim < b.last; ++victim)\n                    visit(Step{index, b.pivot,\
    \ victim, 'R'});\n            };\n            if (b.left_first) { left(); right();\
    \ }\n            else { right(); left(); }\n        }\n    }\n};\n\nnamespace\
    \ strict_neighbor_absorption_detail {\ntemplate<class Seq>\nvoid validate(const\
    \ Seq& v) {\n    using T = std::remove_cvref_t<decltype(v[std::size_t{}])>;\n\
    \    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>\n       \
    \           && std::numeric_limits<T>::digits <= 64,\n                  \"weights\
    \ must be integer values up to 64 bits (not bool)\");\n    for (std::size_t i\
    \ = 0; i < v.size(); ++i)\n        if (v[i] <= 0) throw std::invalid_argument(\"\
    weights must be positive\");\n}\ntemplate<class P, class Q, class Emit>\nbool\
    \ scan(const P& p, const Q& q, Emit emit) {\n    validate(p); validate(q);\n \
    \   if (q.size() > p.size()) return false;\n    std::size_t end = 0;\n    for\
    \ (std::size_t t = 0; t < q.size(); ++t) {\n        std::uint64_t remaining =\
    \ static_cast<std::uint64_t>(q[t]);\n        const auto first = end;\n       \
    \ auto pivot = first; // leftmost maximum in this block\n        while (remaining)\
    \ {\n            if (end == p.size()) return false;\n            const auto w\
    \ = static_cast<std::uint64_t>(p[end]);\n            if (w > remaining) return\
    \ false;\n            remaining -= w;\n            if (p[pivot] < p[end]) pivot\
    \ = end;\n            ++end;\n        }\n        if (end - first == 1) continue;\n\
    \        const bool left_first = pivot != first;\n        if (!left_first) {\n\
    \            // First maximum starts at the left boundary: choose the right\n\
    \            // endpoint of its plateau. All equal => no legal first operation.\n\
    \            while (pivot + 1 < end && p[pivot] == p[pivot + 1]) ++pivot;\n  \
    \          if (pivot + 1 == end) return false;\n        }\n        emit(StrictNeighborAbsorptionPlan::Block{first,\
    \ end, pivot, t, left_first});\n    }\n    return end == p.size();\n}\n} // namespace\
    \ strict_neighbor_absorption_detail\n\ntemplate<class P, class Q>\nstd::optional<std::size_t>\
    \ strict_neighbor_absorption_count(const P& p, const Q& q) {\n    if (!strict_neighbor_absorption_detail::scan(p,\
    \ q, [](const auto&){}))\n        return std::nullopt;\n    return p.size() -\
    \ q.size();\n}\ntemplate<class P, class Q>\nstd::optional<StrictNeighborAbsorptionPlan>\n\
    strict_neighbor_absorption_plan(const P& p, const Q& q) {\n    StrictNeighborAbsorptionPlan\
    \ h;\n    if (!strict_neighbor_absorption_detail::scan(p, q,\n            [&](const\
    \ auto& b){ h.blocks.push_back(b); }))\n        return std::nullopt;\n    h.count\
    \ = p.size() - q.size();\n    return h;\n}\n} // namespace eez::daily\n#line 5\
    \ \"verification/cf733c_strict_absorption.cpp\"\n#include <iostream>\n#line 7\
    \ \"verification/cf733c_strict_absorption.cpp\"\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,m;\n    if (!(std::cin >> n)) return\
    \ 0;\n    std::vector<std::uint64_t> p(n);\n    for (auto& x : p) std::cin >>\
    \ x;\n    std::cin >> m;\n    std::vector<std::uint64_t> q(m);\n    for (auto&\
    \ x : q) std::cin >> x;\n    auto h=eez::daily::strict_neighbor_absorption_plan(p,q);\n\
    \    if (!h) {std::cout << \"NO\\n\";return 0;}\n    std::cout << \"YES\\n\";\n\
    \    h->for_each_step([](const auto& s) {\n        std::cout << s.eater_index+1\
    \ << ' ' << s.direction << '\\n';\n    });\n}\n"
  code: "// Codeforces 733C (local fixture driver, not an online judge verdict).\n\
    #include \"../daily/algorithm/StrictNeighborAbsorption.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <iostream>\n#include <vector>\n\nint main() {\n \
    \   std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n,m;\n    if (!(std::cin >> n)) return 0;\n    std::vector<std::uint64_t> p(n);\n\
    \    for (auto& x : p) std::cin >> x;\n    std::cin >> m;\n    std::vector<std::uint64_t>\
    \ q(m);\n    for (auto& x : q) std::cin >> x;\n    auto h=eez::daily::strict_neighbor_absorption_plan(p,q);\n\
    \    if (!h) {std::cout << \"NO\\n\";return 0;}\n    std::cout << \"YES\\n\";\n\
    \    h->for_each_step([](const auto& s) {\n        std::cout << s.eater_index+1\
    \ << ' ' << s.direction << '\\n';\n    });\n}\n"
  dependsOn:
  - daily/algorithm/StrictNeighborAbsorption.hpp
  isVerificationFile: false
  path: verification/cf733c_strict_absorption.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/cf733c_strict_absorption.cpp
layout: document
redirect_from:
- /library/verification/cf733c_strict_absorption.cpp
- /library/verification/cf733c_strict_absorption.cpp.html
title: verification/cf733c_strict_absorption.cpp
---
