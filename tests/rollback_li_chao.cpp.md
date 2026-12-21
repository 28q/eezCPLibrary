---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RollbackLiChao.hpp
    title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u4ED8\u304D Li Chao \u6728 (RollbackLiChao)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RollbackLiChao.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lines over a fixed discrete domain. Ties prefer the smallest line ID.\n\
    class RollbackLiChao {\npublic:\n    using Coord=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Line { Coord slope,intercept,id; };\n    struct Answer { Wide value;\
    \ Coord id; };\n\nprivate:\n    using Index=std::size_t;\n    struct Edit { Index\
    \ node; std::optional<Line> old; };\n    std::vector<Coord> x;\n    std::vector<std::optional<Line>>\
    \ tree;\n    std::vector<Edit> history;\n    bool maximize;\n\n    static Answer\
    \ evaluate(Line line,Coord x) {\n        return {Wide(line.slope)*x+line.intercept,line.id};\n\
    \    }\n    bool better(Answer a,Answer b) const {\n        if(a.value==b.value)\
    \ return a.id<b.id;\n        return maximize ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,Coord at) const {\n        return better(evaluate(a,at),evaluate(b,at));\n\
    \    }\n    void write(Index node,Line line) {\n        history.push_back({node,tree[node]});\n\
    \        tree[node]=line;\n    }\n    void insert(Index node,Index l,Index r,Line\
    \ line) {\n        if(!tree[node]) { write(node,line); return; }\n        const\
    \ Index m=l+(r-l)/2;\n        Line current=*tree[node];\n        if(better(line,current,x[m]))\
    \ {\n            write(node,line);\n            std::swap(line,current);\n   \
    \     }\n        if(r-l==1) return;\n        // The midpoint loser can only improve\
    \ on one side.\n        if(better(line,current,x[l])) insert(2*node,l,m,line);\n\
    \        else if(better(line,current,x[r-1])) insert(2*node+1,m,r,line);\n   \
    \ }\n    void segment(Index node,Index l,Index r,Index ql,Index qr,Line line)\
    \ {\n        if(qr<=l || r<=ql) return;\n        if(ql<=l && r<=qr) { insert(node,l,r,line);\
    \ return; }\n        const Index m=l+(r-l)/2;\n        segment(2*node,l,m,ql,qr,line);\n\
    \        segment(2*node+1,m,r,ql,qr,line);\n    }\n    Index rank(Coord v) const\
    \ {\n        return Index(std::lower_bound(x.begin(),x.end(),v)-x.begin());\n\
    \    }\n\npublic:\n    explicit RollbackLiChao(std::vector<Coord> coordinates,bool\
    \ maximum=false)\n        : x(std::move(coordinates)),maximize(maximum) {\n  \
    \      std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        std::vector<Coord>(x).swap(x);\n        if(x.size()>tree.max_size()/4)\
    \ throw std::length_error(\"Li Chao coordinate count\");\n        tree.resize(4*x.size());\n\
    \    }\n    std::size_t snapshot() const { return history.size(); }\n\n    void\
    \ rollback(std::size_t token) {\n        if(token>history.size()) throw std::out_of_range(\"\
    invalid Li Chao rollback depth\");\n        while(history.size()>token) {\n  \
    \          auto [node,old]=history.back();\n            tree[node]=old;\n    \
    \        history.pop_back();\n        }\n    }\n    void commit() { history.clear();\
    \ }\n\n    void add_line(Line line) { if(!x.empty()) insert(1,0,x.size(),line);\
    \ }\n    void add_segment(Coord l,Coord r,Line line) {\n        if(l>r) throw\
    \ std::invalid_argument(\"inverted Li Chao segment\");\n        const auto ql=rank(l),qr=rank(r);\n\
    \        if(ql<qr) segment(1,0,x.size(),ql,qr,line);\n    }\n\n    std::optional<Answer>\
    \ query(Coord at) const {\n        const Index i=rank(at);\n        if(i==x.size()\
    \ || x[i]!=at) throw std::out_of_range(\"unregistered Li Chao coordinate\");\n\
    \        std::optional<Answer> best;\n        for(Index node=1,l=0,r=x.size();;)\
    \ {\n            if(tree[node]) {\n                Answer a=evaluate(*tree[node],at);\n\
    \                if(!best || better(a,*best)) best=a;\n            }\n       \
    \     if(r-l==1) break;\n            const Index m=l+(r-l)/2;\n            if(i<m)\
    \ {node*=2;r=m;}\n            else {node=2*node+1;l=m;}\n        }\n        return\
    \ best;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/rollback_li_chao.cpp\"\
    \n\n#include <cassert>\n#include <climits>\n#include <random>\n\nusing Hull=eez::daily::RollbackLiChao;\n\
    using C=Hull::Coord;\nusing W=Hull::Wide;\nstruct Added { Hull::Line line; bool\
    \ full; C l,r; };\n\nint main() {\n    std::mt19937_64 rng(876431);\n    for(bool\
    \ max:{false,true}) for(int t=0;t<550;++t) {\n        std::vector<C> coords{LLONG_MIN,LLONG_MAX,0,0};\n\
    \        for(unsigned i=rng()%33;i--;) coords.push_back(int(rng()%130)-65);\n\
    \        Hull hull(coords,max);\n        std::vector<Added> all;\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ rollback;\n        for(int i=0;i<155;++i) {\n            auto choice=rng()%16;\n\
    \            if(choice==0) { hull.commit(); rollback.clear(); }\n            else\
    \ if(choice<4) rollback.emplace_back(hull.snapshot(),all.size());\n          \
    \  else if(choice<7 && !rollback.empty()) {\n                auto k=rng()%rollback.size();\n\
    \                hull.rollback(rollback[k].first);\n                all.resize(rollback[k].second);\n\
    \                rollback.resize(k+1);\n            } else if(choice>=8) {\n \
    \               C l=int(rng()%230)-115,r=int(rng()%230)-115;\n               \
    \ if(l>r)std::swap(l,r);\n                if(i%9==0) l=LLONG_MIN;\n          \
    \      if(i%7==0) r=LLONG_MAX;\n                Hull::Line line{int(rng()%13)-6,int(rng()%21)-10,int(rng()%12)-6};\n\
    \                if(i%17==0) line.slope=rng()%2?LLONG_MIN:LLONG_MAX;\n       \
    \         if(i%19==0) line.intercept=rng()%2?LLONG_MIN:LLONG_MAX;\n          \
    \      bool full=choice%3==0;\n                if(full) hull.add_line(line); else\
    \ hull.add_segment(l,r,line);\n                all.push_back({line,full,l,r});\n\
    \            }\n            for(int j=0;j<5;++j) {\n                C at=coords[rng()%coords.size()];\n\
    \                std::optional<Hull::Answer> ref;\n                for(auto [line,full,l,r]:all)\
    \ if(full || (l<=at && at<r)) {\n                    W val=W(line.slope)*at+line.intercept;\n\
    \                    if(!ref || (val==ref->value ? line.id<ref->id :\n       \
    \                         max ? val>ref->value : val<ref->value))\n          \
    \              ref=Hull::Answer{val,line.id};\n                }\n           \
    \     auto got=hull.query(at);\n                assert(bool(got)==bool(ref));\n\
    \                if(got) assert(got->value==ref->value && got->id==ref->id);\n\
    \            }\n        }\n    }\n    Hull bounds({LLONG_MIN,LLONG_MAX});\n  \
    \  const W hi=W(1)<<126;\n    bounds.add_line({LLONG_MIN,LLONG_MAX,9});\n    assert(bounds.query(LLONG_MIN)->value==hi+LLONG_MAX);\n\
    \    bounds.add_line({LLONG_MIN,LLONG_MAX,2});\n    assert(bounds.query(LLONG_MIN)->id==2);\n\
    \    bounds.add_segment(LLONG_MIN,LLONG_MAX,{0,0,-4});\n    assert(bounds.query(LLONG_MIN)->value==0\
    \ && bounds.query(LLONG_MAX)->id==2);\n    bounds.commit();\n    assert(bounds.snapshot()==0\
    \ && bounds.query(LLONG_MIN)->value==0);\n    bool invalid=false;\n    try {bounds.query(0);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    invalid=false;\n\
    \    try {bounds.add_segment(2,1,{0,0,0});}\n    catch(const std::invalid_argument&)\
    \ {invalid=true;}\n    assert(invalid);\n    invalid=false;\n    try {bounds.rollback(1);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    Hull\
    \ empty({});\n    empty.add_line({0,0,0}); empty.add_segment(0,1,{0,0,0});\n \
    \   assert(empty.snapshot()==0);\n}\n"
  code: "#include \"../daily/data-structure/RollbackLiChao.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing Hull=eez::daily::RollbackLiChao;\n\
    using C=Hull::Coord;\nusing W=Hull::Wide;\nstruct Added { Hull::Line line; bool\
    \ full; C l,r; };\n\nint main() {\n    std::mt19937_64 rng(876431);\n    for(bool\
    \ max:{false,true}) for(int t=0;t<550;++t) {\n        std::vector<C> coords{LLONG_MIN,LLONG_MAX,0,0};\n\
    \        for(unsigned i=rng()%33;i--;) coords.push_back(int(rng()%130)-65);\n\
    \        Hull hull(coords,max);\n        std::vector<Added> all;\n        std::vector<std::pair<std::size_t,std::size_t>>\
    \ rollback;\n        for(int i=0;i<155;++i) {\n            auto choice=rng()%16;\n\
    \            if(choice==0) { hull.commit(); rollback.clear(); }\n            else\
    \ if(choice<4) rollback.emplace_back(hull.snapshot(),all.size());\n          \
    \  else if(choice<7 && !rollback.empty()) {\n                auto k=rng()%rollback.size();\n\
    \                hull.rollback(rollback[k].first);\n                all.resize(rollback[k].second);\n\
    \                rollback.resize(k+1);\n            } else if(choice>=8) {\n \
    \               C l=int(rng()%230)-115,r=int(rng()%230)-115;\n               \
    \ if(l>r)std::swap(l,r);\n                if(i%9==0) l=LLONG_MIN;\n          \
    \      if(i%7==0) r=LLONG_MAX;\n                Hull::Line line{int(rng()%13)-6,int(rng()%21)-10,int(rng()%12)-6};\n\
    \                if(i%17==0) line.slope=rng()%2?LLONG_MIN:LLONG_MAX;\n       \
    \         if(i%19==0) line.intercept=rng()%2?LLONG_MIN:LLONG_MAX;\n          \
    \      bool full=choice%3==0;\n                if(full) hull.add_line(line); else\
    \ hull.add_segment(l,r,line);\n                all.push_back({line,full,l,r});\n\
    \            }\n            for(int j=0;j<5;++j) {\n                C at=coords[rng()%coords.size()];\n\
    \                std::optional<Hull::Answer> ref;\n                for(auto [line,full,l,r]:all)\
    \ if(full || (l<=at && at<r)) {\n                    W val=W(line.slope)*at+line.intercept;\n\
    \                    if(!ref || (val==ref->value ? line.id<ref->id :\n       \
    \                         max ? val>ref->value : val<ref->value))\n          \
    \              ref=Hull::Answer{val,line.id};\n                }\n           \
    \     auto got=hull.query(at);\n                assert(bool(got)==bool(ref));\n\
    \                if(got) assert(got->value==ref->value && got->id==ref->id);\n\
    \            }\n        }\n    }\n    Hull bounds({LLONG_MIN,LLONG_MAX});\n  \
    \  const W hi=W(1)<<126;\n    bounds.add_line({LLONG_MIN,LLONG_MAX,9});\n    assert(bounds.query(LLONG_MIN)->value==hi+LLONG_MAX);\n\
    \    bounds.add_line({LLONG_MIN,LLONG_MAX,2});\n    assert(bounds.query(LLONG_MIN)->id==2);\n\
    \    bounds.add_segment(LLONG_MIN,LLONG_MAX,{0,0,-4});\n    assert(bounds.query(LLONG_MIN)->value==0\
    \ && bounds.query(LLONG_MAX)->id==2);\n    bounds.commit();\n    assert(bounds.snapshot()==0\
    \ && bounds.query(LLONG_MIN)->value==0);\n    bool invalid=false;\n    try {bounds.query(0);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    invalid=false;\n\
    \    try {bounds.add_segment(2,1,{0,0,0});}\n    catch(const std::invalid_argument&)\
    \ {invalid=true;}\n    assert(invalid);\n    invalid=false;\n    try {bounds.rollback(1);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    Hull\
    \ empty({});\n    empty.add_line({0,0,0}); empty.add_segment(0,1,{0,0,0});\n \
    \   assert(empty.snapshot()==0);\n}\n"
  dependsOn:
  - daily/data-structure/RollbackLiChao.hpp
  isVerificationFile: false
  path: tests/rollback_li_chao.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rollback_li_chao.cpp
layout: document
redirect_from:
- /library/tests/rollback_li_chao.cpp
- /library/tests/rollback_li_chao.cpp.html
title: tests/rollback_li_chao.cpp
---
