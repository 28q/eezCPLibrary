---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CrossBlastWalls.hpp
    title: "\u540C\u3058\u5834\u6240\u3092\u518D\u3073\u53E9\u304F\u3068\u56DB\u65B9\
      \u5411\u306E\u6700\u5BC4\u308A\u306E\u58C1\u3092\u58CA\u3059"
  - icon: ':warning:'
    path: daily/algorithm/FreeWalkSquareWarp.hpp
    title: "\u7121\u6599\u306E\u6B69\u884C\u3068\u8FD1\u508D\u3078\u306E\u30EF\u30FC\
      \u30D7\u306E\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/LetterTeleportRoute.hpp
    title: "\u540C\u3058\u6587\u5B57\u306E\u5E8A\u3078\u306E\u8EE2\u79FB\u3092\u4F7F\
      \u3046\u6700\u77ED\u6B69\u6570"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneSignedBoardGame.hpp
    title: "\u4EA4\u4E92\u306B\u53F3\u4E0B\u3078\u52D5\u304B\u3059\u5F97\u70B9\u30B2\
      \u30FC\u30E0\u306E\u6700\u9069\u306A\u70B9\u5DEE"
  - icon: ':warning:'
    path: daily/algorithm/RefillMedicineRoute.hpp
    title: "\u4E00\u5EA6\u304D\u308A\u306E\u56DE\u5FA9\u85AC\u3067\u79FB\u52D5\u30A8\
      \u30CD\u30EB\u30AE\u30FC\u3092\u88DC\u3046"
  - icon: ':warning:'
    path: daily/algorithm/RowQuotaHarvest.hpp
    title: "\u53F3\u4E0B\u3078\u9032\u307F\u5404\u884C\u306E\u4E0A\u9650\u307E\u3067\
      \u306E\u5546\u54C1\u3092\u56DE\u53CE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StraightRunRepair.hpp
    title: "\u4E00\u76F4\u7DDA\u306B\u6307\u5B9A\u500B\u6570\u306E\u5370\u3092\u5B8C\
      \u6210\u3059\u308B\u6700\u5C11\u306E\u88DC\u4FEE"
  - icon: ':warning:'
    path: daily/algorithm/WatcherShadowRoute.hpp
    title: "\u76E3\u8996\u8005\u306E\u8996\u7DDA\u3092\u6A2A\u5207\u3089\u305A\u306B\
      \u6B69\u304F\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/WindowPaintExteriorColors.hpp
    title: "\u4E00\u679A\u306E\u7A93\u3092\u8986\u3063\u305F\u5F8C\u306B\u5916\u5074\
      \u306B\u6B8B\u308B\u8272\u6570"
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
    \ daily/algorithm/CrossBlastWalls.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/CrossBlastWalls.hpp\"\n#include \"../daily/algorithm/WatcherShadowRoute.hpp\"\
    \n#include \"../daily/algorithm/RefillMedicineRoute.hpp\"\n#include \"../daily/algorithm/LetterTeleportRoute.hpp\"\
    \n#include \"../daily/algorithm/RowQuotaHarvest.hpp\"\n#include \"../daily/algorithm/MonotoneSignedBoardGame.hpp\"\
    \n#include \"../daily/algorithm/WindowPaintExteriorColors.hpp\"\n#include \"../daily/algorithm/StraightRunRepair.hpp\"\
    \n#include \"../daily/algorithm/FreeWalkSquareWarp.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nint main(int argc,char** argv){\n    if(argc!=2)return\
    \ 1;\n    int h,w;std::cin>>h>>w;\n    std::string id=argv[1];\n    auto pos=[](){int\
    \ r,c;std::cin>>r>>c;return Cell{r-1,c-1};};\n    auto grid=[&](){Bits g(h);for(auto&\
    \ row:g)std::cin>>row;return g;};\n    auto endpoints=[&](Bits& g,char target){\n\
    \        Cell s{-1,-1},t{-1,-1};\n        for(int i=0;i<h;++i)for(int j=0;j<w;++j){char&\
    \ x=g[i][j];\n            if(x=='S'){x='.';s={i,j};}else if(x==target){x='.';t={i,j};}\n\
    \        }\n        return std::pair{s,t};\n    };\n    if(id==\"abc370_d\"){int\
    \ q;std::cin>>q;std::vector<Cell> a;while(q--)a.push_back(pos());std::cout<<cross_blast_walls(h,w,a).back();}\n\
    \    else if(id==\"abc317_e\"){std::cout<<watcher_shadow_route(grid());}\n   \
    \ else if(id==\"abc348_d\"){auto g=grid();auto [s,t]=endpoints(g,'T');int n;std::cin>>n;std::vector<BoardMedicine>\
    \ m;\n        while(n--){auto c=pos();int e;std::cin>>e;m.push_back({c,e});}std::cout<<(refill_medicine_route(g,s,t,m)?\"\
    Yes\":\"No\");}\n    else if(id==\"abc184_e\"){auto g=grid();auto [s,t]=endpoints(g,'G');std::cout<<letter_teleport_route(g,s,t);}\n\
    \    else if(id==\"abc175_e\"){int n;std::cin>>n;Matrix a(h,std::vector<std::int32_t>(w));while(n--){auto\
    \ [r,c]=pos();std::cin>>a[r][c];}\n        std::cout<<row_quota_harvest(a,std::vector<int>(h,3));}\n\
    \    else if(id==\"abc201_d\"){auto g=grid();Matrix a(h,std::vector<std::int32_t>(w));for(int\
    \ i=0;i<h;++i)for(int j=0;j<w;++j)a[i][j]=(g[i][j]=='+')?1:-1;\n        auto x=monotone_signed_board_game(a);std::cout<<(x>0?\"\
    Takahashi\":x<0?\"Aoki\":\"Draw\");}\n    else if(id==\"abc278_e\"){int n,kh,kw;std::cin>>n>>kh>>kw;Matrix\
    \ a(h,std::vector<std::int32_t>(w));for(auto& row:a)for(auto& x:row)std::cin>>x;\n\
    \        for(auto& row:window_paint_exterior_colors(a,kh,kw)){for(auto x:row)std::cout<<x<<'\
    \ ';std::cout<<'\\n';}}\n    else if(id==\"abc337_d\"){int k;std::cin>>k;auto\
    \ z=straight_run_repair(grid(),k);std::cout<<(z?z->repairs:-1);}\n    else if(id==\"\
    abc176_d\"){auto s=pos();auto t=pos();std::cout<<free_walk_square_warp(grid(),s,t);}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/CrossBlastWalls.hpp
  - daily/algorithm/WatcherShadowRoute.hpp
  - daily/algorithm/RefillMedicineRoute.hpp
  - daily/algorithm/LetterTeleportRoute.hpp
  - daily/algorithm/RowQuotaHarvest.hpp
  - daily/algorithm/MonotoneSignedBoardGame.hpp
  - daily/algorithm/WindowPaintExteriorColors.hpp
  - daily/algorithm/StraightRunRepair.hpp
  - daily/algorithm/FreeWalkSquareWarp.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_01_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_01_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_01_samples.cpp
- /library/tests/sequence_grid2_01_samples.cpp.html
title: tests/sequence_grid2_01_samples.cpp
---
