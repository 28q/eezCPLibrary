---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistinctBlackRectangleOutcomes.hpp
    title: "\u4E00\u56DE\u306E\u9ED2\u9577\u65B9\u5F62\u5857\u308A\u3067\u3067\u304D\
      \u308B\u7570\u306A\u308B\u76E4\u9762\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualScorePathCompletion.hpp
    title: "\u3069\u306E\u53F3\u4E0B\u5358\u8ABF\u7D4C\u8DEF\u3067\u3082\u5408\u8A08\
      \u304C\u7B49\u3057\u304F\u306A\u308B\u6570\u5B57\u76E4\u3092\u88DC\u5B8C\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForwardKnightArrangements.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u524D\u9032\u30CA\u30A4\u30C8\u8DF3\u8E8D\u3060\
      \u3051\u3067\u5230\u9054\u3059\u308B\u7D4C\u8DEF\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LineFlipUniformRectangle.hpp
    title: "\u884C\u30FB\u5217\u3092\u53CD\u8EE2\u3057\u3066\u5358\u8272\u306B\u3067\
      \u304D\u308B\u6700\u5927\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonemptyLineProjection.hpp
    title: "\u7A7A\u884C\u30FB\u7A7A\u5217\u3092\u6D88\u3057\u3066\u5143\u5EA7\u6A19\
      \u3068\u306E\u5BFE\u5FDC\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/PointQuotaBoundingRectangle.hpp
    title: "K\u70B9\u4EE5\u4E0A\u3092\u542B\u3080\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\
      \u306E\u6700\u5C0F\u9762\u7A4D\u3068\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuadrantHalfTurnStream.hpp
    title: "\u7E26\u6A2A\u306E\u5207\u308C\u76EE\u3067\u56DB\u5206\u3057\u305F\u5404\
      \u9818\u57DF\u306E\u534A\u56DE\u8EE2\u3092\u4E00\u62EC\u9069\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RookPawnSeparationCapacity.hpp
    title: "\u4E92\u3044\u3092\u653B\u6483\u3057\u306A\u3044\u30EB\u30FC\u30AF\u3068\
      \u4E0A\u5411\u304D\u6B69\u5175\u306E\u914D\u7F6E\u5BB9\u91CF\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScaledDiskLatticeCount.hpp
    title: "\u56FA\u5B9A\u5C0F\u6570\u3067\u4E0E\u3048\u305F\u5186\u76E4\u5185\u306E\
      \u6574\u6570\u683C\u5B50\u70B9\u3092\u4E38\u3081\u305A\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WildcardMonotoneTrailUnion.hpp
    title: "\u65B9\u5411\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u306E\u5168\u5358\
      \u8ABF\u7D4C\u8DEF\u304C\u8986\u3046\u9818\u57DF\u3092\u5C64\u5225\u306B\u6C42\
      \u3081\u308B"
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
    \ daily/algorithm/PointQuotaBoundingRectangle.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PointQuotaBoundingRectangle.hpp\"\n#include\
    \ \"../daily/algorithm/NonemptyLineProjection.hpp\"\n#include \"../daily/algorithm/ScaledDiskLatticeCount.hpp\"\
    \n#include \"../daily/algorithm/LineFlipUniformRectangle.hpp\"\n#include \"../daily/algorithm/QuadrantHalfTurnStream.hpp\"\
    \n#include \"../daily/algorithm/RookPawnSeparationCapacity.hpp\"\n#include \"\
    ../daily/algorithm/WildcardMonotoneTrailUnion.hpp\"\n#include \"../daily/algorithm/EqualScorePathCompletion.hpp\"\
    \n#include \"../daily/algorithm/DistinctBlackRectangleOutcomes.hpp\"\n#include\
    \ \"../daily/algorithm/ForwardKnightArrangements.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nstd::vector<std::string>\
    \ grid() {\n  int h, w;\n  cin >> h >> w;\n  std::vector<std::string> a(h);\n\
    \  for (auto &r : a) {\n    cin >> r;\n  }\n  return a;\n}\nBits bits() {\n  auto\
    \ a = grid();\n  for (auto &r : a) {\n    for (auto &c : r) {\n      c = c ==\
    \ '#' ? '1' : '0';\n    }\n  }\n  return a;\n}\nint scaled(std::string s) {\n\
    \  bool sign = s[0] == '-';\n  if (sign) {\n    s.erase(0, 1);\n  }\n  auto dot\
    \ = s.find('.');\n  std::string frac = dot == std::string::npos ? \"\" : s.substr(dot\
    \ + 1);\n  while (frac.size() < 4) {\n    frac += '0';\n  }\n  int n = std::stoi(s.substr(0,\
    \ dot)) * 10000 + std::stoi(frac);\n  return sign ? -n : n;\n}\nbool equalpaths(const\
    \ std::vector<std::string> &in, const std::vector<std::string> &a) {\n  auto [h,\
    \ w] = detail::shape(in);\n  if (detail::shape(a) != detail::Shape{h, w}) {\n\
    \    return false;\n  }\n  Matrix lo(h, std::vector<int>(w)), hi = lo;\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c]\
    \ < '0' || a[r][c] > '9' || (in[r][c] != '?' && in[r][c] != a[r][c])) {\n    \
    \    return false;\n      }\n      int v = a[r][c] - '0';\n      if (!r && !c)\
    \ {\n        lo[r][c] = hi[r][c] = v;\n        continue;\n      }\n      lo[r][c]\
    \ = v + std::min(r ? lo[r - 1][c] : INT32_MAX / 2, c ? lo[r][c - 1] : INT32_MAX\
    \ / 2);\n      hi[r][c] = v + std::max(r ? hi[r - 1][c] : -1, c ? hi[r][c - 1]\
    \ : -1);\n    }\n  }\n  return lo.back().back() == hi.back().back();\n}\nint main(int\
    \ ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string n = av[1];\n\
    \  if (n == \"abc075_d\") {\n    int m, k;\n    cin >> m >> k;\n    std::vector<Cell>\
    \ p(m);\n    for (auto &c : p) {\n      cin >> c.c >> c.r;\n    }\n    cout <<\
    \ point_quota_bounding_rectangle(p, k)->area;\n  } else if (n == \"abc107_b\"\
    ) {\n    auto z = nonempty_line_projection(grid());\n    for (auto &r : z.board)\
    \ {\n      cout << r << '\\n';\n    }\n  } else if (n == \"abc191_d\") {\n   \
    \ std::string x, y, r;\n    cin >> x >> y >> r;\n    cout << scaled_disk_lattice_count(scaled(x),\
    \ scaled(y), scaled(r), 10000);\n  } else if (n == \"arc081_d\") {\n    auto v\
    \ = line_flip_uniform_rectangle(bits());\n    cout << v.width * v.height;\n  }\
    \ else if (n == \"arc153_b\") {\n    auto a = grid();\n    int q;\n    cin >>\
    \ q;\n    std::vector<Cell> cuts(q);\n    for (auto &p : cuts) {\n      cin >>\
    \ p.r >> p.c;\n    }\n    for (auto &r : quadrant_half_turn_stream(a, cuts)) {\n\
    \      cout << r << '\\n';\n    }\n  } else if (n == \"arc171_a\") {\n    int\
    \ T;\n    cin >> T;\n    while (T--) {\n      int n, a, b;\n      cin >> n >>\
    \ a >> b;\n      auto cap = rook_pawn_capacity(n, a);\n      cout << (cap && b\
    \ <= *cap ? \"Yes\" : \"No\") << '\\n';\n    }\n  } else if (n == \"arc197_a\"\
    ) {\n    int T;\n    cin >> T;\n    while (T--) {\n      int h, w;\n      std::string\
    \ s;\n      cin >> h >> w >> s;\n      auto v = wildcard_monotone_trail_union(h,\
    \ w, s);\n      if (v) {\n        cout << v->count << '\\n';\n      }\n    }\n\
    \  } else if (n == \"arc214_a\") {\n    int m;\n    cin >> m;\n    std::vector<std::string>\
    \ a(m), ref;\n    for (auto &r : a) {\n      cin >> r;\n    }\n    std::string\
    \ s;\n    cin >> s;\n    auto v = equal_score_path_completion(a);\n    if (s ==\
    \ \"-1\") {\n      if (!v) {\n        cout << \"OK\";\n      }\n    } else {\n\
    \      ref.push_back(s);\n      for (int i = 1; i < m; ++i) {\n        cin >>\
    \ s;\n        ref.push_back(s);\n      }\n      if (v && equalpaths(a, v->board)\
    \ && equalpaths(a, ref)) {\n        cout << \"OK\";\n      }\n    }\n  } else\
    \ if (n == \"abc475_f\") {\n    cout << distinct_black_rectangle_outcomes(bits());\n\
    \  } else if (n == \"abc145_d\") {\n    int x, y;\n    cin >> x >> y;\n    auto\
    \ v = forward_knight_arrangements(x, y);\n    cout << (v ? v->count : 0);\n  }\
    \ else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/PointQuotaBoundingRectangle.hpp
  - daily/algorithm/NonemptyLineProjection.hpp
  - daily/algorithm/ScaledDiskLatticeCount.hpp
  - daily/algorithm/LineFlipUniformRectangle.hpp
  - daily/algorithm/QuadrantHalfTurnStream.hpp
  - daily/algorithm/RookPawnSeparationCapacity.hpp
  - daily/algorithm/WildcardMonotoneTrailUnion.hpp
  - daily/algorithm/EqualScorePathCompletion.hpp
  - daily/algorithm/DistinctBlackRectangleOutcomes.hpp
  - daily/algorithm/ForwardKnightArrangements.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_38_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_38_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_38_samples.cpp
- /library/tests/sequence_grid2_38_samples.cpp.html
title: tests/sequence_grid2_38_samples.cpp
---
