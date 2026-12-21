---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/RegularSubstringProfile.hpp
    title: "DFA\u304C\u53D7\u7406\u3059\u308B\u9023\u7D9A\u90E8\u5206\u5217\u306E\u500B\
      \u6570\u3068\u6700\u77ED\u30FB\u6700\u9577\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/RegularSubstringProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct RegularSubstringProfile {\n    std::uint64_t\
    \ total = 0;\n    std::vector<std::uint64_t> ending_at, by_final_state;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest, longest;\n};\n\ntemplate<class Seq, class Step, class Accept>\nRegularSubstringProfile\n\
    regular_substring_profile(const Seq& text, std::size_t states, std::size_t initial,\n\
    \                          Step step, Accept accept, std::uint64_t mod) {\n  \
    \  using Id = std::size_t;\n    using U = std::uint64_t;\n    if (initial >= states\
    \ || mod == 0) throw std::invalid_argument(\"invalid regular substring profile\
    \ DFA or modulus\");\n    constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Group { U count = 0; Id first = absent, last = 0; };\n    std::vector<Group>\
    \ current(states), next(states);\n    std::vector<bool> accepting(states);\n \
    \   for (Id q=0;q<states;++q) accepting[q]=accept(q);\n    RegularSubstringProfile\
    \ out;\n    const Id n = text.size();\n    out.ending_at.resize(n);\n    out.by_final_state.resize(states);\n\
    \    const auto add=[&](U a,U b) { return a>=mod-b ? a-(mod-b) : a+b; };\n   \
    \ const auto update=[](auto& result, Id l, Id r, bool longest) {\n        if (result)\
    \ {\n            const Id old=result->second-result->first, len=r-l;\n       \
    \     if (len==old ? l>=result->first : (longest ? len<old : len>old)) return;\n\
    \        }\n        result.emplace(l,r);\n    };\n\n    for (Id i=0;i<n;++i) {\n\
    \        auto& start=current[initial];\n        start.count=add(start.count,U(1)%mod);\n\
    \        if (start.first==absent) start.first=i;\n        start.last=i;\n    \
    \    std::fill(next.begin(),next.end(),Group{});\n        for (Id q=0;q<states;++q)\
    \ {\n            const auto& from=current[q];\n            if (from.first==absent)\
    \ continue;\n            const std::optional<Id> v=step(q,text[i]);\n        \
    \    if (!v) continue;\n            if (*v>=states) throw std::out_of_range(\"\
    regular substring DFA transition\");\n            auto& to=next[*v];\n       \
    \     to.count=add(to.count,from.count);\n            to.first=std::min(to.first,from.first);\n\
    \            to.last=std::max(to.last,from.last);\n        }\n        for (Id\
    \ q=0;q<states;++q) {\n            const auto& v=next[q];\n            if (v.first==absent)\
    \ continue;\n            out.by_final_state[q]=add(out.by_final_state[q],v.count);\n\
    \            if (accepting[q]) {\n                out.ending_at[i]=add(out.ending_at[i],v.count);\n\
    \                update(out.longest,v.first,i+1,true);\n                update(out.shortest,v.last,i+1,false);\n\
    \            }\n        }\n        out.total=add(out.total,out.ending_at[i]);\n\
    \        current.swap(next);\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_regular_substring_profile.cpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <string>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using U=std::uint64_t;\nusing Interval=std::pair<Id,Id>;\nusing Machine=std::vector<std::vector<std::optional<Id>>>;\n\
    using Word=std::vector<unsigned>;\n\nstatic void verify(const Machine& dfa,const\
    \ std::vector<bool>& accept,const Word& s,Id initial,U mod) {\n    const auto\
    \ a=regular_substring_profile(\n        s,dfa.size(),initial,[&](Id q,unsigned\
    \ c){return dfa[q][c];},\n        [&](Id q){return accept[q];},mod);\n    std::vector<U>\
    \ ends(s.size()), counts(dfa.size());\n    std::vector<Interval> ok;\n    for\
    \ (Id l=0;l<s.size();++l) {\n        Id q=initial;\n        for (Id r=l;r<s.size();++r)\
    \ {\n            const auto next=dfa[q][s[r]];\n            if (!next) break;\n\
    \            q=*next;\n            ++counts[q];\n            if (accept[q]) {\n\
    \                ++ends[r];\n                ok.emplace_back(l,r+1);\n       \
    \     }\n        }\n    }\n    for (auto& x:ends) x%=mod;\n    for (auto& x:counts)\
    \ x%=mod;\n    assert(a.ending_at==ends && a.by_final_state==counts && a.total==ok.size()%mod);\n\
    \    if (ok.empty()) {\n        assert(!a.shortest && !a.longest);\n    } else\
    \ {\n        const auto key=[](Interval p){return Interval{p.second-p.first,p.first};};\n\
    \        const auto short_it=std::min_element(ok.begin(),ok.end(),[&](auto x,auto\
    \ y){return key(x)<key(y);});\n        const auto long_it=std::min_element(ok.begin(),ok.end(),[&](auto\
    \ x,auto y){\n            const auto a=key(x),b=key(y);\n            return a.first==b.first\
    \ ? a.second<b.second : a.first>b.first;\n        });\n        assert(a.shortest==*short_it\
    \ && a.longest==*long_it);\n    }\n}\n\nint main() {\n    verify(Machine{{0,0}},{true},{},0,1);\n\
    \    verify(Machine{{0,0}},{true},{0,0,1,1,0},0,1);\n    verify(Machine{{std::nullopt,0}},{false},{0,0,1,1,0},0,7);\n\
    \    std::mt19937 rng(55555);\n    for (int t=0;t<12900;++t) {\n        const\
    \ unsigned q=1+rng()%14, alpha=1+rng()%12;\n        Machine dfa(q,std::vector<std::optional<Id>>(alpha));\n\
    \        std::vector<bool> accept(q);\n        for (unsigned i=0;i<q;++i) {\n\
    \            accept[i]=rng()%2;\n            for (auto& d:dfa[i]) if (t%4==0 ||\
    \ rng()%5) d=rng()%q;\n        }\n        Word s(rng()%67);\n        for (auto&\
    \ c:s) c=rng()%alpha;\n        verify(dfa,accept,s,rng()%q,t%3==0 ? ~U(0) : U(1+rng()%59));\n\
    \    }\n    const std::string text(250000,'a');\n    constexpr U mod=~U(0);\n\
    \    const auto a=regular_substring_profile(text,17,0,\n        [](Id q,char){return\
    \ (q+1)%17;},[](Id){return true;},mod);\n    assert(a.total==U(text.size())*(text.size()+1)/2\
    \ && a.ending_at.back()==text.size());\n    assert(a.longest==Interval(0,text.size())\
    \ && a.shortest==Interval(0,1));\n\n    bool caught=false;\n    try { (void)regular_substring_profile(text,0,0,[](Id,char){return\
    \ 0;},[](Id){return true;},mod); }\n    catch (const std::invalid_argument&) {\
    \ caught=true; }\n    assert(caught);\n    caught=false;\n    try { (void)regular_substring_profile(text,1,0,[](Id,char){return\
    \ 1;},[](Id){return true;},mod); }\n    catch (const std::out_of_range&) { caught=true;\
    \ }\n    assert(caught);\n}\n"
  code: "#include \"../daily/string/RegularSubstringProfile.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using U=std::uint64_t;\nusing Interval=std::pair<Id,Id>;\nusing Machine=std::vector<std::vector<std::optional<Id>>>;\n\
    using Word=std::vector<unsigned>;\n\nstatic void verify(const Machine& dfa,const\
    \ std::vector<bool>& accept,const Word& s,Id initial,U mod) {\n    const auto\
    \ a=regular_substring_profile(\n        s,dfa.size(),initial,[&](Id q,unsigned\
    \ c){return dfa[q][c];},\n        [&](Id q){return accept[q];},mod);\n    std::vector<U>\
    \ ends(s.size()), counts(dfa.size());\n    std::vector<Interval> ok;\n    for\
    \ (Id l=0;l<s.size();++l) {\n        Id q=initial;\n        for (Id r=l;r<s.size();++r)\
    \ {\n            const auto next=dfa[q][s[r]];\n            if (!next) break;\n\
    \            q=*next;\n            ++counts[q];\n            if (accept[q]) {\n\
    \                ++ends[r];\n                ok.emplace_back(l,r+1);\n       \
    \     }\n        }\n    }\n    for (auto& x:ends) x%=mod;\n    for (auto& x:counts)\
    \ x%=mod;\n    assert(a.ending_at==ends && a.by_final_state==counts && a.total==ok.size()%mod);\n\
    \    if (ok.empty()) {\n        assert(!a.shortest && !a.longest);\n    } else\
    \ {\n        const auto key=[](Interval p){return Interval{p.second-p.first,p.first};};\n\
    \        const auto short_it=std::min_element(ok.begin(),ok.end(),[&](auto x,auto\
    \ y){return key(x)<key(y);});\n        const auto long_it=std::min_element(ok.begin(),ok.end(),[&](auto\
    \ x,auto y){\n            const auto a=key(x),b=key(y);\n            return a.first==b.first\
    \ ? a.second<b.second : a.first>b.first;\n        });\n        assert(a.shortest==*short_it\
    \ && a.longest==*long_it);\n    }\n}\n\nint main() {\n    verify(Machine{{0,0}},{true},{},0,1);\n\
    \    verify(Machine{{0,0}},{true},{0,0,1,1,0},0,1);\n    verify(Machine{{std::nullopt,0}},{false},{0,0,1,1,0},0,7);\n\
    \    std::mt19937 rng(55555);\n    for (int t=0;t<12900;++t) {\n        const\
    \ unsigned q=1+rng()%14, alpha=1+rng()%12;\n        Machine dfa(q,std::vector<std::optional<Id>>(alpha));\n\
    \        std::vector<bool> accept(q);\n        for (unsigned i=0;i<q;++i) {\n\
    \            accept[i]=rng()%2;\n            for (auto& d:dfa[i]) if (t%4==0 ||\
    \ rng()%5) d=rng()%q;\n        }\n        Word s(rng()%67);\n        for (auto&\
    \ c:s) c=rng()%alpha;\n        verify(dfa,accept,s,rng()%q,t%3==0 ? ~U(0) : U(1+rng()%59));\n\
    \    }\n    const std::string text(250000,'a');\n    constexpr U mod=~U(0);\n\
    \    const auto a=regular_substring_profile(text,17,0,\n        [](Id q,char){return\
    \ (q+1)%17;},[](Id){return true;},mod);\n    assert(a.total==U(text.size())*(text.size()+1)/2\
    \ && a.ending_at.back()==text.size());\n    assert(a.longest==Interval(0,text.size())\
    \ && a.shortest==Interval(0,1));\n\n    bool caught=false;\n    try { (void)regular_substring_profile(text,0,0,[](Id,char){return\
    \ 0;},[](Id){return true;},mod); }\n    catch (const std::invalid_argument&) {\
    \ caught=true; }\n    assert(caught);\n    caught=false;\n    try { (void)regular_substring_profile(text,1,0,[](Id,char){return\
    \ 1;},[](Id){return true;},mod); }\n    catch (const std::out_of_range&) { caught=true;\
    \ }\n    assert(caught);\n}\n"
  dependsOn:
  - daily/string/RegularSubstringProfile.hpp
  isVerificationFile: false
  path: tests/daily_regular_substring_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_regular_substring_profile.cpp
layout: document
redirect_from:
- /library/tests/daily_regular_substring_profile.cpp
- /library/tests/daily_regular_substring_profile.cpp.html
title: tests/daily_regular_substring_profile.cpp
---
