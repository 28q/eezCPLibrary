---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/RowColumnSwapDistance.hpp
    title: "\u96A3\u308A\u5408\u3046\u884C\u30FB\u5217\u3092\u4EA4\u63DB\u3057\u3066\
      \u30B0\u30EA\u30C3\u30C9\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u624B\
      \u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/RowColumnSwapDistance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html\n\
    #line 2 \"daily/algorithm/InversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct InversionProfile {\n   \
    \ std::uint64_t total = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n\
    };\nnamespace inversion_detail {\ntemplate<bool profile, class Seq, class Less>\n\
    InversionProfile solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n\
    \    std::vector<std::size_t> id(n), tmp(n);\n    std::iota(id.begin(), id.end(),\
    \ std::size_t{0});\n    InversionProfile out;\n    if constexpr (profile) { out.greater_before.resize(n);\
    \ out.smaller_after.resize(n); }\n    auto sort = [&](auto&& self, std::size_t\
    \ l, std::size_t r) -> void {\n        if (r-l < 2) return;\n        auto m =\
    \ l+(r-l)/2;\n        self(self,l,m); self(self,m,r);\n        auto i=l, j=m;\n\
    \        for (auto k=l; k<r; ++k) {\n            if (j<r && (i==m || less(a[id[j]],a[id[i]])))\
    \ {\n                out.total += m-i;\n                if constexpr (profile)\
    \ out.greater_before[id[j]] += m-i;\n                tmp[k] = id[j++];\n     \
    \       } else {\n                if constexpr (profile) out.smaller_after[id[i]]\
    \ += j-m;\n                tmp[k] = id[i++];\n            }\n        }\n     \
    \   for (auto k=l; k<r; ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return\
    \ out;\n}\n} // namespace inversion_detail\n\ntemplate<class Seq, class Less =\
    \ std::less<>>\nstd::uint64_t inversion_count(const Seq& a, Less less = {}) {\n\
    \    return inversion_detail::solve<false>(a,less).total;\n}\ntemplate<class Seq,\
    \ class Less = std::less<>>\nInversionProfile inversion_profile(const Seq& a,\
    \ Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n}\n\n\
    } // namespace eez::daily\n#line 4 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n#include <algorithm>\n#include <chrono>\n#include <concepts>\n#line 9 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n#include <limits>\n#line 11 \"daily/algorithm/RowColumnSwapDistance.hpp\"\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#line 15 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n\nnamespace eez::daily {\n\nclass RowColumnSwapDistance {\n    static std::vector<int>\
    \ identity(int n) {\n        std::vector<int> p(n);\n        std::iota(p.begin(),p.end(),0);\n\
    \        return p;\n    }\npublic:\n    static constexpr int max_small_axis =\
    \ 8;\n    static constexpr std::size_t default_order_limit = 40320;\n    enum\
    \ class State { optimal, impossible, unknown };\n    enum class Axis { row, column\
    \ };\n    struct Plan {\n        std::uint64_t count = 0;\n        // Element\
    \ at destination i comes from original row_order[i] / column_order[i].\n     \
    \   std::vector<int> row_order, column_order;\n        template<class Emit> void\
    \ for_each_swap(Emit emit) const {\n            auto axis = [&](Axis kind,const\
    \ std::vector<int>& target) {\n                auto cur=identity(static_cast<int>(target.size())),\
    \ pos=cur;\n                for (int i=0; i<static_cast<int>(target.size()); ++i)\
    \ {\n                    for (int j=pos[target[i]]; j>i; --j) {\n            \
    \            emit(kind,j-1); // swap current positions j-1 and j of this axis\n\
    \                        const int u=cur[j-1],v=cur[j];\n                    \
    \    std::swap(cur[j-1],cur[j]); pos[u]=j; pos[v]=j-1;\n                    }\n\
    \                }\n            };\n            axis(Axis::row,row_order); axis(Axis::column,column_order);\n\
    \        }\n    };\n    struct Result {\n        State state;\n        std::size_t\
    \ examined; // complete small-axis orders, not arbitrary search nodes\n      \
    \  std::optional<Plan> best; // valid whenever present; minimal iff state==optimal\n\
    \    };\n\n    // Rectangular integral/character grids. All cell values of equal\
    \ value are interchangeable.\n    template<class Grid>\n    static Result solve(const\
    \ Grid& p,const Grid& q,std::size_t order_limit=default_order_limit) {\n     \
    \   return solve_impl(p,q,order_limit,nullptr);\n    }\n\n    // A soft deadline:\
    \ preprocessing and a candidate already in progress are not interrupted.\n   \
    \ template<class Grid>\n    static Result solve_until(const Grid& p,const Grid&\
    \ q,std::chrono::steady_clock::time_point deadline,\n                        \
    \      std::size_t order_limit=default_order_limit) {\n        return solve_impl(p,q,order_limit,&deadline);\n\
    \    }\n\nprivate:\n    template<class Grid>\n    static Result solve_impl(const\
    \ Grid& p,const Grid& q,std::size_t order_limit,\n                           \
    \  const std::chrono::steady_clock::time_point* deadline) {\n        using Value=typename\
    \ Grid::value_type::value_type;\n        static_assert(std::integral<Value> &&\
    \ sizeof(Value)<=8);\n        auto width = [](const Grid& grid) {\n          \
    \  const std::size_t w=grid.empty()?0:grid.front().size();\n            for (const\
    \ auto& row:grid)\n                if (row.size()!=w) throw std::invalid_argument(\"\
    ragged grid\");\n            return w;\n        };\n        const auto wp=width(p),wq=width(q);\n\
    \        if (p.size()!=q.size() || wp!=wq) return {State::impossible,0,{}};\n\
    \        const std::size_t maxint = static_cast<std::size_t>(std::numeric_limits<int>::max());\n\
    \        if (wp>maxint || p.size()>maxint) throw std::length_error(\"row/column\
    \ index limit\");\n        const int h=static_cast<int>(p.size()),w=static_cast<int>(wp);\n\
    \        bool same=true;\n        for (int i=0;i<h && same;++i) for (int j=0;j<w;++j)\n\
    \            if (p[i][j]!=q[i][j]) { same=false; break; }\n        if (same) return\
    \ {State::optimal,0,Plan{0,identity(h),identity(w)}};\n        const bool transposed=h>w;\n\
    \        const int k=std::min(h,w), n=std::max(h,w);\n        const auto expired=[&]{\
    \ return deadline && std::chrono::steady_clock::now()>=*deadline; };\n       \
    \ if (k>max_small_axis || !order_limit || expired()) return {State::unknown,0,{}};\n\
    \        auto at = [&](const Grid& g,int i,int j)->Value {\n            return\
    \ transposed ? g[j][i] : g[i][j];\n        };\n        std::vector<std::vector<int>>\
    \ groups;\n        std::vector<int> labels;\n        for (int i=0;i<k;++i) {\n\
    \            int group=0;\n            for (;group<static_cast<int>(groups.size());++group)\
    \ {\n                int j=0, rep=groups[group][0];\n                while(j<n\
    \ && at(p,i,j)==at(p,rep,j)) ++j;\n                if(j==n) break;\n         \
    \   }\n            if(group==static_cast<int>(groups.size())) groups.emplace_back();\n\
    \            groups[group].push_back(i); labels.push_back(group);\n        }\n\
    \        const auto start=labels, id=identity(k);\n        auto profile_order\
    \ = [&](const Grid& g,const std::vector<int>& perm) {\n            auto sorted=identity(n);\n\
    \            std::sort(sorted.begin(),sorted.end(),[&](int x,int y) {\n      \
    \          for(int i:perm) {\n                    const Value a=at(g,i,x), b=at(g,i,y);\n\
    \                    if(a!=b) return a<b;\n                }\n               \
    \ return x<y; // stable matching of equal profiles\n            });\n        \
    \    return sorted;\n        };\n        const auto targets=profile_order(q,id);\n\
    \        Result result{State::unknown,0,{}};\n        do {\n            if(result.examined==order_limit\
    \ || expired()) return result;\n            ++result.examined;\n            std::vector<int>\
    \ used(groups.size()), a(k), b(n);\n            for(int i=0;i<k;++i) a[i]=groups[labels[i]][used[labels[i]]++];\n\
    \            const auto sources=profile_order(p,a);\n            bool ok=true;\n\
    \            for(int j=0;j<n && ok;++j) {\n                const int s=sources[j],t=targets[j];\n\
    \                for(int i=0;i<k;++i) if(at(p,a[i],s)!=at(q,i,t)) { ok=false;\
    \ break; }\n                b[t]=s;\n            }\n            if(ok) {\n   \
    \             const auto count=inversion_count(a)+inversion_count(b);\n      \
    \          if(!result.best || count<result.best->count) {\n                  \
    \  if(transposed) a.swap(b);\n                    result.best=Plan{count,std::move(a),std::move(b)};\n\
    \                }\n            }\n            std::next_permutation(labels.begin(),labels.end());\
    \ // wraps to sorted labels\n        } while(labels!=start);\n        result.state=result.best?State::optimal:State::impossible;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n#line 3 \"tests/daily_row_column_swap_distance.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_row_column_swap_distance.cpp\"\n#include\
    \ <iostream>\n#include <map>\n#include <queue>\n#line 11 \"tests/daily_row_column_swap_distance.cpp\"\
    \n#include <string>\n#line 13 \"tests/daily_row_column_swap_distance.cpp\"\n\n\
    using D=eez::daily::RowColumnSwapDistance;\nusing Grid=std::vector<std::string>;\n\
    static std::size_t pairs=0;\nstatic Grid word(int h,int w,int base,int x){\n \
    \   Grid g(h,std::string(w,'a'));\n    for(auto& row:g) for(auto& c:row){c=static_cast<char>('a'+x%base);x/=base;}\n\
    \    return g;\n}\nstatic std::map<Grid,int> bfs(const Grid& start){\n    std::map<Grid,int>\
    \ d{{start,0}};std::queue<Grid> queue;queue.push(start);\n    const int h=static_cast<int>(start.size()),w=static_cast<int>(start[0].size());\n\
    \    while(!queue.empty()){\n        auto g=queue.front();queue.pop();\n     \
    \   const int v=d.find(g)->second;\n        auto add=[&](const Grid& a){if(d.emplace(a,v+1).second)queue.push(a);};\n\
    \        for(int i=1;i<h;++i){std::swap(g[i-1],g[i]);add(g);std::swap(g[i-1],g[i]);}\n\
    \        for(int j=1;j<w;++j){\n            for(auto& row:g)std::swap(row[j-1],row[j]);\n\
    \            add(g);for(auto& row:g)std::swap(row[j-1],row[j]);\n        }\n \
    \   }\n    return d;\n}\nstatic void replay(const Grid& p,const Grid& q,const\
    \ D::Plan& plan){\n    auto grid=p;std::size_t steps=0;\n    plan.for_each_swap([&](D::Axis\
    \ a,int i){\n        if(a==D::Axis::row)std::swap(grid.at(i),grid.at(i+1));\n\
    \        else for(auto& s:grid)std::swap(s.at(i),s.at(i+1));\n        ++steps;\n\
    \    });\n    assert(grid==q && steps==plan.count);\n}\nstatic void check(int\
    \ h,int w,int base){\n    int total=1;for(int i=0;i<h*w;++i)total*=base;\n   \
    \ for(int id=0;id<total;++id){\n        const auto p=word(h,w,base,id);const auto\
    \ d=bfs(p);\n        for(int j=0;j<total;++j){\n            const auto q=word(h,w,base,j);\n\
    \            const auto r=D::solve(p,q); const auto it=d.find(q);\n          \
    \  if(it==d.end())assert(r.state==D::State::impossible && !r.best);\n        \
    \    else{\n                assert(r.state==D::State::optimal && r.best && r.best->count==static_cast<unsigned>(it->second));\n\
    \                replay(p,q,*r.best);\n            }\n            ++pairs;\n \
    \       }\n    }\n}\n\nint main(){\n    check(1,4,2);check(4,1,2);check(2,2,3);check(2,3,2);check(3,2,2);check(3,3,2);\n\
    \    Grid p{\"abc\",\"cba\"},q{\"cba\",\"abc\"};\n    const auto cap=D::solve(p,q,1);\n\
    \    assert(cap.state==D::State::unknown && cap.examined==1 && cap.best->count==3);\n\
    \    assert(D::solve(p,q).best->count==1);replay(p,q,*cap.best);\n    using Clock=std::chrono::steady_clock;\n\
    \    const auto past=Clock::time_point::min(),future=Clock::time_point::max();\n\
    \    auto expired=D::solve_until(p,q,past);\n    assert(expired.state==D::State::unknown\
    \ && !expired.best && expired.examined==0);\n    auto match=D::solve_until(p,p,past);\n\
    \    assert(match.state==D::State::optimal && match.best->count==0 && match.examined==0);\n\
    \    auto later=D::solve_until(p,q,future);\n    assert(later.state==D::State::optimal\
    \ && later.best->count==1 && later.examined==2);\n    auto capped=D::solve_until(p,q,future,1);\n\
    \    assert(capped.state==cap.state && capped.examined==cap.examined && capped.best->count==cap.best->count);\n\
    \    auto zero=D::solve(p,q,0);assert(zero.state==D::State::unknown && !zero.best);\n\
    \    Grid x{\"aaaa\",\"bbbb\",\"aaaa\"},y{\"aaaa\",\"aaaa\",\"bbbb\"}; // initial\
    \ labels not sorted\n    auto dupe=D::solve(x,y,3);\n    assert(dupe.state==D::State::optimal\
    \ && dupe.examined==3 && dupe.best->count==1);\n    assert(D::solve(x,y,2).state==D::State::unknown);\n\
    \    assert(D::solve(Grid{},Grid{}).best->count==0);\n    assert(D::solve(Grid{\"\
    \",\"\"},Grid{\"\",\"\"}).best->count==0);\n    assert(D::solve(Grid{\"\"},Grid{}).state==D::State::impossible);\n\
    \    bool bad=false;\n    try{(void)D::solve(Grid{\"a\",\"bb\"},Grid{\"a\",\"\
    bb\"});}\n    catch(const std::invalid_argument&){bad=true;}\n    assert(bad);\n\
    \    Grid large(9,std::string(9,'a')), other=large;other[4][0]='b';\n    assert(D::solve(large,other).state==D::State::unknown);\n\
    \    assert(D::solve(large,large,0).best->count==0);\n    // A long axis is not\
    \ enumerated; row swap plus a reverse order of distinct columns.\n    const int\
    \ n=20000;\n    std::vector<std::vector<int>> a(2,std::vector<int>(n)), b=a;\n\
    \    for(int i=0;i<2;++i) for(int j=0;j<n;++j)a[i][j]=i*n+j;\n    for(int i=0;i<2;++i)\
    \ for(int j=0;j<n;++j)b[i][j]=a[1-i][n-1-j];\n    auto r=D::solve(a,b);\n    assert(r.state==D::State::optimal\
    \ && r.examined==2 &&\n           r.best->count==1+std::uint64_t(n)*(n-1)/2);\n\
    \    for(int i=0;i<2;++i) for(int j=0;j<n;++j)\n        assert(a[r.best->row_order[i]][r.best->column_order[j]]==b[i][j]);\n\
    \    std::cout<<pairs<<\" exhaustive source/target pairs, independent grid BFS\\\
    n\";\n}\n"
  code: "#include \"../daily/algorithm/RowColumnSwapDistance.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <chrono>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iostream>\n#include <map>\n#include <queue>\n#include <stdexcept>\n\
    #include <string>\n#include <vector>\n\nusing D=eez::daily::RowColumnSwapDistance;\n\
    using Grid=std::vector<std::string>;\nstatic std::size_t pairs=0;\nstatic Grid\
    \ word(int h,int w,int base,int x){\n    Grid g(h,std::string(w,'a'));\n    for(auto&\
    \ row:g) for(auto& c:row){c=static_cast<char>('a'+x%base);x/=base;}\n    return\
    \ g;\n}\nstatic std::map<Grid,int> bfs(const Grid& start){\n    std::map<Grid,int>\
    \ d{{start,0}};std::queue<Grid> queue;queue.push(start);\n    const int h=static_cast<int>(start.size()),w=static_cast<int>(start[0].size());\n\
    \    while(!queue.empty()){\n        auto g=queue.front();queue.pop();\n     \
    \   const int v=d.find(g)->second;\n        auto add=[&](const Grid& a){if(d.emplace(a,v+1).second)queue.push(a);};\n\
    \        for(int i=1;i<h;++i){std::swap(g[i-1],g[i]);add(g);std::swap(g[i-1],g[i]);}\n\
    \        for(int j=1;j<w;++j){\n            for(auto& row:g)std::swap(row[j-1],row[j]);\n\
    \            add(g);for(auto& row:g)std::swap(row[j-1],row[j]);\n        }\n \
    \   }\n    return d;\n}\nstatic void replay(const Grid& p,const Grid& q,const\
    \ D::Plan& plan){\n    auto grid=p;std::size_t steps=0;\n    plan.for_each_swap([&](D::Axis\
    \ a,int i){\n        if(a==D::Axis::row)std::swap(grid.at(i),grid.at(i+1));\n\
    \        else for(auto& s:grid)std::swap(s.at(i),s.at(i+1));\n        ++steps;\n\
    \    });\n    assert(grid==q && steps==plan.count);\n}\nstatic void check(int\
    \ h,int w,int base){\n    int total=1;for(int i=0;i<h*w;++i)total*=base;\n   \
    \ for(int id=0;id<total;++id){\n        const auto p=word(h,w,base,id);const auto\
    \ d=bfs(p);\n        for(int j=0;j<total;++j){\n            const auto q=word(h,w,base,j);\n\
    \            const auto r=D::solve(p,q); const auto it=d.find(q);\n          \
    \  if(it==d.end())assert(r.state==D::State::impossible && !r.best);\n        \
    \    else{\n                assert(r.state==D::State::optimal && r.best && r.best->count==static_cast<unsigned>(it->second));\n\
    \                replay(p,q,*r.best);\n            }\n            ++pairs;\n \
    \       }\n    }\n}\n\nint main(){\n    check(1,4,2);check(4,1,2);check(2,2,3);check(2,3,2);check(3,2,2);check(3,3,2);\n\
    \    Grid p{\"abc\",\"cba\"},q{\"cba\",\"abc\"};\n    const auto cap=D::solve(p,q,1);\n\
    \    assert(cap.state==D::State::unknown && cap.examined==1 && cap.best->count==3);\n\
    \    assert(D::solve(p,q).best->count==1);replay(p,q,*cap.best);\n    using Clock=std::chrono::steady_clock;\n\
    \    const auto past=Clock::time_point::min(),future=Clock::time_point::max();\n\
    \    auto expired=D::solve_until(p,q,past);\n    assert(expired.state==D::State::unknown\
    \ && !expired.best && expired.examined==0);\n    auto match=D::solve_until(p,p,past);\n\
    \    assert(match.state==D::State::optimal && match.best->count==0 && match.examined==0);\n\
    \    auto later=D::solve_until(p,q,future);\n    assert(later.state==D::State::optimal\
    \ && later.best->count==1 && later.examined==2);\n    auto capped=D::solve_until(p,q,future,1);\n\
    \    assert(capped.state==cap.state && capped.examined==cap.examined && capped.best->count==cap.best->count);\n\
    \    auto zero=D::solve(p,q,0);assert(zero.state==D::State::unknown && !zero.best);\n\
    \    Grid x{\"aaaa\",\"bbbb\",\"aaaa\"},y{\"aaaa\",\"aaaa\",\"bbbb\"}; // initial\
    \ labels not sorted\n    auto dupe=D::solve(x,y,3);\n    assert(dupe.state==D::State::optimal\
    \ && dupe.examined==3 && dupe.best->count==1);\n    assert(D::solve(x,y,2).state==D::State::unknown);\n\
    \    assert(D::solve(Grid{},Grid{}).best->count==0);\n    assert(D::solve(Grid{\"\
    \",\"\"},Grid{\"\",\"\"}).best->count==0);\n    assert(D::solve(Grid{\"\"},Grid{}).state==D::State::impossible);\n\
    \    bool bad=false;\n    try{(void)D::solve(Grid{\"a\",\"bb\"},Grid{\"a\",\"\
    bb\"});}\n    catch(const std::invalid_argument&){bad=true;}\n    assert(bad);\n\
    \    Grid large(9,std::string(9,'a')), other=large;other[4][0]='b';\n    assert(D::solve(large,other).state==D::State::unknown);\n\
    \    assert(D::solve(large,large,0).best->count==0);\n    // A long axis is not\
    \ enumerated; row swap plus a reverse order of distinct columns.\n    const int\
    \ n=20000;\n    std::vector<std::vector<int>> a(2,std::vector<int>(n)), b=a;\n\
    \    for(int i=0;i<2;++i) for(int j=0;j<n;++j)a[i][j]=i*n+j;\n    for(int i=0;i<2;++i)\
    \ for(int j=0;j<n;++j)b[i][j]=a[1-i][n-1-j];\n    auto r=D::solve(a,b);\n    assert(r.state==D::State::optimal\
    \ && r.examined==2 &&\n           r.best->count==1+std::uint64_t(n)*(n-1)/2);\n\
    \    for(int i=0;i<2;++i) for(int j=0;j<n;++j)\n        assert(a[r.best->row_order[i]][r.best->column_order[j]]==b[i][j]);\n\
    \    std::cout<<pairs<<\" exhaustive source/target pairs, independent grid BFS\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/RowColumnSwapDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: tests/daily_row_column_swap_distance.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_row_column_swap_distance.cpp
layout: document
redirect_from:
- /library/tests/daily_row_column_swap_distance.cpp
- /library/tests/daily_row_column_swap_distance.cpp.html
title: tests/daily_row_column_swap_distance.cpp
---
