---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingAxisMaze.hpp
    title: "\u7E26\u3068\u6A2A\u306E\u79FB\u52D5\u3092\u4EA4\u4E92\u306B\u884C\u3046\
      \u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/CutPointPortions.hpp
    title: "\u76F4\u4EA4\u3059\u308B\u5207\u65AD\u3067\u5206\u3051\u305F\u5168\u533A\
      \u753B\u306E\u70B9\u6570\u306E\u6700\u5C0F\u30FB\u6700\u5927"
  - icon: ':warning:'
    path: daily/algorithm/DiamondWallErasure.hpp
    title: "\u8907\u6570\u306E\u83F1\u5F62\u6D88\u53BB\u3092\u540C\u6642\u306B\u76E4\
      \u3078\u9069\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FerrersMarkedCanvas.hpp
    title: "\u758E\u306A\u8272\u6307\u5B9A\u3092\u6E80\u305F\u3059\u5DE6\u4E0A\u9589\
      \u5305\u306E\u76E4\u9762\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OneDarkRectangleCompletion.hpp
    title: "\u672A\u78BA\u5B9A\u30BB\u30EB\u3092\u57CB\u3081\u3066\u9ED2\u9818\u57DF\
      \u3092\u4E00\u3064\u306E\u9577\u65B9\u5F62\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlimeFrontierGrowth.hpp
    title: "\u4F53\u7A4D\u306E\u6BD4\u7387\u6761\u4EF6\u3092\u6E80\u305F\u3059\u96A3\
      \u63A5\u9818\u57DF\u3092\u5438\u53CE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SparseWallCommandWalk.hpp
    title: "\u758E\u306A\u58C1\u3067\u30B9\u30E9\u30A4\u30C9\u6307\u793A\u304C\u505C\
      \u6B62\u3059\u308B\u5EA7\u6A19\u5217"
  - icon: ':warning:'
    path: daily/algorithm/ToroidalTurningAnt.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u76E4\u3067\u8272\u3092\u53CD\u8EE2\u3057\u306A\
      \u304C\u3089\u66F2\u304C\u308B\u30A2\u30EA\u3092\u9032\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TorusRayMaximumWord.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u76E4\u3092\u516B\u65B9\u5411\u306B\u76F4\u9032\
      \u3057\u3066\u6700\u5927\u306E\u6570\u5217\u3092\u8AAD\u3080"
  - icon: ':warning:'
    path: daily/algorithm/TwoDiamondFacilities.hpp
    title: "\u4E8C\u5730\u70B9\u306B\u8A2D\u5099\u3092\u7F6E\u3044\u3066\u8DDD\u96E2\
      \u5185\u306E\u5E8A\u306E\u548C\u96C6\u5408\u3092\u6700\u5927\u5316"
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
    \ daily/algorithm/FerrersMarkedCanvas.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/FerrersMarkedCanvas.hpp\"\n#include \"../daily/algorithm/SparseWallCommandWalk.hpp\"\
    \n#include \"../daily/algorithm/OneDarkRectangleCompletion.hpp\"\n#include \"\
    ../daily/algorithm/ToroidalTurningAnt.hpp\"\n#include \"../daily/algorithm/TorusRayMaximumWord.hpp\"\
    \n#include \"../daily/algorithm/DiamondWallErasure.hpp\"\n#include \"../daily/algorithm/CutPointPortions.hpp\"\
    \n#include \"../daily/algorithm/SlimeFrontierGrowth.hpp\"\n#include \"../daily/algorithm/AlternatingAxisMaze.hpp\"\
    \n#include \"../daily/algorithm/TwoDiamondFacilities.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nint main(int argc,char** argv){\n    if(argc!=2)return\
    \ 1;\n    std::string id=argv[1];int h,w;std::cin>>h;\n    auto xy=[](){int r,c;std::cin>>r>>c;return\
    \ Cell{r-1,c-1};};\n    auto read=[](int h){Bits g(h);for(auto& row:g)std::cin>>row;return\
    \ g;};\n    if(id==\"abc258_b\"){std::cout<<torus_ray_maximum_word(read(h)).digits;return\
    \ 0;}\n    std::cin>>w;\n    if(id==\"abc386_d\"){std::vector<Cell>b,wh;for(int\
    \ i=0;i<w;++i){auto p=xy();char color;std::cin>>color;(color=='B'?b:wh).push_back(p);}\n\
    \        std::cout<<(ferrers_marked_canvas(h,h,b,wh)?\"Yes\":\"No\");}\n    else\
    \ if(id==\"abc273_d\"){auto s=xy();int n,q;std::cin>>n;std::vector<Cell> walls(n);for(auto&\
    \ p:walls)p=xy();std::cin>>q;\n        std::vector<WallWalkCommand> cmd(q);for(auto&\
    \ z:cmd)std::cin>>z.direction>>z.steps;\n        for(auto [r,c]:sparse_wall_command_walk(h,w,walls,s,cmd))std::cout<<r+1<<'\
    \ '<<c+1<<'\\n';}\n    else if(id==\"abc390_c\")std::cout<<(one_dark_rectangle_completion(read(h))?\"\
    Yes\":\"No\");\n    else if(id==\"abc339_b\"){int n;std::cin>>n;auto out=toroidal_turning_ant(Bits(h,std::string(w,'0')),{0,0},0,n);\n\
    \        for(auto row:out.board){for(auto& c:row)c=c=='0'?'.':'#';std::cout<<row<<'\\\
    n';}}\n    else if(id==\"abc295_b\"){auto g=read(h);std::vector<DiamondBrush>\
    \ b;for(int i=0;i<h;++i)for(int j=0;j<w;++j){\n        char& z=g[i][j];if(z>='1'&&z<='9'){b.push_back({{i,j},z-'0'});z='.';}}\n\
    \        for(auto& row:diamond_wall_erasure(g,b))std::cout<<row<<'\\n';}\n   \
    \ else if(id==\"abc304_d\"){int n,a,b;std::cin>>n;std::vector<Cell> points(n);for(auto&\
    \ p:points)std::cin>>p.r>>p.c;\n        std::cin>>a;std::vector<int> rs(a);for(auto&\
    \ z:rs)std::cin>>z;std::cin>>b;std::vector<int> cs(b);for(auto& z:cs)std::cin>>z;\n\
    \        auto [lo,hi]=cut_point_portions(h,w,rs,cs,points);std::cout<<lo<<' '<<hi;}\n\
    \    else if(id==\"abc384_e\"){std::uint64_t x;std::cin>>x;auto s=xy();std::vector<std::vector<std::uint64_t>>\
    \ a(h,std::vector<std::uint64_t>(w));\n        for(auto& row:a)for(auto& v:row)std::cin>>v;\n\
    \        std::cout<<slime_frontier_growth(a,s,x).volume;}\n    else if(id==\"\
    abc387_d\"){auto g=read(h);Cell s{},t{};for(int i=0;i<h;++i)for(int j=0;j<w;++j){char&\
    \ z=g[i][j];if(z=='S'){s={i,j};z='.';}else if(z=='G'){t={i,j};z='.';}}\n     \
    \   auto p=alternating_axis_maze(g,s,t);std::cout<<(p?static_cast<int>(p->size())-1:-1);}\n\
    \    else if(id==\"abc383_b\"){int d;std::cin>>d;std::cout<<two_diamond_facilities(read(h),d)->covered;}\n\
    \    else return 1;\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/FerrersMarkedCanvas.hpp
  - daily/algorithm/SparseWallCommandWalk.hpp
  - daily/algorithm/OneDarkRectangleCompletion.hpp
  - daily/algorithm/ToroidalTurningAnt.hpp
  - daily/algorithm/TorusRayMaximumWord.hpp
  - daily/algorithm/DiamondWallErasure.hpp
  - daily/algorithm/CutPointPortions.hpp
  - daily/algorithm/SlimeFrontierGrowth.hpp
  - daily/algorithm/AlternatingAxisMaze.hpp
  - daily/algorithm/TwoDiamondFacilities.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_03_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_03_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_03_samples.cpp
- /library/tests/sequence_grid2_03_samples.cpp.html
title: tests/sequence_grid2_03_samples.cpp
---
