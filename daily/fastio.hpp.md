---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/io/fastio.hpp
    title: "\u30D0\u30C3\u30D5\u30A1\u4ED8\u304D\u5165\u51FA\u529B\uFF08daily\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily.cpp
    title: tests/daily.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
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
    \ daily/io/fastio.hpp: line 2: #pragma once found in a non-first line\n"
  code: '#pragma once

    // Compatibility include. New code should include "daily/io/fastio.hpp" directly.

    #include "io/fastio.hpp"

    '
  dependsOn:
  - daily/io/fastio.hpp
  isVerificationFile: false
  path: daily/fastio.hpp
  requiredBy:
  - tests/daily.cpp
  timestamp: '2026-12-14 19:41:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fastio.hpp
layout: document
redirect_from:
- /library/daily/fastio.hpp
- /library/daily/fastio.hpp.html
title: daily/fastio.hpp
---
