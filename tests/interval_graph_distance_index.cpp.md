---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IntervalGraphColoring.hpp
    title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5F69\u8272 (IntervalGraphColoring)"
  - icon: ':warning:'
    path: fast/graph/IntervalGraphDistanceIndex.hpp
    title: "\u533A\u9593\u4EA4\u5DEE\u30B0\u30E9\u30D5\u306E\u6700\u77ED\u8DDD\u96E2\
      \u30FB\u7D4C\u8DEF\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html\n\
    #line 2 \"daily/graph/IntervalGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n#line 5 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\
    \n#include <limits>\n#line 11 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n\n\
    namespace eez::fast {\n\n// Exact hop distances in the (implicit, undirected)\
    \ intersection graph.\n// Uses inclusion-maximal intervals and an ordered forest\
    \ of farthest jumps.\nclass IntervalGraphDistanceIndex {\n    using Interval=eez::daily::ColorInterval;\n\
    \    using Overlap=eez::daily::IntervalOverlap;\n    struct NeighborRange { int\
    \ lo=-1, hi=-1; };\n    struct Label { int id=0, jump=0, root=0, depth=0, tin=0;\
    \ };\n    std::vector<Interval> s_;\n    std::vector<NeighborRange> range_;\n\
    \    std::vector<Label> h_;\n    bool closed_;\n\n    bool meets(std::int64_t\
    \ l,std::int64_t r) const noexcept { return closed_?l<=r:l<r; }\n    void check(int\
    \ i) const {\n        if (i<0 || static_cast<std::size_t>(i)>=s_.size()) throw\
    \ std::out_of_range(\"interval graph vertex\");\n    }\n    // Precondition: i\
    \ is to the left of j, and these nonempty intervals are disjoint.\n    int via_maximal(int\
    \ i,int j) const {\n        int a=range_[i].hi,b=range_[j].lo;\n        if(h_[a].root!=h_[b].root)\
    \ return -1;\n        return a>=b?2:2+(h_[a].depth-h_[b].depth)+(h_[a].tin<h_[b].tin);\n\
    \    }\npublic:\n    explicit IntervalGraphDistanceIndex(std::span<const Interval>\
    \ s,Overlap mode=Overlap::HalfOpen)\n        :closed_(mode==Overlap::Closed) {\n\
    \        if(s.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many intervals\");\n        const int\
    \ n=static_cast<int>(s.size());\n        s_.assign(s.begin(),s.end()); range_.resize(n);\n\
    \        std::vector<int> order;\n        for(int i=0;i<n;++i) {\n           \
    \ if(s[i].right<s[i].left) throw std::invalid_argument(\"reversed interval\");\n\
    \            if(meets(s[i].left,s[i].right)) order.push_back(i);\n        }\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){\n            if(s[i].left!=s[j].left)\
    \ return s[i].left<s[j].left;\n            if(s[i].right!=s[j].right) return s[i].right>s[j].right;\n\
    \            return i<j;\n        });\n        std::vector<std::int64_t> left,right;\n\
    \        for(int i:order) if(right.empty() || right.back()<s[i].right) {\n   \
    \         h_.push_back(Label{i});left.push_back(s[i].left);right.push_back(s[i].right);\n\
    \        }\n        const int m=static_cast<int>(h_.size());\n        int lo=0;\n\
    \        for(int i:order) {\n            while(!meets(s[i].left,right[lo])) ++lo;\n\
    \            auto end=closed_?std::upper_bound(left.begin(),left.end(),s[i].right)\n\
    \                            :std::lower_bound(left.begin(),left.end(),s[i].right);\n\
    \            range_[i]={lo,static_cast<int>(end-left.begin())-1};\n        }\n\
    \        // Head insertion with increasing child ID gives descending child lists;\n\
    \        // pushing those lists onto a LIFO stack visits children in ascending\
    \ order.\n        std::vector<int> head(m,-1),next(m,-1),stack;\n        for(int\
    \ i=0;i<m;++i) {\n            int p=h_[i].jump=range_[h_[i].id].hi;\n        \
    \    if(p!=i) { next[i]=head[p]; head[p]=i; }\n        }\n        int timer=0;\n\
    \        for(int i=0;i<m;++i) if(h_[i].jump==i) {\n            h_[i].root=i; stack.push_back(i);\n\
    \            while(!stack.empty()) {\n                int u=stack.back();stack.pop_back();h_[u].tin=timer++;\n\
    \                for(int v=head[u];v!=-1;v=next[v]) {\n                    h_[v].root=i;h_[v].depth=h_[u].depth+1;stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    // 0 for the same vertex,\
    \ -1 for vertices in different components.\n    int distance(int i,int j) const\
    \ {\n        check(i);check(j);\n        if(i==j) return 0;\n        if(range_[i].hi<0\
    \ || range_[j].hi<0) return -1;\n        if(s_[i].left>s_[j].left) std::swap(i,j);\n\
    \        return meets(s_[j].left,s_[i].right)?1:via_maximal(i,j);\n    }\n   \
    \ // Original input indices, in traversal order. Empty iff unreachable.\n    std::vector<int>\
    \ shortest_path(int i,int j) const {\n        const int d=distance(i,j);\n   \
    \     if(d<0) return {};\n        if(d==0) return {i};\n        if(d==1) return\
    \ {i,j};\n        const bool rev=s_[i].left>s_[j].left;\n        if(rev) std::swap(i,j);\n\
    \        int a=range_[i].hi,b=range_[j].lo;\n        std::vector<int> result;result.reserve(static_cast<std::size_t>(d)+1);\n\
    \        result.push_back(i);\n        while(a<b) { result.push_back(h_[a].id);a=h_[a].jump;\
    \ }\n        result.push_back(h_[b].id);result.push_back(j);\n        if(rev)\
    \ std::reverse(result.begin(),result.end());\n        return result;\n    }\n\
    };\n\n} // namespace eez::fast\n#line 3 \"tests/interval_graph_distance_index.cpp\"\
    \n#include <cassert>\n#include <climits>\n#line 9 \"tests/interval_graph_distance_index.cpp\"\
    \n#include <random>\n#line 12 \"tests/interval_graph_distance_index.cpp\"\nusing\
    \ Interval=eez::daily::ColorInterval;\nusing Mode=eez::daily::IntervalOverlap;\n\
    using Index=eez::fast::IntervalGraphDistanceIndex;\n\nstatic void check(const\
    \ std::vector<Interval>& s,Mode mode) {\n    const int n=static_cast<int>(s.size());\n\
    \    const Index g(s,mode);\n    std::vector<std::vector<int>> adj(n);\n    for(int\
    \ u=0;u<n;++u) for(int v=0;v<u;++v) {\n        const auto l=std::max(s[u].left,s[v].left),r=std::min(s[u].right,s[v].right);\n\
    \        if((mode==Mode::Closed?l<=r:l<r)) {\n            adj[u].push_back(v);adj[v].push_back(u);\n\
    \        }\n    }\n    for(int u=0;u<n;++u) {\n        std::vector<int> d(n,-1);d[u]=0;\n\
    \        std::queue<int> q;q.push(u);\n        while(!q.empty()) {\n         \
    \   int v=q.front();q.pop();\n            for(int w:adj[v]) if(d[w]<0) { d[w]=d[v]+1;q.push(w);\
    \ }\n        }\n        for(int v=0;v<n;++v) {\n            assert(g.distance(u,v)==d[v]);\n\
    \            const auto p=g.shortest_path(u,v);\n            if(d[v]<0) { assert(p.empty());\
    \ continue; }\n            assert(static_cast<int>(p.size())==d[v]+1);\n     \
    \       assert(p.front()==u && p.back()==v);\n            for(std::size_t t=1;t<p.size();++t)\
    \ {\n                const auto& a=adj[p[t-1]];\n                assert(std::find(a.begin(),a.end(),p[t])!=a.end());\n\
    \            }\n        }\n    }\n}\ntemplate<class Exception,class Fn> static\
    \ void rejects(Fn fn) {\n    bool ok=false;try{ fn(); }catch(const Exception&){ok=true;}assert(ok);\n\
    }\nint main() {\n    rejects<std::invalid_argument>([]{Index i(std::vector<Interval>{{4,3}});});\n\
    \    const Index empty(std::vector<Interval>{});\n    rejects<std::out_of_range>([&]{empty.distance(0,0);});\n\
    \    const Index one(std::vector<Interval>{{2,6}});\n    rejects<std::out_of_range>([&]{one.shortest_path(-1,0);});\n\
    \    rejects<std::out_of_range>([&]{one.distance(0,1);});\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    for(Mode mode:{Mode::HalfOpen,Mode::Closed}) {\n        check({},mode);\n\
    \        check({{0,0},{0,0},{0,0}},mode);\n        check({{lo,lo},{lo,lo+1},{lo+1,-1},{-1,0},{0,hi},{hi,hi}},mode);\n\
    \        check({{lo,hi},{lo,hi},{lo+1,hi-1},{lo+2,hi-2},{0,0}},mode);\n      \
    \  check({{0,2},{2,5},{3,6},{3,8},{1,7},{8,9},{6,7},{5,5},{2,4},{2,5}},mode);\n\
    \    }\n    std::mt19937 rng(31415927);\n    for(int t=0;t<400;++t) {\n      \
    \  int n=1+int(rng()%55);\n        std::vector<Interval> s;\n        for(int i=0;i<n;++i)\
    \ {\n            int l=int(rng()%120)-60,r=l+int(rng()%(1+t%19));\n          \
    \  if(!s.empty() && !(rng()%9)) s.push_back(s[rng()%s.size()]);\n            else\
    \ s.push_back({l,r});\n        }\n        check(s,Mode::HalfOpen);check(s,Mode::Closed);\n\
    \    }\n    // Long jumps cannot recurse; sparse paths and dense containment stay\
    \ linear space.\n    constexpr int n=200000;\n    std::vector<Interval> chain(n),nest(n);\n\
    \    for(int i=0;i<n;++i) { chain[i]={i,i+1};nest[i]={i,2*n-i}; }\n    const Index\
    \ chain_graph(chain,Mode::Closed),dense_graph(nest);\n    auto witness=chain_graph.shortest_path(n-1,0);\n\
    \    for(int i=0;i<n;++i) {\n        assert(chain_graph.distance(i,n-1)==n-1-i);\n\
    \        assert(witness[i]==n-1-i);\n        assert(dense_graph.distance(0,i)==(i!=0));\n\
    \    }\n}\n"
  code: "#include \"../fast/graph/IntervalGraphDistanceIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <random>\n#include <stdexcept>\n\
    #include <vector>\nusing Interval=eez::daily::ColorInterval;\nusing Mode=eez::daily::IntervalOverlap;\n\
    using Index=eez::fast::IntervalGraphDistanceIndex;\n\nstatic void check(const\
    \ std::vector<Interval>& s,Mode mode) {\n    const int n=static_cast<int>(s.size());\n\
    \    const Index g(s,mode);\n    std::vector<std::vector<int>> adj(n);\n    for(int\
    \ u=0;u<n;++u) for(int v=0;v<u;++v) {\n        const auto l=std::max(s[u].left,s[v].left),r=std::min(s[u].right,s[v].right);\n\
    \        if((mode==Mode::Closed?l<=r:l<r)) {\n            adj[u].push_back(v);adj[v].push_back(u);\n\
    \        }\n    }\n    for(int u=0;u<n;++u) {\n        std::vector<int> d(n,-1);d[u]=0;\n\
    \        std::queue<int> q;q.push(u);\n        while(!q.empty()) {\n         \
    \   int v=q.front();q.pop();\n            for(int w:adj[v]) if(d[w]<0) { d[w]=d[v]+1;q.push(w);\
    \ }\n        }\n        for(int v=0;v<n;++v) {\n            assert(g.distance(u,v)==d[v]);\n\
    \            const auto p=g.shortest_path(u,v);\n            if(d[v]<0) { assert(p.empty());\
    \ continue; }\n            assert(static_cast<int>(p.size())==d[v]+1);\n     \
    \       assert(p.front()==u && p.back()==v);\n            for(std::size_t t=1;t<p.size();++t)\
    \ {\n                const auto& a=adj[p[t-1]];\n                assert(std::find(a.begin(),a.end(),p[t])!=a.end());\n\
    \            }\n        }\n    }\n}\ntemplate<class Exception,class Fn> static\
    \ void rejects(Fn fn) {\n    bool ok=false;try{ fn(); }catch(const Exception&){ok=true;}assert(ok);\n\
    }\nint main() {\n    rejects<std::invalid_argument>([]{Index i(std::vector<Interval>{{4,3}});});\n\
    \    const Index empty(std::vector<Interval>{});\n    rejects<std::out_of_range>([&]{empty.distance(0,0);});\n\
    \    const Index one(std::vector<Interval>{{2,6}});\n    rejects<std::out_of_range>([&]{one.shortest_path(-1,0);});\n\
    \    rejects<std::out_of_range>([&]{one.distance(0,1);});\n    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();\n\
    \    for(Mode mode:{Mode::HalfOpen,Mode::Closed}) {\n        check({},mode);\n\
    \        check({{0,0},{0,0},{0,0}},mode);\n        check({{lo,lo},{lo,lo+1},{lo+1,-1},{-1,0},{0,hi},{hi,hi}},mode);\n\
    \        check({{lo,hi},{lo,hi},{lo+1,hi-1},{lo+2,hi-2},{0,0}},mode);\n      \
    \  check({{0,2},{2,5},{3,6},{3,8},{1,7},{8,9},{6,7},{5,5},{2,4},{2,5}},mode);\n\
    \    }\n    std::mt19937 rng(31415927);\n    for(int t=0;t<400;++t) {\n      \
    \  int n=1+int(rng()%55);\n        std::vector<Interval> s;\n        for(int i=0;i<n;++i)\
    \ {\n            int l=int(rng()%120)-60,r=l+int(rng()%(1+t%19));\n          \
    \  if(!s.empty() && !(rng()%9)) s.push_back(s[rng()%s.size()]);\n            else\
    \ s.push_back({l,r});\n        }\n        check(s,Mode::HalfOpen);check(s,Mode::Closed);\n\
    \    }\n    // Long jumps cannot recurse; sparse paths and dense containment stay\
    \ linear space.\n    constexpr int n=200000;\n    std::vector<Interval> chain(n),nest(n);\n\
    \    for(int i=0;i<n;++i) { chain[i]={i,i+1};nest[i]={i,2*n-i}; }\n    const Index\
    \ chain_graph(chain,Mode::Closed),dense_graph(nest);\n    auto witness=chain_graph.shortest_path(n-1,0);\n\
    \    for(int i=0;i<n;++i) {\n        assert(chain_graph.distance(i,n-1)==n-1-i);\n\
    \        assert(witness[i]==n-1-i);\n        assert(dense_graph.distance(0,i)==(i!=0));\n\
    \    }\n}\n"
  dependsOn:
  - fast/graph/IntervalGraphDistanceIndex.hpp
  - daily/graph/IntervalGraphColoring.hpp
  isVerificationFile: false
  path: tests/interval_graph_distance_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/interval_graph_distance_index.cpp
layout: document
redirect_from:
- /library/tests/interval_graph_distance_index.cpp
- /library/tests/interval_graph_distance_index.cpp.html
title: tests/interval_graph_distance_index.cpp
---
