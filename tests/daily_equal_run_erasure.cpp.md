---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/EqualRunErasure.hpp
    title: "\u540C\u3058\u5024\u306E\u9023\u7D9A\u533A\u9593\u3092\u6D88\u3057\u3066\
      \u76EE\u6A19\u5217\u306B\u3059\u308B\u6700\u5C0F\u624B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/EqualRunErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct EqualRunErasureMove { std::size_t\
    \ l, r; }; // erase all still-live original positions in [l,r)\nstruct EqualRunErasurePlan\
    \ {\n    std::size_t minimum = 0;\n    std::vector<std::size_t> kept; // original\
    \ positions spelling the target, in order\n    std::vector<EqualRunErasureMove>\
    \ moves;\n};\n\nnamespace equal_run_erasure_detail {\nusing U = std::size_t;\n\
    using C = std::uint32_t;\ninline constexpr C inf = std::numeric_limits<C>::max();\n\
    inline U cells(U rows, U stride) {\n    if (rows > std::vector<C>{}.max_size()/stride)\
    \ throw std::length_error(\"equal-run erasure DP\");\n    return rows*stride;\n\
    }\ntemplate<bool plan, class P, class Q, class Eq>\nstd::optional<EqualRunErasurePlan>\
    \ solve(const P& p, const Q& q, Eq& eq) {\n    const U original=p.size(), m=q.size();\n\
    \    if (m>original) return std::nullopt;\n    if (original>=inf) throw std::length_error(\"\
    equal-run erasure sequence\");\n    U matched=0;\n    for (U i=0;i<original &&\
    \ matched<m;++i) if (eq(p[i],q[matched])) ++matched;\n    if (matched!=m) return\
    \ std::nullopt; // survivors must be a subsequence\n    EqualRunErasurePlan out;\n\
    \    if (original==m) {\n        if constexpr (plan) { out.kept.resize(m); std::iota(out.kept.begin(),out.kept.end(),U{0});\
    \ }\n        return out;\n    }\n\n    // With an empty target and one or two\
    \ equivalence classes, the remaining\n    // runs alternate. Erase odd-indexed\
    \ runs, then all of the first class.\n    if (!m) {\n        U runs=1, second=0;\n\
    \        bool binary=true;\n        for (U i=1;i<original;++i) if (!eq(p[i-1],p[i]))\
    \ {\n            ++runs;\n            if (runs==2) second=i;\n            else\
    \ if (!eq(p[i],p[(runs&1)?0:second])) { binary=false; break; }\n        }\n  \
    \      if (binary) {\n            out.minimum=runs/2+1;\n            if constexpr\
    \ (plan) {\n                out.moves.reserve(out.minimum);\n                U\
    \ start=0;\n                bool erase=false;\n                for (U i=1;i<=original;++i)\
    \ if (i==original || !eq(p[i-1],p[i])) {\n                    if (erase) out.moves.push_back({start,i});\n\
    \                    start=i; erase=!erase;\n                }\n             \
    \   out.moves.push_back({0,original});\n            }\n            return out;\n\
    \        }\n    }\n\n    // For empty targets only: adjacent equivalent copies\
    \ may be erased together without loss.\n    std::vector<U> run;\n    if (!m) for\
    \ (U i=0;i<original;++i)\n        if (!i || !eq(p[i-1],p[i])) run.push_back(i);\n\
    \    const U n=m?original:run.size(), R=n-m, stride=R+1;\n    auto pos=[&](U i)->U\
    \ { return m?i:(i==n?original:run[i]); };\n    std::vector<C> clear(cells(n+1,stride));\n\
    \    auto d=[&](U l,U r)->C& { return clear[l*stride+(r-l)]; };\n    for (U len=1;len<=R;++len)\
    \ for (U l=0;l<=n-len;++l) {\n        const U r=l+len;\n        C ans=1+d(l+1,r);\n\
    \        for (U k=l+1;k<r;++k)\n            if (eq(p[pos(l)],p[pos(k)])) ans=std::min(ans,d(l+1,k)+d(k,r));\n\
    \        d(l,r)=ans;\n    }\n\n    // After t kept items, x erased items mean\
    \ that exactly t+x input items were consumed.\n    U last=0;\n    std::vector<C>\
    \ prev_choice;\n    if (m) {\n        if constexpr (plan) prev_choice.resize(cells(m,stride));\n\
    \        std::vector<C> old(stride,inf), next(stride,inf); old[0]=0;\n       \
    \ for (U t=0;t<m;++t) {\n            std::fill(next.begin(),next.end(),inf);\n\
    \            for (U y=0;y<=R;++y) if (eq(p[t+y],q[t])) {\n                for\
    \ (U x=0;x<=y;++x) if (old[x]!=inf) {\n                    const C cost=old[x]+d(t+x,t+y);\n\
    \                    if (cost<next[y]) {\n                        next[y]=cost;\n\
    \                        if constexpr (plan) prev_choice[t*stride+y]=static_cast<C>(x);\n\
    \                    }\n                }\n            }\n            old.swap(next);\n\
    \        }\n        C best=inf;\n        for (U y=0;y<=R;++y) if (old[y]!=inf)\
    \ {\n            const C cost=old[y]+d(m+y,n);\n            if (cost<best) { best=cost;\
    \ last=y; }\n        }\n        out.minimum=best;\n    } else out.minimum=d(0,n);\n\
    \n    if constexpr (plan) {\n        out.kept.resize(m);\n        for (U t=m;t>0;--t)\
    \ {\n            out.kept[t-1]=(t-1)+last;\n            last=prev_choice[(t-1)*stride+last];\n\
    \        }\n        struct Task { U l,r,head; }; // surviving positions from head\
    \ through l merge at l's erasure\n        std::vector<Task> stack;\n        auto\
    \ gap=[&](U l,U r) {\n            if (l<r) stack.push_back({l,r,l});\n       \
    \     while (!stack.empty()) {\n                const auto [a,b,head]=stack.back();\
    \ stack.pop_back();\n                if (d(a,b)==1+d(a+1,b)) {\n             \
    \       out.moves.push_back({pos(head),pos(a+1)});\n                    if (a+1<b)\
    \ stack.push_back({a+1,b,a+1});\n                } else {\n                  \
    \  U k=a+1;\n                    while (k<b && (!eq(p[pos(a)],p[pos(k)]) || d(a+1,k)+d(k,b)!=d(a,b)))\
    \ ++k;\n                    if (k==b) throw std::logic_error(\"equal-run erasure\
    \ reconstruction\");\n                    stack.push_back({k,b,head}); // prefix\
    \ joins k after its separating gap is gone\n                    if (a+1<k) stack.push_back({a+1,k,a+1});\n\
    \                }\n            }\n        };\n        U left=0;\n        for\
    \ (U keep:out.kept) { gap(left,keep); left=keep+1; }\n        gap(left,n);\n \
    \   }\n    return out;\n}\n} // namespace equal_run_erasure_detail\n\n// A move\
    \ erases any nonempty equal-valued consecutive block (not necessarily a maximal\
    \ run).\n// nullopt iff q is not a subsequence of p. Eq must be an equivalence\
    \ relation.\ntemplate<class P,class Q,class Eq=std::equal_to<>>\nstd::optional<std::size_t>\
    \ minimum_equal_run_erasures(const P& p,const Q& q,Eq eq={}) {\n    const auto\
    \ x=equal_run_erasure_detail::solve<false>(p,q,eq);\n    if (!x) return std::nullopt;\n\
    \    return x->minimum;\n}\ntemplate<class P,class Q,class Eq=std::equal_to<>>\n\
    std::optional<EqualRunErasurePlan> equal_run_erasure_plan(const P& p,const Q&\
    \ q,Eq eq={}) {\n    return equal_run_erasure_detail::solve<true>(p,q,eq);\n}\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_equal_run_erasure.cpp\"\n#include\
    \ <cassert>\n#include <cctype>\n#include <iostream>\n#include <map>\n#include\
    \ <set>\n#include <string>\n#include <utility>\n#line 10 \"tests/daily_equal_run_erasure.cpp\"\
    \nusing namespace eez::daily;\n\nstatic std::vector<std::string> words(int n,int\
    \ alphabet) {\n    std::vector<std::string> out{\"\"}; std::size_t a=0,b=1;\n\
    \    for(int k=0;k<n;++k) {\n        for(std::size_t i=a;i<b;++i) for(int c=0;c<alphabet;++c)\n\
    \            out.push_back(out[i]+static_cast<char>('a'+c));\n        a=b; b=out.size();\n\
    \    }\n    return out;\n}\n// Independent literal BFS: remove any nonempty uniform\
    \ substring from the current whole word.\nstatic std::map<std::string,int> distances(const\
    \ std::string& source) {\n    std::map<std::string,int> d{{source,0}}; std::vector<std::string>\
    \ queue{source};\n    for(std::size_t i=0;i<queue.size();++i) {\n        const\
    \ std::string p=queue[i]; const int nxt=d.at(p)+1;\n        for(std::size_t l=0;l<p.size();++l)\n\
    \            for(std::size_t r=l;r<p.size() && p[r]==p[l];++r) {\n           \
    \     auto q=p.substr(0,l)+p.substr(r+1);\n                if(d.emplace(q,nxt).second)\
    \ queue.push_back(std::move(q));\n            }\n    }\n    return d;\n}\ntemplate<class\
    \ P,class Q,class Eq=std::equal_to<>>\nstatic void replay(const P& p,const Q&\
    \ q,const EqualRunErasurePlan& plan,Eq eq={}) {\n    std::set<std::size_t> live;\n\
    \    for(std::size_t i=0;i<p.size();++i) live.insert(live.end(),i);\n    assert(plan.minimum==plan.moves.size()\
    \ && plan.kept.size()==q.size());\n    for(const auto [l,r]:plan.moves) {\n  \
    \      assert(l<r && r<=p.size());\n        auto it=live.lower_bound(l); assert(it!=live.end()\
    \ && *it<r);\n        const auto first=*it;\n        while(it!=live.end() && *it<r)\
    \ { assert(eq(p[first],p[*it])); it=live.erase(it); }\n    }\n    assert(std::vector<std::size_t>(live.begin(),live.end())==plan.kept);\n\
    \    for(std::size_t i=0;i<q.size();++i) assert(eq(p[plan.kept[i]],q[i]));\n}\n\
    static std::pair<std::size_t,std::size_t> exhaustive(int n,int alphabet) {\n \
    \   auto s=words(n,alphabet);std::size_t total=0,reachable=0;\n    for(const auto&\
    \ p:s) {\n        auto d=distances(p);\n        for(const auto& q:s) {\n     \
    \       ++total;\n            const auto it=d.find(q);\n            auto c=minimum_equal_run_erasures(p,q);\
    \ auto x=equal_run_erasure_plan(p,q);\n            assert(static_cast<bool>(x)==(it!=d.end())\
    \ && static_cast<bool>(x)==static_cast<bool>(c));\n            if(x) {\n     \
    \           assert(*c==static_cast<std::size_t>(it->second) && x->minimum==*c);\n\
    \                replay(p,q,*x); ++reachable;\n            }\n        }\n    }\n\
    \    return {total,reachable};\n}\n// Uncompressed cubic DP before the binary\
    \ optimization, independently instantiated.\nstatic std::size_t reference_clear(const\
    \ std::string& p) {\n    const auto n=p.size();\n    std::vector<std::vector<std::size_t>>\
    \ dp(n+1,std::vector<std::size_t>(n+1));\n    for(std::size_t len=1;len<=n;++len)\
    \ for(std::size_t l=0;l+len<=n;++l) {\n        const auto r=l+len; dp[l][r]=1+dp[l+1][r];\n\
    \        for(auto k=l+1;k<r;++k) if(p[l]==p[k])\n            dp[l][r]=std::min(dp[l][r],dp[l+1][k]+dp[k][r]);\n\
    \    }\n    return dp[0][n];\n}\n// Fast dispatch intervals start at a live position;\
    \ each cell is visited and spliced once.\nstatic void large_binary_replay(const\
    \ std::string& p) {\n    auto a=equal_run_erasure_plan(p,std::string{}); assert(a\
    \ && a->kept.empty());\n    assert(a->minimum==p.size()/2+1 && a->moves.size()==a->minimum);\n\
    \    assert(minimum_equal_run_erasures(p,std::string{})==a->minimum);\n    const\
    \ auto n=p.size();\n    std::vector<std::size_t> next(n+1), prev(n+1);\n    std::vector<bool>\
    \ alive(n,true);\n    for(std::size_t i=0;i<=n;++i) { next[i]=i<n?i+1:n; prev[i]=i?i-1:n;\
    \ }\n    std::size_t deleted=0;\n    for(auto [l,r]:a->moves) {\n        assert(l<r\
    \ && r<=n && alive[l]); const auto before=prev[l];\n        std::size_t i=l;\n\
    \        while(i<r) { assert(alive[i] && p[i]==p[l]);alive[i]=false;++deleted;i=next[i];\
    \ }\n        if(before<n) next[before]=i;\n        prev[i]=before;\n    }\n  \
    \  assert(deleted==n);\n}\nint main() {\n    const auto a=exhaustive(7,2),b=exhaustive(5,3);\n\
    \    for(const auto& w:words(12,2)) {\n        auto bplan=equal_run_erasure_plan(w,std::string{});\n\
    \        assert(bplan && bplan->minimum==reference_clear(w));\n        replay(w,std::string{},*bplan);\n\
    \    }\n    for(const std::string& w:std::vector<std::string>{\"abc\",\"abacacb\"\
    ,\"ababababababababc\",\"caabccbdabcc\"}) {\n        auto cplan=equal_run_erasure_plan(w,std::string{});\n\
    \        assert(cplan && cplan->minimum==reference_clear(w)); replay(w,std::string{},*cplan);\n\
    \    }\n    std::string alternating(200000,'a');\n    for(std::size_t i=1;i<alternating.size();i+=2)\
    \ alternating[i]='b';\n    large_binary_replay(alternating);\n    alternating.pop_back();large_binary_replay(alternating);\n\
    \    const auto check=[](const std::string& p,const std::string& q,std::size_t\
    \ d) {\n        auto x=equal_run_erasure_plan(p,q);assert(x&&x->minimum==d);\n\
    \        assert(minimum_equal_run_erasures(p,q)==d);replay(p,q,*x);return *x;\n\
    \    };\n    check(\"aaaa\",\"aa\",1); // impossible under maximal-run-only rules\n\
    \    auto opt=check(\"abab\",\"b\",2); assert(opt.kept[0]==3); // earliest embedding\
    \ costs 3\n    check(\"abbba\",\"\",2);\n    check(\"abaca\",\"\",3); check(\"\
    abcddcba\",\"\",4); // Codeforces 1132F official samples\n    std::string prefix(100000,'a'),middle(100000,'b');\n\
    \    check(prefix+middle+prefix,\"\",2); // 300,000 keys, only 3 compressed runs\n\
    \    std::vector<long long> p(200004),q;\n    for(std::size_t i=0;i<p.size();++i)\
    \ p[i]=static_cast<long long>(i);\n    p.front()=std::numeric_limits<long long>::min();p.back()=std::numeric_limits<long\
    \ long>::max();\n    for(std::size_t i=0;i<p.size();++i) if(i!=7 && i!=993 &&\
    \ i!=994 && i!=135004) q.push_back(p[i]);\n    auto longplan=equal_run_erasure_plan(p,q);\n\
    \    assert(longplan && longplan->minimum==4);replay(p,q,*longplan);\n    struct\
    \ Key{int id;}; // no ordering, hashing, or native == required\n    std::vector<Key>\
    \ pp{{1},{10},{1},{20},{2}},qq{{3},{15}};\n    auto parity=[](const Key& x,const\
    \ Key& y){return (x.id&1)==(y.id&1);};\n    auto eqplan=equal_run_erasure_plan(pp,qq,parity);assert(eqplan&&eqplan->minimum==2);\n\
    \    replay(pp,qq,*eqplan,parity);\n    std::cout<<a.first+b.first<<\" whole-word\
    \ BFS comparisons; \"<<a.second+b.second<<\" shortest witnesses replayed\\n\"\
    ;\n}\n"
  code: "#include \"../daily/algorithm/EqualRunErasure.hpp\"\n#include <cassert>\n\
    #include <cctype>\n#include <iostream>\n#include <map>\n#include <set>\n#include\
    \ <string>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    \nstatic std::vector<std::string> words(int n,int alphabet) {\n    std::vector<std::string>\
    \ out{\"\"}; std::size_t a=0,b=1;\n    for(int k=0;k<n;++k) {\n        for(std::size_t\
    \ i=a;i<b;++i) for(int c=0;c<alphabet;++c)\n            out.push_back(out[i]+static_cast<char>('a'+c));\n\
    \        a=b; b=out.size();\n    }\n    return out;\n}\n// Independent literal\
    \ BFS: remove any nonempty uniform substring from the current whole word.\nstatic\
    \ std::map<std::string,int> distances(const std::string& source) {\n    std::map<std::string,int>\
    \ d{{source,0}}; std::vector<std::string> queue{source};\n    for(std::size_t\
    \ i=0;i<queue.size();++i) {\n        const std::string p=queue[i]; const int nxt=d.at(p)+1;\n\
    \        for(std::size_t l=0;l<p.size();++l)\n            for(std::size_t r=l;r<p.size()\
    \ && p[r]==p[l];++r) {\n                auto q=p.substr(0,l)+p.substr(r+1);\n\
    \                if(d.emplace(q,nxt).second) queue.push_back(std::move(q));\n\
    \            }\n    }\n    return d;\n}\ntemplate<class P,class Q,class Eq=std::equal_to<>>\n\
    static void replay(const P& p,const Q& q,const EqualRunErasurePlan& plan,Eq eq={})\
    \ {\n    std::set<std::size_t> live;\n    for(std::size_t i=0;i<p.size();++i)\
    \ live.insert(live.end(),i);\n    assert(plan.minimum==plan.moves.size() && plan.kept.size()==q.size());\n\
    \    for(const auto [l,r]:plan.moves) {\n        assert(l<r && r<=p.size());\n\
    \        auto it=live.lower_bound(l); assert(it!=live.end() && *it<r);\n     \
    \   const auto first=*it;\n        while(it!=live.end() && *it<r) { assert(eq(p[first],p[*it]));\
    \ it=live.erase(it); }\n    }\n    assert(std::vector<std::size_t>(live.begin(),live.end())==plan.kept);\n\
    \    for(std::size_t i=0;i<q.size();++i) assert(eq(p[plan.kept[i]],q[i]));\n}\n\
    static std::pair<std::size_t,std::size_t> exhaustive(int n,int alphabet) {\n \
    \   auto s=words(n,alphabet);std::size_t total=0,reachable=0;\n    for(const auto&\
    \ p:s) {\n        auto d=distances(p);\n        for(const auto& q:s) {\n     \
    \       ++total;\n            const auto it=d.find(q);\n            auto c=minimum_equal_run_erasures(p,q);\
    \ auto x=equal_run_erasure_plan(p,q);\n            assert(static_cast<bool>(x)==(it!=d.end())\
    \ && static_cast<bool>(x)==static_cast<bool>(c));\n            if(x) {\n     \
    \           assert(*c==static_cast<std::size_t>(it->second) && x->minimum==*c);\n\
    \                replay(p,q,*x); ++reachable;\n            }\n        }\n    }\n\
    \    return {total,reachable};\n}\n// Uncompressed cubic DP before the binary\
    \ optimization, independently instantiated.\nstatic std::size_t reference_clear(const\
    \ std::string& p) {\n    const auto n=p.size();\n    std::vector<std::vector<std::size_t>>\
    \ dp(n+1,std::vector<std::size_t>(n+1));\n    for(std::size_t len=1;len<=n;++len)\
    \ for(std::size_t l=0;l+len<=n;++l) {\n        const auto r=l+len; dp[l][r]=1+dp[l+1][r];\n\
    \        for(auto k=l+1;k<r;++k) if(p[l]==p[k])\n            dp[l][r]=std::min(dp[l][r],dp[l+1][k]+dp[k][r]);\n\
    \    }\n    return dp[0][n];\n}\n// Fast dispatch intervals start at a live position;\
    \ each cell is visited and spliced once.\nstatic void large_binary_replay(const\
    \ std::string& p) {\n    auto a=equal_run_erasure_plan(p,std::string{}); assert(a\
    \ && a->kept.empty());\n    assert(a->minimum==p.size()/2+1 && a->moves.size()==a->minimum);\n\
    \    assert(minimum_equal_run_erasures(p,std::string{})==a->minimum);\n    const\
    \ auto n=p.size();\n    std::vector<std::size_t> next(n+1), prev(n+1);\n    std::vector<bool>\
    \ alive(n,true);\n    for(std::size_t i=0;i<=n;++i) { next[i]=i<n?i+1:n; prev[i]=i?i-1:n;\
    \ }\n    std::size_t deleted=0;\n    for(auto [l,r]:a->moves) {\n        assert(l<r\
    \ && r<=n && alive[l]); const auto before=prev[l];\n        std::size_t i=l;\n\
    \        while(i<r) { assert(alive[i] && p[i]==p[l]);alive[i]=false;++deleted;i=next[i];\
    \ }\n        if(before<n) next[before]=i;\n        prev[i]=before;\n    }\n  \
    \  assert(deleted==n);\n}\nint main() {\n    const auto a=exhaustive(7,2),b=exhaustive(5,3);\n\
    \    for(const auto& w:words(12,2)) {\n        auto bplan=equal_run_erasure_plan(w,std::string{});\n\
    \        assert(bplan && bplan->minimum==reference_clear(w));\n        replay(w,std::string{},*bplan);\n\
    \    }\n    for(const std::string& w:std::vector<std::string>{\"abc\",\"abacacb\"\
    ,\"ababababababababc\",\"caabccbdabcc\"}) {\n        auto cplan=equal_run_erasure_plan(w,std::string{});\n\
    \        assert(cplan && cplan->minimum==reference_clear(w)); replay(w,std::string{},*cplan);\n\
    \    }\n    std::string alternating(200000,'a');\n    for(std::size_t i=1;i<alternating.size();i+=2)\
    \ alternating[i]='b';\n    large_binary_replay(alternating);\n    alternating.pop_back();large_binary_replay(alternating);\n\
    \    const auto check=[](const std::string& p,const std::string& q,std::size_t\
    \ d) {\n        auto x=equal_run_erasure_plan(p,q);assert(x&&x->minimum==d);\n\
    \        assert(minimum_equal_run_erasures(p,q)==d);replay(p,q,*x);return *x;\n\
    \    };\n    check(\"aaaa\",\"aa\",1); // impossible under maximal-run-only rules\n\
    \    auto opt=check(\"abab\",\"b\",2); assert(opt.kept[0]==3); // earliest embedding\
    \ costs 3\n    check(\"abbba\",\"\",2);\n    check(\"abaca\",\"\",3); check(\"\
    abcddcba\",\"\",4); // Codeforces 1132F official samples\n    std::string prefix(100000,'a'),middle(100000,'b');\n\
    \    check(prefix+middle+prefix,\"\",2); // 300,000 keys, only 3 compressed runs\n\
    \    std::vector<long long> p(200004),q;\n    for(std::size_t i=0;i<p.size();++i)\
    \ p[i]=static_cast<long long>(i);\n    p.front()=std::numeric_limits<long long>::min();p.back()=std::numeric_limits<long\
    \ long>::max();\n    for(std::size_t i=0;i<p.size();++i) if(i!=7 && i!=993 &&\
    \ i!=994 && i!=135004) q.push_back(p[i]);\n    auto longplan=equal_run_erasure_plan(p,q);\n\
    \    assert(longplan && longplan->minimum==4);replay(p,q,*longplan);\n    struct\
    \ Key{int id;}; // no ordering, hashing, or native == required\n    std::vector<Key>\
    \ pp{{1},{10},{1},{20},{2}},qq{{3},{15}};\n    auto parity=[](const Key& x,const\
    \ Key& y){return (x.id&1)==(y.id&1);};\n    auto eqplan=equal_run_erasure_plan(pp,qq,parity);assert(eqplan&&eqplan->minimum==2);\n\
    \    replay(pp,qq,*eqplan,parity);\n    std::cout<<a.first+b.first<<\" whole-word\
    \ BFS comparisons; \"<<a.second+b.second<<\" shortest witnesses replayed\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/EqualRunErasure.hpp
  isVerificationFile: false
  path: tests/daily_equal_run_erasure.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_equal_run_erasure.cpp
layout: document
redirect_from:
- /library/tests/daily_equal_run_erasure.cpp
- /library/tests/daily_equal_run_erasure.cpp.html
title: tests/daily_equal_run_erasure.cpp
---
