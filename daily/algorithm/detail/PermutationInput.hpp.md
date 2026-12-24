---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementPlans.hpp
    title: "\u9806\u5217\u30FB\u4E26\u3079\u66FF\u3048\u306E\u56FA\u5B9A\u64CD\u4F5C\
      12\u7A2E"
  - icon: ':warning:'
    path: daily/algorithm/RestrictedPermutationOperations.hpp
    title: "\u4F7F\u3048\u308B\u4EA4\u63DB\u30FB\u56DE\u8EE2\u306B\u5236\u7D04\u306E\
      \u3042\u308B\u9806\u5217\u64CD\u4F5C10\u7A2E"
  - icon: ':warning:'
    path: tests/sequence_transforms/permutation_arrangements.cpp
    title: tests/sequence_transforms/permutation_arrangements.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/restricted_permutation_operations.cpp
    title: tests/sequence_transforms/restricted_permutation_operations.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/PermutationInput.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/PermutationInput.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/PermutationInput.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/PermutationInput.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/PermutationInput.hpp\n\
    #pragma once\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\nnamespace eez::daily::arrangement {\nusing Interval = std::pair<int,int>;\
    \ // [first, second); Swap below uses two indices instead.\nusing Swap = std::pair<int,int>;\n\
    namespace detail {\ninline int size(std::size_t n) {\n    if(n > 100000000) throw\
    \ std::length_error(\"arrangement: N exceeds 100000000\");\n    return static_cast<int>(n);\n\
    }\ninline void permutation(const std::vector<int>& p) {\n    const int n=size(p.size());\n\
    \    std::vector<unsigned char> seen(n);\n    for(int x:p) {\n        if(x<0||x>=n||seen[x])\
    \ throw std::invalid_argument(\"not a permutation of [0,N)\");\n        seen[x]=1;\n\
    \    }\n}\n} // namespace detail\n} // namespace eez::daily::arrangement\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/detail/PermutationInput.hpp
  requiredBy:
  - tests/sequence_transforms/restricted_permutation_operations.cpp
  - tests/sequence_transforms/permutation_arrangements.cpp
  - daily/algorithm/PermutationArrangementPlans.hpp
  - daily/algorithm/RestrictedPermutationOperations.hpp
  timestamp: '2026-12-25 01:57:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/PermutationInput.hpp
layout: document
redirect_from:
- /library/daily/algorithm/detail/PermutationInput.hpp
- /library/daily/algorithm/detail/PermutationInput.hpp.html
title: daily/algorithm/detail/PermutationInput.hpp
---
