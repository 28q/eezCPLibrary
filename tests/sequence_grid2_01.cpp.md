---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CrossBlastWalls.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u307E\u305F\u306F\u56DB\u65B9\u5411\u306E\u6700\
      \u5BC4\u308A\u6B8B\u5B58\u30BB\u30EB\u3092\u524A\u9664\u3059\u308B\u52D5\u7684\
      \u500B\u6570\u7BA1\u7406"
  - icon: ':warning:'
    path: daily/algorithm/FreeWalkSquareWarp.hpp
    title: "\u56DB\u8FD1\u508D\u8CBB\u7528 0\u30FB\u5468\u56F2 5\xD75 \u3078\u306E\
      \u79FB\u52D5\u8CBB\u7528 1 \u306E\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LeastMonotoneBoardWord.hpp
    title: "\u53F3\u30FB\u4E0B\u79FB\u52D5\u3067\u8AAD\u3080\u6700\u5C0F\u306E\u76E4\
      \u9762\u6587\u5B57\u5217"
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
    title: "\u5730\u70B9\u3054\u3068\u306E\u6B8B\u79FB\u52D5\u6570\u306E\u4E00\u5EA6\
      \u9650\u308A\u306E\u7F6E\u63DB\u306B\u3088\u308B\u683C\u5B50\u5230\u9054\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/RowQuotaHarvest.hpp
    title: "\u884C\u3054\u3068\u306E\u9078\u629E\u6570\u4E0A\u9650\u4ED8\u304D\u53F3\
      \u4E0B\u5358\u8ABF\u8DEF\u306E\u6700\u5927\u91CD\u307F\u548C"
  - icon: ':warning:'
    path: daily/algorithm/StraightRunRepair.hpp
    title: "\u6A2A\u30FB\u7E26\u306E\u9577\u3055 K \u306E\u9023\u7D9A\u533A\u9593\u3092\
      \u5168\u6307\u5B9A\u5024\u306B\u3059\u308B\u6700\u5C0F\u70B9\u5909\u66F4\u6570"
  - icon: ':warning:'
    path: daily/algorithm/WatcherShadowRoute.hpp
    title: "\u969C\u5BB3\u7269\u3067\u906E\u3089\u308C\u308B\u65B9\u5411\u4ED8\u304D\
      \u76F4\u7DDA\u3092\u907F\u3051\u308B\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/WindowPaintExteriorColors.hpp
    title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u9577\u65B9\u5F62\u306E\u5916\u90E8\u306B\
      \u3042\u308B\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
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
    \n#include \"../daily/algorithm/FreeWalkSquareWarp.hpp\"\n#include \"../daily/algorithm/LeastMonotoneBoardWord.hpp\"\
    \n#include <cassert>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n\
    #include <set>\nusing namespace eez::daily::board;\nnamespace {\nint checks=0;\n\
    void check(bool b){++checks;if(!b)std::abort();}\ntemplate<class F> std::vector<int>\
    \ neighbors(int n,int h,int w,F allow,int start){\n    std::vector<int> d(n,-1),q(1,start);d[start]=0;\n\
    \    for(std::size_t i=0;i<q.size();++i)for(int u=0;u<n;++u)if(d[u]<0&&allow(q[i]/w,q[i]%w,u/w,u%w,h,w)){\n\
    \        d[u]=d[q[i]]+1;q.push_back(u);\n    }\n    return d;\n}\nvoid run(){\n\
    \    std::mt19937 rng(317348);auto ri=[&](int n){return int(rng()%n);};\n    for(int\
    \ it=0;it<2500;++it){\n        int h=1+ri(4),w=1+ri(4),n=h*w; std::vector<Cell>\
    \ visits;\n        Bits walls(h,std::string(w,'#'));int count=n;std::vector<std::int64_t>\
    \ want;\n        for(int m=0;m<30;++m){\n            int r=ri(h),c=ri(w);visits.push_back({r,c});\n\
    \            if(walls[r][c]=='#'){walls[r][c]='.';--count;}\n            else\
    \ for(auto [dr,dc]:std::vector<Cell>{{0,1},{0,-1},{1,0},{-1,0}})\n           \
    \     for(int a=r+dr,b=c+dc;a>=0&&a<h&&b>=0&&b<w;a+=dr,b+=dc)if(walls[a][b]=='#'){walls[a][b]='.';--count;break;}\n\
    \            want.push_back(count);\n        }\n        check(want==cross_blast_walls(h,w,visits));\n\
    \        Matrix a(h,std::vector<std::int32_t>(w));Bits word(h,std::string(w,'a')),marks=word,land=word,tel=word;\n\
    \        for(int i=0;i<h;++i)for(int j=0;j<w;++j){\n            a[i][j]=ri(9)-4;word[i][j]=char('a'+ri(4));marks[i][j]=\"\
    xo.\"[ri(3)];land[i][j]=ri(4)?'.':'#';tel[i][j]=\"..#abc\"[ri(6)];\n        }\n\
    \        int s=ri(n),t=ri(n);Cell start{s/w,s%w},goal{t/w,t%w};land[s/w][s%w]=land[t/w][t%w]='.';\n\
    \        if(tel[s/w][s%w]=='#')tel[s/w][s%w]='.';\n        if(tel[t/w][t%w]=='#')tel[t/w][t%w]='.';\n\
    \        auto td=neighbors(n,h,w,[&](int x,int y,int u,int v,int,int){return tel[u][v]!='#'&&(std::abs(x-u)+std::abs(y-v)==1||(tel[x][y]>='a'&&tel[x][y]==tel[u][v]));},s);\n\
    \        check(letter_teleport_route(tel,start,goal)==td[t]);\n        std::vector<std::vector<int>>\
    \ war(n,std::vector<int>(n,1000));\n        for(int i=0;i<n;++i)for(int j=0;j<n;++j){\n\
    \            int r=std::abs(i/w-j/w),c=std::abs(i%w-j%w);\n            if(land[i/w][i%w]=='.'&&land[j/w][j%w]=='.'&&std::max(r,c)<=2)war[i][j]=r+c<=1?0:1;\n\
    \        }\n        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)war[i][j]=std::min(war[i][j],war[i][k]+war[k][j]);\n\
    \        check(free_walk_square_warp(land,start,goal)==(war[s][t]==1000?-1:war[s][t]));\n\
    \        int k=1+ri(5),best=1000;\n        for(int r=0;r<h;++r)for(int c=0;c<w;++c)for(int\
    \ v=0;v<2;++v){\n            int cost=0;for(int j=0;j<k;++j){int x=r+j*v,y=c+j*(1-v);\n\
    \                if(x>=h||y>=w||marks[x][y]=='x'){cost=1000;break;}cost+=marks[x][y]=='.';}\n\
    \            best=std::min(best,cost);\n        }\n        auto seg=straight_run_repair(marks,k);check((seg?seg->repairs:1000)==best);\n\
    \        if(seg){int cost=0;for(int j=0;j<k;++j){int x=seg->begin.r+j*seg->vertical,y=seg->begin.c+j*!seg->vertical;check(x<h&&y<w&&marks[x][y]!='x');cost+=marks[x][y]=='.';}check(cost==best);}\n\
    \        int kh=1+ri(h),kw=1+ri(w);auto exterior=window_paint_exterior_colors(a,kh,kw);\n\
    \        for(int r=0;r<=h-kh;++r)for(int c=0;c<=w-kw;++c){\n            std::set<int>\
    \ outside;\n            for(int x=0;x<h;++x)for(int y=0;y<w;++y)if(x<r||x>=r+kh||y<c||y>=c+kw)outside.insert(a[x][y]);\n\
    \            check(static_cast<std::size_t>(exterior[r][c])==outside.size());\n\
    \        }\n        std::vector<int> quota(h);for(int& q:quota)q=ri(5);\n    \
    \    int harvest=0;std::string least;std::vector<Cell> path;\n        auto all=[&](auto&&\
    \ self,int r,int c)->void{\n            path.push_back({r,c});\n            if(r==h-1&&c==w-1){\n\
    \                std::string read;std::vector<std::vector<int>> bins(h);\n   \
    \             for(auto [x,y]:path){read+=word[x][y];if(a[x][y]>0)bins[x].push_back(a[x][y]);}\n\
    \                if(least.empty()||read<least)least=read;\n                int\
    \ sum=0;for(int x=0;x<h;++x){std::sort(bins[x].rbegin(),bins[x].rend());for(int\
    \ j=0;j<std::min<int>(quota[x],bins[x].size());++j)sum+=bins[x][j];}\n       \
    \         harvest=std::max(harvest,sum);\n            }else{\n               \
    \ if(r+1<h)self(self,r+1,c);\n                if(c+1<w)self(self,r,c+1);\n   \
    \         }\n            path.pop_back();\n        };all(all,0,0);check(row_quota_harvest(a,quota)==harvest);check(least_monotone_board_word(word)==least);\n\
    \        auto game=[&](auto&& self,int r,int c,int score,bool first)->int{\n \
    \           if(r==h-1&&c==w-1)return score;\n            int res=first?-1000:1000;\n\
    \            for(auto [u,v]:std::vector<Cell>{{r+1,c},{r,c+1}})if(u<h&&v<w){\n\
    \                int nx=self(self,u,v,score+(first?1:-1)*a[u][v],!first);\n  \
    \              res=first?std::max(res,nx):std::min(res,nx);\n            }\n \
    \           return res;\n        };\n        check(monotone_signed_board_game(a)==game(game,0,0,0,true));\n\
    \        std::vector<BoardMedicine> meds;\n        for(int j=0;j<4;++j){int x=ri(n);if(land[x/w][x%w]=='.')meds.push_back({{x/w,x%w},ri(7)});}\n\
    \        using St=std::array<int,3>;std::set<St> seen;std::vector<St> q;\n   \
    \     auto put=[&](int p,int e,int f){St z{p,e,f};if(seen.insert(z).second)q.push_back(z);};\n\
    \        put(s,0,0);bool possible=false;\n        for(std::size_t j=0;j<q.size();++j){\n\
    \            auto [p,e,f]=q[j];if(p==t){possible=true;break;}\n            for(std::size_t\
    \ i=0;i<meds.size();++i)if(!(f>>i&1)&&meds[i].cell==Cell{p/w,p%w})put(p,meds[i].energy,f|(1<<i));\n\
    \            if(e)for(int u=0;u<n;++u)if(land[u/w][u%w]=='.'&&std::abs(u/w-p/w)+std::abs(u%w-p%w)==1)put(u,e-1,f);\n\
    \        }\n        check(refill_medicine_route(land,start,goal,meds)==possible);\n\
    \        if(s!=t){\n            Bits z(h,std::string(w,'.'));for(auto& row:z)for(char&\
    \ ch:row)ch=\"....#<>^v\"[ri(9)];\n            z[s/w][s%w]='S';z[t/w][t%w]='G';\n\
    \            auto safe=[&](int x,int y){\n                if(std::string(\".SG\"\
    ).find(z[x][y])==std::string::npos)return false;\n                for(int i=0;i<h;++i)for(int\
    \ j=0;j<w;++j){\n                    char ch=z[i][j];int dr=(ch=='v')-(ch=='^'),dc=(ch=='>')-(ch=='<');\n\
    \                    if(!dr&&!dc)continue;\n                    for(int u=i+dr,v=j+dc;u>=0&&u<h&&v>=0&&v<w;u+=dr,v+=dc){\n\
    \                        if(std::string(\".SG\").find(z[u][v])==std::string::npos)break;\n\
    \                        if(x==u&&y==v)return false;\n                    }\n\
    \                }\n                return true;\n            };\n           \
    \ auto d=neighbors(n,h,w,[&](int x,int y,int u,int v,int,int){return std::abs(x-u)+std::abs(y-v)==1&&safe(u,v);},s);\n\
    \            check(watcher_shadow_route(z)==(safe(s/w,s%w)?d[t]:-1));\n      \
    \  }\n    }\n    check(cross_blast_walls(2147483647,2147483647,{{0,0},{0,0}}).back()==4611686014132420606LL);\n\
    \    check(monotone_signed_board_game({{0,INT32_MIN,INT32_MAX}})==std::int64_t(INT32_MIN)-INT32_MAX);\n\
    \    std::cout<<checks<<\" oracle/witness checks passed\\n\";\n}\n}\nint main(){run();}\n"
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
  - daily/algorithm/LeastMonotoneBoardWord.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_01.cpp
- /library/tests/sequence_grid2_01.cpp.html
title: tests/sequence_grid2_01.cpp
---
