---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ThompsonRegex.hpp
    title: "\u30D0\u30C3\u30AF\u30C8\u30E9\u30C3\u30AF\u3057\u306A\u3044\u30D0\u30A4\
      \u30C8\u6B63\u898F\u8868\u73FE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ThompsonRegex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ThompsonRegex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass ThompsonRegex\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    enum class Kind { epsilon,byte,any,accept };\n    struct State { Kind kind;\
    \ Z x,y; unsigned char byte; };\n    struct Frag { Z first,last; };\n    std::vector<State>\
    \ states_;\n    Z start_=0,accept_=0;\n\n    Z state(Kind kind=Kind::epsilon,Z\
    \ x=none,Z y=none,unsigned char c=0) {\n        states_.push_back({kind,x,y,c});\n\
    \        return states_.size()-1;\n    }\n    template<class Visit>\n    bool\
    \ scan(std::string_view text,bool restart,Visit visit) const {\n        std::vector<unsigned\
    \ char> seen(states_.size());\n        std::vector<Z> active,next,work;\n    \
    \    auto add=[&](std::vector<Z>& dst,Z v) {\n            if (seen[v]) return;\n\
    \            seen[v]=1;\n            work.push_back(v);\n            while (!work.empty())\
    \ {\n                const auto i=work.back();\n                work.pop_back();\n\
    \                const auto s=states_[i];\n                if (s.kind!=Kind::epsilon)\
    \ {\n                    dst.push_back(i);\n                    continue;\n  \
    \              }\n                for (auto j:{s.x,s.y}) if (j!=none && !seen[j])\
    \ {\n                    seen[j]=1;\n                    work.push_back(j);\n\
    \                }\n            }\n        };\n        add(active,start_);\n \
    \       if (seen[accept_] && visit(Z{0})) return true;\n        for (Z i=0;i<text.size();++i)\
    \ {\n            const auto byte=static_cast<unsigned char>(text[i]);\n      \
    \      next.clear();\n            std::fill(seen.begin(),seen.end(),0);\n    \
    \        for (auto q:active) {\n                const auto s=states_[q];\n   \
    \             if (s.kind==Kind::any || (s.kind==Kind::byte && s.byte==byte)) add(next,s.x);\n\
    \            }\n            if (restart) add(next,start_);\n            active.swap(next);\n\
    \            if (seen[accept_] && visit(i+1)) return true;\n            if (active.empty())\
    \ break;\n        }\n        return false;\n    }\n\npublic:\n    explicit ThompsonRegex(std::string_view\
    \ pattern) {\n        std::vector<Frag> vals;\n        std::vector<char> ops;\n\
    \        bool have=false,quantified=false;\n        auto empty=[&]() { const auto\
    \ q=state(); vals.push_back({q,q}); };\n        auto invalid=[](){throw std::invalid_argument(\"\
    invalid Thompson regex\");};\n        auto reduce=[&]() {\n            if (vals.size()<2)\
    \ invalid();\n            const auto b=vals.back(); vals.pop_back();\n       \
    \     const auto a=vals.back(); vals.pop_back();\n            const auto op=ops.back();\
    \ ops.pop_back();\n            if (op=='&') { states_[a.last].x=b.first; vals.push_back({a.first,b.last});\
    \ }\n            else {\n                const auto s=state(Kind::epsilon,a.first,b.first),t=state();\n\
    \                states_[a.last].x=states_[b.last].x=t;\n                vals.push_back({s,t});\n\
    \            }\n        };\n        auto binary=[&](char op) {\n            while\
    \ (!ops.empty() && ops.back()!='(' && (op=='|' || ops.back()=='&')) reduce();\n\
    \            ops.push_back(op);\n        };\n        auto atom=[&](Kind kind,unsigned\
    \ char c) {\n            if (have) binary('&');\n            const auto end=state(),s=state(kind,end,none,c);\n\
    \            vals.push_back({s,end});\n            have=true; quantified=false;\n\
    \        };\n        for (Z i=0;i<pattern.size();++i) {\n            const auto\
    \ c=static_cast<unsigned char>(pattern[i]);\n            if (c=='\\\\') {\n  \
    \              if (++i==pattern.size()) invalid();\n                atom(Kind::byte,static_cast<unsigned\
    \ char>(pattern[i]));\n            } else if (c=='(') {\n                if (have)\
    \ binary('&');\n                ops.push_back('(');\n                have=false;\
    \ quantified=false;\n            } else if (c==')') {\n                if (!have)\
    \ empty();\n                while (!ops.empty() && ops.back()!='(') reduce();\n\
    \                if (ops.empty()) invalid();\n                ops.pop_back();\n\
    \                have=true; quantified=false;\n            } else if (c=='|')\
    \ {\n                if (!have) empty();\n                binary('|'); have=false;\
    \ quantified=false;\n            } else if (c=='*' || c=='+' || c=='?') {\n  \
    \              if (!have || quantified) invalid();\n                const auto\
    \ old=vals.back();\n                const auto t=state();\n                states_[old.last].x=t;\n\
    \                if (c!='?') states_[old.last].y=old.first;\n                const\
    \ auto s=c=='+'?old.first:state(Kind::epsilon,old.first,t);\n                vals.back()={s,t};\n\
    \                quantified=true;\n            } else atom(c=='.'?Kind::any:Kind::byte,c);\n\
    \        }\n        if (!have) empty();\n        while (!ops.empty()) {\n    \
    \        if (ops.back()=='(') invalid();\n            reduce();\n        }\n \
    \       if (vals.size()!=1) invalid();\n        start_=vals.back().first; accept_=vals.back().last;\n\
    \        states_[accept_].kind=Kind::accept;\n    }\n\n    bool full_match(std::string_view\
    \ text) const {\n        return scan(text,false,[&](Z end){return end==text.size();});\n\
    \    }\n    bool contains_match(std::string_view text) const {\n        return\
    \ scan(text,true,[](Z){return true;});\n    }\n    std::vector<Z> prefix_lengths(std::string_view\
    \ text) const {\n        std::vector<Z> out;\n        scan(text,false,[&](Z end){out.push_back(end);return\
    \ false;});\n        return out;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/daily_thompson_regex.cpp\"\n#include <cassert>\n#include <random>\n\
    #include <string>\nusing namespace eez::daily;\nusing Z=std::size_t;\nstruct Node\
    \ { char kind; int left,right; char literal; };\nusing B=std::vector<unsigned\
    \ char>;\nint main() {\n    std::mt19937 rng(699421);\n    for (int t=0;t<4500;++t)\
    \ {\n        std::vector<Node> nodes;\n        auto make=[&](auto&& self,int depth)->int\
    \ {\n            const char options[]={'e','l','d','c','a','*','+','?'};\n   \
    \         char k=options[rng()%(depth?8:3)];\n            int l=-1,r=-1;\n   \
    \         if (k!='e' && k!='l' && k!='d') {\n                l=self(self,depth-1);\n\
    \                if (k=='c' || k=='a') r=self(self,depth-1);\n            }\n\
    \            const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};\n\
    \            nodes.push_back({k,l,r,chars[rng()%7]});\n            return int(nodes.size())-1;\n\
    \        };\n        const auto root=make(make,4);\n        std::vector<std::string>\
    \ form;\n        const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};\n\
    \        std::string text(rng()%13,'a');\n        for (auto& c:text) c=chars[rng()%7];\n\
    \        const auto n=text.size(),side=n+1;\n        auto idx=[&](Z l,Z r){return\
    \ l*side+r;};\n        std::vector<B> language;\n        for (auto [kind,left,right,byte]:nodes)\
    \ {\n            B values(side*side,0);\n            auto l=[&](Z a,Z b){return\
    \ language[left][idx(a,b)]!=0;};\n            auto r=[&](Z a,Z b){return language[right][idx(a,b)]!=0;};\n\
    \            if (kind=='e') form.push_back(\"()\");\n            else if (kind=='l')\
    \ form.push_back(std::string(\"\\\\\")+byte);\n            else if (kind=='d')\
    \ form.push_back(\".\");\n            else if (kind=='c') form.push_back(\"(\"\
    +form[left]+form[right]+\")\");\n            else if (kind=='a') form.push_back(\"\
    (\"+form[left]+\"|\"+form[right]+\")\");\n            else form.push_back(\"(\"\
    +form[left]+\")\"+kind);\n            B star(side*side,0);\n            if (kind=='*'\
    \ || kind=='+') {\n                for (Z a=side;a--;) for (Z b=a;b<=n;++b) {\n\
    \                    bool yes=a==b;\n                    for (Z k=a+1;k<=b &&\
    \ !yes;++k) yes=l(a,k) && star[idx(k,b)];\n                    star[idx(a,b)]=yes;\n\
    \                }\n            }\n            for (Z a=0;a<=n;++a) for (Z b=a;b<=n;++b)\
    \ {\n                bool yes=false;\n                if (kind=='e') yes=a==b;\n\
    \                else if (kind=='d' || kind=='l') yes=b==a+1 && (kind=='d' ||\
    \ text[a]==byte);\n                else if (kind=='a') yes=l(a,b) || r(a,b);\n\
    \                else if (kind=='?') yes=a==b || l(a,b);\n                else\
    \ if (kind=='*') yes=star[idx(a,b)];\n                else for (Z k=a;k<=b &&\
    \ !yes;++k)\n                    yes=l(a,k) && (kind=='c'?r(k,b):bool(star[idx(k,b)]));\n\
    \                values[idx(a,b)]=yes;\n            }\n            language.push_back(std::move(values));\n\
    \        }\n        const ThompsonRegex re(form[root]);\n        std::vector<Z>\
    \ prefixes;\n        bool any=false;\n        for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r)\
    \ if (language[root][idx(l,r)]) {\n            any=true;\n            if (!l)\
    \ prefixes.push_back(r);\n        }\n        assert(re.full_match(text)==bool(language[root][idx(0,n)]));\n\
    \        assert(re.prefix_lengths(text)==prefixes && re.contains_match(text)==any);\n\
    \    }\n    const ThompsonRegex precedence(\"a|b+c?d\");\n    assert(precedence.full_match(\"\
    a\") && precedence.full_match(\"bbcd\"));\n    assert(!precedence.full_match(\"\
    bb\") && precedence.contains_match(\"zzbd\"));\n    const ThompsonRegex empty(\"\
    a|\");\n    assert(empty.full_match(\"\") && empty.contains_match(\"z\"));\n \
    \   for (auto p:{\"(\",\")\",\"a*+\",\"?a\",\"a\\\\\"}) {\n        try { ThompsonRegex\
    \ invalid(p); assert(false); }\n        catch (const std::invalid_argument&) {}\n\
    \    }\n    const ThompsonRegex adversarial(\"(a|aa|aaa)*b\");\n    const std::string\
    \ repeated(125000,'a');\n    assert(!adversarial.full_match(repeated));\n    assert(adversarial.full_match(repeated+\"\
    b\"));\n    const ThompsonRegex deep(std::string(40000,'(')+\"a\"+std::string(40000,')'));\n\
    \    assert(deep.full_match(\"a\"));\n}\n"
  code: "#include \"../daily/string/ThompsonRegex.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <string>\nusing namespace eez::daily;\nusing Z=std::size_t;\n\
    struct Node { char kind; int left,right; char literal; };\nusing B=std::vector<unsigned\
    \ char>;\nint main() {\n    std::mt19937 rng(699421);\n    for (int t=0;t<4500;++t)\
    \ {\n        std::vector<Node> nodes;\n        auto make=[&](auto&& self,int depth)->int\
    \ {\n            const char options[]={'e','l','d','c','a','*','+','?'};\n   \
    \         char k=options[rng()%(depth?8:3)];\n            int l=-1,r=-1;\n   \
    \         if (k!='e' && k!='l' && k!='d') {\n                l=self(self,depth-1);\n\
    \                if (k=='c' || k=='a') r=self(self,depth-1);\n            }\n\
    \            const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};\n\
    \            nodes.push_back({k,l,r,chars[rng()%7]});\n            return int(nodes.size())-1;\n\
    \        };\n        const auto root=make(make,4);\n        std::vector<std::string>\
    \ form;\n        const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};\n\
    \        std::string text(rng()%13,'a');\n        for (auto& c:text) c=chars[rng()%7];\n\
    \        const auto n=text.size(),side=n+1;\n        auto idx=[&](Z l,Z r){return\
    \ l*side+r;};\n        std::vector<B> language;\n        for (auto [kind,left,right,byte]:nodes)\
    \ {\n            B values(side*side,0);\n            auto l=[&](Z a,Z b){return\
    \ language[left][idx(a,b)]!=0;};\n            auto r=[&](Z a,Z b){return language[right][idx(a,b)]!=0;};\n\
    \            if (kind=='e') form.push_back(\"()\");\n            else if (kind=='l')\
    \ form.push_back(std::string(\"\\\\\")+byte);\n            else if (kind=='d')\
    \ form.push_back(\".\");\n            else if (kind=='c') form.push_back(\"(\"\
    +form[left]+form[right]+\")\");\n            else if (kind=='a') form.push_back(\"\
    (\"+form[left]+\"|\"+form[right]+\")\");\n            else form.push_back(\"(\"\
    +form[left]+\")\"+kind);\n            B star(side*side,0);\n            if (kind=='*'\
    \ || kind=='+') {\n                for (Z a=side;a--;) for (Z b=a;b<=n;++b) {\n\
    \                    bool yes=a==b;\n                    for (Z k=a+1;k<=b &&\
    \ !yes;++k) yes=l(a,k) && star[idx(k,b)];\n                    star[idx(a,b)]=yes;\n\
    \                }\n            }\n            for (Z a=0;a<=n;++a) for (Z b=a;b<=n;++b)\
    \ {\n                bool yes=false;\n                if (kind=='e') yes=a==b;\n\
    \                else if (kind=='d' || kind=='l') yes=b==a+1 && (kind=='d' ||\
    \ text[a]==byte);\n                else if (kind=='a') yes=l(a,b) || r(a,b);\n\
    \                else if (kind=='?') yes=a==b || l(a,b);\n                else\
    \ if (kind=='*') yes=star[idx(a,b)];\n                else for (Z k=a;k<=b &&\
    \ !yes;++k)\n                    yes=l(a,k) && (kind=='c'?r(k,b):bool(star[idx(k,b)]));\n\
    \                values[idx(a,b)]=yes;\n            }\n            language.push_back(std::move(values));\n\
    \        }\n        const ThompsonRegex re(form[root]);\n        std::vector<Z>\
    \ prefixes;\n        bool any=false;\n        for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r)\
    \ if (language[root][idx(l,r)]) {\n            any=true;\n            if (!l)\
    \ prefixes.push_back(r);\n        }\n        assert(re.full_match(text)==bool(language[root][idx(0,n)]));\n\
    \        assert(re.prefix_lengths(text)==prefixes && re.contains_match(text)==any);\n\
    \    }\n    const ThompsonRegex precedence(\"a|b+c?d\");\n    assert(precedence.full_match(\"\
    a\") && precedence.full_match(\"bbcd\"));\n    assert(!precedence.full_match(\"\
    bb\") && precedence.contains_match(\"zzbd\"));\n    const ThompsonRegex empty(\"\
    a|\");\n    assert(empty.full_match(\"\") && empty.contains_match(\"z\"));\n \
    \   for (auto p:{\"(\",\")\",\"a*+\",\"?a\",\"a\\\\\"}) {\n        try { ThompsonRegex\
    \ invalid(p); assert(false); }\n        catch (const std::invalid_argument&) {}\n\
    \    }\n    const ThompsonRegex adversarial(\"(a|aa|aaa)*b\");\n    const std::string\
    \ repeated(125000,'a');\n    assert(!adversarial.full_match(repeated));\n    assert(adversarial.full_match(repeated+\"\
    b\"));\n    const ThompsonRegex deep(std::string(40000,'(')+\"a\"+std::string(40000,')'));\n\
    \    assert(deep.full_match(\"a\"));\n}\n"
  dependsOn:
  - daily/string/ThompsonRegex.hpp
  isVerificationFile: false
  path: tests/daily_thompson_regex.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_thompson_regex.cpp
layout: document
redirect_from:
- /library/tests/daily_thompson_regex.cpp
- /library/tests/daily_thompson_regex.cpp.html
title: tests/daily_thompson_regex.cpp
---
