---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColoredStackBoard.hpp
    title: "\u8272\u5E8A\u4E0A\u3067\u99D2\u306E\u4E0A\u306E\u5C71\u3092\u904B\u3073\
      \u521D\u3081\u30664\u6BB5\u306B\u306A\u308B\u624B\u756A\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComponentScoreDie.hpp
    title: "\u30C0\u30A4\u30B9\u306E\u5E95\u9762\u3068\u7740\u5730\u70B9\u3092\u6BD4\
      \u8F03\u3057\u3066\u5411\u304D\u3092\u6C7A\u3081\u540C\u5024\u9818\u57DF\u306E\
      \u5F97\u70B9\u3092\u7A4D\u3080"
  - icon: ':warning:'
    path: daily/algorithm/FaceTurnCube.hpp
    title: "\u8272\u4ED8\u304D\u7ACB\u65B9\u4F53\u306E\u6307\u793A\u3055\u308C\u305F\
      \u9762\u3060\u3051\u3092\u9806\u306B\u56DE\u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LampFacingCoverage.hpp
    title: "\u6700\u59278\u706F\u306E\u76F4\u7DDA\u7167\u660E\u306E\u5411\u304D\u3092\
      \u9078\u3073\u6697\u3044\u30BB\u30EB\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LargestMagicPatch.hpp
    title: "\u7E26\u30FB\u6A2A\u30FB\u5BFE\u89D2\u306E\u548C\u304C\u5168\u3066\u7B49\
      \u3057\u3044\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/MoatLayoutTable.hpp
    title: "4\xD74\u306E\u6307\u5B9A\u30BB\u30EB\u3092\u3059\u3079\u3066\u56F2\u3080\
      \u5358\u7D14\u306A\u683C\u5B50\u591A\u89D2\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonopoleMagnetComponents.hpp
    title: "\u78C1\u77F3\u3092\u901A\u305B\u308B\u884C\u5217\u306E\u9ED2\u533A\u9593\
      \u6761\u4EF6\u3092\u5224\u5B9A\u3057\u3066\u5FC5\u8981\u500B\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParitySplitFireballs.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u4E0A\u3067\u540C\u7740\u3057\u305F\u7C92\u3092\
      \u65B9\u5411\u306E\u5076\u5947\u306B\u5FDC\u3058\u30664\u5206\u88C2\u3055\u305B\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SpiralMarbleCascades.hpp
    title: "\u6E26\u5DFB\u304D\u72B6\u306E\u7389\u5217\u3092\u4E00\u65B9\u5411\u306B\
      \u629C\u304D\u9023\u9396\u6D88\u53BB\u30FB\u7FA4\u5909\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeBarrierFlood.hpp
    title: "3\u500B\u306E\u58C1\u3067\u683C\u5B50\u306E\u6C34\u306E\u5E83\u304C\u308A\
      \u3092\u906E\u308A\u6B8B\u308B\u7A7A\u5730\u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/FaceTurnCube.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/FaceTurnCube.hpp\"\n#include \"../daily/algorithm/ColoredStackBoard.hpp\"\
    \n#include \"../daily/algorithm/ParitySplitFireballs.hpp\"\n#include \"../daily/algorithm/LampFacingCoverage.hpp\"\
    \n#include \"../daily/algorithm/SpiralMarbleCascades.hpp\"\n#include \"../daily/algorithm/ComponentScoreDie.hpp\"\
    \n#include \"../daily/algorithm/MoatLayoutTable.hpp\"\n#include \"../daily/algorithm/LargestMagicPatch.hpp\"\
    \n#include \"../daily/algorithm/MonopoleMagnetComponents.hpp\"\n#include \"../daily/algorithm/ThreeBarrierFlood.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int x;\n  std::cin >> x;\n  return x;\n}\nMatrix mat(int h, int w) {\n\
    \  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row : a) {\n    for\
    \ (auto &v : row) {\n      v = get();\n    }\n  }\n  return a;\n}\n} // namespace\n\
    int main(int argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ s = argv[1];\n  if (s == \"boj5373\") {\n    int t = get();\n    while (t--)\
    \ {\n      std::vector<std::string> moves(get());\n      for (auto &m : moves)\
    \ {\n        std::cin >> m;\n      }\n      auto fs = face_turn_cube(moves);\n\
    \      for (auto row : fs.at('U')) {\n        std::cout << row << '\\n';\n   \
    \   }\n    }\n  } else if (s == \"boj17837\") {\n    int n = get(), k = get();\n\
    \    auto a = mat(n, n);\n    std::vector<StackPawn> p(k);\n    const int dirs[]\
    \ = {-1, 1, 3, 0, 2};\n    for (auto &x : p) {\n      x = {{get() - 1, get() -\
    \ 1}, dirs[get()]};\n    }\n    auto v = colored_stack_board(a, p, 1000);\n  \
    \  std::cout << (v ? v->first : -1);\n  } else if (s == \"boj20056\") {\n    int\
    \ n = get(), m = get(), k = get();\n    std::vector<ToroidBall> bs(m);\n    for\
    \ (auto &b : bs) {\n      b = {{get() - 1, get() - 1}, get(), get(), get()};\n\
    \    }\n    std::int64_t tot = 0;\n    for (auto b : parity_split_fireballs(n,\
    \ bs, k)) {\n      tot += b.mass;\n    }\n    std::cout << tot;\n  } else if (s\
    \ == \"boj15683\") {\n    int h = get(), w = get();\n    std::cout << lamp_facing_coverage(mat(h,\
    \ w)).unlit;\n  } else if (s == \"boj21611\") {\n    int n = get(), m = get();\n\
    \    auto a = mat(n, n);\n    const int ds[] = {-1, 0, 2, 3, 1};\n    std::vector<std::pair<int,\
    \ int>> spells(m);\n    for (auto &v : spells) {\n      v = {ds[get()], get()};\n\
    \    }\n    auto x = spiral_marble_cascades(a, spells);\n    std::cout << x.exploded[1]\
    \ + 2 * x.exploded[2] + 3 * x.exploded[3];\n  } else if (s == \"boj23288\") {\n\
    \    int n = get(), m = get(), k = get();\n    std::cout << component_score_die(mat(n,\
    \ m), k).score;\n  } else if (s == \"abc219e\") {\n    unsigned mask = 0;\n  \
    \  for (int i = 0; i < 16; ++i) {\n      mask |= unsigned(get()) << i;\n    }\n\
    \    std::cout << MoatLayoutTable().count(mask);\n  } else if (s == \"lc1895\"\
    ) {\n    int h = get(), w = get();\n    std::cout << largest_magic_patch(mat(h,\
    \ w)).side;\n  } else if (s == \"cf1344b\") {\n    int h = get();\n    get();\n\
    \    Bits g(h);\n    for (auto &row : g) {\n      std::cin >> row;\n      for\
    \ (auto &c : row) {\n        c = c == '#' ? '1' : '0';\n      }\n    }\n    std::cout\
    \ << monopole_magnet_components(g).value_or(-1);\n  } else if (s == \"boj14502\"\
    ) {\n    int h = get(), w = get();\n    std::cout << three_barrier_flood(mat(h,\
    \ w))->dry;\n  } else {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/FaceTurnCube.hpp
  - daily/algorithm/ColoredStackBoard.hpp
  - daily/algorithm/ParitySplitFireballs.hpp
  - daily/algorithm/LampFacingCoverage.hpp
  - daily/algorithm/SpiralMarbleCascades.hpp
  - daily/algorithm/ComponentScoreDie.hpp
  - daily/algorithm/MoatLayoutTable.hpp
  - daily/algorithm/LargestMagicPatch.hpp
  - daily/algorithm/MonopoleMagnetComponents.hpp
  - daily/algorithm/ThreeBarrierFlood.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_10_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_10_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_10_samples.cpp
- /library/tests/sequence_grid2_10_samples.cpp.html
title: tests/sequence_grid2_10_samples.cpp
---
