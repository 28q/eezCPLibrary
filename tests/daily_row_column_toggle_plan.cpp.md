---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/RowColumnTogglePlan.hpp
    title: "\u884C\u5168\u4F53\u30FB\u5217\u5168\u4F53\u306E\u53CD\u8EE2\u3067\u4E8C\
      \u5024\u76E4\u9762\u3092\u5408\u308F\u305B\u308B\u6700\u5C0F\u6599\u91D1"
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
    \ daily/algorithm/RowColumnTogglePlan.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/RowColumnTogglePlan.hpp\"\n#include <cassert>\n\
    #include <functional>\n#include <iostream>\n#include <queue>\n#include <utility>\n\
    \nusing RC = eez::daily::RowColumnTogglePlan;\nusing I = std::size_t;\nusing U\
    \ = std::uint64_t;\nusing Key = std::pair<U,I>;\n\nstatic int mask_at(int p, int\
    \ i) { return (p >> i) & 1; }\nstatic RC::Board board(int h, int w, int bits)\
    \ {\n    RC::Board b(h, std::string(w,'0'));\n    for (int i=0; i<h; ++i) for\
    \ (int j=0; j<w; ++j)\n        b[i][j] += static_cast<char>(mask_at(bits,i*w+j));\n\
    \    return b;\n}\nstatic std::vector<Key> shortest(int h,int w,const std::vector<U>&\
    \ price) {\n    // Independent Dijkstra on entire boards, not row/column assignments.\n\
    \    std::vector<int> move(h+w);\n    for(int y=0;y<h;++y)for(int x=0;x<w;++x){\n\
    \        move[y] |= 1<<(y*w+x); move[h+x] |= 1<<(y*w+x);\n    }\n    const int\
    \ n=1<<(h*w);\n    const Key inf={~U{},0};\n    std::vector<Key> d(n,inf); d[0]={0,0};\n\
    \    using Item=std::pair<Key,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    q.push({d[0],0});\n    while(!q.empty()){\n        auto [a,v]=q.top();q.pop();\
    \ if(a!=d[v])continue;\n        for(int t=0;t<h+w;++t){\n            int u=v^move[t];\n\
    \            Key b{a.first+price[t],a.second+1};\n            if(b<d[u]){d[u]=b;q.push({b,u});}\n\
    \        }\n    }\n    return d;\n}\nstatic void actual(const RC::Plan& plan,const\
    \ std::vector<U>& rc,const std::vector<U>& cc){\n    U cost=0; I count=0;\n  \
    \  for(I i=0;i<rc.size();++i) if(plan.rows[i]) {cost+=rc[i];++count;}\n    for(I\
    \ j=0;j<cc.size();++j) if(plan.cols[j]) {cost+=cc[j];++count;}\n    assert(cost==plan.cost&&count==plan.moves);\n\
    }\nstatic void exhaustive_dense(std::uint64_t& pairs){\n    for(auto [h,w]: std::vector<std::pair<int,int>>{{1,1},{1,3},{2,2},{2,3},{3,3}}){\n\
    \        const int n=1<<(h*w);\n        for(int schedule=0;schedule<3;++schedule){\n\
    \            std::vector<U> prices(h+w,1);\n            for(int k=0;k<h+w;++k)if(schedule)prices[k]=schedule==1?U((k*2+1)%4):0;\n\
    \            auto rc=std::vector<U>(prices.begin(),prices.begin()+h);\n      \
    \      auto cc=std::vector<U>(prices.begin()+h,prices.end());\n            auto\
    \ d=shortest(h,w,prices);\n            for(int v=0;v<n;++v)for(int u=0;u<n;++u){\n\
    \                auto p=board(h,w,v), t=board(h,w,u);\n                auto a=RC::solve(p,t,rc,cc);\n\
    \                assert(bool(a)==(d[v^u].first!=~U{}));\n                if(a){\n\
    \                    assert((Key{a->cost,a->moves}==d[v^u]));\n              \
    \      assert(a->apply_to(p)==t); actual(*a,rc,cc);\n                }\n     \
    \           ++pairs;\n            }\n        }\n    }\n}\nstatic void exhaustive_missing(std::uint64_t&\
    \ cases){\n    const int h=3,w=3;\n    for(int code=0;code<19683;++code){ // absent\
    \ / unchanged / toggled, independently per cell\n        int t=code;\n       \
    \ std::vector<RC::Cell> cells;\n        for(int k=0;k<9;++k){\n            const\
    \ int v=t%3; t/=3;\n            bool b=((code/3+k*31)%7)<3;\n            if(v)cells.push_back({I(k/3),I(k%3),b,static_cast<bool>(b^(v==2))});\n\
    \        }\n        for(int profile=0;profile<3;++profile){\n            std::vector<U>\
    \ rc(h),cc(w);\n            for(int i=0;i<h;++i)rc[i]=profile==0?1:U((code+i*7)%5)*(profile==1);\n\
    \            for(int j=0;j<w;++j)cc[j]=profile==0?1:U((code/3+j*3)%4)*(profile==1);\n\
    \            std::optional<Key> best;\n            for(int bits=0;bits<(1<<(h+w));++bits){\n\
    \                bool ok=true;\n                for(auto c:cells)if((c.before^mask_at(bits,int(c.row))^mask_at(bits,h+int(c.col)))!=c.after){ok=false;break;}\n\
    \                if(!ok)continue;\n                Key s{};\n                for(int\
    \ i=0;i<h+w;++i)if(mask_at(bits,i)){s.first+=(i<h?rc[i]:cc[i-h]);++s.second;}\n\
    \                if(!best||s<*best)best=s;\n            }\n            auto a=RC::solve_observed(h,w,cells,rc,cc);\n\
    \            assert(bool(a)==bool(best));\n            if(a){\n              \
    \  assert((Key{a->cost,a->moves}==*best));\n                for(auto c:cells)assert(a->after(c.row,c.col,c.before)==c.after);\n\
    \                actual(*a,rc,cc);\n            }\n            ++cases;\n    \
    \    }\n    }\n}\ntemplate<class E, class F> static void exception(F f){\n   \
    \ bool got=false;try{f();}catch(const E&){got=true;}assert(got);\n}\nint main(){\n\
    \    std::uint64_t pairs=0,cases=0;\n    exhaustive_dense(pairs);exhaustive_missing(cases);\n\
    \    assert(RC::solve({},{})->moves==0);\n    assert(RC::solve({\"\",\"\"},{\"\
    \",\"\"})->moves==0);\n    assert(!RC::solve({\"00\"},{\"0\"}));\n    assert(!RC::solve({\"\
    00\",\"00\"},{\"00\",\"01\"}));\n    exception<std::invalid_argument>([]{RC::solve({\"\
    2\"},{\"\"});});\n    exception<std::invalid_argument>([]{RC::solve({\"0\",\"\"\
    },{\"\"});});\n    exception<std::invalid_argument>([]{RC::solve({\"0\"},{\"0\"\
    },std::vector<U>{2,3});});\n    exception<std::out_of_range>([]{RC::solve_observed(0,1,std::vector<RC::Cell>{{0,0,0,0}});});\n\
    \    exception<std::length_error>([]{RC::solve_observed(~I{},1,{});});\n    auto\
    \ empty=RC::solve_observed(0,4,{}); assert(empty&&empty->cols.size()==4&&empty->moves==0);\n\
    \    for(auto c:std::vector<RC::Cell>{{0,0,0,1},{0,0,1,1},{0,0,1,0}})\n      \
    \  assert(!RC::solve_observed(1,1,std::vector<RC::Cell>{{0,0,0,0},c}));\n    assert(RC::solve_observed(1,1,std::vector<RC::Cell>{{0,0,1,0},{0,0,1,0}})->moves==1);\n\
    \    U mx=~U{};\n    const RC::Board z={\"00\",\"00\"},checker={\"10\",\"01\"\
    };\n    auto a=RC::solve({\"00\",\"00\"},{\"11\",\"00\"},std::vector<U>{mx,mx},std::vector<U>{mx,mx});\n\
    \    assert(a&&a->cost==mx&&a->moves==1);\n    assert(RC::solve(z,checker,std::vector<U>{mx,1},std::vector<U>{0,1})->cost==1);\n\
    \    exception<std::overflow_error>([&]{RC::solve(z,checker,std::vector<U>{mx,mx},std::vector<U>{mx,mx});});\n\
    \    const std::vector<RC::Cell> costly{{0,0,0,1},{1,1,0,1}};\n    exception<std::overflow_error>([&]{RC::solve_observed(2,2,costly,std::vector<U>{mx,mx},std::vector<U>{mx,mx});});\n\
    \    auto impossible=costly;\n    for(auto e:std::vector<RC::Cell>{{2,2,0,1},{2,3,0,0},{3,2,0,0},{3,3,0,0}})\n\
    \        impossible.push_back(e);\n    assert(!RC::solve_observed(4,4,impossible,std::vector<U>(4,mx),std::vector<U>(4,mx)));\n\
    \    exception<std::invalid_argument>([&]{a->apply_to({\"0\"});});\n    exception<std::invalid_argument>([&]{a->apply_to({\"\
    00\",\"9x\"});});\n    exception<std::out_of_range>([&]{a->after(13,0,true);});\n\
    \    const I n=200000;\n    std::vector<RC::Cell> obs; obs.reserve(2*n-1);\n \
    \   for(I i=0;i<n;++i){\n        obs.push_back({i,i,false,static_cast<bool>(i%2)});\n\
    \        if(i)obs.push_back({i,i-1,true,static_cast<bool>(!(i%2))});\n    }\n\
    \    auto big=RC::solve_observed(n,n,obs);\n    assert(big&&big->cost==n/2&&big->moves==n/2);\n\
    \    for(auto c:obs)assert(big->after(c.row,c.col,c.before)==c.after);\n    std::cout\
    \ << \"weighted whole-board shortest-path pairs \" << pairs << \"; partial-board\
    \ subset oracles \" << cases\n              << \"; giant sparse 200000x200000\
    \ / observations \" << obs.size() << '\\n';\n}\n"
  dependsOn:
  - daily/algorithm/RowColumnTogglePlan.hpp
  isVerificationFile: false
  path: tests/daily_row_column_toggle_plan.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_row_column_toggle_plan.cpp
layout: document
redirect_from:
- /library/tests/daily_row_column_toggle_plan.cpp
- /library/tests/daily_row_column_toggle_plan.cpp.html
title: tests/daily_row_column_toggle_plan.cpp
---
