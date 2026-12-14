---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ntt998.hpp
    title: ntt998
  - icon: ':heavy_check_mark:'
    path: fast/fps/detail/fps998_inv.hpp
    title: fast/fps/detail/fps998_inv.hpp
  - icon: ':heavy_check_mark:'
    path: fast/fps/detail/fps998_inv_ntt.hpp
    title: fast/fps/detail/fps998_inv_ntt.hpp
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
    \ fast/fps/detail/fps998_inv.hpp: line 2: #pragma once found in a non-first line\n"
  code: '#pragma once

    // Compatibility include. New code should include "fast/fps/detail/fps998_inv.hpp"
    directly.

    #include "../../fast/fps/detail/fps998_inv.hpp"

    '
  dependsOn:
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: fps/detail/fps998_inv.hpp
  requiredBy: []
  timestamp: '2026-12-14 19:41:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fps/detail/fps998_inv.hpp
layout: document
redirect_from:
- /library/fps/detail/fps998_inv.hpp
- /library/fps/detail/fps998_inv.hpp.html
title: fps/detail/fps998_inv.hpp
---
