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
    links:
    - https://atcoder.jp/contests/abc332/tasks/abc332_d
  bundledCode: "#line 1 \"verification/abc332d_row_column_swaps.cpp\"\n// Local input/output\
    \ driver for https://atcoder.jp/contests/abc332/tasks/abc332_d\n#line 2 \"daily/algorithm/RowColumnSwapDistance.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnSwapDistance.hpp.html\n\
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
    \        return result;\n    }\n};\n} // namespace eez::daily\n#line 4 \"verification/abc332d_row_column_swaps.cpp\"\
    \n#include <iostream>\n#line 6 \"verification/abc332d_row_column_swaps.cpp\"\n\
    \nint main() {\n    int h,w;\n    if (!(std::cin>>h>>w) || h<2 || h>5 || w<2 ||\
    \ w>5) return 1;\n    std::vector<std::vector<int>> p(h,std::vector<int>(w)),\
    \ q=p;\n    for(auto g:{&p,&q}) for(auto& row:*g) for(auto& x:row) if(!(std::cin>>x))\
    \ return 1;\n    using D=eez::daily::RowColumnSwapDistance;\n    const auto r=D::solve(p,q);\n\
    \    if(r.state==D::State::unknown) return 2; // impossible at the official dimensions\n\
    \    if(r.state==D::State::optimal) std::cout<<r.best->count<<'\\n';\n    else\
    \ std::cout<<-1<<'\\n';\n}\n"
  code: "// Local input/output driver for https://atcoder.jp/contests/abc332/tasks/abc332_d\n\
    #include \"../daily/algorithm/RowColumnSwapDistance.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <vector>\n\nint main() {\n    int h,w;\n    if (!(std::cin>>h>>w)\
    \ || h<2 || h>5 || w<2 || w>5) return 1;\n    std::vector<std::vector<int>> p(h,std::vector<int>(w)),\
    \ q=p;\n    for(auto g:{&p,&q}) for(auto& row:*g) for(auto& x:row) if(!(std::cin>>x))\
    \ return 1;\n    using D=eez::daily::RowColumnSwapDistance;\n    const auto r=D::solve(p,q);\n\
    \    if(r.state==D::State::unknown) return 2; // impossible at the official dimensions\n\
    \    if(r.state==D::State::optimal) std::cout<<r.best->count<<'\\n';\n    else\
    \ std::cout<<-1<<'\\n';\n}\n"
  dependsOn:
  - daily/algorithm/RowColumnSwapDistance.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: verification/abc332d_row_column_swaps.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verification/abc332d_row_column_swaps.cpp
layout: document
redirect_from:
- /library/verification/abc332d_row_column_swaps.cpp
- /library/verification/abc332d_row_column_swaps.cpp.html
title: verification/abc332d_row_column_swaps.cpp
---
