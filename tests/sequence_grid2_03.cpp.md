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
    title: "\u8907\u6570\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u7403\u306B\
      \u3088\u308B\u30BB\u30EB\u306E\u4E00\u62EC\u524A\u9664"
  - icon: ':warning:'
    path: daily/algorithm/FerrersMarkedCanvas.hpp
    title: "\u6307\u5B9A 0/1 \u30BB\u30EB\u3092\u6E80\u305F\u3059\u5DE6\u4E0A\u9589\
      \u5305\u884C\u5217\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/OneDarkRectangleCompletion.hpp
    title: "\u672A\u78BA\u5B9A\u30BB\u30EB\u3092\u57CB\u3081\u3066\u9ED2\u9818\u57DF\
      \u3092\u4E00\u3064\u306E\u9577\u65B9\u5F62\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlimeFrontierGrowth.hpp
    title: "\u7DCF\u91CD\u307F\u306B\u5BFE\u3059\u308B\u6BD4\u7387\u5236\u7D04\u4ED8\
      \u304D\u96A3\u63A5\u30BB\u30EB\u8FFD\u52A0\u306E\u6700\u5927\u6210\u5206\u91CD\
      \u307F"
  - icon: ':warning:'
    path: daily/algorithm/SparseWallCommandWalk.hpp
    title: "\u758E\u306A\u969C\u5BB3\u7269\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\u306E\
      \u65B9\u5411\u6307\u5B9A\u79FB\u52D5\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/ToroidalTurningAnt.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u4E8C\u5024\u683C\u5B50\u306E\u53CD\u8EE2\u30FB\
      \u5024\u306B\u5FDC\u3058\u305F\u65CB\u56DE\u30FB\u79FB\u52D5\u306E\u53CD\u5FA9\
      \uFF08Langton \u306E\u30A2\u30EA\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/TorusRayMaximumWord.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u76E4\u3092\u516B\u65B9\u5411\u306B\u76F4\u9032\
      \u3057\u3066\u6700\u5927\u306E\u6570\u5217\u3092\u8AAD\u3080"
  - icon: ':warning:'
    path: daily/algorithm/TwoDiamondFacilities.hpp
    title: "\u4E8C\u3064\u306E\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u7403\
      \u306B\u3088\u308B\u6709\u52B9\u30BB\u30EB\u306E\u6700\u5927\u88AB\u8986\u6570"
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
    \n#include \"../daily/algorithm/TwoDiamondFacilities.hpp\"\n#include <cstdlib>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks=0;void ck(bool ok){++checks;if(!ok)std::abort();}\nvoid\
    \ test(){\n    std::mt19937 rng(386273);auto ri=[&](int n){return static_cast<int>(rng()%n);};\n\
    \    for(int rep=0;rep<1500;++rep){\n        int h=1+ri(3),w=1+ri(3),n=h*w;\n\
    \        Bits partial(h,std::string(w,'.')),land=partial,bt=partial;std::vector<Cell>\
    \ dark,white,blocks;\n        int first=ri(n),last=ri(n);Cell s{first/w,first%w},t{last/w,last%w};\n\
    \        for(int k=0;k<n;++k){\n            Cell p{k/w,k%w};char ch=\"?.#\"[ri(3)];partial[p.r][p.c]=ch;\n\
    \            if(ch=='#')dark.push_back(p);\n            if(ch=='.')white.push_back(p);\n\
    \            bt[p.r][p.c]=char('0'+ri(2));\n            if(k!=first&&k!=last&&!ri(3)){land[p.r][p.c]='#';blocks.push_back(p);}\n\
    \        }\n        int must=(1<<n)-1;bool can=false;\n        for(int mask=0;mask<(1<<n);++mask){\n\
    \            bool ok=true;for(int k=0;k<n;++k){\n                int r=k/w,c=k%w;bool\
    \ b=(mask>>k)&1;\n                if(b&&((r>0&&!((mask>>(k-w))&1))||(c>0&&!((mask>>(k-1))&1))))ok=false;\n\
    \                if((b&&partial[r][c]=='.')||(!b&&partial[r][c]=='#'))ok=false;\n\
    \            }if(ok){can=true;must&=mask;}\n        }\n        auto bands=ferrers_marked_canvas(h,w,dark,white);ck(bool(bands)==can);\n\
    \        if(bands){int mask=0,last_r=-1,prev=w+1;\n            for(auto [r,width]:*bands){ck(r>last_r&&r<h&&width>0&&width<=w&&width<prev);\n\
    \                for(int a=last_r+1;a<=r;++a)for(int b=0;b<width;++b)mask|=1<<(a*w+b);\n\
    \                last_r=r;prev=width;\n            }ck(mask==must);}\n       \
    \ int minarea=100;for(int r=0;r<h;++r)for(int c=0;c<w;++c)for(int a=r;a<h;++a)for(int\
    \ b=c;b<w;++b){\n            bool ok=true;for(int k=0;k<n;++k){int x=k/w,y=k%w;\n\
    \                bool inside=r<=x&&x<=a&&c<=y&&y<=b;\n                if((inside&&partial[x][y]=='.')||(!inside&&partial[x][y]=='#'))ok=false;}\n\
    \            if(ok)minarea=std::min(minarea,(a-r+1)*(b-c+1));\n        }\n   \
    \     auto rect=one_dark_rectangle_completion(partial);ck((rect?(rect->bottom-rect->top)*(rect->right-rect->left):100)==minarea);\n\
    \        if(rect)for(int k=0;k<n;++k){int x=k/w,y=k%w;bool inside=rect->top<=x&&x<rect->bottom&&rect->left<=y&&y<rect->right;\n\
    \            ck(inside?partial[x][y]!='.':partial[x][y]!='#');}\n        std::vector<WallWalkCommand>\
    \ cmds;std::vector<Cell> expected;Cell p=s;\n        for(int q=0;q<18;++q){char\
    \ d=\"DLRU\"[ri(4)];int len=ri(20);\n            for(int z=0;z<len;++z){int r=p.r+(d=='D')-(d=='U'),c=p.c+(d=='R')-(d=='L');\n\
    \                if(r<0||r>=h||c<0||c>=w||land[r][c]=='#')break;\n           \
    \     p={r,c};}\n            cmds.push_back({d,len});expected.push_back(p);}\n\
    \        ck(sparse_wall_command_walk(h,w,blocks,s,cmds)==expected);\n        int\
    \ dir=ri(4),moves=ri(45);auto ant=toroidal_turning_ant(bt,s,dir,moves);\n    \
    \    int dx=detail::dr[dir],dy=detail::dc[dir];p=s;\n        for(int i=0;i<moves;++i){auto&\
    \ ch=bt[p.r][p.c];int x=dx,y=dy;\n            if(ch=='0'){dx=y;dy=-x;ch='1';}else{dx=-y;dy=x;ch='0';}\n\
    \            p={(p.r+dx+h)%h,(p.c+dy+w)%w};}\n        ck(p==ant.position&&bt==ant.board&&detail::dr[ant.direction]==dx&&detail::dc[ant.direction]==dy);\n\
    \        std::vector<DiamondBrush> brush;for(int j=0;j<3;++j)brush.push_back({{ri(h),ri(w)},ri(3)});\n\
    \        auto cleared=land;for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(auto [q,d]:brush)if(std::abs(i-q.r)+std::abs(j-q.c)<=d)cleared[i][j]='.';\n\
    \        ck(diamond_wall_erasure(land,brush)==cleared);\n        std::vector<int>\
    \ rows,cols;for(int i=2;i<=h*2;i+=2)if(ri(2))rows.push_back(i);\n        for(int\
    \ i=2;i<=w*2;i+=2)if(ri(2))cols.push_back(i);\n        std::vector<Cell> points;for(int\
    \ j=0;j<8;++j)points.push_back({1+2*ri(h+1),1+2*ri(w+1)});\n        auto bounds=cut_point_portions(2*h+2,2*w+2,rows,cols,points);int\
    \ lo=8,hi=0;\n        rows.push_back(2*h+2);cols.push_back(2*w+2);int top=0;\n\
    \        for(int b:rows){int left=0;for(int right:cols){int cnt=0;for(auto pt:points)cnt+=top<pt.r&&pt.r<b&&left<pt.c&&pt.c<right;\n\
    \            lo=std::min(lo,cnt);hi=std::max(hi,cnt);left=right;}top=b;}\n   \
    \     ck(bounds.first==static_cast<std::size_t>(lo)&&bounds.second==static_cast<std::size_t>(hi));\n\
    \        std::vector<std::vector<std::uint64_t>> val(h,std::vector<std::uint64_t>(w));for(auto&\
    \ row:val)for(auto& z:row)z=1+ri(14);\n        int factor=1+ri(4),best=0;\n  \
    \      std::vector<char> reach(1<<n);reach[1<<first]=1;\n        for(int mask=0;mask<(1<<n);++mask)if(reach[mask]){int\
    \ sum=0;for(int j=0;j<n;++j)if((mask>>j)&1)sum+=static_cast<int>(val[j/w][j%w]);\n\
    \            best=std::max(best,sum);for(int k=0;k<n;++k)if(!((mask>>k)&1)&&val[k/w][k%w]*factor<static_cast<std::uint64_t>(sum))\n\
    \                for(int j=0;j<n;++j)if(((mask>>j)&1)&&std::abs(j/w-k/w)+std::abs(j%w-k%w)==1)reach[mask|(1<<k)]=1;}\n\
    \        auto growth=slime_frontier_growth(val,s,factor);ck(growth.volume==static_cast<std::uint64_t>(best));\n\
    \        std::uint64_t volume=val[s.r][s.c];std::set<int> acquired{first};\n \
    \       for(auto q:growth.order){bool adj=false;for(int u:acquired)adj|=std::abs(u/w-q.r)+std::abs(u%w-q.c)==1;\n\
    \            ck(adj&&!acquired.count(q.r*w+q.c)&&val[q.r][q.c]*factor<volume);volume+=val[q.r][q.c];acquired.insert(q.r*w+q.c);}\n\
    \        ck(volume==growth.volume);\n        auto alt=alternating_axis_maze(land,s,t);int\
    \ shortest=100;\n        for(int axis=0;axis<2;++axis){\n            std::vector<int>\
    \ positions{first};\n            for(int step=0;step<=2*n;++step){\n         \
    \       if(std::find(positions.begin(),positions.end(),last)!=positions.end())shortest=std::min(shortest,step);\n\
    \                std::set<int> next;for(int u:positions)for(int v=0;v<n;++v){int\
    \ x=std::abs(u/w-v/w),y=std::abs(u%w-v%w);\n                    if(land[v/w][v%w]=='.'&&x+y==1&&x==((step+axis)&1))next.insert(v);}\n\
    \                positions.assign(next.begin(),next.end());}}\n        ck((alt?static_cast<int>(alt->size())-1:100)==shortest);\n\
    \        if(alt){ck(alt->front()==s&&alt->back()==t);int previous=-1;\n      \
    \      for(std::size_t j=1;j<alt->size();++j){auto u=(*alt)[j-1],v=(*alt)[j];int\
    \ dr=std::abs(u.r-v.r);\n                ck(dr+std::abs(u.c-v.c)==1&&land[v.r][v.c]=='.'&&dr!=previous);previous=dr;}}\n\
    \        int radius=ri(4),humid=-1;auto covered=[&](Cell p1,Cell p2){int acc=0;for(int\
    \ k=0;k<n;++k){int i=k/w,j=k%w;\n            if(land[i][j]=='.'&&std::min(std::abs(i-p1.r)+std::abs(j-p1.c),std::abs(i-p2.r)+std::abs(j-p2.c))<=radius)++acc;}return\
    \ acc;};\n        for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(land[i/w][i%w]=='.'&&land[j/w][j%w]=='.')humid=std::max(humid,covered({i/w,i%w},{j/w,j%w}));\n\
    \        auto fac=two_diamond_facilities(land,radius);ck((fac?fac->covered:-1)==humid);\n\
    \        if(fac)ck(fac->first!=fac->second&&land[fac->first.r][fac->first.c]=='.'&&land[fac->second.r][fac->second.c]=='.'&&covered(fac->first,fac->second)==humid);\n\
    \        int len=1+ri(5);Bits digits(len,std::string(len,'0'));for(auto& row:digits)for(auto&\
    \ x:row)x=char('0'+ri(10));int top_num=-1;\n        auto eval=[&](int r,int c,int\
    \ a,int b){int number=0;for(int i=0;i<len;++i)number=number*10+digits[(r+a*i+len*len)%len][(c+b*i+len*len)%len]-'0';return\
    \ number;};\n        for(int i=0;i<len;++i)for(int j=0;j<len;++j)for(int v=-1;v<=1;++v)for(int\
    \ z=-1;z<=1;++z)if(v||z)top_num=std::max(top_num,eval(i,j,v,z));\n        auto\
    \ ray=torus_ray_maximum_word(digits);ck(std::stoi(ray.digits)==top_num&&eval(ray.start.r,ray.start.c,ray.step.r,ray.step.c)==top_num);\n\
    \    }\n    std::cout<<checks<<\" oracle/witness checks passed\\n\";\n}\n}\nint\
    \ main(){test();}\n"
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
  path: tests/sequence_grid2_03.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_03.cpp
- /library/tests/sequence_grid2_03.cpp.html
title: tests/sequence_grid2_03.cpp
---
