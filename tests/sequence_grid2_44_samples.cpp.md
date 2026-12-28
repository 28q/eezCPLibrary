---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BaselineCirclePacking.hpp
    title: "\u5168\u5186\u3092\u5E95\u8FBA\u306B\u63A5\u3057\u3066\u7BB1\u306B\u7D0D\
      \u3081\u308B\u6700\u5C0F\u5E45\u3068\u914D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ChosenClusterGravity.hpp
    title: "\u9078\u3093\u3060\u540C\u5024\u6210\u5206\u3092\u6D88\u3057\u3066\u4E0B\
      \u8A70\u3081\u30FB\u5DE6\u8A70\u3081\u3059\u308B\u6307\u793A\u5217\u3092\u518D\
      \u751F\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiceSilhouettePips.hpp
    title: "\u753B\u50CF\u306E\u30B5\u30A4\u30B3\u30ED\u3054\u3068\u306B\u72EC\u7ACB\
      \u3057\u305F\u76EE\u306E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EvenNeighborhoodCompletion.hpp
    title: "\u5404\u30BB\u30EB\u306E\u4E0A\u4E0B\u5DE6\u53F3\u306E1\u306E\u500B\u6570\
      \u3092\u5076\u6570\u306B\u3059\u308B\u6700\u5C11\u8FFD\u52A0\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FleetDamageRegister.hpp
    title: "\u65E2\u77E5\u306E\u8239\u4F53\u3078\u306E\u640D\u50B7\u66F4\u65B0\u5F8C\
      \u306B\u751F\u5B58\u3059\u308B\u8239\u306E\u6570\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/KnightThreatKingRoute.hpp
    title: "\u56FA\u5B9A\u30CA\u30A4\u30C8\u306E\u5229\u304D\u3092\u907F\u3051\u308B\
      \u30AD\u30F3\u30B0\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MatchstickSquareRemoval.hpp
    title: "\u5168\u3066\u306E\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u3092\u58CA\u3059\
      \u6700\u5C11\u306E\u30DE\u30C3\u30C1\u68D2\u9664\u53BB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RegularPolygonAxisBox.hpp
    title: "\u6B63\u591A\u89D2\u5F62\u306E3\u9802\u70B9\u304B\u3089\u6700\u5C0F\u306E\
      \u8EF8\u5E73\u884C\u5916\u67A0\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatedBoardWrap.hpp
    title: "\u56DE\u8EE2\u3057\u305F\u975E\u91CD\u8907\u9577\u65B9\u5F62\u7FA4\u3092\
      \u5305\u3080\u51F8\u5916\u67A0\u306E\u9762\u7A4D\u3068\u5145\u586B\u7387\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeLineRotationPuzzle.hpp
    title: "\u5404\u884C\u306E\u53F3\u5FAA\u74B0\u3068\u5404\u5217\u306E\u4E0A\u5FAA\
      \u74B0\u30673\xD73\u76E4\u3092\u6574\u5217\u3059\u308B\u6700\u77ED\u624B\u9806\
      \u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/EvenNeighborhoodCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/EvenNeighborhoodCompletion.hpp\"\n#include\
    \ \"../daily/algorithm/KnightThreatKingRoute.hpp\"\n#include \"../daily/algorithm/ThreeLineRotationPuzzle.hpp\"\
    \n#include \"../daily/algorithm/RotatedBoardWrap.hpp\"\n#include \"../daily/algorithm/BaselineCirclePacking.hpp\"\
    \n#include \"../daily/algorithm/RegularPolygonAxisBox.hpp\"\n#include \"../daily/algorithm/ChosenClusterGravity.hpp\"\
    \n#include \"../daily/algorithm/DiceSilhouettePips.hpp\"\n#include \"../daily/algorithm/FleetDamageRegister.hpp\"\
    \n#include \"../daily/algorithm/MatchstickSquareRemoval.hpp\"\n#include <iostream>\n\
    #include <iomanip>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nint get() {\n  int x;\n  cin >> x;\n  return x;\n}\nvoid do_step(std::array<int,\
    \ 9> &b, int v) {\n  std::array<int, 9> o = b;\n  if (v < 3) {\n    for (int c\
    \ = 0; c < 3; ++c) {\n      b[3 * v + (c + 1) % 3] = o[3 * v + c];\n    }\n  }\
    \ else {\n    for (int r = 0; r < 3; ++r) {\n      b[3 * ((r + 2) % 3) + v - 3]\
    \ = o[3 * r + v - 3];\n    }\n  }\n}\nint main(int argc, char **argv) {\n  if\
    \ (argc != 2) {\n    return 1;\n  }\n  std::string k = argv[1];\n  if (k == \"\
    uva11464\") {\n    int n = get();\n    Bits a(n, std::string(n, '0'));\n    for\
    \ (auto &r : a) {\n      for (auto &v : r) {\n        v += get();\n      }\n \
    \   }\n    auto z = even_neighborhood_completion(a);\n    cout << (z ? z->added\
    \ : -1);\n  } else if (k == \"uva11352\") {\n    int h = get(), w = get();\n \
    \   Bits a(h);\n    for (auto &r : a) {\n      cin >> r;\n      if (int(r.size())\
    \ != w) {\n        return 3;\n      }\n    }\n    auto z = knight_threat_king_route(a);\n\
    \    if (z) {\n      cout << \"Minimal possible length of a trip is \" << z->size()\
    \ - 1;\n    } else {\n      cout << \"King Peter, you can't go now!\";\n    }\n\
    \  } else if (k == \"uva11513\") {\n    std::array<int, 9> a{};\n    for (int\
    \ &x : a) {\n      x = get();\n    }\n    auto z = three_line_rotation_puzzle(a);\n\
    \    std::string ref;\n    cin >> ref;\n    if (ref == \"Not\") {\n      if (!z)\
    \ {\n        cout << \"OK\";\n      }\n    } else {\n      int m = std::stoi(ref);\n\
    \      std::string route;\n      cin >> route;\n      if (!z || int(z->size())\
    \ != m || int(route.size()) != 2 * m) {\n        return 4;\n      }\n      auto\
    \ b = a;\n      for (int op : *z) {\n        do_step(a, op);\n      }\n      for\
    \ (int i = 0; i < m; ++i) {\n        do_step(b, (route[2 * i] == 'H' ? 0 : 3)\
    \ + route[2 * i + 1] - '1');\n      }\n      if (std::is_sorted(a.begin(), a.end())\
    \ && std::is_sorted(b.begin(), b.end())) {\n        cout << \"OK\";\n      }\n\
    \    }\n  } else if (k == \"uva10652\") {\n    std::vector<WrappedBoard> v(get());\n\
    \    for (auto &b : v) {\n      cin >> b.x >> b.y >> b.width >> b.height >> b.clockwise_degrees;\n\
    \    }\n    cout << std::fixed << std::setprecision(1) << 100 * rotated_board_wrap(v).utilization;\n\
    \  } else if (k == \"uva10012\") {\n    std::vector<long double> v(get());\n \
    \   for (auto &b : v) {\n      cin >> b;\n    }\n    cout << std::fixed << std::setprecision(3)\
    \ << baseline_circle_packing(v).width;\n  } else if (k == \"uva10577\") {\n  \
    \  int n = get();\n    RegularBoxPoint a, b, c;\n    cin >> a.x >> a.y >> b.x\
    \ >> b.y >> c.x >> c.y;\n    cout << std::fixed << std::setprecision(3) << regular_polygon_axis_box(n,\
    \ a, b, c).area();\n  } else if (k == \"uva339\") {\n    int h = get(), w = get();\n\
    \    Bits a(h, std::string(w, '.'));\n    for (int r = h - 1; r >= 0; --r) {\n\
    \      for (auto &v : a[r]) {\n        v = char('0' + get());\n      }\n    }\n\
    \    std::vector<Cell> q(get());\n    for (auto &v : q) {\n      int r = get(),\
    \ c = get();\n      v = {h - r, c - 1};\n    }\n    auto z = chosen_cluster_gravity(a,\
    \ q);\n    if (z.board.back().front() == '.') {\n      cout << \"empty\";\n  \
    \  } else {\n      for (auto &r : z.board) {\n        cout << r << '\\n';\n  \
    \    }\n    }\n  } else if (k == \"uva657\") {\n    int w = get(), h = get();\n\
    \    Bits a(h);\n    for (auto &r : a) {\n      cin >> r;\n      if (int(r.size())\
    \ != w) {\n        return 6;\n      }\n    }\n    std::vector<int> v;\n    for\
    \ (auto b : dice_silhouette_pips(a)) {\n      v.push_back(b.pips);\n    }\n  \
    \  std::sort(v.begin(), v.end());\n    for (int x : v) {\n      cout << x << \"\
    \ \";\n    }\n  } else if (k == \"uva11953\") {\n    Bits a(get());\n    for (auto\
    \ &r : a) {\n      cin >> r;\n    }\n    cout << FleetDamageRegister(a).afloat();\n\
    \  } else if (k == \"uva1603\") {\n    int n = get();\n    std::vector<int> v(get());\n\
    \    for (auto &x : v) {\n      x = get() - 1;\n    }\n    cout << matchstick_square_removal(n,\
    \ v).size();\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/EvenNeighborhoodCompletion.hpp
  - daily/algorithm/KnightThreatKingRoute.hpp
  - daily/algorithm/ThreeLineRotationPuzzle.hpp
  - daily/algorithm/RotatedBoardWrap.hpp
  - daily/algorithm/BaselineCirclePacking.hpp
  - daily/algorithm/RegularPolygonAxisBox.hpp
  - daily/algorithm/ChosenClusterGravity.hpp
  - daily/algorithm/DiceSilhouettePips.hpp
  - daily/algorithm/FleetDamageRegister.hpp
  - daily/algorithm/MatchstickSquareRemoval.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_44_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_44_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_44_samples.cpp
- /library/tests/sequence_grid2_44_samples.cpp.html
title: tests/sequence_grid2_44_samples.cpp
---
