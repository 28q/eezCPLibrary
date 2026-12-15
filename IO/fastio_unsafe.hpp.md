---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/io/fastio_unsafe.hpp
    title: fastio_unsafe
  _extendedRequiredBy: []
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
    \ fast/io/fastio_unsafe.hpp: line 2: #pragma once found in a non-first line\n"
  code: '#pragma once

    // Compatibility include. New code should include "fast/io/fastio_unsafe.hpp"
    directly.

    #include "../fast/io/fastio_unsafe.hpp"

    '
  dependsOn:
  - fast/io/fastio_unsafe.hpp
  isVerificationFile: false
  path: IO/fastio_unsafe.hpp
  requiredBy: []
  timestamp: '2026-12-14 19:41:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: IO/fastio_unsafe.hpp
layout: document
redirect_from:
- /library/IO/fastio_unsafe.hpp
- /library/IO/fastio_unsafe.hpp.html
title: IO/fastio_unsafe.hpp
---
