---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CrossLightsOutPlan.hpp
    title: "\u5341\u5B57\u8FD1\u508D\u306E\u540C\u6642 XOR \u306B\u3088\u308B\u4E8C\
      \u5024\u884C\u5217\u5909\u63DB\u306E\u6700\u5C11\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FixedRectangleBitBrush.hpp
    title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u306E\u9577\u65B9\u5F62\u3092\u53CD\u8EE2\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LineOverwriteRecovery.hpp
    title: "\u884C\u30FB\u5217\u3092\u5358\u8272\u3067\u4E0A\u66F8\u304D\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeLayerPrinter.hpp
    title: "\u8272\u5225\u4E00\u5EA6\u306E\u9577\u65B9\u5F62\u4E0A\u66F8\u304D\u306B\
      \u3088\u308B\u76EE\u6A19\u884C\u5217\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/OrderedSubmatrixDeletion.hpp
    title: "\u884C\u5217\u304B\u3089\u884C\u30FB\u5217\u3092\u6D88\u3057\u3066\u4E00\
      \u81F4\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PrefixRectangleUnitPlan.hpp
    title: "\u5DE6\u4E0A\u306B\u56FA\u5B9A\u3057\u305F\u9577\u65B9\u5F62\u3078\u306E\
      \u5358\u4F4D\u52A0\u6E1B\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/RectangleStampCoverage.hpp
    title: "\u540C\u3058\u9577\u65B9\u5F62\u30B9\u30BF\u30F3\u30D7\u3067\u4E8C\u5024\
      \u76E4\u9762\u3092\u57CB\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleFloodRecolor.hpp
    title: "\u540C\u8272\u9023\u7D50\u6210\u5206\u3092\u4E00\u5EA6\u3060\u3051\u5857\
      \u308A\u66FF\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlidingTileReachability.hpp
    title: "\u7A7A\u767D\u4E00\u500B\u306E\u30B9\u30E9\u30A4\u30C9\u30D1\u30BA\u30EB\
      \u306E\u5230\u9054\u6027"
  - icon: ':warning:'
    path: daily/algorithm/SquareOverwriteRecovery.hpp
    title: "2\xD72 \u306E\u91CD\u306D\u5857\u308A\u3092\u9006\u9806\u306B\u5FA9\u5143\
      \u3059\u308B"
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
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "// Independent finite board oracles and witness replay.\n#include \"../daily/algorithm/CrossLightsOutPlan.hpp\"\
    \n#include \"../daily/algorithm/FixedRectangleBitBrush.hpp\"\n#include \"../daily/algorithm/LineOverwriteRecovery.hpp\"\
    \n#include \"../daily/algorithm/MonochromeLayerPrinter.hpp\"\n#include \"../daily/algorithm/OrderedSubmatrixDeletion.hpp\"\
    \n#include \"../daily/algorithm/PrefixRectangleUnitPlan.hpp\"\n#include \"../daily/algorithm/RectangleStampCoverage.hpp\"\
    \n#include \"../daily/algorithm/SingleFloodRecolor.hpp\"\n#include \"../daily/algorithm/SlidingTileReachability.hpp\"\
    \n#include \"../daily/algorithm/SquareOverwriteRecovery.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <iostream>\n#include <numeric>\n#include <set>\n\
    using namespace eez::daily::board;\nstatic int checks;\nstatic void check(bool\
    \ v){++checks;assert(v);}\nBits bits(int h,int w,int s){Bits v(h,std::string(w,'0'));for(int\
    \ i=0;i<h;++i)for(int j=0;j<w;++j)v[i][j]+=int((s>>(i*w+j))&1);return v;}\nMatrix\
    \ mat(int h,int w,int s,int base=3){Matrix m(h,std::vector<std::int32_t>(w));for(auto&\
    \ r:m)for(auto& x:r){x=s%base;s/=base;}return m;}\nstd::vector<int> distance(int\
    \ count,const std::vector<int>& gen,int start,bool paint){\n    std::vector<int>d(count,-1),q{start};d[start]=0;\n\
    \    for(size_t i=0;i<q.size();++i)for(int m:gen){int nxt=paint?(q[i]|m):(q[i]^m);if(d[nxt]<0){d[nxt]=d[q[i]]+1;q.push_back(nxt);}}\n\
    \    return d;\n}\nint rectmask(int w,int i,int j,int a,int b){int m=0;for(int\
    \ y=i;y<i+a;++y)for(int x=j;x<j+b;++x)m|=1<<(y*w+x);return m;}\nvoid brushes(){\n\
    \ for(int h=1;h<=3;++h)for(int w=1;w<=3;++w){int size=1<<(h*w);const auto z=bits(h,w,0);\n\
    \  std::vector<int> crosses;\n  for(int i=0;i<h;++i)for(int j=0;j<w;++j){int m=0;for(int\
    \ r=0;r<h;++r)for(int c=0;c<w;++c)if(std::abs(r-i)+std::abs(c-j)<=1)m|=1<<(r*w+c);crosses.push_back(m);}\n\
    \  auto dd=distance(size,crosses,0,false);\n  for(int k=0;k<size;++k){auto res=cross_lights_out(z,bits(h,w,k));check((res.verdict==LightsVerdict::solved)==(dd[k]>=0));if(dd[k]>=0){int\
    \ y=0;for(auto [i,j]:res.presses)y^=crosses.at(i*w+j);check(y==k&&int(res.presses.size())==dd[k]);}}\n\
    \  for(int a=1;a<=h+1;++a)for(int b=1;b<=w+1;++b){std::vector<int> gen;\n   for(int\
    \ i=0;i<=h-a;++i)for(int j=0;j<=w-b;++j)gen.push_back(rectmask(w,i,j,a,b));\n\
    \   auto d=distance(size,gen,0,false);\n   for(int k=0;k<size;++k){auto t=bits(h,w,k);auto\
    \ v=fixed_rectangle_bit_brush(z,t,a,b);check(bool(v)==(d[k]>=0));if(v){int x=0;for(auto\
    \ [i,j]:*v){check(i>=0&&j>=0&&i<=h-a&&j<=w-b);x^=rectmask(w,i,j,a,b);}check(x==k&&int(v->size())==d[k]);}}\n\
    \   const int step=h*w<=6?1:101;\n   for(int s=0;s<size;s+=step){auto ds=distance(size,gen,s,true);for(int\
    \ k=0;k<size;++k){auto v=rectangle_stamp_coverage(bits(h,w,s),bits(h,w,k),a,b);\n\
    \    check(bool(v)==(ds[k]>=0));if(v){int x=s;for(auto [i,j]:*v){check(i>=0&&j>=0&&i<=h-a&&j<=w-b);x|=rectmask(w,i,j,a,b);}check(x==k);}}}\n\
    \  }\n }\n check(cross_lights_out({\"00\",\"00\"},{\"10\",\"00\"},1).verdict==LightsVerdict::width_limit);\n\
    \ check(cross_lights_out({\"0\"},{\"1\"},1).presses.size()==1);\n}\nstruct Paint{int\
    \ i,j,a,b,col;};\nMatrix painted(Matrix x,Paint m){for(int i=m.i;i<m.i+m.a;++i)for(int\
    \ j=m.j;j<m.j+m.b;++j)x[i][j]=m.col;return x;}\nvoid printers(){\n const int h=2,w=3,colors=3;Matrix\
    \ zero=mat(h,w,0);\n for(int mode=0;mode<3;++mode){std::vector<Paint> moves;\n\
    \    for(int c=1;c<=colors;++c)for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(int\
    \ a=1;a<=h-i;++a)for(int b=1;b<=w-j;++b){\n      if(mode==1&&!(a==2&&b==2))continue;\n\
    \      if(mode==2&&!(a==1&&b==w)&&!(b==1&&a==h))continue;\n      moves.push_back({i,j,a,b,c});}\n\
    \    using State=std::pair<Matrix,int>;std::set<State> seen{{zero,0}};std::set<Matrix>\
    \ good{zero};std::queue<State> q;q.emplace(zero,0);\n    while(!q.empty()){auto\
    \ [v,used]=q.front();q.pop();for(auto m:moves){if(mode==0&&(used>>(m.col-1)&1))continue;State\
    \ n={painted(v,m),mode==0?(used|(1<<(m.col-1))):0};\n        if(seen.insert(n).second){good.insert(n.first);q.push(n);}}}\n\
    \    for(int s=0;s<4096;++s){Matrix t=mat(h,w,s,4),v=zero;bool ok=good.count(t);\n\
    \      if(mode==0){auto p=monochrome_layer_printer(t);check(bool(p)==ok);if(!p)continue;std::set<int>\
    \ used;for(auto m:*p){check(used.insert(m.color).second);v=painted(v,{m.top,m.left,m.bottom-m.top,m.right-m.left,m.color});}}\n\
    \      if(mode==1){auto p=square_overwrite_recovery(t);check(bool(p)==ok);if(!p)continue;for(auto\
    \ m:*p)v=painted(v,{m.r,m.c,2,2,m.color});}\n      if(mode==2){auto p=line_overwrite_recovery(t);check(bool(p)==ok);if(!p)continue;for(auto\
    \ m:*p)v=painted(v,m.row?Paint{m.index,0,1,w,m.color}:Paint{0,m.index,h,1,m.color});}\n\
    \      check(v==t);\n    }\n }\n}\nMatrix flood(Matrix a,int r,int c,int v){\n\
    \  Matrix sel=a;for(auto& row:sel)for(auto& x:row)x=0;sel[r][c]=1;int col=a[r][c];bool\
    \ again=true;\n  while(again){again=false;for(int i=0;i<2;++i)for(int j=0;j<3;++j)if(a[i][j]==col&&!sel[i][j]&&\n\
    \  ((i&&sel[i-1][j])||(i<1&&sel[i+1][j])||(j&&sel[i][j-1])||(j<2&&sel[i][j+1]))){sel[i][j]=1;again=true;}}\n\
    \  for(int i=0;i<2;++i)for(int j=0;j<3;++j)if(sel[i][j])a[i][j]=v;\n  return a;\n\
    }\nvoid others(){\n for(int s=0;s<64;++s){auto p=mat(2,3,s,2);std::set<Matrix>\
    \ good{p};\n  for(int r=0;r<2;++r)for(int c=0;c<3;++c)for(int x:{0,1,2})good.insert(flood(p,r,c,x));\n\
    \  for(int k=0;k<729;++k){auto t=mat(2,3,k);auto f=single_flood_recolor(p,t);check(bool(f)==bool(good.count(t)));if(f){Matrix\
    \ v=p;for(auto m:*f)v=flood(v,m.seed.r,m.seed.c,m.color);check(v==t&&f->size()<=1);}}\n\
    \  std::set<Matrix> sub;for(int mr=0;mr<4;++mr)for(int mc=0;mc<8;++mc){Matrix\
    \ a;for(int i=0;i<2;++i)if((mr>>i)&1){a.push_back({});for(int j=0;j<3;++j)if((mc>>j)&1)a.back().push_back(p[i][j]);}sub.insert(a);}\n\
    \  for(int r=0;r<=2;++r)for(int c=0;c<=3;++c)for(int m=0;m<(1<<(r*c));++m){auto\
    \ t=mat(r,c,m,2);auto res=ordered_submatrix_deletion(p,t);check(bool(res)==bool(sub.count(t)));if(res){Matrix\
    \ v;for(int i:res->rows){v.push_back({});for(int j:res->columns)v.back().push_back(p[i][j]);}check(v==t);}}\n\
    \ }\n for(auto [h,w]:{Cell{1,4},Cell{4,1},Cell{2,2},Cell{2,3},Cell{3,2}}){int\
    \ n=h*w;auto p=mat(h,w,0);for(int i=0;i<n;++i)p[i/w][i%w]=i;\n  std::set<Matrix>\
    \ reached{p};std::queue<Matrix> q;q.push(p);\n  while(!q.empty()){auto x=q.front();q.pop();int\
    \ k=0;while(x[k/w][k%w])++k;for(int j=0;j<n;++j)if(std::abs(k/w-j/w)+std::abs(k%w-j%w)==1){auto\
    \ y=x;std::swap(y[k/w][k%w],y[j/w][j%w]);if(reached.insert(y).second)q.push(y);}}\n\
    \  std::vector<int> a(n);std::iota(a.begin(),a.end(),0);do{auto t=p;for(int i=0;i<n;++i)t[i/w][i%w]=a[i];check(sliding_tile_reachable(t,p)==bool(reached.count(t)));}while(std::next_permutation(a.begin(),a.end()));\n\
    \ }\n Matrix z=mat(2,2,0);std::map<Matrix,int>dist{{z,0}};std::queue<Matrix> q;q.push(z);\n\
    \ while(!q.empty()){auto s=q.front();q.pop();int d=dist[s];auto res=prefix_rectangle_unit_plan(z,s);check(res&&res->moves==std::uint64_t(d));auto\
    \ y=z;\n  for(auto m:res->runs)for(int i=0;i<m.bottom;++i)for(int j=0;j<m.right;++j)y[i][j]+=static_cast<std::int32_t>(m.signed_count);\n\
    \  check(y==s);if(d>=5)continue;\n  for(int h=1;h<=2;++h)for(int w=1;w<=2;++w)for(int\
    \ x:{-1,1}){auto t=s;for(int i=0;i<h;++i)for(int j=0;j<w;++j)t[i][j]+=x;if(dist.emplace(t,d+1).second)q.push(t);}\n\
    \ }\n auto full=prefix_rectangle_unit_plan({{INT32_MIN}},{{INT32_MAX}});check(full&&full->moves==UINT32_MAX);\n\
    }\nint main(){brushes();printers();others();bool bad=false;try{(void)sliding_tile_reachable({{0,0}},{{0,1}});}catch(const\
    \ std::invalid_argument&){bad=true;}check(bad);\n check(single_flood_recolor({},{})->empty());check(ordered_submatrix_deletion({{1}},{}).has_value());check(!prefix_rectangle_unit_plan({{}},{}));\n\
    \ check(monochrome_layer_printer({{1,1,1,1},{1,2,2,1},{1,2,2,1},{1,1,1,1}}).has_value());\n\
    \ check(monochrome_layer_printer({{1,1,1,1},{1,1,3,3},{1,1,3,4},{5,5,1,4}}).has_value());\n\
    \ check(!monochrome_layer_printer({{1,2,1},{2,1,2},{1,2,1}}));\n check(ordered_submatrix_deletion({{1,2,3,4,5},{6,7,8,9,10},{11,12,13,14,15},{16,17,18,19,20}},{{6,8,9},{16,18,19}}).has_value());\n\
    \ std::cout<<\"grid batch 01: \"<<checks<<\" assertions passed\\n\";}\n"
  dependsOn:
  - daily/algorithm/CrossLightsOutPlan.hpp
  - daily/algorithm/FixedRectangleBitBrush.hpp
  - daily/algorithm/LineOverwriteRecovery.hpp
  - daily/algorithm/MonochromeLayerPrinter.hpp
  - daily/algorithm/OrderedSubmatrixDeletion.hpp
  - daily/algorithm/PrefixRectangleUnitPlan.hpp
  - daily/algorithm/RectangleStampCoverage.hpp
  - daily/algorithm/SingleFloodRecolor.hpp
  - daily/algorithm/SlidingTileReachability.hpp
  - daily/algorithm/SquareOverwriteRecovery.hpp
  isVerificationFile: false
  path: tests/sequence_grid_01.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid_01.cpp
- /library/tests/sequence_grid_01.cpp.html
title: tests/sequence_grid_01.cpp
---
