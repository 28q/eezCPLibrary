---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/fps998.hpp
    title: "FPS \u9006\u5143\u3068\u7DDA\u5F62\u6F38\u5316\u5F0F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/math/BernoulliNumbers.hpp
    title: "Bernoulli \u6570\u3068\u7D2F\u4E57\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/bernoulli_number
    links:
    - https://judge.yosupo.jp/problem/bernoulli_number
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
    \ daily/fps/fps998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bernoulli_number\"\n#include\
    \ \"../../daily/fps/fps998.hpp\"\n#include \"../../daily/math/BernoulliNumbers.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n\nint main() {\n    using namespace\
    \ eez::daily;\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    const auto ans =\
    \ bernoulli_numbers<fps998::mint>(n+1,[](const auto& p,std::size_t m) {\n    \
    \    return fps998::inv(p,m);\n    });\n    for(std::size_t i=0;i<ans.size();++i)\
    \ {\n        if(i) std::cout << ' ';\n        std::cout << ans[i].val();\n   \
    \ }\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/fps/fps998.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/BernoulliNumbers.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
  requiredBy: []
  timestamp: '2026-12-19 02:31:26+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp.html
title: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
---
