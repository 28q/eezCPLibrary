---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WeightedCykParser.hpp
    title: "\u4E8C\u5206\u6587\u6CD5\u306E\u6700\u5C0F\u30B3\u30B9\u30C8\u69CB\u6587\
      \u89E3\u6790"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WeightedCykParser.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WeightedCykParser.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass WeightedCykParser {\npublic:\n\
    \    using Cost=std::int64_t;\n    struct TerminalRule { std::size_t head; int\
    \ token; Cost cost; };\n    struct BinaryRule { std::size_t head,left,right; Cost\
    \ cost; };\n    static constexpr auto none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node {\n        std::size_t begin,end,state,rule,left,right;\n   \
    \     bool terminal() const { return left==none; }\n    };\n\nprivate:\n    struct\
    \ Choice { Cost cost; std::size_t rule,split; };\n    std::size_t symbols_, side_;\n\
    \    std::vector<BinaryRule> binary_;\n    std::vector<std::optional<Choice>>\
    \ dp_;\n\n    std::size_t offset(std::size_t l,std::size_t r,std::size_t a) const\
    \ {\n        return (l*side_+r)*symbols_+a;\n    }\n    void check_range(std::size_t\
    \ l,std::size_t r,std::size_t a) const {\n        if (a>=symbols_ || l>r || r>=side_)\
    \ throw std::out_of_range(\"invalid grammar query\");\n    }\n    static Cost\
    \ add(Cost a,Cost b) {\n        constexpr auto lo=std::numeric_limits<Cost>::min(),\
    \ hi=std::numeric_limits<Cost>::max();\n        if ((b>0 && a>hi-b) || (b<0 &&\
    \ a<lo-b))\n            throw std::overflow_error(\"grammar derivation cost outside\
    \ int64\");\n        return a+b;\n    }\n    static Cost add_three(Cost a,Cost\
    \ b,Cost c) {\n        if ((a<0)==(b<0) && (a<0)!=(c<0)) std::swap(b,c);\n   \
    \     return add(add(a,b),c);\n    }\n    void improve(std::size_t l,std::size_t\
    \ r,std::size_t a,Choice x) {\n        auto& cell=dp_[offset(l,r,a)];\n      \
    \  if (!cell || x.cost<cell->cost) cell=x;\n    }\n    static std::vector<int>\
    \ bytes(std::string_view s) {\n        std::vector<int> a;\n        a.reserve(s.size());\n\
    \        for (unsigned char c:s) a.push_back(c);\n        return a;\n    }\n\n\
    public:\n    WeightedCykParser(std::size_t states,std::span<const int> text,\n\
    \                      std::span<const TerminalRule> terminal,std::span<const\
    \ BinaryRule> binary)\n        : symbols_(states),side_(text.size()+1),binary_(binary.begin(),binary.end())\
    \ {\n        if (!states || !side_) throw std::invalid_argument(\"invalid grammar\
    \ dimensions\");\n        auto state=[&](std::size_t a) {\n            if (a>=states)\
    \ throw std::invalid_argument(\"grammar state out of range\");\n        };\n \
    \       for (auto r:terminal) state(r.head);\n        for (auto r:binary_) { state(r.head);\
    \ state(r.left); state(r.right); }\n        if (side_>dp_.max_size()/states/side_)\n\
    \            throw std::length_error(\"grammar table too large\");\n        dp_.resize(side_*side_*states);\n\
    \        const auto n=text.size();\n        for (std::size_t i=0;i<n;++i)\n  \
    \          for (std::size_t j=0;j<terminal.size();++j) {\n                const\
    \ auto r=terminal[j];\n                if (text[i]==r.token) improve(i,i+1,r.head,{r.cost,j,none});\n\
    \            }\n        if (binary_.empty()) return;\n        for (std::size_t\
    \ len=2;len<=n;++len)\n            for (std::size_t l=0;l<=n-len;++l) {\n    \
    \            const auto r=l+len;\n                for (auto k=l+1;k<r;++k)\n \
    \                   for (std::size_t j=0;j<binary_.size();++j) {\n           \
    \             const auto b=binary_[j];\n                        const auto& x=dp_[offset(l,k,b.left)];\n\
    \                        const auto& y=dp_[offset(k,r,b.right)];\n           \
    \             if (x && y) improve(l,r,b.head,{add_three(x->cost,y->cost,b.cost),j,k});\n\
    \                    }\n            }\n    }\n    WeightedCykParser(std::size_t\
    \ states,std::string_view text,\n                      std::span<const TerminalRule>\
    \ terminal,std::span<const BinaryRule> binary)\n        : WeightedCykParser(states,std::span<const\
    \ int>(bytes(text)),terminal,binary) {}\n\n    std::optional<Cost> cost(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        check_range(l,r,state);\n\
    \        const auto& c=dp_[offset(l,r,state)];\n        if (!c) return std::nullopt;\n\
    \        return c->cost;\n    }\n    std::optional<std::vector<Node>> parse(std::size_t\
    \ l,std::size_t r,std::size_t state) const {\n        if (!cost(l,r,state)) return\
    \ std::nullopt;\n        auto node=[&](std::size_t a,std::size_t b,std::size_t\
    \ s) {\n            return Node{a,b,s,dp_[offset(a,b,s)]->rule,none,none};\n \
    \       };\n        std::vector<Node> out{node(l,r,state)};\n        for (std::size_t\
    \ i=0;i<out.size();++i) {\n            const auto x=out[i];\n            const\
    \ auto c=*dp_[offset(x.begin,x.end,x.state)];\n            if (c.split==none)\
    \ continue;\n            const auto b=binary_[c.rule];\n            out[i].left=out.size();\
    \ out[i].right=out.size()+1;\n            out.push_back(node(x.begin,c.split,b.left));\n\
    \            out.push_back(node(c.split,x.end,b.right));\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_weighted_cyk_parser.cpp\"\
    \n#include <cassert>\n#include <algorithm>\n#include <string>\n#include <functional>\n\
    #include <random>\n#line 8 \"tests/daily_weighted_cyk_parser.cpp\"\nusing P=eez::daily::WeightedCykParser;\n\
    using I=P::Cost;\nusing Z=std::size_t;\nint main() {\n    std::mt19937 rng(31109);\n\
    \    for (Z t=0;t<1600;++t) {\n        const Z states=1+rng()%4,n=rng()%6, nt=rng()%11,\
    \ nb=rng()%10;\n        std::vector<int> text(n);\n        for (auto& a:text)\
    \ a=int(rng()%3)-1;\n        std::vector<P::TerminalRule> terminal;\n        std::vector<P::BinaryRule>\
    \ binary;\n        for (Z i=0;i<nt;++i) terminal.push_back({rng()%states,int(rng()%3)-1,int(rng()%11)-5});\n\
    \        for (Z i=0;i<nb;++i) binary.push_back({rng()%states,rng()%states,rng()%states,int(rng()%11)-5});\n\
    \        const P p(states,text,terminal,binary);\n        auto brute=[&](auto&&\
    \ self,Z l,Z r,Z a)->std::vector<I> {\n            std::vector<I> out;\n     \
    \       if (r==l+1) for (auto q:terminal)\n                if (q.head==a && q.token==text[l])\
    \ out.push_back(q.cost);\n            for (auto q:binary) if (q.head==a)\n   \
    \             for (Z k=l+1;k<r;++k) {\n                    const auto left=self(self,l,k,q.left),right=self(self,k,r,q.right);\n\
    \                    for (auto x:left) for (auto y:right) out.push_back(x+y+q.cost);\n\
    \                }\n            return out;\n        };\n        for (Z a=0;a<states;++a)\
    \ for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r) {\n            const auto want=brute(brute,l,r,a);\n\
    \            const auto best=p.cost(l,r,a);\n            const auto tree=p.parse(l,r,a);\n\
    \            assert(bool(best)==!want.empty() && bool(tree)==bool(best));\n  \
    \          if (!best) continue;\n            assert(*best==*std::min_element(want.begin(),want.end()));\n\
    \            assert(tree->size()==2*(r-l)-1);\n            assert(tree->front().begin==l\
    \ && tree->front().end==r && tree->front().state==a);\n            I total=0;\n\
    \            std::vector<int> parent_count(tree->size());\n            for (Z\
    \ i=0;i<tree->size();++i) {\n                const auto x=(*tree)[i];\n      \
    \          if (x.terminal()) {\n                    const auto q=terminal.at(x.rule);\n\
    \                    assert(q.head==x.state && x.end==x.begin+1 && text[x.begin]==q.token);\n\
    \                    total+=q.cost;\n                } else {\n              \
    \      const auto q=binary.at(x.rule);\n                    const auto left=tree->at(x.left),right=tree->at(x.right);\n\
    \                    assert(x.left>i && x.right>i);\n                    assert(q.head==x.state\
    \ && q.left==left.state && q.right==right.state);\n                    assert(x.begin==left.begin\
    \ && left.end==right.begin && right.end==x.end);\n                    total+=q.cost;\n\
    \                    ++parent_count[x.left]; ++parent_count[x.right];\n      \
    \          }\n            }\n            assert(total==*best && parent_count[0]==0);\n\
    \            for (Z i=1;i<tree->size();++i) assert(parent_count[i]==1);\n    \
    \    }\n    }\n    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    const P::TerminalRule terminals[]={{1,255,hi},{2,0,hi},{3,255,lo}};\n   \
    \ const P::BinaryRule rules[]={{0,1,2,lo},{0,3,2,hi}};\n    const char s[]={static_cast<char>(255),0};\n\
    \    P extremes(4,std::string_view(s,2),terminals,rules);\n    assert(extremes.cost(0,2,0)==hi-1);\n\
    \    const P::BinaryRule overflow[]={{0,1,2,0}};\n    try { P bad(4,std::string_view(s,2),terminals,overflow);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n    const P::TerminalRule\
    \ t[]={{0,'x',1}};\n    const P::BinaryRule b[]={{0,0,0,-1}};\n    P dense(1,std::string(220,'x'),t,b);\n\
    \    assert(dense.cost(0,220,0)==1 && dense.parse(0,220,0)->size()==439);\n}\n"
  code: "#include \"../daily/string/WeightedCykParser.hpp\"\n#include <cassert>\n\
    #include <algorithm>\n#include <string>\n#include <functional>\n#include <random>\n\
    #include <vector>\nusing P=eez::daily::WeightedCykParser;\nusing I=P::Cost;\n\
    using Z=std::size_t;\nint main() {\n    std::mt19937 rng(31109);\n    for (Z t=0;t<1600;++t)\
    \ {\n        const Z states=1+rng()%4,n=rng()%6, nt=rng()%11, nb=rng()%10;\n \
    \       std::vector<int> text(n);\n        for (auto& a:text) a=int(rng()%3)-1;\n\
    \        std::vector<P::TerminalRule> terminal;\n        std::vector<P::BinaryRule>\
    \ binary;\n        for (Z i=0;i<nt;++i) terminal.push_back({rng()%states,int(rng()%3)-1,int(rng()%11)-5});\n\
    \        for (Z i=0;i<nb;++i) binary.push_back({rng()%states,rng()%states,rng()%states,int(rng()%11)-5});\n\
    \        const P p(states,text,terminal,binary);\n        auto brute=[&](auto&&\
    \ self,Z l,Z r,Z a)->std::vector<I> {\n            std::vector<I> out;\n     \
    \       if (r==l+1) for (auto q:terminal)\n                if (q.head==a && q.token==text[l])\
    \ out.push_back(q.cost);\n            for (auto q:binary) if (q.head==a)\n   \
    \             for (Z k=l+1;k<r;++k) {\n                    const auto left=self(self,l,k,q.left),right=self(self,k,r,q.right);\n\
    \                    for (auto x:left) for (auto y:right) out.push_back(x+y+q.cost);\n\
    \                }\n            return out;\n        };\n        for (Z a=0;a<states;++a)\
    \ for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r) {\n            const auto want=brute(brute,l,r,a);\n\
    \            const auto best=p.cost(l,r,a);\n            const auto tree=p.parse(l,r,a);\n\
    \            assert(bool(best)==!want.empty() && bool(tree)==bool(best));\n  \
    \          if (!best) continue;\n            assert(*best==*std::min_element(want.begin(),want.end()));\n\
    \            assert(tree->size()==2*(r-l)-1);\n            assert(tree->front().begin==l\
    \ && tree->front().end==r && tree->front().state==a);\n            I total=0;\n\
    \            std::vector<int> parent_count(tree->size());\n            for (Z\
    \ i=0;i<tree->size();++i) {\n                const auto x=(*tree)[i];\n      \
    \          if (x.terminal()) {\n                    const auto q=terminal.at(x.rule);\n\
    \                    assert(q.head==x.state && x.end==x.begin+1 && text[x.begin]==q.token);\n\
    \                    total+=q.cost;\n                } else {\n              \
    \      const auto q=binary.at(x.rule);\n                    const auto left=tree->at(x.left),right=tree->at(x.right);\n\
    \                    assert(x.left>i && x.right>i);\n                    assert(q.head==x.state\
    \ && q.left==left.state && q.right==right.state);\n                    assert(x.begin==left.begin\
    \ && left.end==right.begin && right.end==x.end);\n                    total+=q.cost;\n\
    \                    ++parent_count[x.left]; ++parent_count[x.right];\n      \
    \          }\n            }\n            assert(total==*best && parent_count[0]==0);\n\
    \            for (Z i=1;i<tree->size();++i) assert(parent_count[i]==1);\n    \
    \    }\n    }\n    const I hi=std::numeric_limits<I>::max(),lo=std::numeric_limits<I>::min();\n\
    \    const P::TerminalRule terminals[]={{1,255,hi},{2,0,hi},{3,255,lo}};\n   \
    \ const P::BinaryRule rules[]={{0,1,2,lo},{0,3,2,hi}};\n    const char s[]={static_cast<char>(255),0};\n\
    \    P extremes(4,std::string_view(s,2),terminals,rules);\n    assert(extremes.cost(0,2,0)==hi-1);\n\
    \    const P::BinaryRule overflow[]={{0,1,2,0}};\n    try { P bad(4,std::string_view(s,2),terminals,overflow);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n    const P::TerminalRule\
    \ t[]={{0,'x',1}};\n    const P::BinaryRule b[]={{0,0,0,-1}};\n    P dense(1,std::string(220,'x'),t,b);\n\
    \    assert(dense.cost(0,220,0)==1 && dense.parse(0,220,0)->size()==439);\n}\n"
  dependsOn:
  - daily/string/WeightedCykParser.hpp
  isVerificationFile: false
  path: tests/daily_weighted_cyk_parser.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_cyk_parser.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_cyk_parser.cpp
- /library/tests/daily_weighted_cyk_parser.cpp.html
title: tests/daily_weighted_cyk_parser.cpp
---
