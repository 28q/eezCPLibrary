---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CornerMotifFlagCompletions.hpp
    title: "\u4E09\u6587\u5B57\u306EL\u5B57\u6A21\u69D8\u3092\u542B\u3080\u65D7\u306E\
      \u88DC\u5B8C\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CuboidFaceContacts.hpp
    title: "\u4F53\u7A4D\u306E\u91CD\u306A\u3089\u306A\u3044\u683C\u5B50\u76F4\u65B9\
      \u4F53\u306E\u63A5\u89E6\u76F8\u624B\u3068\u9762\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
    title: "K\u500B\u4EE5\u4E0A\u306E\u76F4\u65B9\u4F53\u3067\u8986\u308F\u308C\u305F\
      \u7A7A\u9593\u306E\u4F53\u7A4D\u3092\u5168K\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactPatchClassGrid.hpp
    title: "\u540C\u3058\u5927\u304D\u3055\u306E\u5168\u3066\u306E\u7A93\u3092\u5B8C\
      \u5168\u4E00\u81F4\u3067\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExteriorHexFacade.hpp
    title: "\u516D\u89D2\u5F62\u306E\u5EFA\u7269\u3067\u5916\u304B\u3089\u98FE\u308C\
      \u308B\u58C1\u306E\u9577\u3055\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LongestThinIceTrail.hpp
    title: "\u5272\u3063\u305F\u6C37\u306B\u623B\u3089\u305A\u6B69\u3051\u308B\u6700\
      \u5927\u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedMazeCheckpoints.hpp
    title: "\u58C1\u3092\u907F\u3051\u6307\u5B9A\u3055\u308C\u305F\u9806\u3067\u30C1\
      \u30A7\u30C3\u30AF\u30DD\u30A4\u30F3\u30C8\u3092\u305F\u3069\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SandcastleWaveTimes.hpp
    title: "\u7802\u306E\u5F37\u5EA6\u3068\u5468\u56F2\u516B\u30DE\u30B9\u306B\u3088\
      \u308B\u540C\u6642\u5D29\u58CA\u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SpacedTurnPathCount.hpp
    title: "\u9023\u7D9A\u3057\u305F\u4E8C\u4EA4\u70B9\u3067\u66F2\u304C\u3089\u306A\
      \u3044\u5358\u8ABF\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeCubeOverlapVolumes.hpp
    title: "\u91CD\u306A\u308A\u306E\u591A\u91CD\u5EA6\u5225\u4F53\u7A4D\u304B\u3089\
      \u540C\u3058\u5927\u304D\u3055\u306E\u4E09\u7ACB\u65B9\u4F53\u3092\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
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
    \ daily/algorithm/CuboidFaceContacts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/CuboidFaceContacts.hpp\"\n#include \"../daily/algorithm/ThreeCubeOverlapVolumes.hpp\"\
    \n#include \"../daily/algorithm/CuboidMultiplicityVolumeProfile.hpp\"\n#include\
    \ \"../daily/algorithm/ExteriorHexFacade.hpp\"\n#include \"../daily/algorithm/OrderedMazeCheckpoints.hpp\"\
    \n#include \"../daily/algorithm/SpacedTurnPathCount.hpp\"\n#include \"../daily/algorithm/SandcastleWaveTimes.hpp\"\
    \n#include \"../daily/algorithm/LongestThinIceTrail.hpp\"\n#include \"../daily/algorithm/ExactPatchClassGrid.hpp\"\
    \n#include \"../daily/algorithm/CornerMotifFlagCompletions.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing Box = eez::daily::AxisAlignedBox3;\n\
    int get() {\n  int n;\n  std::cin >> n;\n  return n;\n}\nBits read(int h) {\n\
    \  Bits b(h);\n  for (auto &s : b) {\n    std::cin >> s;\n  }\n  return b;\n}\n\
    Bits nums(int h, int w) {\n  Bits b(h, std::string(w, '0'));\n  for (auto &s :\
    \ b) {\n    for (auto &x : s) {\n      x = '0' + get();\n    }\n  }\n  return\
    \ b;\n}\nstd::vector<Box> boxes(int n) {\n  std::vector<Box> b(n);\n  for (auto\
    \ &x : b) {\n    std::cin >> x.xl >> x.yl >> x.zl >> x.xr >> x.yr >> x.zr;\n \
    \ }\n  return b;\n}\nint main(int argc, char **argv) {\n  if (argc != 2) {\n \
    \   return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"abc312_e\") {\n \
    \   int n = get();\n    auto b = boxes(n);\n    std::vector<int> a(n);\n    for\
    \ (auto c : cuboid_face_contacts(b)) {\n      ++a[c.a];\n      ++a[c.b];\n   \
    \ }\n    for (auto x : a) {\n      std::cout << x << '\\n';\n    }\n  } else if\
    \ (s == \"abc343_e\") {\n    int a = get(), b = get(), c = get();\n    auto p\
    \ = three_cube_overlap_volumes(7, a, b, c);\n    if (!p) {\n      std::cout <<\
    \ \"No\";\n      return 0;\n    }\n    std::map<std::array<int, 3>, int> vox;\n\
    \    for (auto [x, y, z] : *p) {\n      if (std::max({std::abs(x), std::abs(y),\
    \ std::abs(z)}) > 100) {\n        return 2;\n      }\n      for (int i = x; i\
    \ < x + 7; ++i) {\n        for (int j = y; j < y + 7; ++j) {\n          for (int\
    \ k = z; k < z + 7; ++k) {\n            ++vox[{i, j, k}];\n          }\n     \
    \   }\n      }\n    }\n    std::array<int, 4> f{};\n    for (auto [k, v] : vox)\
    \ {\n      (void)k;\n      ++f[v];\n    }\n    if (f[1] != a || f[2] != b || f[3]\
    \ != c) {\n      return 2;\n    }\n    std::cout << \"VALID\";\n  } else if (s\
    \ == \"joi2013yo_e\") {\n    int n = get(), k = get();\n    std::cout << cuboid_multiplicity_volume_profile(boxes(n))[k];\n\
    \  } else if (s == \"joi2012yo_e\") {\n    int w = get(), h = get();\n    std::cout\
    \ << exterior_hex_facade(nums(h, w));\n  } else if (s == \"joi2011yo_e\") {\n\
    \    int h = get(), w = get(), n = get();\n    auto a = read(h);\n    std::vector<Cell>\
    \ p(n + 1);\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        char x = a[r][c];\n        if (x == 'S') {\n          p[0] = {r,\
    \ c};\n        }\n        if (x >= '1' && x <= '9') {\n          p[x - '0'] =\
    \ {r, c};\n        }\n        a[r][c] = x == 'X' ? '1' : '0';\n      }\n    }\n\
    \    auto z = ordered_maze_checkpoints(a, p);\n    if (!z) {\n      return 2;\n\
    \    }\n    std::cout << z->steps;\n  } else if (s == \"joi2010yo_e\") {\n   \
    \ int w = get(), h = get();\n    std::cout << spaced_turn_path_count(Bits(h, std::string(w,\
    \ '0')), 100000);\n  } else if (s == \"joi2015yo_e\") {\n    int h = get();\n\
    \    get();\n    std::cout << sandcastle_wave_times(read(h)).first;\n  } else\
    \ if (s == \"joi2009yo_d\") {\n    int w = get(), h = get();\n    std::cout <<\
    \ longest_thin_ice_trail(nums(h, w));\n  } else if (s == \"abc430_b\") {\n   \
    \ int n = get(), m = get();\n    std::cout << exact_patch_class_grid(read(n),\
    \ m, m).first;\n  } else if (s == \"joi2011yo_f\") {\n    int h = get();\n   \
    \ get();\n    std::cout << corner_motif_flag_completions(read(h), 100000);\n \
    \ } else {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/CuboidFaceContacts.hpp
  - daily/geometry/BoxUnionVolume.hpp
  - daily/algorithm/ThreeCubeOverlapVolumes.hpp
  - daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
  - daily/algorithm/ExteriorHexFacade.hpp
  - daily/algorithm/OrderedMazeCheckpoints.hpp
  - daily/algorithm/SpacedTurnPathCount.hpp
  - daily/algorithm/SandcastleWaveTimes.hpp
  - daily/algorithm/LongestThinIceTrail.hpp
  - daily/algorithm/ExactPatchClassGrid.hpp
  - daily/algorithm/CornerMotifFlagCompletions.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_23_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_23_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_23_samples.cpp
- /library/tests/sequence_grid2_23_samples.cpp.html
title: tests/sequence_grid2_23_samples.cpp
---
