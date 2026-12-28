---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingFootCliff.hpp
    title: "\u5DE6\u53F3\u306E\u8DB3\u3092\u4EA4\u4E92\u306B\u7F6E\u304F\u8DB3\u5834\
      \u76E4\u306E\u6700\u5C0F\u6240\u8981\u6642\u9593\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EdgeAttachedSquareArtwork.hpp
    title: "\u6307\u5B9A\u30BF\u30A4\u30EB\u306E\u96A3\u306B\u9806\u756A\u306B\u63A5\
      \u7740\u3057\u3066\u5916\u67A0\u3068\u91CD\u306A\u308A\u3092\u8ABF\u3079\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HorizontalRunFallScore.hpp
    title: "\u540C\u5024\u306E\u6C34\u5E73\u30E9\u30F3\u306E\u4E00\u6589\u6D88\u53BB\
      \u3068\u843D\u4E0B\u3067\u751F\u3058\u308B\u9023\u9396\u5F97\u70B9\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaxMonotoneDecimalWord.hpp
    title: "\u6570\u5B57\u30BB\u30EB\u3092\u53F3\u4E0B\u306B\u305F\u3069\u3063\u3066\
      \u8AAD\u3081\u308B\u6700\u5927\u306E\u5341\u9032\u6574\u6570\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NthTogglingGridWalk.hpp
    title: "\u901A\u904E\u3067\u77E2\u5370\u304C\u53CD\u8EE2\u3059\u308B\u6563\u6B69\
      \u306E\u7B2CN\u56DE\u306E\u51FA\u53E3\u3068\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RelativeTurnOverrideRoute.hpp
    title: "\u30BB\u30EB\u65E2\u5B9A\u306E\u76F8\u5BFE\u65CB\u56DE\u3092\u4E0A\u66F8\
      \u304D\u3057\u3066\u30B4\u30FC\u30EB\u3078\u9032\u3080\u6700\u5B89\u7D4C\u8DEF\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RepeatingFramePalette.hpp
    title: "\u5916\u5468\u304B\u3089\u5468\u671F\u7684\u306B\u5857\u308B\u683C\u5B50\
      \u306E\u70B9\u8272\u3068\u8272\u5225\u306E\u7DCF\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StackedPieceMassAudit.hpp
    title: "\u6A39\u72B6\u306B\u7A4D\u3093\u3060\u30D4\u30FC\u30B9\u306E\u7D2F\u7A4D\
      \u91CD\u5FC3\u304C\u652F\u6301\u7AEF\u306E\u5185\u5074\u304B\u3092\u691C\u7B97\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TargetColorFloodFive.hpp
    title: "\u5DE6\u4E0A\u306E\u9023\u7D50\u6210\u5206\u3092\u4E94\u56DE\u5857\u308A\
      \u66FF\u3048\u6307\u5B9A\u8272\u306B\u306A\u308B\u6700\u5927\u9762\u7A4D\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnstackAndPileCubes.hpp
    title: "\u4E0A\u306E\u7A4D\u6728\u3092\u500B\u5225\u306B\u5E8A\u3078\u623B\u3057\
      \u3066\u304B\u3089\u6307\u5B9A\u306E\u5C71\u9802\u306B\u8F09\u305B\u308B"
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
    \ daily/algorithm/NthTogglingGridWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/NthTogglingGridWalk.hpp\"\n#include \"../daily/algorithm/RepeatingFramePalette.hpp\"\
    \n#include \"../daily/algorithm/UnstackAndPileCubes.hpp\"\n#include \"../daily/algorithm/MaxMonotoneDecimalWord.hpp\"\
    \n#include \"../daily/algorithm/AlternatingFootCliff.hpp\"\n#include \"../daily/algorithm/RelativeTurnOverrideRoute.hpp\"\
    \n#include \"../daily/algorithm/EdgeAttachedSquareArtwork.hpp\"\n#include \"../daily/algorithm/StackedPieceMassAudit.hpp\"\
    \n#include \"../daily/algorithm/TargetColorFloodFive.hpp\"\n#include \"../daily/algorithm/HorizontalRunFallScore.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nint get() {\n  int x;\n  cin >> x;\n  return x;\n}\nMatrix mat(int\
    \ h, int w) {\n  Matrix a(h, std::vector<int>(w));\n  for (auto &r : a) {\n  \
    \  for (auto &v : r) {\n      v = get();\n    }\n  }\n  return a;\n}\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ k = argv[1];\n  if (k == \"aoj0541\") {\n    int h = get(), w = get(), n = get();\n\
    \    Bits a(h, std::string(w, '0'));\n    for (auto &r : a) {\n      for (char\
    \ &c : r) {\n        c = char('0' + get());\n      }\n    }\n    auto p = nth_toggling_grid_walk(a,\
    \ n).exit;\n    cout << p.r + 1 << \" \" << p.c + 1;\n  } else if (k == \"aoj0556\"\
    ) {\n    int n = get(), q = get();\n    RepeatingFramePalette z(n, n, 3);\n  \
    \  while (q--) {\n      int r = get(), c = get();\n      cout << z.color({r -\
    \ 1, c - 1}) + 1 << \"\\n\";\n    }\n  } else if (k == \"aoj1120\") {\n    int\
    \ n = get(), m = get();\n    UnstackAndPileCubes z(n);\n    while (m--) {\n  \
    \    int s = get(), t = get();\n      z.move(s - 1, t - 1);\n    }\n    std::vector<int>\
    \ sizes;\n    for (auto &v : z.piles()) {\n      sizes.push_back(int(v.size()));\n\
    \    }\n    std::sort(sizes.begin(), sizes.end());\n    for (int v : sizes) {\n\
    \      cout << v << \" \";\n    }\n  } else if (k == \"aoj1126\" || k == \"aoj1168\"\
    ) {\n    int w = get(), h = get();\n    Bits a(h);\n    for (auto &r : a) {\n\
    \      cin >> r;\n      if (int(r.size()) != w) {\n        return 3;\n      }\n\
    \    }\n    if (k == \"aoj1126\") {\n      cout << max_monotone_decimal_word(a).value_or(\"\
    0\");\n    } else {\n      cout << (stacked_piece_mass_audit(a).stable ? \"STABLE\"\
    \ : \"UNSTABLE\");\n    }\n  } else if (k == \"aoj1150\") {\n    int w = get(),\
    \ h = get();\n    Bits a(h, std::string(w, ' '));\n    for (auto &r : a) {\n \
    \     for (auto &v : r) {\n        cin >> v;\n      }\n    }\n    cout << alternating_foot_cliff(a).value_or(-1);\n\
    \  } else if (k == \"aoj1156\") {\n    int w = get(), h = get();\n    auto a =\
    \ mat(h, w);\n    std::array<int, 4> x{};\n    for (auto &v : x) {\n      v =\
    \ get();\n    }\n    cout << relative_turn_override_route(a, {0, 0}, {h - 1, w\
    \ - 1}, 1, x);\n  } else if (k == \"aoj1165\") {\n    int n = get();\n    std::vector<std::pair<int,\
    \ int>> op;\n    while (--n) {\n      int p = get(), d = get();\n      op.emplace_back(p,\
    \ d);\n    }\n    auto z = edge_attached_square_artwork(op);\n    if (!z) {\n\
    \      return 4;\n    }\n    cout << z->width << \" \" << z->height;\n  } else\
    \ if (k == \"aoj1174\") {\n    int h = get(), w = get(), c = get();\n    cout\
    \ << target_color_flood_five(mat(h, w), c).cells;\n  } else if (k == \"aoj1193\"\
    ) {\n    int h = get();\n    cout << horizontal_run_fall_score(mat(h, 5)).total;\n\
    \  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/NthTogglingGridWalk.hpp
  - daily/algorithm/RepeatingFramePalette.hpp
  - daily/algorithm/UnstackAndPileCubes.hpp
  - daily/algorithm/MaxMonotoneDecimalWord.hpp
  - daily/algorithm/AlternatingFootCliff.hpp
  - daily/algorithm/RelativeTurnOverrideRoute.hpp
  - daily/algorithm/EdgeAttachedSquareArtwork.hpp
  - daily/algorithm/StackedPieceMassAudit.hpp
  - daily/algorithm/TargetColorFloodFive.hpp
  - daily/algorithm/HorizontalRunFallScore.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_45_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_45_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_45_samples.cpp
- /library/tests/sequence_grid2_45_samples.cpp.html
title: tests/sequence_grid2_45_samples.cpp
---
