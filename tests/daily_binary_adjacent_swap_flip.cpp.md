---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BinaryAdjacentSwapFlip.hpp
    title: "\u4E8C\u9032\u5217\u3092\u96A3\u63A5\u4EA4\u63DB\u3068 1 \u70B9\u53CD\u8EE2\
      \u3067\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u8CBB\u7528"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BinaryAdjacentSwapFlip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryAdjacentSwapFlip.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BinaryAdjacentSwapFlipPlan\
    \ {\n    struct Slide { std::size_t from, to; }; // slide this one through neighboring\
    \ zeroes\n    std::uint64_t cost = 0;\n    // Execute in this order: turn_off,\
    \ slides in recorded order, turn_on.\n    std::vector<std::size_t> turn_off, turn_on;\n\
    \    std::vector<Slide> slides;\n};\n\nnamespace binary_adjacent_swap_flip_detail\
    \ {\nusing U = std::uint64_t;\nusing I = std::int64_t;\ninline int delta(char\
    \ p, char q) { return (p=='1')-(q=='1'); }\ninline U mag(I x) { return x<0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\ninline void pay(U& sum, U units, U price) {\n    if\
    \ (price && units > (std::numeric_limits<U>::max()-sum)/price)\n        throw\
    \ std::overflow_error(\"optimal binary swap/flip cost exceeds uint64_t\");\n \
    \   sum += units*price;\n}\n\nstruct Mass {\n    U lo=0;\n    unsigned hi=0; //\
    \ at most 3: total slope mass never exceeds 2*A+2*B\n    void add(U x) { const\
    \ U old=lo; lo+=x; hi+=lo<old; }\n    void sub(U x) { hi-=lo<x; lo-=x; } // precondition:\
    \ total >= x\n};\nstruct Slopes {\n    std::deque<Mass> bucket{Mass{}};\n    I\
    \ first=0,last=0;\n    explicit Slopes(U b) { bucket.front().add(b); bucket.front().add(b);\
    \ }\n    void insert(I c,U a) {\n        // The previous c still has positive\
    \ mass. The new c differs by at\n        // most one: the active coordinates form\
    \ a contiguous interval.\n        if (c<first) { --first;bucket.emplace_front();\
    \ }\n        if (c>last) { ++last;bucket.emplace_back(); }\n        auto& m=bucket[static_cast<std::size_t>(c-first)];\n\
    \        m.add(a);m.add(a);\n    }\n    template<bool Left> I trim(U amount) {\n\
    \        for (;;) {\n            auto& m=Left?bucket.front():bucket.back();\n\
    \            I key=Left?first:last;\n            if (m.hi || m.lo>amount) { m.sub(amount);return\
    \ key; }\n            amount-=m.lo;\n            if constexpr (Left) { bucket.pop_front();++first;\
    \ }\n            else { bucket.pop_back();--last; }\n            if (!amount)return\
    \ key;\n        }\n    }\n};\n\ninline void slides(BinaryAdjacentSwapFlipPlan&\
    \ h,std::string_view p,std::string_view q) {\n    std::vector<std::size_t> from,\
    \ to;\n    std::size_t off=0,on=0;\n    for (std::size_t i=0;i<p.size();++i) {\n\
    \        if (off<h.turn_off.size() && h.turn_off[off]==i) ++off;\n        else\
    \ if (p[i]=='1') from.push_back(i);\n        if (on<h.turn_on.size() && h.turn_on[on]==i)\
    \ ++on;\n        else if (q[i]=='1') to.push_back(i);\n    }\n    // Match surviving\
    \ ones by rank, without crossing. Complete all left\n    // movers from left to\
    \ right, then all right movers from right to left.\n    for (std::size_t j=0;j<from.size();++j)\n\
    \        if (from[j]>to[j]) h.slides.push_back({from[j],to[j]});\n    for (std::size_t\
    \ j=from.size();j--;)\n        if (from[j]<to[j]) h.slides.push_back({from[j],to[j]});\n\
    }\n\ntemplate<bool Witness>\nstd::optional<BinaryAdjacentSwapFlipPlan> solve(std::string_view\
    \ p, std::string_view q,U a,U b) {\n    const auto n=p.size();\n    if (n!=q.size())\
    \ return std::nullopt;\n    if (n>static_cast<U>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"binary string exceeds signed coordinate range\"\
    );\n    I imbalance=0;\n    std::size_t mismatch=0;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        if ((p[i]!='0' && p[i]!='1') || (q[i]!='0' && q[i]!='1')) return\
    \ std::nullopt;\n        imbalance+=delta(p[i],q[i]); mismatch+=p[i]!=q[i];\n\
    \    }\n    BinaryAdjacentSwapFlipPlan h;\n    if (!mismatch) return h;\n    if\
    \ (a/2>=b) { // one swap can be replaced by two flips\n        pay(h.cost,mismatch,b);\n\
    \        if constexpr (Witness)\n            for (std::size_t i=0;i<n;++i) if\
    \ (p[i]!=q[i])\n                (p[i]=='1' ? h.turn_off : h.turn_on).push_back(i);\n\
    \        return h;\n    }\n    if (!a) {\n        pay(h.cost,mag(imbalance),b);\n\
    \        if constexpr (Witness) {\n            for (std::size_t i=0;i<n && imbalance;++i)\
    \ {\n                if (imbalance>0 && delta(p[i],q[i])==1) { h.turn_off.push_back(i);\
    \ --imbalance; }\n                if (imbalance<0 && delta(p[i],q[i])==-1) { h.turn_on.push_back(i);\
    \ ++imbalance; }\n            }\n            slides(h,p,q);\n        }\n     \
    \   return h;\n    }\n\n    // c_i = prefix source-minus-target. Let y_i be the\
    \ cumulative net\n    // deletions. With endpoints y_-1=0,y_(n-1)=c_(n-1), minimize\n\
    \    // a*sum_{i<n-1}|c_i-y_i| + b*sum_i|y_i-y_(i-1)|.\n    std::vector<std::pair<I,I>>\
    \ bounds; bounds.reserve(n-1);\n    Slopes mass(b);\n    I c=0;\n    for (std::size_t\
    \ i=0;i+1<n;++i) {\n        c+=delta(p[i],q[i]);\n        mass.insert(c,a);\n\
    \        const auto low=mass.trim<true>(a), high=mass.trim<false>(a);\n      \
    \  bounds.emplace_back(low,high);\n    }\n    std::vector<I> z;\n    if constexpr\
    \ (Witness) z.resize(n);\n    I y=imbalance; c=imbalance;\n    for (std::size_t\
    \ i=n;i--;) {\n        const I prev=i ? std::clamp(y,bounds[i-1].first,bounds[i-1].second)\
    \ : 0;\n        pay(h.cost,mag(y-prev),b);\n        pay(h.cost,mag(c-y),a); //\
    \ final edge is zero\n        if constexpr (Witness) z[i]=y-prev;\n        y=prev;\
    \ c-=delta(p[i],q[i]);\n    }\n    if constexpr (Witness) {\n        // Sorted\
    \ real and virtual supply/demand endpoints. n is virtual:\n        // same ordering\
    \ as the position where the sentinel is inserted.\n        // Sum of virtual multiplicities\
    \ <= mismatch since b>0 and flipping\n        // all mismatches costs b*mismatch.\n\
    \        std::vector<std::size_t> supply,demand;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            const auto d=delta(p[i],q[i]);\n            if (d>0) supply.push_back(i);\n\
    \            if (d<0) demand.push_back(i);\n            auto& virt=z[i]>0?demand:supply;\n\
    \            virt.insert(virt.end(),static_cast<std::size_t>(mag(z[i])),n);\n\
    \        }\n        for (std::size_t j=0;j<supply.size();++j) {\n            if\
    \ (supply[j]!=n && demand[j]==n) h.turn_off.push_back(supply[j]);\n          \
    \  if (supply[j]==n && demand[j]!=n) h.turn_on.push_back(demand[j]);\n       \
    \ }\n        slides(h,p,q);\n    }\n    return h;\n}\n} // namespace binary_adjacent_swap_flip_detail\n\
    \ninline std::optional<std::uint64_t> binary_adjacent_swap_flip_cost(\n      \
    \  std::string_view p,std::string_view q,std::uint64_t swap_price,std::uint64_t\
    \ flip_price) {\n    auto h=binary_adjacent_swap_flip_detail::solve<false>(p,q,swap_price,flip_price);\n\
    \    if (!h) return std::nullopt;\n    return h->cost;\n}\ninline std::optional<BinaryAdjacentSwapFlipPlan>\
    \ binary_adjacent_swap_flip_plan(\n        std::string_view p,std::string_view\
    \ q,std::uint64_t swap_price,std::uint64_t flip_price) {\n    return binary_adjacent_swap_flip_detail::solve<true>(p,q,swap_price,flip_price);\n\
    }\n} // namespace eez::daily\n#line 3 \"tests/daily_binary_adjacent_swap_flip.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_binary_adjacent_swap_flip.cpp\"\n\
    #include <functional>\n#include <iostream>\n#line 8 \"tests/daily_binary_adjacent_swap_flip.cpp\"\
    \n#include <queue>\n#include <random>\n#include <set>\n#include <string>\n#line\
    \ 13 \"tests/daily_binary_adjacent_swap_flip.cpp\"\n\nnamespace {\nnamespace d=eez::daily;\n\
    using U=std::uint64_t;\nusing Plan=d::BinaryAdjacentSwapFlipPlan;\nstd::size_t\
    \ checks=0,steps=0;\nstd::string word(unsigned v,unsigned n) {\n    std::string\
    \ s(n,'0');\n    for (unsigned i=0;i<n;++i) if ((v>>i)&1U) s[i]='1';\n    return\
    \ s;\n}\nstd::vector<U> oracle(unsigned p,unsigned n,U a,U b) {\n    using Edge=std::pair<U,unsigned>;\n\
    \    std::vector<U> dist(1U<<n,std::numeric_limits<U>::max());\n    std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>>\
    \ queue;\n    queue.emplace(0,p);dist[p]=0;\n    while (!queue.empty()) {\n  \
    \      const auto [cost,state]=queue.top();queue.pop();\n        if (cost!=dist[state])continue;\n\
    \        auto go=[&](unsigned v,U w) { if(cost+w<dist[v]) {\n            dist[v]=cost+w;queue.emplace(dist[v],v);\n\
    \        }};\n        for(unsigned i=0;i<n;++i) {\n            go(state^(1U<<i),b);\n\
    \            if(i+1<n && (((state>>i)^(state>>(i+1)))&1U)) go(state^(3U<<i),a);\n\
    \        }\n    }\n    return dist;\n}\nvoid literal(std::string p,const std::string&\
    \ q,const Plan& h,U a,U b) {\n    U paid=0;\n    for(auto i:h.turn_off) { assert(i<p.size()\
    \ && p[i]=='1');p[i]='0';paid+=b; }\n    for(auto [from,to]:h.slides) {\n    \
    \    assert(from<p.size() && to<p.size() && from!=to);\n        while(from!=to)\
    \ {\n            auto next=to<from?from-1:from+1;\n            assert(p[from]=='1'&&p[next]=='0');\n\
    \            std::swap(p[from],p[next]);paid+=a;++steps;from=next;\n        }\n\
    \    }\n    for(auto i:h.turn_on) { assert(i<p.size() && p[i]=='0');p[i]='1';paid+=b;\
    \ }\n    assert(paid==h.cost && p==q);\n}\nvoid expected(const std::string& p,const\
    \ std::string& q,U a,U b,U answer) {\n    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b);\n\
    \    assert(h && h->cost==answer);\n    assert(d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);\n\
    \    literal(p,q,*h,a,b);\n    ++checks;\n}\nvoid big(std::string p,const std::string&\
    \ q,U a,U b,U answer) {\n    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b).value();\n\
    \    assert(h.cost==answer&&d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);\n\
    \    std::set<std::size_t> alive;\n    for(std::size_t i=0;i<p.size();++i)if(p[i]=='1')alive.insert(i);\n\
    \    U paid=0;\n    for(auto i:h.turn_off){ assert(alive.erase(i)==1);paid+=b;\
    \ }\n    for(auto [from,to]:h.slides){\n        auto it=alive.lower_bound(std::min(from,to));\n\
    \        assert(it!=alive.end() && *it==from);\n        it=alive.erase(it);\n\
    \        assert(it==alive.end() || *it>std::max(from,to));\n        assert(alive.insert(to).second);\n\
    \        paid+=a*(std::max(from,to)-std::min(from,to));\n    }\n    for(auto i:h.turn_on){\
    \ assert(alive.insert(i).second);paid+=b; }\n    assert(paid==answer);\n    for(std::size_t\
    \ i=0;i<q.size();++i)assert(alive.contains(i)==(q[i]=='1'));\n}\n}\n\nint main()\
    \ {\n    for(unsigned n=0;n<=7;++n) for(auto [a,b]:std::vector<std::pair<U,U>>{\n\
    \            {0,0},{0,3},{3,0},{1,1},{1,20},{2,1},{3,2},{4,7},{9,1}}) {\n    \
    \    unsigned count=1U<<n;\n        for(unsigned p=0;p<count;++p) {\n        \
    \    auto dist=oracle(p,n,a,b);const auto src=word(p,n);\n            for(unsigned\
    \ q=0;q<count;++q)expected(src,word(q,n),a,b,dist[q]);\n        }\n    }\n   \
    \ const U max=std::numeric_limits<U>::max();\n    expected(\"001\",\"100\",max/2,max,2*(max/2));\n\
    \    expected(\"000\",\"101\",max,max/2,2*(max/2));\n    expected(\"01\",\"10\"\
    ,max,max,max);\n    expected(\"0\",\"1\",max,max,max);\n    for(auto [a,b]:std::vector<std::pair<U,U>>{{0,max},{max,max},{max-1,max}})\
    \ {\n        for(bool witness:{false,true}) {\n            bool bad=false;\n \
    \           try {\n                if(witness)(void)d::binary_adjacent_swap_flip_plan(\"\
    000\",\"111\",a,b);\n                else (void)d::binary_adjacent_swap_flip_cost(\"\
    000\",\"111\",a,b);\n            } catch(const std::overflow_error&) {bad=true;}\n\
    \            assert(bad);\n        }\n    }\n    assert(!d::binary_adjacent_swap_flip_cost(\"\
    01\",\"1\",0,0));\n    assert(!d::binary_adjacent_swap_flip_plan(\"2\",\"2\",1,1));\n\
    \    assert(!d::binary_adjacent_swap_flip_plan(\"0\",\"a\",1,1));\n    constexpr\
    \ std::size_t m=100000;\n    const std::string zero(m,'0'),one(m,'1');\n    //\
    \ Both left and right directions, including 10^10 real unit swaps.\n    big(one+zero,zero+one,1,max,U(m)*m);\n\
    \    big(zero+one,one+zero,1,max,U(m)*m);\n    // Sending t closest ones across\
    \ the boundary costs t^2 swaps plus\n    // 2*(m-t) flips. The minimum at these\
    \ prices is attained at t=50.\n    big(one+zero,zero+one,1,50,2500+2*(m-50)*50);\n\
    \    big(one+zero,zero+one,0,50,0);\n    std::string p(2*m,'0'),q=p;\n    for(std::size_t\
    \ i=0;i<2*m;++i) (i%2?p:q)[i]='1';\n    big(p,q,1,19,m);\n    std::cout<<checks<<\"\
    \ Dijkstra/edge checks, \"<<steps<<\" individual adjacent swaps; 5 N=200000 compressed\
    \ replays passed\\n\";\n}\n"
  code: "#include \"../daily/string/BinaryAdjacentSwapFlip.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <functional>\n#include <iostream>\n\
    #include <limits>\n#include <queue>\n#include <random>\n#include <set>\n#include\
    \ <string>\n#include <vector>\n\nnamespace {\nnamespace d=eez::daily;\nusing U=std::uint64_t;\n\
    using Plan=d::BinaryAdjacentSwapFlipPlan;\nstd::size_t checks=0,steps=0;\nstd::string\
    \ word(unsigned v,unsigned n) {\n    std::string s(n,'0');\n    for (unsigned\
    \ i=0;i<n;++i) if ((v>>i)&1U) s[i]='1';\n    return s;\n}\nstd::vector<U> oracle(unsigned\
    \ p,unsigned n,U a,U b) {\n    using Edge=std::pair<U,unsigned>;\n    std::vector<U>\
    \ dist(1U<<n,std::numeric_limits<U>::max());\n    std::priority_queue<Edge,std::vector<Edge>,std::greater<Edge>>\
    \ queue;\n    queue.emplace(0,p);dist[p]=0;\n    while (!queue.empty()) {\n  \
    \      const auto [cost,state]=queue.top();queue.pop();\n        if (cost!=dist[state])continue;\n\
    \        auto go=[&](unsigned v,U w) { if(cost+w<dist[v]) {\n            dist[v]=cost+w;queue.emplace(dist[v],v);\n\
    \        }};\n        for(unsigned i=0;i<n;++i) {\n            go(state^(1U<<i),b);\n\
    \            if(i+1<n && (((state>>i)^(state>>(i+1)))&1U)) go(state^(3U<<i),a);\n\
    \        }\n    }\n    return dist;\n}\nvoid literal(std::string p,const std::string&\
    \ q,const Plan& h,U a,U b) {\n    U paid=0;\n    for(auto i:h.turn_off) { assert(i<p.size()\
    \ && p[i]=='1');p[i]='0';paid+=b; }\n    for(auto [from,to]:h.slides) {\n    \
    \    assert(from<p.size() && to<p.size() && from!=to);\n        while(from!=to)\
    \ {\n            auto next=to<from?from-1:from+1;\n            assert(p[from]=='1'&&p[next]=='0');\n\
    \            std::swap(p[from],p[next]);paid+=a;++steps;from=next;\n        }\n\
    \    }\n    for(auto i:h.turn_on) { assert(i<p.size() && p[i]=='0');p[i]='1';paid+=b;\
    \ }\n    assert(paid==h.cost && p==q);\n}\nvoid expected(const std::string& p,const\
    \ std::string& q,U a,U b,U answer) {\n    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b);\n\
    \    assert(h && h->cost==answer);\n    assert(d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);\n\
    \    literal(p,q,*h,a,b);\n    ++checks;\n}\nvoid big(std::string p,const std::string&\
    \ q,U a,U b,U answer) {\n    auto h=d::binary_adjacent_swap_flip_plan(p,q,a,b).value();\n\
    \    assert(h.cost==answer&&d::binary_adjacent_swap_flip_cost(p,q,a,b)==answer);\n\
    \    std::set<std::size_t> alive;\n    for(std::size_t i=0;i<p.size();++i)if(p[i]=='1')alive.insert(i);\n\
    \    U paid=0;\n    for(auto i:h.turn_off){ assert(alive.erase(i)==1);paid+=b;\
    \ }\n    for(auto [from,to]:h.slides){\n        auto it=alive.lower_bound(std::min(from,to));\n\
    \        assert(it!=alive.end() && *it==from);\n        it=alive.erase(it);\n\
    \        assert(it==alive.end() || *it>std::max(from,to));\n        assert(alive.insert(to).second);\n\
    \        paid+=a*(std::max(from,to)-std::min(from,to));\n    }\n    for(auto i:h.turn_on){\
    \ assert(alive.insert(i).second);paid+=b; }\n    assert(paid==answer);\n    for(std::size_t\
    \ i=0;i<q.size();++i)assert(alive.contains(i)==(q[i]=='1'));\n}\n}\n\nint main()\
    \ {\n    for(unsigned n=0;n<=7;++n) for(auto [a,b]:std::vector<std::pair<U,U>>{\n\
    \            {0,0},{0,3},{3,0},{1,1},{1,20},{2,1},{3,2},{4,7},{9,1}}) {\n    \
    \    unsigned count=1U<<n;\n        for(unsigned p=0;p<count;++p) {\n        \
    \    auto dist=oracle(p,n,a,b);const auto src=word(p,n);\n            for(unsigned\
    \ q=0;q<count;++q)expected(src,word(q,n),a,b,dist[q]);\n        }\n    }\n   \
    \ const U max=std::numeric_limits<U>::max();\n    expected(\"001\",\"100\",max/2,max,2*(max/2));\n\
    \    expected(\"000\",\"101\",max,max/2,2*(max/2));\n    expected(\"01\",\"10\"\
    ,max,max,max);\n    expected(\"0\",\"1\",max,max,max);\n    for(auto [a,b]:std::vector<std::pair<U,U>>{{0,max},{max,max},{max-1,max}})\
    \ {\n        for(bool witness:{false,true}) {\n            bool bad=false;\n \
    \           try {\n                if(witness)(void)d::binary_adjacent_swap_flip_plan(\"\
    000\",\"111\",a,b);\n                else (void)d::binary_adjacent_swap_flip_cost(\"\
    000\",\"111\",a,b);\n            } catch(const std::overflow_error&) {bad=true;}\n\
    \            assert(bad);\n        }\n    }\n    assert(!d::binary_adjacent_swap_flip_cost(\"\
    01\",\"1\",0,0));\n    assert(!d::binary_adjacent_swap_flip_plan(\"2\",\"2\",1,1));\n\
    \    assert(!d::binary_adjacent_swap_flip_plan(\"0\",\"a\",1,1));\n    constexpr\
    \ std::size_t m=100000;\n    const std::string zero(m,'0'),one(m,'1');\n    //\
    \ Both left and right directions, including 10^10 real unit swaps.\n    big(one+zero,zero+one,1,max,U(m)*m);\n\
    \    big(zero+one,one+zero,1,max,U(m)*m);\n    // Sending t closest ones across\
    \ the boundary costs t^2 swaps plus\n    // 2*(m-t) flips. The minimum at these\
    \ prices is attained at t=50.\n    big(one+zero,zero+one,1,50,2500+2*(m-50)*50);\n\
    \    big(one+zero,zero+one,0,50,0);\n    std::string p(2*m,'0'),q=p;\n    for(std::size_t\
    \ i=0;i<2*m;++i) (i%2?p:q)[i]='1';\n    big(p,q,1,19,m);\n    std::cout<<checks<<\"\
    \ Dijkstra/edge checks, \"<<steps<<\" individual adjacent swaps; 5 N=200000 compressed\
    \ replays passed\\n\";\n}\n"
  dependsOn:
  - daily/string/BinaryAdjacentSwapFlip.hpp
  isVerificationFile: false
  path: tests/daily_binary_adjacent_swap_flip.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_binary_adjacent_swap_flip.cpp
layout: document
redirect_from:
- /library/tests/daily_binary_adjacent_swap_flip.cpp
- /library/tests/daily_binary_adjacent_swap_flip.cpp.html
title: tests/daily_binary_adjacent_swap_flip.cpp
---
