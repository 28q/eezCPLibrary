---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CompactingPairPatience.hpp
    title: "\u540C\u5024\u8FD1\u63A5\u5BFE\u3092\u6D88\u3057\u3066\u884C\u512A\u5148\
      \u306B\u8A70\u3081\u76F4\u3059\u76E4\u306E\u6700\u5C11\u6B8B\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveRoomRun.hpp
    title: "\u9023\u756A\u306E\u90E8\u5C4B\u3060\u3051\u306B\u9032\u3081\u308B\u8FF7\
      \u8DEF\u306E\u6700\u9577\u8A2A\u554F\u5217\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualAreaRibbonCuts.hpp
    title: "\u4E8C\u6298\u308C\u7DDA\u306E\u9593\u3092\u7B49\u9762\u7A4D\u306E\u7E26\
      \u5207\u7247\u306B\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExposedDiscPairRemoval.hpp
    title: "\u91CD\u306A\u308B\u5186\u677F\u304B\u3089\u9732\u51FA\u3057\u305F\u540C\
      \u8272\u5BFE\u3092\u6D88\u3059\u6700\u5927\u679A\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalRoyalMoveAudit.hpp
    title: "\u76F4\u4EA4\u4E8C\u99D2\u306E\u6307\u793A\u624B\u3092\u9055\u53CD\u30FB\
      \u7D99\u7D9A\u30FB\u624B\u8A70\u307E\u308A\u306B\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PolarEdgeJigsaw.hpp
    title: "\u6975\u6027\u4ED8\u304D\u306E\u8FBA\u3092\u6301\u3064\u6B63\u65B9\u5F62\
      \u30BF\u30A4\u30EB\u306E\u6574\u5408\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuarterTurnPolylineKey.hpp
    title: "\u4E26\u9032\u30FB\u76F4\u89D2\u56DE\u8EE2\u30FB\u9006\u9806\u3067\u4E00\
      \u81F4\u3059\u308B\u6298\u308C\u7DDA\u3092\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatedPatchOccurrences.hpp
    title: "\u9577\u65B9\u5F62\u30E2\u30C1\u30FC\u30D5\u306E\u56DB\u56DE\u8EE2\u305D\
      \u308C\u305E\u308C\u306E\u51FA\u73FE\u4F4D\u7F6E\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StraightBinaryRuns.hpp
    title: "\u56DB\u3064\u306E\u8EF8\u65B9\u5411\u3067\u6700\u9577\u306E1\u306E\u9023\
      \u7D9A\u5217\u3068\u4E21\u7AEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TiltedBoxFill.hpp
    title: "\u958B\u3044\u305F\u76F4\u65B9\u4F53\u3092\u50BE\u3051\u305F\u5F8C\u306E\
      \u6DB2\u4F53\u306E\u6B8B\u91CF\u3068\u6D41\u51FA\u91CF\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/StraightBinaryRuns.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/StraightBinaryRuns.hpp\"\n#include \"../daily/algorithm/PolarEdgeJigsaw.hpp\"\
    \n#include \"../daily/algorithm/QuarterTurnPolylineKey.hpp\"\n#include \"../daily/algorithm/ExposedDiscPairRemoval.hpp\"\
    \n#include \"../daily/algorithm/CompactingPairPatience.hpp\"\n#include \"../daily/algorithm/OrthogonalRoyalMoveAudit.hpp\"\
    \n#include \"../daily/algorithm/RotatedPatchOccurrences.hpp\"\n#include \"../daily/algorithm/TiltedBoxFill.hpp\"\
    \n#include \"../daily/algorithm/ConsecutiveRoomRun.hpp\"\n#include \"../daily/algorithm/EqualAreaRibbonCuts.hpp\"\
    \n#include <iostream>\n#include <iomanip>\nusing namespace eez::daily::board;\n\
    using std::cin;\nusing std::cout;\nint get() {\n  int x;\n  cin >> x;\n  return\
    \ x;\n}\nBits rows(int n) {\n  Bits a(n);\n  for (auto &r : a) {\n    cin >> r;\n\
    \  }\n  return a;\n}\nint main(int argc, char **argv) {\n  if (argc != 2) {\n\
    \    return 1;\n  }\n  std::string k = argv[1];\n  if (k == \"aoj0151\") {\n \
    \   auto z = straight_binary_runs(rows(get()));\n    int b = 0;\n    for (auto\
    \ x : z) {\n      b = std::max(b, x.length);\n    }\n    cout << b;\n  } else\
    \ if (k == \"aoj1116\") {\n    cout << polar_edge_jigsaw(3, 3, rows(9)).count;\n\
    \  } else if (k == \"aoj1136\") {\n    int n = get();\n    auto key = []() {\n\
    \      std::vector<Cell> v(get());\n      for (auto &p : v) {\n        p.r = get();\n\
    \        p.c = get();\n      }\n      return quarter_turn_polyline_key(v);\n \
    \   };\n    auto b = key();\n    for (int i = 1; i <= n; ++i) {\n      if (key()\
    \ == b) {\n        cout << i << \" \";\n      }\n    }\n    cout << \"+++++\"\
    ;\n  } else if (k == \"aoj1175\") {\n    std::vector<StackedColorDisc> a(get());\n\
    \    for (auto &p : a) {\n      cin >> p.x >> p.y >> p.radius >> p.color;\n  \
    \  }\n    cout << 2 * exposed_disc_pair_removal(a).size();\n  } else if (k ==\
    \ \"aoj1110\") {\n    std::vector<int> a(20);\n    for (auto &v : a) {\n     \
    \ v = get();\n    }\n    cout << compacting_pair_patience(a, 4).left;\n  } else\
    \ if (k == \"uva255\") {\n    auto point = []() {\n      int v = get();\n    \
    \  return Cell{v / 8, v % 8};\n    };\n    auto s = point(), q = point(), to =\
    \ point();\n    auto z = orthogonal_royal_move_audit(8, 8, s, q, to);\n    const\
    \ char *res[] = {\"Illegal state\", \"Illegal move\", \"Move not allowed\", \"\
    Continue\", \"Stop\"};\n    cout << res[int(z.status)];\n  } else if (k == \"\
    uva10855\") {\n    int h = get(), n = get();\n    auto b = rows(h), p = rows(n);\n\
    \    for (auto const &v : rotated_patch_occurrences(b, p)) {\n      cout << v.size()\
    \ << \" \";\n    }\n  } else if (k == \"uva11909\") {\n    int l = get(), w =\
    \ get(), h = get(), d = get();\n    cout << std::fixed << std::setprecision(3)\
    \ << tilted_box_fill(l, w, h, d, l * w * h).left\n         << \" mL\";\n  } else\
    \ if (k == \"cube_iv\") {\n    int n = get();\n    Matrix a(n, std::vector<int>(n));\n\
    \    for (auto &r : a) {\n      for (auto &v : r) {\n        v = get();\n    \
    \  }\n    }\n    auto z = consecutive_room_run(a);\n    cout << z.start << \"\
    \ \" << z.path.size();\n  } else if (k == \"irregular_cakes\") {\n    int w =\
    \ get(), l = get(), u = get(), g = get();\n    std::vector<RibbonPoint> a(l),\
    \ b(u);\n    for (auto &v : a) {\n      cin >> v.x >> v.y;\n    }\n    for (auto\
    \ &v : b) {\n      cin >> v.x >> v.y;\n    }\n    if (a.back().x != w) {\n   \
    \   return 3;\n    }\n    cout << std::fixed << std::setprecision(6);\n    for\
    \ (auto z : equal_area_ribbon_cuts(a, b, g).cuts) {\n      cout << z << \" \"\
    ;\n    }\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/StraightBinaryRuns.hpp
  - daily/algorithm/PolarEdgeJigsaw.hpp
  - daily/algorithm/QuarterTurnPolylineKey.hpp
  - daily/algorithm/ExposedDiscPairRemoval.hpp
  - daily/algorithm/CompactingPairPatience.hpp
  - daily/algorithm/OrthogonalRoyalMoveAudit.hpp
  - daily/algorithm/RotatedPatchOccurrences.hpp
  - daily/algorithm/TiltedBoxFill.hpp
  - daily/algorithm/ConsecutiveRoomRun.hpp
  - daily/algorithm/EqualAreaRibbonCuts.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_46_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_46_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_46_samples.cpp
- /library/tests/sequence_grid2_46_samples.cpp.html
title: tests/sequence_grid2_46_samples.cpp
---
