---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/WeightedSlopeTrick.hpp
    title: "\u91CD\u307F\u4ED8\u304D Slope Trick\uFF08\u533A\u5206\u7DDA\u5F62\u51F8\
      \u95A2\u6570\u306E\u66F4\u65B0\u30FB\u6700\u5C0F\u5024\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/WeightedSlopeTrick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedSlopeTrick.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nclass WeightedSlopeTrick {\npublic:\n    using Coord\
    \ = long long;\n    using Mass = long long;\n    using Wide = __int128_t;\nprivate:\n\
    \    struct Node;\n    using Tree = std::unique_ptr<Node>;\n    struct Node {\n\
    \        Wide x, lo, hi, sum, lazy=0;\n        Mass mass, weight;\n        std::uint64_t\
    \ priority;\n        Tree l,r;\n        Node(Wide key,Mass w,std::uint64_t p)\n\
    \            : x(key),lo(key),hi(key),sum(key*w),mass(w),weight(w),priority(p)\
    \ {}\n    };\n    Tree left,right;\n    Wide best=0;\n    Mass used=0;\n    std::mt19937_64\
    \ rng;\n\n    static Mass mass(const Tree& t) { return t?t->mass:0; }\n    static\
    \ Wide sum(const Tree& t) { return t?t->sum:0; }\n    static void shift_tree(Tree&\
    \ t,Wide d) {\n        if (!t) return;\n        t->x+=d; t->lo+=d; t->hi+=d;\n\
    \        t->sum+=d*t->mass; t->lazy+=d;\n    }\n    static void push(Node* n)\
    \ {\n        shift_tree(n->l,n->lazy); shift_tree(n->r,n->lazy);\n        n->lazy=0;\n\
    \    }\n    static void pull(Tree& t) {\n        t->mass=t->weight+mass(t->l)+mass(t->r);\n\
    \        t->sum=t->x*t->weight+sum(t->l)+sum(t->r);\n        t->lo=t->l?t->l->lo:t->x;\n\
    \        t->hi=t->r?t->r->hi:t->x;\n    }\n    static Tree merge(Tree a,Tree b)\
    \ {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->priority>b->priority)\
    \ {\n            push(a.get()); a->r=merge(std::move(a->r),std::move(b)); pull(a);\n\
    \            return a;\n        }\n        push(b.get()); b->l=merge(std::move(a),std::move(b->l));\
    \ pull(b);\n        return b;\n    }\n    void put(Tree& t,Wide x,Mass w) {\n\
    \        if (!w) return;\n        if (!t) { t=std::make_unique<Node>(x,w,rng());\
    \ return; }\n        push(t.get());\n        if (x==t->x) t->weight+=w;\n    \
    \    else if (x<t->x) {\n            put(t->l,x,w);\n            if (t->l->priority>t->priority)\
    \ {\n                auto p=std::move(t->l);\n                t->l=std::move(p->r);\
    \ pull(t);\n                p->r=std::move(t); t=std::move(p);\n            }\n\
    \        } else {\n            put(t->r,x,w);\n            if (t->r->priority>t->priority)\
    \ {\n                auto p=std::move(t->r);\n                t->r=std::move(p->l);\
    \ pull(t);\n                p->l=std::move(t); t=std::move(p);\n            }\n\
    \        }\n        pull(t);\n    }\n    static std::pair<Tree,Tree> split_key(Tree\
    \ t,Wide x,bool inclusive) {\n        if (!t) return {};\n        push(t.get());\n\
    \        if (t->x<x || (inclusive && t->x==x)) {\n            auto [a,b]=split_key(std::move(t->r),x,inclusive);\n\
    \            t->r=std::move(a); pull(t);\n            return {std::move(t),std::move(b)};\n\
    \        }\n        auto [a,b]=split_key(std::move(t->l),x,inclusive);\n     \
    \   t->l=std::move(b); pull(t);\n        return {std::move(a),std::move(t)};\n\
    \    }\n    // Cut after the first k copies by mass. The boundary key may be split.\n\
    \    std::pair<Tree,Tree> split(Tree t,Mass k) {\n        if (k==0) return {nullptr,std::move(t)};\n\
    \        if (k==mass(t)) return {std::move(t),nullptr};\n        Node* p=t.get();\n\
    \        for (;;) {\n            push(p);\n            const Wide x=p->x;\n  \
    \          const Mass l=mass(p->l), w=p->weight;\n            if (k<l) p=p->l.get();\n\
    \            else if (k>l+w) { k-=l+w; p=p->r.get(); }\n            else {\n \
    \               if (k==l) return split_key(std::move(t),x,false);\n          \
    \      if (k==l+w) return split_key(std::move(t),x,true);\n                auto\
    \ [a,rest]=split_key(std::move(t),x,false);\n                auto [old,b]=split_key(std::move(rest),x,true);\n\
    \                auto first=std::make_unique<Node>(x,k-l,rng());\n           \
    \     auto last=std::make_unique<Node>(x,w-(k-l),rng());\n                return\
    \ {merge(std::move(a),std::move(first)),\n                        merge(std::move(last),std::move(b))};\n\
    \            }\n        }\n    }\n    using Aggregate=std::pair<Mass,Wide>;\n\
    \    static Aggregate prefix(const Tree& t,Wide x,bool inclusive,Wide offset=0)\
    \ {\n        if (!t) return {0,0};\n        const Wide key=t->x+offset, child_offset=offset+t->lazy;\n\
    \        if (key>x || (!inclusive && key==x))\n            return prefix(t->l,x,inclusive,child_offset);\n\
    \        auto [m,s]=prefix(t->r,x,inclusive,child_offset);\n        const Mass\
    \ lm=mass(t->l);\n        return {m+lm+t->weight,s+(sum(t->l)+child_offset*lm)+key*t->weight};\n\
    \    }\n    Tree join(Tree a,Tree b) {\n        if (!a || !b || a->hi<b->lo) return\
    \ merge(std::move(a),std::move(b));\n        const Wide x=a->hi; // equality at\
    \ the boundary\n        const Mass before=prefix(a,x,false).first, first=prefix(b,x,true).first;\n\
    \        auto [al,ar]=split(std::move(a),before);\n        auto [bl,br]=split(std::move(b),first);\n\
    \        ar->weight+=bl->weight;\n        ar->priority=rng(); pull(ar);\n    \
    \    return merge(merge(std::move(al),std::move(ar)),std::move(br));\n    }\n\
    \    void reserve_mass(Mass w,Mass times) {\n        if (w<0) throw std::invalid_argument(\"\
    negative hinge mass\");\n        if (w>(std::numeric_limits<Mass>::max()-used)/times)\n\
    \            throw std::overflow_error(\"cumulative hinge mass\");\n        used+=w*times;\n\
    \    }\n    void add_left_impl(Coord a,Mass w) {\n        const Mass taken=std::min(w,prefix(right,a,false).first);\n\
    \        auto [moved,remain]=split(std::move(right),taken);\n        best+=Wide(a)*taken-sum(moved);\n\
    \        right=std::move(remain);\n        left=join(std::move(left),std::move(moved));\n\
    \        put(left,a,w-taken); put(right,a,taken);\n    }\n    void add_right_impl(Coord\
    \ a,Mass w) {\n        const Mass taken=std::min(w,mass(left)-prefix(left,a,true).first);\n\
    \        const Mass kept=mass(left)-taken;\n        auto [remain,moved]=split(std::move(left),kept);\n\
    \        best+=sum(moved)-Wide(a)*taken;\n        left=std::move(remain);\n  \
    \      right=join(std::move(moved),std::move(right));\n        put(right,a,w-taken);\
    \ put(left,a,taken);\n    }\n    static void check_shift(const Tree& t,Coord dx)\
    \ {\n        if (t && (t->lo+dx<std::numeric_limits<Coord>::min() ||\n       \
    \           t->hi+dx>std::numeric_limits<Coord>::max()))\n            throw std::overflow_error(\"\
    breakpoint coordinate\");\n    }\npublic:\n    explicit WeightedSlopeTrick(std::uint64_t\
    \ seed=std::random_device{}()) : rng(seed) {}\n    void add_left(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_left_impl(a,w); }\n    void add_right(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_right_impl(a,w); }\n    void add_abs(Coord a,Mass\
    \ w=1) {\n        reserve_mass(w,2); add_left_impl(a,w); add_right_impl(a,w);\n\
    \    }\n    // f_new(x)=min f(y) on [x-hi,x-lo].\n    void shift(Coord lo,Coord\
    \ hi) {\n        if (lo>hi) throw std::invalid_argument(\"inverted shift\");\n\
    \        check_shift(left,lo); check_shift(right,hi);\n        shift_tree(left,lo);\
    \ shift_tree(right,hi);\n    }\n    void clear_left() { left.reset(); }\n    void\
    \ clear_right() { right.reset(); }\n    Wide minimum() const { return best; }\n\
    \    std::pair<std::optional<Coord>,std::optional<Coord>> minimizers() const {\n\
    \        std::optional<Coord> lo,hi;\n        if (left) lo=Coord(left->hi);\n\
    \        if (right) hi=Coord(right->lo);\n        return {lo,hi};\n    }\n   \
    \ Wide evaluate(Coord x) const {\n        auto [ml,sl]=prefix(left,x,true);\n\
    \        auto [mr,sr]=prefix(right,x,false);\n        const Wide a=(sum(left)-sl)-Wide(x)*(mass(left)-ml),\
    \ b=Wide(x)*mr-sr;\n        Wide value;\n        if (__builtin_add_overflow(best,a,&value)\
    \ ||\n            __builtin_add_overflow(value,b,&value))\n            throw std::overflow_error(\"\
    evaluated slope trick value\");\n        return value;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/weighted_slope_trick.cpp\"\n\n#line 4 \"tests/weighted_slope_trick.cpp\"\
    \n#include <cassert>\n#include <climits>\n#line 7 \"tests/weighted_slope_trick.cpp\"\
    \n#include <vector>\n\nusing ST=eez::daily::WeightedSlopeTrick;\nusing W=ST::Wide;\n\
    \nint main() {\n    std::mt19937 rng(781621);\n    constexpr int radius=180;\n\
    \    for (int t=0;t<400;++t) {\n        ST batched(t), units(t+1);\n        std::vector<long\
    \ long> dp(2*radius+1);\n        for (int q=0;q<30;++q) {\n            int type=rng()%6,\
    \ a=int(rng()%25)-12, w=rng()%6;\n            if (type<3) {\n                auto\
    \ add=[&](ST& s,int weight) {\n                    if(type==0) s.add_left(a,weight);\n\
    \                    if(type==1) s.add_right(a,weight);\n                    if(type==2)\
    \ s.add_abs(a,weight);\n                };\n                add(batched,w);\n\
    \                for(int i=0;i<w;++i) add(units,1);\n                for(int x=-radius;x<=radius;++x)\n\
    \                    dp[x+radius]+=w*(type==0?std::max(a-x,0):type==1?std::max(x-a,0):std::abs(a-x));\n\
    \            } else {\n                int lo=int(rng()%7)-3, hi=int(rng()%7)-3;\n\
    \                if(lo>hi) std::swap(lo,hi);\n                auto new_dp=dp;\n\
    \                for(int x=-radius;x<=radius;++x) {\n                    if(type==3)\
    \ {\n                        int l=std::clamp(x-hi,-radius,radius)+radius;\n \
    \                       int r=std::clamp(x-lo,-radius,radius)+radius;\n      \
    \                  new_dp[x+radius]=*std::min_element(dp.begin()+l,dp.begin()+r+1);\n\
    \                    } else if(type==4)\n                        new_dp[x+radius]=*std::min_element(dp.begin()+x+radius,dp.end());\n\
    \                    else\n                        new_dp[x+radius]=*std::min_element(dp.begin(),dp.begin()+x+radius+1);\n\
    \                }\n                dp=std::move(new_dp);\n                if(type==3)\
    \ { batched.shift(lo,hi); units.shift(lo,hi); }\n                if(type==4) {\
    \ batched.clear_left(); units.clear_left(); }\n                if(type==5) { batched.clear_right();\
    \ units.clear_right(); }\n            }\n            long long best=LLONG_MAX;\n\
    \            int first=101,last=-101;\n            for(int x=-85;x<=85;++x) {\n\
    \                auto v=dp[x+radius];\n                assert(batched.evaluate(x)==v\
    \ && units.evaluate(x)==v);\n                if(v<best) { best=v; first=x; }\n\
    \                if(v==best) last=x;\n            }\n            assert(batched.minimum()==best\
    \ && units.minimum()==best);\n            auto [lo,hi]=batched.minimizers();\n\
    \            if(first>-85) assert(lo==first);\n            if(last<85) assert(hi==last);\n\
    \        }\n    }\n    ST extreme(1);\n    extreme.add_left(LLONG_MAX,LLONG_MAX-1);\n\
    \    extreme.add_right(LLONG_MIN);\n    assert(extreme.minimum()==W(LLONG_MAX)-LLONG_MIN);\n\
    \    assert(extreme.evaluate(LLONG_MIN)==W(LLONG_MAX-1)*(W(LLONG_MAX)-LLONG_MIN));\n\
    \    bool rejected=false;\n    try { extreme.shift(0,1); } catch(const std::overflow_error&)\
    \ { rejected=true; }\n    assert(rejected && extreme.minimizers().first==LLONG_MAX);\n\
    \    // A pending lazy tag can exceed long long even when each shifted\n    //\
    \ breakpoint and each operation's shift are individually representable.\n    ST\
    \ lazy(3);\n    lazy.add_left(LLONG_MIN, LLONG_MAX-2);\n    lazy.add_left(LLONG_MIN+1,\
    \ 1);\n    lazy.add_left(LLONG_MIN+2, 1);\n    lazy.shift(LLONG_MAX, LLONG_MAX);\n\
    \    lazy.shift(LLONG_MAX-1, LLONG_MAX-1);\n    assert(lazy.minimizers().first==LLONG_MAX);\n\
    \    assert(lazy.evaluate(LLONG_MAX-1)==1);\n    assert(lazy.evaluate(LLONG_MIN)==W(LLONG_MAX-2)*(W(LLONG_MAX)-2-LLONG_MIN)\n\
    \           +(W(LLONG_MAX)-1-LLONG_MIN)+(W(LLONG_MAX)-LLONG_MIN));\n    ST large(2);\n\
    \    for(int i=0;i<16000;++i) large.add_abs(i-8000,1000000000);\n    assert(large.minimum()==W(64000000)*1000000000);\n\
    \    large.clear_left(); large.clear_right();\n    assert(!large.minimizers().first\
    \ && !large.minimizers().second);\n    assert(large.evaluate(LLONG_MIN)==large.minimum());\n\
    \    ST moved(std::move(large));\n    assert(moved.minimum()==W(64000000)*1000000000);\n\
    }\n"
  code: "#include \"../daily/optimization/WeightedSlopeTrick.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <random>\n#include <vector>\n\
    \nusing ST=eez::daily::WeightedSlopeTrick;\nusing W=ST::Wide;\n\nint main() {\n\
    \    std::mt19937 rng(781621);\n    constexpr int radius=180;\n    for (int t=0;t<400;++t)\
    \ {\n        ST batched(t), units(t+1);\n        std::vector<long long> dp(2*radius+1);\n\
    \        for (int q=0;q<30;++q) {\n            int type=rng()%6, a=int(rng()%25)-12,\
    \ w=rng()%6;\n            if (type<3) {\n                auto add=[&](ST& s,int\
    \ weight) {\n                    if(type==0) s.add_left(a,weight);\n         \
    \           if(type==1) s.add_right(a,weight);\n                    if(type==2)\
    \ s.add_abs(a,weight);\n                };\n                add(batched,w);\n\
    \                for(int i=0;i<w;++i) add(units,1);\n                for(int x=-radius;x<=radius;++x)\n\
    \                    dp[x+radius]+=w*(type==0?std::max(a-x,0):type==1?std::max(x-a,0):std::abs(a-x));\n\
    \            } else {\n                int lo=int(rng()%7)-3, hi=int(rng()%7)-3;\n\
    \                if(lo>hi) std::swap(lo,hi);\n                auto new_dp=dp;\n\
    \                for(int x=-radius;x<=radius;++x) {\n                    if(type==3)\
    \ {\n                        int l=std::clamp(x-hi,-radius,radius)+radius;\n \
    \                       int r=std::clamp(x-lo,-radius,radius)+radius;\n      \
    \                  new_dp[x+radius]=*std::min_element(dp.begin()+l,dp.begin()+r+1);\n\
    \                    } else if(type==4)\n                        new_dp[x+radius]=*std::min_element(dp.begin()+x+radius,dp.end());\n\
    \                    else\n                        new_dp[x+radius]=*std::min_element(dp.begin(),dp.begin()+x+radius+1);\n\
    \                }\n                dp=std::move(new_dp);\n                if(type==3)\
    \ { batched.shift(lo,hi); units.shift(lo,hi); }\n                if(type==4) {\
    \ batched.clear_left(); units.clear_left(); }\n                if(type==5) { batched.clear_right();\
    \ units.clear_right(); }\n            }\n            long long best=LLONG_MAX;\n\
    \            int first=101,last=-101;\n            for(int x=-85;x<=85;++x) {\n\
    \                auto v=dp[x+radius];\n                assert(batched.evaluate(x)==v\
    \ && units.evaluate(x)==v);\n                if(v<best) { best=v; first=x; }\n\
    \                if(v==best) last=x;\n            }\n            assert(batched.minimum()==best\
    \ && units.minimum()==best);\n            auto [lo,hi]=batched.minimizers();\n\
    \            if(first>-85) assert(lo==first);\n            if(last<85) assert(hi==last);\n\
    \        }\n    }\n    ST extreme(1);\n    extreme.add_left(LLONG_MAX,LLONG_MAX-1);\n\
    \    extreme.add_right(LLONG_MIN);\n    assert(extreme.minimum()==W(LLONG_MAX)-LLONG_MIN);\n\
    \    assert(extreme.evaluate(LLONG_MIN)==W(LLONG_MAX-1)*(W(LLONG_MAX)-LLONG_MIN));\n\
    \    bool rejected=false;\n    try { extreme.shift(0,1); } catch(const std::overflow_error&)\
    \ { rejected=true; }\n    assert(rejected && extreme.minimizers().first==LLONG_MAX);\n\
    \    // A pending lazy tag can exceed long long even when each shifted\n    //\
    \ breakpoint and each operation's shift are individually representable.\n    ST\
    \ lazy(3);\n    lazy.add_left(LLONG_MIN, LLONG_MAX-2);\n    lazy.add_left(LLONG_MIN+1,\
    \ 1);\n    lazy.add_left(LLONG_MIN+2, 1);\n    lazy.shift(LLONG_MAX, LLONG_MAX);\n\
    \    lazy.shift(LLONG_MAX-1, LLONG_MAX-1);\n    assert(lazy.minimizers().first==LLONG_MAX);\n\
    \    assert(lazy.evaluate(LLONG_MAX-1)==1);\n    assert(lazy.evaluate(LLONG_MIN)==W(LLONG_MAX-2)*(W(LLONG_MAX)-2-LLONG_MIN)\n\
    \           +(W(LLONG_MAX)-1-LLONG_MIN)+(W(LLONG_MAX)-LLONG_MIN));\n    ST large(2);\n\
    \    for(int i=0;i<16000;++i) large.add_abs(i-8000,1000000000);\n    assert(large.minimum()==W(64000000)*1000000000);\n\
    \    large.clear_left(); large.clear_right();\n    assert(!large.minimizers().first\
    \ && !large.minimizers().second);\n    assert(large.evaluate(LLONG_MIN)==large.minimum());\n\
    \    ST moved(std::move(large));\n    assert(moved.minimum()==W(64000000)*1000000000);\n\
    }\n"
  dependsOn:
  - daily/optimization/WeightedSlopeTrick.hpp
  isVerificationFile: false
  path: tests/weighted_slope_trick.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_slope_trick.cpp
layout: document
redirect_from:
- /library/tests/weighted_slope_trick.cpp
- /library/tests/weighted_slope_trick.cpp.html
title: tests/weighted_slope_trick.cpp
---
