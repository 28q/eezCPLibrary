---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingAlphabetWordProfile.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u30A2\u30EB\u30D5\u30A1\u30D9\u30C3\u30C8\u4E0A\
      \u306E\u4EA4\u4E92\u5897\u6E1B\u8A9E\u3092\u672B\u5C3E\u5024\u5225\u306B\u6570\
      \u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LakeDrainCompletion.hpp
    title: "\u4E8C\u5024\u72B6\u614B\u306E\u8A2D\u5B9A\u30A4\u30D9\u30F3\u30C8\u3068\
      \u4E00\u6210\u5206\u89E3\u9664\u30A4\u30D9\u30F3\u30C8\u306E\u76EE\u6A19\u72B6\
      \u614B\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/RainDryLakeAssignment.hpp
    title: "\u540C\u5024\u306E\u9023\u7D9A\u51FA\u73FE\u9593\u3078\u306E\u7A7A\u304D\
      \u4F4D\u7F6E\u306E\u91CD\u8907\u306A\u3057\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingAlphabetWordProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"daily/algorithm/AlternatingAlphabetWordProfile.hpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <set>\n#include <map>\n\
    #include <iostream>\n#include <functional>\nusing namespace eez::daily;\nusing\
    \ V = std::vector<int>;\nusing U = std::vector<std::uint32_t>;\nusing I = std::int64_t;\n\
    #include \"daily/algorithm/LakeDrainCompletion.hpp\"\n#include \"daily/algorithm/RainDryLakeAssignment.hpp\"\
    \nint main() {\n  constexpr int M = 1000000007;\n  int checks = 0, compat = 0,\
    \ samples = 0;\n  for (int d = 0; d <= 6; ++d) {\n    for (int n = 0; n <= 8;\
    \ ++n) {\n      V v(d);\n      int count = 0;\n      std::function<void(V &)>\
    \ rec = [&](V &seq) {\n        if (int(seq.size()) == n) {\n          ++count;\n\
    \          if (n) {\n            ++v[seq.back()];\n          }\n          return;\n\
    \        }\n        for (int x = 0; x < d; ++x) {\n          if (!seq.empty()\
    \ && x == seq.back()) {\n            continue;\n          }\n          if (seq.size()\
    \ >= 2 && ((seq[seq.size() - 2] < seq.back()) == (seq.back() < x))) {\n      \
    \      continue;\n          }\n          seq.push_back(x);\n          rec(seq);\n\
    \          seq.pop_back();\n        }\n      };\n      V seq;\n      rec(seq);\n\
    \      auto p = alternating_alphabet_word_profile(n, d);\n      assert(p.total\
    \ == count && p.ending == v);\n      ++checks;\n    }\n  }\n  for (int d = 3;\
    \ d <= 15; ++d) {\n    V up(d, 1), down(d, 1);\n    for (int n = 2; n <= 2800;\
    \ ++n) {\n      V a(d), b(d);\n      for (int j = 0; j < d; ++j) {\n        for\
    \ (int k = 0; k < d; ++k) {\n          if (k < j) {\n            a[j] = (a[j]\
    \ + down[k]) % M;\n          }\n          if (k > j) {\n            b[j] = (b[j]\
    \ + up[k]) % M;\n          }\n        }\n      }\n      up.swap(a);\n      down.swap(b);\n\
    \      if (n < 25 || n % 83 == 0) {\n        auto p = alternating_alphabet_word_profile(n,\
    \ d);\n        int total = 0;\n        for (int j = 0; j < d; ++j) {\n       \
    \   int expected = (up[j] + down[j]) % M;\n          assert(p.ending[j] == expected);\n\
    \          total = (total + expected) % M;\n        }\n        assert(p.total\
    \ == total);\n        ++checks;\n      }\n    }\n  }\n  for (int n = 0; n <= 7;\
    \ ++n) {\n    int count = 1;\n    for (int i = 0; i < n; ++i) {\n      count *=\
    \ 4;\n    }\n    for (int s = 0; s < count; ++s) {\n      V old(n), calendar(n),\
    \ initial(3), final(3);\n      int bits = s;\n      for (int i = 0; i < n; ++i)\
    \ {\n        old[i] = bits % 4;\n        bits /= 4;\n        calendar[i] = old[i]\
    \ - 1;\n        if (old[i]) {\n          final[old[i] - 1] = 1;\n        }\n \
    \     }\n      auto spec = rain_dry_lake_assignment(old),\n           gen = lake_drain_completion(initial,\
    \ final, calendar);\n      assert(bool(spec) == bool(gen));\n      if (gen) {\n\
    \        auto state = initial;\n        for (int i = 0; i < n; ++i) {\n      \
    \    if (calendar[i] >= 0) {\n            assert(!state[calendar[i]]);\n     \
    \       state[calendar[i]] = 1;\n          } else if ((*gen)[i] >= 0) {\n    \
    \        state[(*gen)[i]] = 0;\n          }\n        }\n        assert(state ==\
    \ final);\n      }\n      ++compat;\n    }\n  }\n  auto sample = [&](bool b) {\n\
    \    assert(b);\n    ++samples;\n  };\n  sample(alternating_alphabet_word_profile(3,\
    \ 2).total == 2);\n  sample(alternating_alphabet_word_profile(3, 3).total == 10);\n\
    \  assert(alternating_alphabet_word_profile(std::numeric_limits<std::uint64_t>::max(),\
    \ 2).total ==\n         2);\n  ++checks;\n  std::cout << checks << \" independent\
    \ checks, \" << compat << \" compatibility cases, \" << samples\n            <<\
    \ \" official cases\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AlternatingAlphabetWordProfile.hpp
  - daily/algorithm/LakeDrainCompletion.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/RainDryLakeAssignment.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range2_64.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:50:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range2_64.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range2_64.cpp
- /library/tests/sequence_transforms/range2_64.cpp.html
title: tests/sequence_transforms/range2_64.cpp
---
