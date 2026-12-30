---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColumnAddRowResetQueries.hpp
    title: "\u5217\u533A\u9593\u3078\u306E\u52A0\u7B97\u30FB\u884C\u5168\u4F53\u306E\
      \u521D\u671F\u5316\u5F8C\u306E\u70B9\u306E\u5024"
  - icon: ':warning:'
    path: daily/algorithm/FallingHorizontalBars.hpp
    title: "\u4E92\u3044\u306B\u91CD\u306A\u3089\u306A\u3044\u6C34\u5E73\u533A\u9593\
      \u306E\u5782\u76F4\u79FB\u52D5\u5F8C\u306E\u505C\u6B62\u5EA7\u6A19"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    \ daily/algorithm/ColumnAddRowResetQueries.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/ColumnAddRowResetQueries.hpp\"\n#include \"\
    ../daily/algorithm/FallingHorizontalBars.hpp\"\n#include <iostream>\nusing namespace\
    \ eez::daily::board;\nint main(int argc,char** argv){\n    if(argc!=2)return 1;\n\
    \    int h,w,n;std::cin>>h>>w>>n;\n    if(std::string(argv[1])==\"abc253_f\"){\n\
    \        std::vector<MatrixEdit> a;\n        while(n--){int op,i,j,v;std::cin>>op;if(op==1){std::cin>>i>>j>>v;a.push_back(MatrixEdit::add(i-1,j,v));}\n\
    \            else if(op==2){std::cin>>i>>v;a.push_back(MatrixEdit::reset(i-1,v));}\n\
    \            else {std::cin>>i>>j;a.push_back(MatrixEdit::get(i-1,j-1));}}\n \
    \       for(auto x:column_add_row_reset_queries(h,w,a))std::cout<<x<<'\\n';\n\
    \    }else if(std::string(argv[1])==\"abc382_f\"){\n        std::vector<HorizontalBar>\
    \ a;\n        while(n--){int r,c,len;std::cin>>r>>c>>len;a.push_back({r-1,c-1,c-1+len});}\n\
    \        for(auto x:falling_horizontal_bars(h,w,a))std::cout<<x+1<<'\\n';\n  \
    \  }else return 1;\n}\n"
  dependsOn:
  - daily/algorithm/ColumnAddRowResetQueries.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/FallingHorizontalBars.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_02_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_02_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_02_samples.cpp
- /library/tests/sequence_grid2_02_samples.cpp.html
title: tests/sequence_grid2_02_samples.cpp
---
