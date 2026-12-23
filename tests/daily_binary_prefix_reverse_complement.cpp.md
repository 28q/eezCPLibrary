---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BinaryPrefixReverseComplement.hpp
    title: "\u4E8C\u9032\u5217\u3092\u63A5\u982D\u8F9E\u306E\u9006\u9806\u5316\u3068\
      \ 0\u30FB1 \u53CD\u8EE2\u3067\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BinaryPrefixReverseComplement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Each returned length k reverses [0,k) and exchanges\
    \ its 0s and 1s.\n// All equal-length binary strings admit a plan; it need not\
    \ be shortest.\ninline std::optional<std::vector<std::size_t>> binary_prefix_reverse_complement_plan(\n\
    \    std::string_view source, std::string_view target) {\n    if (source.size()\
    \ != target.size()\n            || source.find_first_not_of(\"01\") != std::string_view::npos\n\
    \            || target.find_first_not_of(\"01\") != std::string_view::npos)\n\
    \        return std::nullopt;\n    std::vector<std::size_t> plan;\n    std::size_t\
    \ l = 0, r = source.size();\n    bool flipped = false;\n    while (l < r) {\n\
    \        const std::size_t k = r - l;\n        const bool want = target[k - 1]\
    \ == '1';\n        const bool back = (source[flipped ? l : r - 1] == '1') != flipped;\n\
    \        if (back == want) {\n            if (flipped) ++l; else --r;\n      \
    \      continue;\n        }\n        // After the full flip the old front becomes\
    \ the new back, complemented.\n        const bool front = (source[flipped ? r\
    \ - 1 : l] == '1') != flipped;\n        if (front == want) plan.push_back(1);\n\
    \        plan.push_back(k);\n        // The old front is now fixed and never examined\
    \ again. Its optional\n        // 1-flip therefore needs no mutation of the stored\
    \ source interval.\n        if (flipped) --r; else ++l;\n        flipped = !flipped;\n\
    \    }\n    return plan;\n}\n} // namespace eez::daily\n#line 2 \"tests/daily_binary_prefix_reverse_complement.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <string>\n#line 8 \"tests/daily_binary_prefix_reverse_complement.cpp\"\
    \n\nstatic std::string binary(int n, int v) {\n    std::string s(n, '0');\n  \
    \  for (int i = 0; i < n; ++i) s[i] = char('0' + (v >> i & 1));\n    return s;\n\
    }\nstatic void replay_flip(std::string& s, std::size_t k) {\n    assert(1 <= k\
    \ && k <= s.size());\n    std::reverse(s.begin(), s.begin() + k);\n    for (std::size_t\
    \ i = 0; i < k; ++i) s[i] = s[i] == '0' ? '1' : '0';\n}\nint main() {\n    using\
    \ eez::daily::binary_prefix_reverse_complement_plan;\n    std::uint64_t checked\
    \ = 0;\n    for (int n = 0; n <= 9; ++n) {\n        for (int a = 0; a < (1 <<\
    \ n); ++a) for (int b = 0; b < (1 << n); ++b) {\n            auto board = binary(n,\
    \ a);\n            auto dst = binary(n, b);\n            const auto p = binary_prefix_reverse_complement_plan(board,\
    \ dst);\n            assert(p && p->size() <= static_cast<std::size_t>(n == 0\
    \ ? 0 : 2*n - 1));\n            if (a == b) assert(p->empty());\n            for\
    \ (auto k : *p) replay_flip(board, k);\n            assert(board == dst);\n  \
    \          ++checked;\n        }\n    }\n    assert(checked == 349525);\n    assert(!binary_prefix_reverse_complement_plan(\"\
    \", \"0\"));\n    assert(!binary_prefix_reverse_complement_plan(\"a\", \"a\"));\n\
    \    assert(!binary_prefix_reverse_complement_plan(\"0\", \"2\"));\n    std::string\
    \ s = \"001\";\n    const auto p = binary_prefix_reverse_complement_plan(s, \"\
    000\");\n    assert(p && p->size() == 4);\n    replay_flip(s, 2); replay_flip(s,\
    \ 3);\n    assert(s == \"000\");\n    constexpr std::size_t n = 200000;\n    auto\
    \ big = binary_prefix_reverse_complement_plan(std::string(n,'0'), std::string(n,'1'));\n\
    \    assert(big && *big == std::vector<std::size_t>{n});\n    std::cout << checked\
    \ << \" literal replays and operation-count bounds passed\\n\";\n}\n"
  code: "#include \"../daily/string/BinaryPrefixReverseComplement.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <string>\n#include <vector>\n\nstatic std::string binary(int n, int v) {\n \
    \   std::string s(n, '0');\n    for (int i = 0; i < n; ++i) s[i] = char('0' +\
    \ (v >> i & 1));\n    return s;\n}\nstatic void replay_flip(std::string& s, std::size_t\
    \ k) {\n    assert(1 <= k && k <= s.size());\n    std::reverse(s.begin(), s.begin()\
    \ + k);\n    for (std::size_t i = 0; i < k; ++i) s[i] = s[i] == '0' ? '1' : '0';\n\
    }\nint main() {\n    using eez::daily::binary_prefix_reverse_complement_plan;\n\
    \    std::uint64_t checked = 0;\n    for (int n = 0; n <= 9; ++n) {\n        for\
    \ (int a = 0; a < (1 << n); ++a) for (int b = 0; b < (1 << n); ++b) {\n      \
    \      auto board = binary(n, a);\n            auto dst = binary(n, b);\n    \
    \        const auto p = binary_prefix_reverse_complement_plan(board, dst);\n \
    \           assert(p && p->size() <= static_cast<std::size_t>(n == 0 ? 0 : 2*n\
    \ - 1));\n            if (a == b) assert(p->empty());\n            for (auto k\
    \ : *p) replay_flip(board, k);\n            assert(board == dst);\n          \
    \  ++checked;\n        }\n    }\n    assert(checked == 349525);\n    assert(!binary_prefix_reverse_complement_plan(\"\
    \", \"0\"));\n    assert(!binary_prefix_reverse_complement_plan(\"a\", \"a\"));\n\
    \    assert(!binary_prefix_reverse_complement_plan(\"0\", \"2\"));\n    std::string\
    \ s = \"001\";\n    const auto p = binary_prefix_reverse_complement_plan(s, \"\
    000\");\n    assert(p && p->size() == 4);\n    replay_flip(s, 2); replay_flip(s,\
    \ 3);\n    assert(s == \"000\");\n    constexpr std::size_t n = 200000;\n    auto\
    \ big = binary_prefix_reverse_complement_plan(std::string(n,'0'), std::string(n,'1'));\n\
    \    assert(big && *big == std::vector<std::size_t>{n});\n    std::cout << checked\
    \ << \" literal replays and operation-count bounds passed\\n\";\n}\n"
  dependsOn:
  - daily/string/BinaryPrefixReverseComplement.hpp
  isVerificationFile: false
  path: tests/daily_binary_prefix_reverse_complement.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:39:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_binary_prefix_reverse_complement.cpp
layout: document
redirect_from:
- /library/tests/daily_binary_prefix_reverse_complement.cpp
- /library/tests/daily_binary_prefix_reverse_complement.cpp.html
title: tests/daily_binary_prefix_reverse_complement.cpp
---
