---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CenteredUniformSquareIndex.hpp
    title: "\u5404\u30BB\u30EB\u3092\u4E2D\u5FC3\u3068\u3059\u308B\u6700\u5927\u306E\
      \u5358\u8272\u6B63\u65B9\u5F62\u3092\u524D\u8A08\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ColorWheelMonocycle.hpp
    title: "\u79FB\u52D5\u56DE\u6570\u306E\u5270\u4F59\u306B\u5236\u7D04\u304C\u3042\
      \u308B\u5411\u304D\u4ED8\u304D\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/CyclicDominanceRounds.hpp
    title: "K \u5024\u306E\u5FAA\u74B0\u512A\u8D8A\u95A2\u4FC2\u306B\u3088\u308B\u56DB\
      \u8FD1\u508D\u540C\u6642\u7F6E\u63DB\u306E\u53CD\u5FA9"
  - icon: ':warning:'
    path: daily/algorithm/EdgeWarningExplorers.hpp
    title: "\u683C\u5B50\u5916\u9077\u79FB\u304C\u767A\u751F\u3057\u305F\u4F4D\u7F6E\
      \u3092\u4FDD\u5B58\u3059\u308B\u8907\u6570\u79FB\u52D5\u547D\u4EE4\u306E\u5B9F\
      \u884C"
  - icon: ':warning:'
    path: daily/algorithm/EqualConnectedDistricts.hpp
    title: "\u30E9\u30D9\u30EB\u3054\u3068\u306E\u7B49\u9762\u7A4D\u304B\u3064\u9023\
      \u7D50\u306A\u683C\u5B50\u5206\u5272\u306E\u691C\u8A3C"
  - icon: ':warning:'
    path: daily/algorithm/GoAreaTerritoryScore.hpp
    title: "\u56F2\u7881\u306E\u7D42\u5C40\u76E4\u3067\u77F3\u3068\u4E00\u8272\u306E\
      \u307F\u304C\u56F2\u3080\u7A7A\u70B9\u3092\u96C6\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PalaceGeneralEscapes.hpp
    title: "\u8C61\u68CB\u306E\u738B\u624B\u5C40\u9762\u3067\u9ED2\u5C06\u304C\u9003\
      \u3052\u3089\u308C\u308B\u5408\u6CD5\u624B\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RightWallVisitProfile.hpp
    title: "\u53F3\u624B\u6CD5\u306B\u3088\u308B\u683C\u5B50\u9589\u8DEF\u306E\u30BB\
      \u30EB\u5225\u8A2A\u554F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TriangularFieldCenters.hpp
    title: "\u4E09\u89D2\u5F62\u30BF\u30A4\u30EB\u306E\u884C\u512A\u5148\u901A\u756A\
      \u304B\u3089\u91CD\u5FC3\u3068\u91CD\u5FC3\u9593\u8DDD\u96E2\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoColorKnightHole.hpp
    title: "1 \u7A7A\u304D\u30BB\u30EB\u306E 5\xD75 \u683C\u5B50\u306B\u304A\u3051\
      \u308B\u4E8C\u5024\u30CA\u30A4\u30C8\u79FB\u52D5\u306E\u5236\u9650\u6DF1\u3055\
      \u5230\u9054\u6027"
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
    \ daily/algorithm/TwoColorKnightHole.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/TwoColorKnightHole.hpp\"\n#include \"../daily/algorithm/ColorWheelMonocycle.hpp\"\
    \n#include \"../daily/algorithm/EqualConnectedDistricts.hpp\"\n#include \"../daily/algorithm/GoAreaTerritoryScore.hpp\"\
    \n#include \"../daily/algorithm/CyclicDominanceRounds.hpp\"\n#include \"../daily/algorithm/RightWallVisitProfile.hpp\"\
    \n#include \"../daily/algorithm/EdgeWarningExplorers.hpp\"\n#include \"../daily/algorithm/TriangularFieldCenters.hpp\"\
    \n#include \"../daily/algorithm/CenteredUniformSquareIndex.hpp\"\n#include \"\
    ../daily/algorithm/PalaceGeneralEscapes.hpp\"\n#include <iostream>\n#include <iomanip>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nint main(int\
    \ argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ k = argv[1];\n  int h, w;\n  if (k == \"uva10422\") {\n    Bits a(5), b;\n \
    \   for (auto &s : a) {\n      std::getline(cin, s);\n    }\n    for (auto r :\
    \ {\"11111\", \"01111\", \"00 11\", \"00001\", \"00000\"}) {\n      b.emplace_back(r);\n\
    \    }\n    auto z = two_color_knight_hole(a, b);\n    if (z) {\n      cout <<\
    \ \"Solvable in \" << *z << \" move(s).\";\n    } else {\n      cout << \"Unsolvable\
    \ in less than 11 move(s).\";\n    }\n  } else if (k == \"uva10047\") {\n    cin\
    \ >> h >> w;\n    Bits g(h);\n    Cell s{-1, -1}, t{-1, -1};\n    for (int i =\
    \ 0; i < h; ++i) {\n      cin >> g[i];\n      for (int j = 0; j < w; ++j) {\n\
    \        if (g[i][j] == 'S') {\n          s = {i, j};\n        }\n        if (g[i][j]\
    \ == 'T') {\n          t = {i, j};\n        }\n      }\n    }\n    auto z = color_wheel_monocycle(g,\
    \ s, t);\n    if (z) {\n      cout << \"minimum time = \" << *z << \" sec\";\n\
    \    } else {\n      cout << \"destination not reachable\";\n    }\n  } else if\
    \ (k == \"uva11110\") {\n    cin >> h;\n    Matrix a(h, std::vector<int>(h, h\
    \ - 1));\n    for (int c = 0; c < h - 1; ++c) {\n      for (int i = 0; i < h;\
    \ ++i) {\n        int r, j;\n        cin >> r >> j;\n        a[r - 1][j - 1] =\
    \ c;\n      }\n    }\n    cout << (equal_connected_districts(a, h).equal_connected\
    \ ? \"good\" : \"wrong\");\n  } else if (k == \"uva852\") {\n    Bits b(9);\n\
    \    for (auto &r : b) {\n      cin >> r;\n    }\n    auto z = go_area_territory_score(b);\n\
    \    cout << \"Black \" << z.black << \" White \" << z.white;\n  } else if (k\
    \ == \"uva12187\") {\n    int q, t;\n    cin >> q >> h >> w >> t;\n    Matrix\
    \ a(h, std::vector<int>(w));\n    for (auto &r : a) {\n      for (int &x : r)\
    \ {\n        cin >> x;\n      }\n    }\n    for (auto &r : cyclic_dominance_rounds(a,\
    \ q, t).board) {\n      for (int i = 0; i < w; ++i) {\n        if (i) {\n    \
    \      cout << ' ';\n        }\n        cout << r[i];\n      }\n      cout <<\
    \ '\\n';\n    }\n  } else if (k == \"uva556\") {\n    cin >> h >> w;\n    Bits\
    \ a(h);\n    for (auto &r : a) {\n      cin >> r;\n    }\n    auto z = right_wall_visit_profile(a,\
    \ {h - 1, 0}, 1);\n    if (z.end != WallWalkEnd::returned) {\n      return 2;\n\
    \    }\n    int hist[5]{};\n    for (int i = 0; i < h; ++i) {\n      for (int\
    \ j = 0; j < w; ++j) {\n        if (a[i][j] == '0') {\n          ++hist[z.entries[i][j]];\n\
    \        }\n      }\n    }\n    for (int i = 0; i < 5; ++i) {\n      cout << std::setw(3)\
    \ << hist[i];\n    }\n  } else if (k == \"uva118\") {\n    cin >> w >> h;\n  \
    \  std::vector<EdgeExplorer> v;\n    int x, y;\n    char d;\n    std::string f,\
    \ key = \"NESW\";\n    while (cin >> x >> y >> d >> f) {\n      v.push_back({{h\
    \ - y, x}, int(key.find(d)), f});\n    }\n    for (auto z : edge_warning_explorers(h\
    \ + 1, w + 1, v)) {\n      cout << z.position.c << ' ' << h - z.position.r <<\
    \ ' ' << key[z.dir]\n           << (z.lost ? \" LOST\" : \"\") << '\\n';\n   \
    \ }\n  } else if (k == \"uva10233\") {\n    unsigned x, y;\n    cin >> x >> y;\n\
    \    cout << std::fixed << std::setprecision(3) << triangular_field_distance(x,\
    \ y);\n  } else if (k == \"uva10908\") {\n    int q;\n    cin >> h >> w >> q;\n\
    \    Bits b(h);\n    for (auto &r : b) {\n      cin >> r;\n    }\n    auto z =\
    \ centered_uniform_square_index(b);\n    cout << h << ' ' << w << ' ' << q <<\
    \ '\\n';\n    while (q--) {\n      int i, j;\n      cin >> i >> j;\n      cout\
    \ << z[i][j] << '\\n';\n    }\n  } else if (k == \"uva1589\") {\n    int n, r,\
    \ c;\n    cin >> n >> r >> c;\n    std::vector<PalacePiece> a(n);\n    for (auto\
    \ &v : a) {\n      cin >> v.type >> v.at.r >> v.at.c;\n      --v.at.r;\n     \
    \ --v.at.c;\n    }\n    cout << (palace_general_escapes({r - 1, c - 1}, a).empty()\
    \ ? \"YES\" : \"NO\");\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/TwoColorKnightHole.hpp
  - daily/algorithm/ColorWheelMonocycle.hpp
  - daily/algorithm/EqualConnectedDistricts.hpp
  - daily/algorithm/GoAreaTerritoryScore.hpp
  - daily/algorithm/CyclicDominanceRounds.hpp
  - daily/algorithm/RightWallVisitProfile.hpp
  - daily/algorithm/EdgeWarningExplorers.hpp
  - daily/algorithm/TriangularFieldCenters.hpp
  - daily/algorithm/CenteredUniformSquareIndex.hpp
  - daily/algorithm/PalaceGeneralEscapes.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_40_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_40_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_40_samples.cpp
- /library/tests/sequence_grid2_40_samples.cpp.html
title: tests/sequence_grid2_40_samples.cpp
---
