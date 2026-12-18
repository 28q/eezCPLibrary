---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/Int32MinTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u7B26\u53F7\u4ED8\u304D32\u30D3\u30C3\u30C8\u533A\
      \u9593\u6700\u5C0F\u306EAVX2\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/staticrmq
    links:
    - https://judge.yosupo.jp/problem/staticrmq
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
    \ fast/data-structure/Int32MinTree.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n#include \"\
    ../../fast/data-structure/Int32MinTree.hpp\"\n#include <iostream>\n#include <vector>\n\
    int main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n   \
    \ int n,q;std::cin>>n>>q;\n    std::vector<int> a(n);\n    for(int& x:a)std::cin>>x;\n\
    \    eez::fast::Int32MinTree tree(a);\n    while(q--){int l,r;std::cin>>l>>r;std::cout<<tree.prod(l,r)<<'\\\
    n';}\n}\n"
  dependsOn:
  - fast/data-structure/Int32MinTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-18 18:04:05+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-staticrmq-int32-min-tree.test.cpp
---
