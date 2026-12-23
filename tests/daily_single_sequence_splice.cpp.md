---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/SingleSequenceSplice.hpp
    title: "1 \u56DE\u306E\u30D6\u30ED\u30C3\u30AF\u524A\u9664\u30FB\u633F\u5165\u3001\
      \u307E\u305F\u306F 1 \u8981\u7D20\u306E\u79FB\u52D5\u3067\u5217\u3092\u4E00\u81F4\
      \u3055\u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SingleSequenceSplice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Every valid start of one contiguous deletion is\
    \ in the inclusive interval [first,last].\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_deletion_positions(const P& p, const Q& q) {\n \
    \   const std::size_t n = p.size(), m = q.size();\n    if (n < m) return std::nullopt;\n\
    \    std::size_t prefix = 0, suffix = 0;\n    while (prefix < m && p[prefix] ==\
    \ q[prefix]) ++prefix;\n    while (suffix < m && p[n - suffix - 1] == q[m - suffix\
    \ - 1]) ++suffix;\n    if (m - suffix > prefix) return std::nullopt;\n    return\
    \ std::pair{m - suffix, prefix};\n}\n\n// Insert q[g,g+q.size()-p.size()) at gap\
    \ g in p. Both bounds are inclusive.\ntemplate<class P, class Q>\nstd::optional<std::pair<std::size_t,\
    \ std::size_t>>\nsingle_block_insertion_positions(const P& p, const Q& q) {\n\
    \    return single_block_deletion_positions(q, p);\n}\n\nstruct SingleElementMoveBox\
    \ {\n    std::size_t removed_first, removed_last;\n    std::size_t final_first,\
    \ final_last;\n};\n\n// Remove one element of p and reinsert it at its final 0-based\
    \ position in q.\n// The disjoint closed rectangles describe all (removed index,\
    \ final index) choices.\ntemplate<class P, class Q>\nstd::vector<SingleElementMoveBox>\
    \ single_element_moves(const P& p, const Q& q) {\n    const std::size_t n = p.size();\n\
    \    if (q.size() != n) return {};\n    std::size_t a = 0;\n    while (a < n &&\
    \ p[a] == q[a]) ++a;\n    std::vector<SingleElementMoveBox> answer;\n    if (a\
    \ == n) {\n        // Staying within a maximal run of equal elements makes exactly\
    \ no change.\n        for (std::size_t l = 0; l < n;) {\n            std::size_t\
    \ r = l + 1;\n            while (r < n && p[l] == p[r]) ++r;\n            answer.push_back({l,\
    \ r - 1, l, r - 1});\n            l = r;\n        }\n        return answer;\n\
    \    }\n    std::size_t b = n - 1;\n    while (p[b] == q[b]) --b;\n    auto add_extensions\
    \ = [&](std::size_t source, bool to_right) {\n        std::size_t l = a, r = b;\n\
    \        while (l && p[l - 1] == p[source]) --l;\n        while (r + 1 < n &&\
    \ p[r + 1] == p[source]) ++r;\n        if (to_right) answer.push_back({l, a, b,\
    \ r});\n        else answer.push_back({b, r, l, a});\n    };\n    if (p[a] ==\
    \ q[b]) {\n        auto t = a;\n        while (t < b && p[t + 1] == q[t]) ++t;\n\
    \        if (t == b) add_extensions(a, true);\n    }\n    if (p[b] == q[a]) {\n\
    \        auto t = a;\n        while (t < b && p[t] == q[t + 1]) ++t;\n       \
    \ if (t == b) add_extensions(b, false);\n    }\n    return answer;\n}\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_single_sequence_splice.cpp\"\n#include\
    \ <cassert>\n#line 4 \"tests/daily_single_sequence_splice.cpp\"\n#include <iostream>\n\
    #line 6 \"tests/daily_single_sequence_splice.cpp\"\n#include <string>\n#line 9\
    \ \"tests/daily_single_sequence_splice.cpp\"\n\nusing namespace eez::daily;\n\
    using Bounds = std::optional<std::pair<std::size_t,std::size_t>>;\n\nstatic std::vector<std::string>\
    \ words(int base, int max_len) {\n    std::vector<std::string> all{\"\"};\n  \
    \  for (std::size_t i = 0; i < all.size(); ++i) {\n        const auto w = all[i];\n\
    \        if (static_cast<int>(w.size()) < max_len)\n            for (int x = 0;\
    \ x < base; ++x) all.push_back(w + char('a' + x));\n    }\n    return all;\n}\n\
    static void oracle(const std::string& p, const std::string& q) {\n    Bounds gaps;\n\
    \    if (q.size() <= p.size()) {\n        const auto d = p.size() - q.size();\n\
    \        for (std::size_t g = 0; g <= q.size(); ++g) {\n            auto edit\
    \ = p;\n            edit.erase(g,d);\n            if (edit == q) {\n         \
    \       if (!gaps) gaps = std::pair{g,g};\n                else { assert(g ==\
    \ gaps->second + 1); gaps->second = g; }\n            }\n        }\n    }\n  \
    \  assert(single_block_deletion_positions(p,q) == gaps);\n    assert(single_block_insertion_positions(q,p)\
    \ == gaps);\n    if (gaps) for (auto g = gaps->first; g <= gaps->second; ++g)\
    \ {\n        auto edit = q;\n        edit.insert(g,p,g,p.size()-q.size());\n \
    \       assert(edit == p);\n    }\n    const auto boxes = single_element_moves(p,q);\n\
    \    if (p != q) assert(boxes.size() <= 2);\n    if (p.size() != q.size()) { assert(boxes.empty());\
    \ return; }\n    const auto n = p.size();\n    std::vector<int> expected(n*n),\
    \ got(n*n);\n    for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j\
    \ < n; ++j) {\n        auto edit = p;\n        char x = edit[i];\n        edit.erase(i,1);\n\
    \        edit.insert(j,1,x);\n        expected[i*n+j] = edit == q;\n    }\n  \
    \  for (auto b : boxes) {\n        assert(b.removed_first <= b.removed_last &&\
    \ b.removed_last < n);\n        assert(b.final_first <= b.final_last && b.final_last\
    \ < n);\n        for (auto i = b.removed_first; i <= b.removed_last; ++i)\n  \
    \          for (auto j = b.final_first; j <= b.final_last; ++j) ++got[i*n+j];\n\
    \    }\n    assert(got == expected);  // includes disjointness\n}\nint main()\
    \ {\n    std::size_t cases = 0;\n    for (auto [alphabet,depth] : {std::pair{2,7},\
    \ std::pair{3,5}}) {\n        const auto seqs = words(alphabet, depth);\n    \
    \    for (const auto& p : seqs) for (const auto& q : seqs) { oracle(p,q); ++cases;\
    \ }\n    }\n    // Many duplicate witnesses are retained compactly without N^2\
    \ output.\n    std::string p(200000,'a'), q = p;\n    p[99999] = q[100000] = 'b';\n\
    \    auto boxes = single_element_moves(p,q);\n    assert(boxes.size() == 2);\n\
    \    auto a = boxes[0], b = boxes[1];\n    assert(a.removed_first == 99999 &&\
    \ a.removed_last == 99999 &&\n           a.final_first == 100000 && a.final_last\
    \ == 100000);\n    assert(b.removed_first == 100000 && b.removed_last == p.size()-1\
    \ &&\n           b.final_first == 0 && b.final_last == 99999);\n    q[100000]\
    \ = 'a'; q[150000] = 'b';\n    assert(single_element_moves(p,q).size() == 1);\n\
    \    std::cout << cases << \" source/target pairs\\n\";\n}\n"
  code: "#include \"../daily/algorithm/SingleSequenceSplice.hpp\"\n#include <cassert>\n\
    #include <cstddef>\n#include <iostream>\n#include <optional>\n#include <string>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::daily;\nusing Bounds\
    \ = std::optional<std::pair<std::size_t,std::size_t>>;\n\nstatic std::vector<std::string>\
    \ words(int base, int max_len) {\n    std::vector<std::string> all{\"\"};\n  \
    \  for (std::size_t i = 0; i < all.size(); ++i) {\n        const auto w = all[i];\n\
    \        if (static_cast<int>(w.size()) < max_len)\n            for (int x = 0;\
    \ x < base; ++x) all.push_back(w + char('a' + x));\n    }\n    return all;\n}\n\
    static void oracle(const std::string& p, const std::string& q) {\n    Bounds gaps;\n\
    \    if (q.size() <= p.size()) {\n        const auto d = p.size() - q.size();\n\
    \        for (std::size_t g = 0; g <= q.size(); ++g) {\n            auto edit\
    \ = p;\n            edit.erase(g,d);\n            if (edit == q) {\n         \
    \       if (!gaps) gaps = std::pair{g,g};\n                else { assert(g ==\
    \ gaps->second + 1); gaps->second = g; }\n            }\n        }\n    }\n  \
    \  assert(single_block_deletion_positions(p,q) == gaps);\n    assert(single_block_insertion_positions(q,p)\
    \ == gaps);\n    if (gaps) for (auto g = gaps->first; g <= gaps->second; ++g)\
    \ {\n        auto edit = q;\n        edit.insert(g,p,g,p.size()-q.size());\n \
    \       assert(edit == p);\n    }\n    const auto boxes = single_element_moves(p,q);\n\
    \    if (p != q) assert(boxes.size() <= 2);\n    if (p.size() != q.size()) { assert(boxes.empty());\
    \ return; }\n    const auto n = p.size();\n    std::vector<int> expected(n*n),\
    \ got(n*n);\n    for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j\
    \ < n; ++j) {\n        auto edit = p;\n        char x = edit[i];\n        edit.erase(i,1);\n\
    \        edit.insert(j,1,x);\n        expected[i*n+j] = edit == q;\n    }\n  \
    \  for (auto b : boxes) {\n        assert(b.removed_first <= b.removed_last &&\
    \ b.removed_last < n);\n        assert(b.final_first <= b.final_last && b.final_last\
    \ < n);\n        for (auto i = b.removed_first; i <= b.removed_last; ++i)\n  \
    \          for (auto j = b.final_first; j <= b.final_last; ++j) ++got[i*n+j];\n\
    \    }\n    assert(got == expected);  // includes disjointness\n}\nint main()\
    \ {\n    std::size_t cases = 0;\n    for (auto [alphabet,depth] : {std::pair{2,7},\
    \ std::pair{3,5}}) {\n        const auto seqs = words(alphabet, depth);\n    \
    \    for (const auto& p : seqs) for (const auto& q : seqs) { oracle(p,q); ++cases;\
    \ }\n    }\n    // Many duplicate witnesses are retained compactly without N^2\
    \ output.\n    std::string p(200000,'a'), q = p;\n    p[99999] = q[100000] = 'b';\n\
    \    auto boxes = single_element_moves(p,q);\n    assert(boxes.size() == 2);\n\
    \    auto a = boxes[0], b = boxes[1];\n    assert(a.removed_first == 99999 &&\
    \ a.removed_last == 99999 &&\n           a.final_first == 100000 && a.final_last\
    \ == 100000);\n    assert(b.removed_first == 100000 && b.removed_last == p.size()-1\
    \ &&\n           b.final_first == 0 && b.final_last == 99999);\n    q[100000]\
    \ = 'a'; q[150000] = 'b';\n    assert(single_element_moves(p,q).size() == 1);\n\
    \    std::cout << cases << \" source/target pairs\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleSequenceSplice.hpp
  isVerificationFile: false
  path: tests/daily_single_sequence_splice.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:37:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_single_sequence_splice.cpp
layout: document
redirect_from:
- /library/tests/daily_single_sequence_splice.cpp
- /library/tests/daily_single_sequence_splice.cpp.html
title: tests/daily_single_sequence_splice.cpp
---
