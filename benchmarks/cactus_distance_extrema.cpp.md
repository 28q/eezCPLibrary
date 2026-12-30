---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  - icon: ':warning:'
    path: fast/graph/CactusDistanceExtrema.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u68EE\u306E\u5168\u9802\u70B9\u304B\u3089\u306E\
      \u8DDD\u96E2\uFF0B\u9802\u70B9\u91CD\u307F\u306E\u6700\u5C0F\u5024\u30FB\u6700\
      \u5927\u5024"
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
    \ fast/graph/CactusDistanceExtrema.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../fast/graph/CactusDistanceExtrema.hpp\"\n#include \"../daily/graph/BlockCutForest.hpp\"\
    \n#include \"../daily/tree/TreeDiameter.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstdlib>\n#include <chrono>\n#include\
    \ <cstdint>\n#include <deque>\n#include <iostream>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\nusing namespace std;\nusing W=__int128_t;\nusing\
    \ U=uint64_t;\nstruct Arc{int a,b;U len;};\nstruct Score{W d=0;int who=-1;bool\
    \ operator==(const Score&)const=default;};\nstruct Inc{int i,v,block;};\nusing\
    \ Target=optional<int64_t>;\nbool better(Score a,Score b,bool maximum){\n  if(a.who<0)return\
    \ false;\n  if(b.who<0)return true;\n  if(a.d!=b.d)return maximum ? a.d>b.d :\
    \ a.d<b.d;\n  return a.who<b.who;\n}\nScore take(Score a,Score b,bool maximum){return\
    \ better(b,a,maximum)?b:a;}\nScore offset(Score a,W delta){if(a.who>=0)a.d+=delta;return\
    \ a;}\nstruct Block{vector<int>v;vector<W>x;vector<int>edges;};\nstruct Index\
    \ {\n int n;\n vector<Block> blocks;\n vector<vector<int>> incident;\n vector<Inc>\
    \ id;\n vector<int> parents,order;\n explicit Index(int v,const vector<Arc>& es):n(v),incident(n){\n\
    \   vector<pair<int,int>>ends;for(auto a:es)ends.emplace_back(a.a,a.b);\n   eez::daily::BlockCutForest\
    \ cut(n,ends);\n   const auto& bs=cut.blocks(); const auto& bs_for_edge=cut.edge_blocks();\n\
    \   vector<vector<int>> byblock(bs.size());for(int i=0;i<int(es.size());i++)byblock[bs_for_edge[i]].push_back(i);\n\
    \   vector<pair<int,int>>degrees(n);\n   for(int b=0;b<int(bs.size());b++){\n\
    \     const auto& bag=byblock[b];if(bag.empty())continue;\n     Block z;\n   \
    \  if(bag.size()==1){auto e=es[bag[0]];z.v={e.a,e.b};z.x={0,W(e.len)};}\n    \
    \ else{\n       if(bag.size()!=bs[b].size())throw invalid_argument(\"non-cactus\"\
    );\n       for(int x:bs[b])degrees[x]={-1,-1};\n       auto place=[&](int x,int\
    \ e){auto&[p,q]=degrees[x];if(p<0)p=e;else if(q<0)q=e;else throw invalid_argument(\"\
    non-cactus degree\");};\n       for(auto i:bag){place(es[i].a,i);place(es[i].b,i);}\n\
    \       int s=bs[b][0],j=s,prev=-1;\n       W p=0;do{\n         auto[a,c]=degrees[j];if(a<0||c<0||z.v.size()>=bag.size())throw\
    \ invalid_argument(\"non-cactus cycle\");\n         int e=a!=prev?a:c;auto k=es[e];z.v.push_back(j);z.x.push_back(p);\n\
    \         p+=k.len;prev=e;j=k.a==j?k.b:k.a;\n       }while(j!=s);\n       if(z.v.size()!=bag.size())throw\
    \ invalid_argument(\"non-cactus block\");\n       z.x.push_back(p);\n     }\n\
    \     int block=blocks.size();\n     for(int i=0;i<int(z.v.size());i++){int k=int(id.size());id.push_back({i,z.v[i],block});incident[z.v[i]].push_back(k);z.edges.push_back(k);}\n\
    \     blocks.push_back(move(z));\n   }\n   parents.assign(n+blocks.size(),-2);\n\
    \   for(int s=0;s<n;s++)if(parents[s]==-2){\n     size_t start=order.size();order.push_back(s);parents[s]=-1;\n\
    \     for(size_t k=start;k<order.size();k++){\n       int u=order[k];const auto&es=u<n?incident[u]:blocks[u-n].edges;\n\
    \       for(auto i:es)if(i!=parents[u]){\n         auto e=id[i];int z=u<n?n+e.block:e.v;\n\
    \         assert(parents[z]==-2);parents[z]=i;order.push_back(z);\n       }\n\
    \     }\n   }\n }\n Score seed(const vector<Target>&wt,int v)const {return wt[v]?Score{*wt[v],v}:Score{};}\n\
    \ // Flag \"rmq\" selects independent block kernel: upper_bound + static max tree,\n\
    \ // keeping graph setup, traversal and return contract identical.\n vector<Score>\
    \ solve(const vector<Target>&wt,bool maximum,bool exclude_self,int method=0)const{\n\
    \   vector<array<Score,2>>value(id.size());\n   vector<Score>ans(n);\n   for(auto\
    \ it=order.rbegin();it!=order.rend();it++){\n     int v=*it,e=parents[v];if(e<0)continue;\n\
    \     auto k=id[e];\n     if(v<n){\n       auto b=seed(wt,v);\n       for(auto\
    \ a:incident[v])if(a!=e)b=take(b,value[a][1],maximum);\n       value[e][0]=b;\n\
    \     }else{\n       const auto&q=blocks[v-n];\n       Score out;\n       for(int\
    \ i=0;i<int(q.v.size());i++)if(i!=k.i){\n         W d=q.x[i]-q.x[k.i];if(d<0)d=-d;\n\
    \         if(q.x.size()!=2)d=min(d,q.x.back()-d);\n         out=take(out,offset(value[q.edges[i]][0],d),maximum);\n\
    \       }\n       value[e][1]=out;\n     }\n   }\n   vector<W>x;\n   vector<Score>tag;\n\
    \   vector<int>dq;\n   vector<Score>seg;\n   for(int v:order){\n     if(v<n){\n\
    \       Score before;int owner=-2;\n       Score best=seed(wt,v),runner;\n   \
    \    for(auto a:incident[v]){\n         const auto val=value[a][1];before=take(before,val,maximum);\n\
    \         if(better(val,best,maximum)){runner=best;best=val;owner=a;}\n      \
    \   else runner=take(runner,val,maximum);\n       }\n       ans[v]=exclude_self?before:best;\n\
    \       for(auto a:incident[v])value[a][0]=owner==a?runner:best;\n       continue;\n\
    \     }\n     const auto&b=blocks[v-n];const int s=b.v.size();\n     if(b.x.size()==2){\n\
    \       value[b.edges[0]][1]=offset(value[b.edges[1]][0],b.x[1]);value[b.edges[1]][1]=offset(value[b.edges[0]][0],b.x[1]);continue;\n\
    \     }\n     for(auto e:b.edges)value[e][1]={};\n     const W per=b.x.back();\n\
    \     if(method==2){\n       for(int i=0;i<s;i++)for(int j=0;j<s;j++)if(i!=j){\n\
    \         W d=b.x[j]-b.x[i];if(d<0)d=-d;auto&out=value[b.edges[i]][1];\n     \
    \    out=take(out,offset(value[b.edges[j]][0],min(d,per-d)),maximum);\n      \
    \ }\n       continue;\n     }\n     x.resize(2*s);tag.resize(2*s);\n     for(int\
    \ rev:{0,1}){\n       for(int a=0;a<s;a++){\n          int i=rev?(a==0?0:s-a):a;\n\
    \          x[a]=rev&&a>0?per-b.x[i]:b.x[i];x[s+a]=x[a]+per;\n          const auto\
    \ in=value[b.edges[i]][0];\n          tag[a]=offset(in,x[a]);tag[s+a]=offset(in,x[s+a]);\n\
    \       }\n       if(method==0){\n         int j=1;dq.clear();size_t h=0;\n  \
    \       for(int a=0;a<s;a++){\n           while(h<dq.size()&&dq[h]<=a)h++;\n \
    \          j=max(j,a+1);\n           while(j<a+s&&2*(x[j]-x[a])<=per){\n     \
    \        if(tag[j].who>=0){\n               while(h<dq.size()&&better(tag[j],tag[dq.back()],maximum))dq.pop_back();\n\
    \               dq.push_back(j);\n             }\n             j++;\n        \
    \   }\n           if(h<dq.size()){\n             int i=rev?(a==0?0:s-a):a;auto&out=value[b.edges[i]][1];\n\
    \             out=take(out,offset(tag[dq[h]],-x[a]),maximum);\n           }\n\
    \         }\n       }else{\n         const int base=2*s;seg.resize(2*base);\n\
    \         copy(tag.begin(),tag.end(),seg.begin()+base);\n         for(int j=base-1;j>0;j--)seg[j]=take(seg[2*j],seg[2*j+1],maximum);\n\
    \         for(int a=0;a<s;a++){\n           int l=a+1+base,r=int(upper_bound(x.begin()+a+1,x.begin()+a+s,x[a]+per/2)-x.begin())+base;\n\
    \           Score best;for(;l<r;l/=2,r/=2){if(l%2)best=take(best,seg[l++],maximum);if(r%2)best=take(best,seg[--r],maximum);}\n\
    \           int i=rev?(a==0?0:s-a):a;auto&out=value[b.edges[i]][1];out=take(out,offset(best,-x[a]),maximum);\n\
    \         }\n       }\n     }\n   }\n   return ans;\n }\n};\nint main(){\n  using\
    \ S=eez::fast::CactusDistanceExtrema;\n  mt19937_64 rng(512170);\n  const int\
    \ n=70000;\n  for(auto [name,group]:vector<pair<const char*,int>>{\n      {\"\
    one-long-cycle\",n},{\"triangles\",2},{\"nineteen-cycles\",18},{\"mixed-width-500\"\
    ,500}\n  }){\n    vector<Arc> old;vector<S::Edge> es;vector<Target> prize(n);\n\
    \    vector<int> p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);\n\
    \    for(int i=1;i<n;){\n      const int k=min(n-i,group);int last=i-1;\n    \
    \  for(int j=0;j<k;++j){es.push_back({p[last],p[i+j],rng()%10000});last=i+j;}\n\
    \      es.push_back({p[i-1],p[last],rng()%10000});i+=k;\n    }\n    shuffle(es.begin(),es.end(),rng);\n\
    \    for(auto e:es)old.push_back({e.u,e.v,e.length});\n    for(auto& v:prize)v=int64_t(rng()%39226)-17000;\n\
    \    vector<Score> expected=Index(n,old).solve(prize,true,true,1);\n    vector<double>\
    \ full[3],kernel[3];\n    int routes=group<20?3:2;\n    for(int r=0;r<5;++r)for(int\
    \ j=0;j<routes;++j){\n      int mode=(r+j)%routes;\n      auto a=chrono::steady_clock::now(),b=a,c=a;\n\
    \      if(mode==0){\n        S g(n,es);b=chrono::steady_clock::now();\n      \
    \  auto z=g.solve(prize,S::Objective::maximum,true);c=chrono::steady_clock::now();\n\
    \        for(int i=0;i<n;++i)if(z[i].score!=expected[i].d || z[i].vertex!=expected[i].who)abort();\n\
    \      }else{\n        Index g(n,old);b=chrono::steady_clock::now();\n       \
    \ auto z=g.solve(prize,true,true,mode);c=chrono::steady_clock::now();\n      \
    \  if(z!=expected)abort();\n      }\n      full[mode].push_back(chrono::duration<double,milli>(c-a).count());\n\
    \      kernel[mode].push_back(chrono::duration<double,milli>(c-b).count());\n\
    \    }\n    cout<<name;\n    for(int i=0;i<routes;++i){\n      sort(full[i].begin(),full[i].end());sort(kernel[i].begin(),kernel[i].end());\n\
    \      cout<<\" \"<<full[i][2]<<\"/\"<<kernel[i][2]<<\" ms\";\n    }\n    cout<<\"\
    \ (total/profile, production / RMQ / small direct if present)\\n\"<<flush;\n \
    \ }\n  using namespace eez::daily;\n  vector<S::Edge> seg;vector<TreeLengthEdge>\
    \ ordinary;\n  for(int i=1;i<n;++i){\n    const int v=rng()%i;const U len=rng()%400;\n\
    \    seg.push_back({i,v,len});ordinary.push_back({i,v,static_cast<int64_t>(len)});\n\
    \  }\n  const auto ref=tree_diameter(n,ordinary).eccentricity;vector<double> time[2];\n\
    \  for(int i=0;i<5;++i)for(int j=0;j<2;++j){\n    int path=(i+j)%2;auto a=chrono::steady_clock::now(),b=a;\n\
    \    if(path){\n      auto z=S(n,seg).solve(S::Objective::maximum);b=chrono::steady_clock::now();\n\
    \      for(int v=0;v<n;++v)if(z[v].score!=ref[v])abort();\n    }else{\n      auto\
    \ z=tree_diameter(n,ordinary);b=chrono::steady_clock::now();\n      if(z.eccentricity!=ref)abort();\n\
    \    }\n    time[path].push_back(chrono::duration<double,milli>(b-a).count());\n\
    \  }\n  for(auto& x:time)sort(x.begin(),x.end());\n  cout<<\"tree-only eccentricity\
    \ \"<<time[0][2]<<\" / \"<<time[1][2]<<\" ms\\n\";\n}\n"
  dependsOn:
  - fast/graph/CactusDistanceExtrema.hpp
  - daily/graph/BlockCutForest.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: benchmarks/cactus_distance_extrema.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/cactus_distance_extrema.cpp
layout: document
redirect_from:
- /library/benchmarks/cactus_distance_extrema.cpp
- /library/benchmarks/cactus_distance_extrema.cpp.html
title: benchmarks/cactus_distance_extrema.cpp
---
