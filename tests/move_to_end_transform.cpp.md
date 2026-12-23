---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MoveToEndTransform.hpp
    title: "1 \u8981\u7D20\u3092\u5217\u306E\u5148\u982D\u30FB\u672B\u5C3E\u306B\u79FB\
      \u3059\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MoveToEndTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <map>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// An operation removes one occurrence, then inserts it at the front/back.\n\
    // Values equivalent under Compare are interchangeable; witnesses identify\n//\
    \ physical occurrences by both original index and current (pre-move) index.\n\
    class MoveToEndTransform {\n    using S = std::size_t;\n    using Segment = std::pair<S,S>;\n\
    \    std::vector<S> p_, q_;\n    std::vector<std::vector<S>> pos_; // target positions\
    \ for each symbol\n    bool ok_ = false, equal_ = false;\n\n    Segment front_segment()\
    \ const {\n        S j = q_.size();\n        for (S i = p_.size(); i && j; --i)\n\
    \            if (p_[i-1] == q_[j-1]) --j;\n        return {j,q_.size()};\n   \
    \ }\n    Segment back_segment() const {\n        S j = 0;\n        for (S x :\
    \ p_)\n            if (j < q_.size() && q_[j] == x) ++j;\n        return {0,j};\n\
    \    }\n    // d[r] = maximum length of a suffix of q[0,r) that is a subsequence\
    \ of p.\n    // Descend through matches, so one source occurrence is never used\
    \ twice.\n    std::vector<S> lengths() const {\n        std::vector<S> d(q_.size()+1,\
    \ 0);\n        for (S x : p_) {\n            const auto& v = pos_[x];\n      \
    \      for (auto it = v.rbegin(); it != v.rend(); ++it) {\n                const\
    \ S j = *it;\n                d[j+1] = std::max(d[j+1], d[j]+1);\n           \
    \ }\n        }\n        return d;\n    }\n    Segment either_segment() const {\n\
    \        if (equal_) return {0,q_.size()};\n        const auto d = lengths();\n\
    \        const S r = static_cast<S>(std::max_element(d.begin(),d.end())-d.begin());\n\
    \        return {r-d[r],r};\n    }\npublic:\n    enum class End { front, back\
    \ };\n    struct Move { S original_index, current_index; End to; };\n    struct\
    \ Plan {\n        S kept_first, kept_last; // half-open target block of unmoved\
    \ occurrences\n        std::vector<Move> moves; // in execution order\n    };\n\
    \n    // Seq: vector, string, span, ...; indices [0,size()), copyable ordered\
    \ keys.\n    template<class Seq, class Compare = std::less<>>\n    MoveToEndTransform(const\
    \ Seq& p, const Seq& q, Compare cmp = {}) {\n        const S n = p.size();\n \
    \       if (n != q.size()) return;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        p_.reserve(n); q_.reserve(n);\n        std::vector<S> freq;\n\
    \        for (const auto& x : p) {\n            auto [it, fresh] = id.try_emplace(x,id.size());\n\
    \            if (fresh) freq.push_back(0);\n            p_.push_back(it->second);\n\
    \            ++freq[it->second];\n        }\n        pos_.resize(id.size());\n\
    \        for (const auto& x : q) {\n            auto it = id.find(x);\n      \
    \      if (it == id.end() || !freq[it->second]) return;\n            const S k\
    \ = it->second;\n            --freq[k]; pos_[k].push_back(q_.size()); q_.push_back(k);\n\
    \        }\n        ok_ = true; equal_ = (p_ == q_);\n    }\n    bool reachable()\
    \ const { return ok_; }\n\n    std::optional<S> front_count() const {\n      \
    \  if (!ok_) return std::nullopt;\n        return front_segment().first;\n   \
    \ }\n    std::optional<S> back_count() const {\n        if (!ok_) return std::nullopt;\n\
    \        return q_.size()-back_segment().second;\n    }\n    std::optional<S>\
    \ either_count() const {\n        if (!ok_) return std::nullopt;\n        auto\
    \ [l,r] = either_segment();\n        return q_.size()-(r-l);\n    }\n\nprivate:\n\
    \    // A move to the front in reverse target-prefix order, then moves to the\n\
    \    // back in suffix order. Fenwick stores only as-yet-unmoved source tokens.\n\
    \    std::optional<Plan> make_plan(Segment block) const {\n        if (!ok_) return\
    \ std::nullopt;\n        const S n = p_.size(); const auto [l,r] = block;\n  \
    \      Plan out{l,r,{}};\n        if (r-l == n) return equal_ ? std::optional<Plan>(std::move(out))\
    \ : std::nullopt;\n        std::vector<std::vector<S>> spare(pos_.size());\n \
    \       S j = l;\n        for (S i = 0; i < n; ++i) {\n            if (j < r &&\
    \ p_[i] == q_[j]) ++j;\n            else spare[p_[i]].push_back(i);\n        }\n\
    \        if (j != r) return std::nullopt;\n        out.moves.reserve(n-(r-l));\n\
    \        std::vector<S> bit(n+1);\n        for (S i = 1; i <= n; ++i) bit[i] =\
    \ i & (S(0)-i);\n        S front = 0;\n        auto emit = [&](S dst, End to)\
    \ {\n            auto& v = spare[q_[dst]]; const S src = v.back(); v.pop_back();\n\
    \            S current = front;\n            for (S i = src; i; i &= i-1) current\
    \ += bit[i];\n            // A budget witness need not move an element already\
    \ at that end.\n            if (!((to == End::front && current == 0) ||\n    \
    \              (to == End::back && current == n-1)))\n                out.moves.push_back({src,current,to});\n\
    \            for (S i = src+1; i <= n;) {\n                --bit[i];\n       \
    \         const S step = i & (S(0)-i);\n                if (step > n-i) break;\n\
    \                i += step;\n            }\n            if (to == End::front)\
    \ ++front;\n        };\n        for (S k = l; k; --k) emit(k-1, End::front);\n\
    \        for (S k = r; k < n; ++k) emit(k, End::back);\n        return out;\n\
    \    }\npublic:\n    std::optional<Plan> front_plan() const {\n        if (!ok_)\
    \ return std::nullopt;\n        return make_plan(front_segment());\n    }\n  \
    \  std::optional<Plan> back_plan() const {\n        if (!ok_) return std::nullopt;\n\
    \        return make_plan(back_segment());\n    }\n    std::optional<Plan> either_plan()\
    \ const {\n        if (!ok_) return std::nullopt;\n        return make_plan(either_segment());\n\
    \    }\n    // At most front_limit front moves and back_limit back moves. Only\
    \ the\n    // target block between the budgets is forced to remain a subsequence.\n\
    \    bool reachable_with_limits(S front_limit, S back_limit) const {\n       \
    \ if (!ok_) return false;\n        const S n = q_.size(), l = std::min(n,front_limit);\n\
    \        const S r = n-std::min(n,back_limit);\n        if (l >= r) return true;\n\
    \        S j = l;\n        for (S x : p_) if (x == q_[j] && ++j == r) return true;\n\
    \        return false;\n    }\n    // One witness respecting both budgets. Does\
    \ not promise minimum length.\n    std::optional<Plan> with_limits(S front_limit,\
    \ S back_limit) const {\n        if (!ok_) return std::nullopt;\n        const\
    \ S n = q_.size(), l = std::min(n,front_limit);\n        if (equal_) return make_plan({0,n});\n\
    \        const S r = std::max(l,n-std::min(n,back_limit));\n        return make_plan({l,r});\n\
    \    }\n    // All undominated feasible (front count, back count) pairs, in order\n\
    \    // of increasing front count (and strictly decreasing back count).\n    std::vector<Segment>\
    \ pareto_counts() const {\n        if (!ok_) return {};\n        if (equal_) return\
    \ {{0,0}};\n        const auto d = lengths(); const S n = q_.size();\n       \
    \ std::vector<Segment> out;\n        for (S r = 0; r <= n; ++r) {\n          \
    \  const S l = r-d[r];\n            if (!out.empty() && out.back().first == l)\
    \ out.back().second = n-r;\n            else out.emplace_back(l,n-r);\n      \
    \  }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    tests/move_to_end_transform.cpp\"\n#include <array>\n#include <cassert>\n#include\
    \ <iostream>\n#include <limits>\n#include <numeric>\n#include <queue>\n#include\
    \ <string>\n#line 10 \"tests/move_to_end_transform.cpp\"\nusing T = eez::daily::MoveToEndTransform;\n\
    using S = std::size_t;\nusing Pair = std::pair<S,S>;\n\nint code(const std::vector<int>&\
    \ a) {\n    int out=0;\n    for (int x : a) out=out*3+x;\n    return out;\n}\n\
    \n// Enumerate physical removals/reinsertions. The production algorithm does not\n\
    // search this graph, or use any of these BFS distances.\nstd::vector<int> bfs(const\
    \ std::vector<std::array<std::vector<int>,2>>& moves, int start, int mask) {\n\
    \    std::vector<int> d(moves.size(),-1);\n    std::queue<int> q; q.push(start);\
    \ d[start]=0;\n    while (!q.empty()) {\n        int x=q.front(); q.pop();\n \
    \       for (int k=0;k<2;++k) if (mask & (1<<k))\n            for (int y : moves[x][k])\
    \ if (d[y]<0) { d[y]=d[x]+1; q.push(y); }\n    }\n    return d;\n}\n\n// A path\
    \ in layered (state,front-uses,back-uses) space records exact budgets.\nstd::vector<std::vector<char>>\
    \ budget_oracle(const std::vector<std::array<std::vector<int>,2>>& m,\n      \
    \                                      int start,int n) {\n    std::vector<std::vector<char>>\
    \ out((n+1)*(n+1),std::vector<char>(m.size()));\n    out[0][start]=true;\n   \
    \ for (int f=0;f<=n;++f) for (int b=0;b<=n;++b) {\n        int here=f*(n+1)+b;\n\
    \        for (int k=0;k<2;++k) {\n            if ((k==0 ? f : b) == n) continue;\n\
    \            auto& next=out[here+(k==0 ? n+1 : 1)];\n            for (S v=0;v<m.size();++v)\
    \ if (out[here][v]) {\n                next[v]=true; // unused allowance\n   \
    \             for (int w : m[v][k]) next[w]=true;\n            }\n        }\n\
    \    }\n    return out;\n}\n\nPair replay(const std::vector<int>& p, const std::vector<int>&\
    \ q, const T::Plan& plan) {\n    std::vector<S> live(p.size()); std::iota(live.begin(),live.end(),0);\n\
    \    std::vector<bool> moved(p.size());\n    Pair counts{};\n    for (auto [id,i,end]\
    \ : plan.moves) {\n        assert(i<live.size() && live[i]==id && !moved[id]);\n\
    \        moved[id]=true; live.erase(live.begin()+i);\n        if (end==T::End::front)\
    \ {assert(i!=0); ++counts.first; live.insert(live.begin(),id);}\n        else\
    \ {assert(i!=live.size()); ++counts.second; live.push_back(id);}\n    }\n    assert(plan.kept_first<=plan.kept_last\
    \ && plan.kept_last<=q.size());\n    for (S i=0;i<q.size();++i) {\n        assert(p[live[i]]==q[i]);\n\
    \        if (plan.kept_first<=i && i<plan.kept_last) assert(!moved[live[i]]);\n\
    \    }\n    return counts;\n}\n\nint main() {\n    long long pairs=0, budgets=0,\
    \ plans=0;\n    for (int n=0,m=1;n<=6;++n,m*=3) {\n        std::vector<std::vector<int>>\
    \ words(m,std::vector<int>(n));\n        std::vector<std::array<std::vector<int>,2>>\
    \ moves(m);\n        for (int v=0;v<m;++v) {\n            int t=v;\n         \
    \   for (int j=n-1;j>=0;--j) {words[v][j]=t%3;t/=3;}\n            for (int i=0;i<n;++i)\
    \ for (int k=0;k<2;++k) {\n                auto x=words[v]; int e=x[i]; x.erase(x.begin()+i);\n\
    \                x.insert(k ? x.end() : x.begin(),e); moves[v][k].push_back(code(x));\n\
    \            }\n        }\n        for (int v=0;v<m;++v) {\n            auto f=bfs(moves,v,1),\
    \ b=bfs(moves,v,2), e=bfs(moves,v,3);\n            auto lim=n<=4?budget_oracle(moves,v,n):std::vector<std::vector<char>>{};\n\
    \            for (int w=0;w<m;++w) {\n                const T t(words[v],words[w]);\
    \ ++pairs;\n                assert(t.reachable()==(e[w]>=0));\n              \
    \  auto check=[&](auto c,auto h,int true_dist,int mask) {\n                  \
    \  assert(bool(c)==(true_dist>=0) && bool(h)==bool(c));\n                    if\
    \ (!c) return;\n                    assert(*c==S(true_dist) && h->moves.size()==*c);\n\
    \                    auto [nf,nb]=replay(words[v],words[w],*h); ++plans;\n   \
    \                 assert((mask&1 || !nf) && (mask&2 || !nb));\n              \
    \  };\n                check(t.front_count(),t.front_plan(),f[w],1);\n       \
    \         check(t.back_count(),t.back_plan(),b[w],2);\n                check(t.either_count(),t.either_plan(),e[w],3);\n\
    \                if (!lim.empty()) {\n                    std::vector<Pair> pf;\n\
    \                    for (int a=0;a<=n;++a) for (int z=0;z<=n;++z) {\n       \
    \                 int idx=a*(n+1)+z; bool wanted=lim[idx][w];\n              \
    \          auto h=t.with_limits(a,z); ++budgets;\n                        assert(t.reachable_with_limits(a,z)==wanted\
    \ && bool(h)==wanted);\n                        if (h) {\n                   \
    \         auto [nf,nb]=replay(words[v],words[w],*h); ++plans;\n              \
    \              assert(nf<=S(a) && nb<=S(z));\n                        }\n    \
    \                    if (wanted && (!a || !lim[idx-(n+1)][w]) && (!z || !lim[idx-1][w]))\n\
    \                            pf.emplace_back(a,z);\n                    }\n  \
    \                  assert(t.pareto_counts()==pf);\n                }\n       \
    \     }\n        }\n    }\n    {\n        std::vector<long long> p{std::numeric_limits<long\
    \ long>::max()},q;\n        T t(p,q); assert(!t.reachable() && !t.with_limits(7,9)\
    \ && t.pareto_counts().empty());\n        std::string s=\"aBC\",u=\"bcA\";\n \
    \       const T v(s,u,[](char x,char y){return (x|32)<(y|32);});\n        assert(v.back_count()==1\
    \ && v.reachable_with_limits(0,1));\n        assert(v.either_count()==1 && v.with_limits(~S{},~S{}));\n\
    \    }\n    {\n        constexpr S n=200000;\n        std::vector<int> a(n),b(n);\
    \ std::iota(a.begin(),a.end(),0);\n        std::reverse_copy(a.begin(),a.end(),b.begin());\n\
    \        const T t(a,b); assert(t.either_count()==n-1 && t.front_count()==n-1\
    \ && t.back_count()==n-1);\n        auto h=t.either_plan(); assert(h && h->moves.size()==n-1);\n\
    \        std::fill(a.begin(),a.end(),4); const T z(a,a);\n        assert(z.either_count()==0\
    \ && z.either_plan()->moves.empty());\n        assert((z.pareto_counts()==std::vector<Pair>{{0,0}}));\n\
    \    }\n    std::cout << pairs << \" ordered word pairs, \" << budgets << \" two-budget\
    \ decisions, \"\n              << plans << \" witnesses replayed; N=200000 controls\
    \ passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/MoveToEndTransform.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <iostream>\n#include <limits>\n#include <numeric>\n\
    #include <queue>\n#include <string>\n#include <vector>\nusing T = eez::daily::MoveToEndTransform;\n\
    using S = std::size_t;\nusing Pair = std::pair<S,S>;\n\nint code(const std::vector<int>&\
    \ a) {\n    int out=0;\n    for (int x : a) out=out*3+x;\n    return out;\n}\n\
    \n// Enumerate physical removals/reinsertions. The production algorithm does not\n\
    // search this graph, or use any of these BFS distances.\nstd::vector<int> bfs(const\
    \ std::vector<std::array<std::vector<int>,2>>& moves, int start, int mask) {\n\
    \    std::vector<int> d(moves.size(),-1);\n    std::queue<int> q; q.push(start);\
    \ d[start]=0;\n    while (!q.empty()) {\n        int x=q.front(); q.pop();\n \
    \       for (int k=0;k<2;++k) if (mask & (1<<k))\n            for (int y : moves[x][k])\
    \ if (d[y]<0) { d[y]=d[x]+1; q.push(y); }\n    }\n    return d;\n}\n\n// A path\
    \ in layered (state,front-uses,back-uses) space records exact budgets.\nstd::vector<std::vector<char>>\
    \ budget_oracle(const std::vector<std::array<std::vector<int>,2>>& m,\n      \
    \                                      int start,int n) {\n    std::vector<std::vector<char>>\
    \ out((n+1)*(n+1),std::vector<char>(m.size()));\n    out[0][start]=true;\n   \
    \ for (int f=0;f<=n;++f) for (int b=0;b<=n;++b) {\n        int here=f*(n+1)+b;\n\
    \        for (int k=0;k<2;++k) {\n            if ((k==0 ? f : b) == n) continue;\n\
    \            auto& next=out[here+(k==0 ? n+1 : 1)];\n            for (S v=0;v<m.size();++v)\
    \ if (out[here][v]) {\n                next[v]=true; // unused allowance\n   \
    \             for (int w : m[v][k]) next[w]=true;\n            }\n        }\n\
    \    }\n    return out;\n}\n\nPair replay(const std::vector<int>& p, const std::vector<int>&\
    \ q, const T::Plan& plan) {\n    std::vector<S> live(p.size()); std::iota(live.begin(),live.end(),0);\n\
    \    std::vector<bool> moved(p.size());\n    Pair counts{};\n    for (auto [id,i,end]\
    \ : plan.moves) {\n        assert(i<live.size() && live[i]==id && !moved[id]);\n\
    \        moved[id]=true; live.erase(live.begin()+i);\n        if (end==T::End::front)\
    \ {assert(i!=0); ++counts.first; live.insert(live.begin(),id);}\n        else\
    \ {assert(i!=live.size()); ++counts.second; live.push_back(id);}\n    }\n    assert(plan.kept_first<=plan.kept_last\
    \ && plan.kept_last<=q.size());\n    for (S i=0;i<q.size();++i) {\n        assert(p[live[i]]==q[i]);\n\
    \        if (plan.kept_first<=i && i<plan.kept_last) assert(!moved[live[i]]);\n\
    \    }\n    return counts;\n}\n\nint main() {\n    long long pairs=0, budgets=0,\
    \ plans=0;\n    for (int n=0,m=1;n<=6;++n,m*=3) {\n        std::vector<std::vector<int>>\
    \ words(m,std::vector<int>(n));\n        std::vector<std::array<std::vector<int>,2>>\
    \ moves(m);\n        for (int v=0;v<m;++v) {\n            int t=v;\n         \
    \   for (int j=n-1;j>=0;--j) {words[v][j]=t%3;t/=3;}\n            for (int i=0;i<n;++i)\
    \ for (int k=0;k<2;++k) {\n                auto x=words[v]; int e=x[i]; x.erase(x.begin()+i);\n\
    \                x.insert(k ? x.end() : x.begin(),e); moves[v][k].push_back(code(x));\n\
    \            }\n        }\n        for (int v=0;v<m;++v) {\n            auto f=bfs(moves,v,1),\
    \ b=bfs(moves,v,2), e=bfs(moves,v,3);\n            auto lim=n<=4?budget_oracle(moves,v,n):std::vector<std::vector<char>>{};\n\
    \            for (int w=0;w<m;++w) {\n                const T t(words[v],words[w]);\
    \ ++pairs;\n                assert(t.reachable()==(e[w]>=0));\n              \
    \  auto check=[&](auto c,auto h,int true_dist,int mask) {\n                  \
    \  assert(bool(c)==(true_dist>=0) && bool(h)==bool(c));\n                    if\
    \ (!c) return;\n                    assert(*c==S(true_dist) && h->moves.size()==*c);\n\
    \                    auto [nf,nb]=replay(words[v],words[w],*h); ++plans;\n   \
    \                 assert((mask&1 || !nf) && (mask&2 || !nb));\n              \
    \  };\n                check(t.front_count(),t.front_plan(),f[w],1);\n       \
    \         check(t.back_count(),t.back_plan(),b[w],2);\n                check(t.either_count(),t.either_plan(),e[w],3);\n\
    \                if (!lim.empty()) {\n                    std::vector<Pair> pf;\n\
    \                    for (int a=0;a<=n;++a) for (int z=0;z<=n;++z) {\n       \
    \                 int idx=a*(n+1)+z; bool wanted=lim[idx][w];\n              \
    \          auto h=t.with_limits(a,z); ++budgets;\n                        assert(t.reachable_with_limits(a,z)==wanted\
    \ && bool(h)==wanted);\n                        if (h) {\n                   \
    \         auto [nf,nb]=replay(words[v],words[w],*h); ++plans;\n              \
    \              assert(nf<=S(a) && nb<=S(z));\n                        }\n    \
    \                    if (wanted && (!a || !lim[idx-(n+1)][w]) && (!z || !lim[idx-1][w]))\n\
    \                            pf.emplace_back(a,z);\n                    }\n  \
    \                  assert(t.pareto_counts()==pf);\n                }\n       \
    \     }\n        }\n    }\n    {\n        std::vector<long long> p{std::numeric_limits<long\
    \ long>::max()},q;\n        T t(p,q); assert(!t.reachable() && !t.with_limits(7,9)\
    \ && t.pareto_counts().empty());\n        std::string s=\"aBC\",u=\"bcA\";\n \
    \       const T v(s,u,[](char x,char y){return (x|32)<(y|32);});\n        assert(v.back_count()==1\
    \ && v.reachable_with_limits(0,1));\n        assert(v.either_count()==1 && v.with_limits(~S{},~S{}));\n\
    \    }\n    {\n        constexpr S n=200000;\n        std::vector<int> a(n),b(n);\
    \ std::iota(a.begin(),a.end(),0);\n        std::reverse_copy(a.begin(),a.end(),b.begin());\n\
    \        const T t(a,b); assert(t.either_count()==n-1 && t.front_count()==n-1\
    \ && t.back_count()==n-1);\n        auto h=t.either_plan(); assert(h && h->moves.size()==n-1);\n\
    \        std::fill(a.begin(),a.end(),4); const T z(a,a);\n        assert(z.either_count()==0\
    \ && z.either_plan()->moves.empty());\n        assert((z.pareto_counts()==std::vector<Pair>{{0,0}}));\n\
    \    }\n    std::cout << pairs << \" ordered word pairs, \" << budgets << \" two-budget\
    \ decisions, \"\n              << plans << \" witnesses replayed; N=200000 controls\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/MoveToEndTransform.hpp
  isVerificationFile: false
  path: tests/move_to_end_transform.cpp
  requiredBy: []
  timestamp: '2026-12-24 00:31:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/move_to_end_transform.cpp
layout: document
redirect_from:
- /library/tests/move_to_end_transform.cpp
- /library/tests/move_to_end_transform.cpp.html
title: tests/move_to_end_transform.cpp
---
