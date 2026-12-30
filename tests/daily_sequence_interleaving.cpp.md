---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/SequenceInterleaving.hpp
    title: "2\u5217\u306E\u9806\u5E8F\u4FDD\u5B58\u30DE\u30FC\u30B8\u3068\u76EE\u6A19\
      \u5217\u4E00\u81F4\u306E\u500B\u6570\u30FB\u6700\u5C0F\u5207\u66FF\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/SequenceInterleaving.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SequenceInterleaving.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SequenceInterleaving {\n    std::uint64_t embeddings=0;\n\
    \    bool overflow=false;\n    std::optional<std::size_t> min_switches;\n    std::vector<unsigned\
    \ char> source;\n};\n\nnamespace sequence_interleaving_detail {\nusing Z=std::size_t;\n\
    using U=std::uint64_t;\ninline constexpr auto inf=std::numeric_limits<Z>::max();\n\
    inline constexpr auto max_count=std::numeric_limits<U>::max();\n\nstruct Cell\
    \ {\n    U count=0;\n    bool overflow=false;\n    std::array<Z,2> switches{inf,inf};\n\
    };\n\ntemplate<class A,class B,class T>\nSequenceInterleaving solve(const A& a,const\
    \ B& b,const T& target,bool reconstruct) {\n    const Z n=a.size(),m=b.size();\n\
    \    using Parent=std::array<unsigned char,2>;\n    std::vector<Parent> prev;\n\
    \    if (m==inf) throw std::length_error(\"interleaving row too large\");\n  \
    \  if (reconstruct) {\n        if (n==inf || n+1>prev.max_size()/(m+1))\n    \
    \        throw std::length_error(\"interleaving traceback table too large\");\n\
    \        prev.resize((n+1)*(m+1));\n    }\n    std::vector<Cell> row(m+1);\n \
    \   for (Z i=0;;++i) {\n        for (Z j=0;j<=m;++j) {\n            if (!i &&\
    \ !j) {row[0].count=1;continue;}\n            Cell now;\n            auto append=[&](const\
    \ Cell& old,unsigned lane,bool first) {\n                if (old.overflow || old.count>max_count-now.count)\
    \ {\n                    now.count=max_count; now.overflow=true;\n           \
    \     } else now.count+=old.count;\n                if (first) {now.switches[lane]=0;return;}\n\
    \                for (unsigned char p=0;p<2;++p) if (old.switches[p]!=inf) {\n\
    \                    const auto candidate=old.switches[p]+(p!=lane);\n       \
    \             if (candidate<now.switches[lane]) {\n                        now.switches[lane]=candidate;\n\
    \                        if (reconstruct) prev[i*(m+1)+j][lane]=p;\n         \
    \           }\n                }\n            };\n            if (i && a[i-1]==target[i+j-1])\
    \ append(row[j],0,i==1 && !j);\n            if (j && b[j-1]==target[i+j-1]) append(row[j-1],1,j==1\
    \ && !i);\n            row[j]=now;\n        }\n        if (i==n) break;\n    }\n\
    \    const auto end=row[m];\n    SequenceInterleaving result;\n    result.embeddings=end.count;\
    \ result.overflow=end.overflow;\n    if (!end.count) return result;\n    if (!n\
    \ && !m) {result.min_switches=0;return result;}\n    unsigned char lane=end.switches[0]<=end.switches[1]?0:1;\n\
    \    result.min_switches=end.switches[lane];\n    if (reconstruct) {\n       \
    \ result.source.reserve(n+m);\n        for (Z i=n,j=m;i||j;) {\n            result.source.push_back(lane);\n\
    \            const auto p=prev[i*(m+1)+j][lane];\n            if (lane==0) --i;\
    \ else --j;\n            lane=p;\n        }\n        std::reverse(result.source.begin(),result.source.end());\n\
    \    }\n    return result;\n}\n} // namespace sequence_interleaving_detail\n\n\
    template<class A,class B,class T>\nSequenceInterleaving sequence_interleaving(const\
    \ A& a,const B& b,const T& target,\n                                         \
    \  bool reconstruct=true) {\n    const std::size_t n=a.size(),m=b.size(),total=target.size();\n\
    \    if (n>total || m!=total-n) return {};\n    if (n>=m) return sequence_interleaving_detail::solve(a,b,target,reconstruct);\n\
    \    auto out=sequence_interleaving_detail::solve(b,a,target,reconstruct);\n \
    \   for (auto& v:out.source) v^=1;\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_sequence_interleaving.cpp\"\n#include <bit>\n#include <cassert>\n\
    #include <random>\n#include <string>\n#include <string_view>\nusing namespace\
    \ eez::daily;\nusing Z=std::size_t;\nusing U=std::uint64_t;\n\ntemplate<class\
    \ T>\nvoid check(const T& a,const T& b,const T& target) {\n    const auto n=a.size(),m=b.size();\n\
    \    U count=0;\n    std::optional<Z> changes;\n    if (n+m==target.size()) for\
    \ (unsigned mask=0;mask<(1U<<(n+m));++mask) {\n        if (Z(std::popcount(mask))!=m)\
    \ continue;\n        Z i=0,j=0,delta=0;\n        bool ok=true;\n        for (Z\
    \ k=0;k<n+m;++k) {\n            const auto s=(mask>>k)&1U;\n            if ((s?b[j++]:a[i++])!=target[k])\
    \ {ok=false;break;}\n            if (k && s!=((mask>>(k-1))&1U)) ++delta;\n  \
    \      }\n        if (ok) {\n            ++count;\n            if (!changes ||\
    \ delta<*changes) changes=delta;\n        }\n    }\n    auto out=sequence_interleaving(a,b,target);\n\
    \    auto compact=sequence_interleaving(a,b,target,false);\n    assert(!out.overflow\
    \ && out.embeddings==count && out.min_switches==changes);\n    assert(!compact.overflow\
    \ && compact.embeddings==count && compact.min_switches==changes && compact.source.empty());\n\
    \    if (!changes) { assert(out.source.empty()); return; }\n    assert(out.source.size()==n+m);\n\
    \    Z i=0,j=0,delta=0;\n    for (Z k=0;k<n+m;++k) {\n        const auto s=out.source[k];\n\
    \        assert(s<=1 && (s?j<m:i<n));\n        assert((s?b[j++]:a[i++])==target[k]);\n\
    \        if (k && s!=out.source[k-1]) ++delta;\n    }\n    assert(i==n && j==m\
    \ && delta==*changes);\n}\nint main() {\n    using namespace std::literals;\n\
    \    check(\"aabcc\"sv,\"dbbca\"sv,\"aadbbcbcac\"sv);\n    check(\"aabcc\"sv,\"\
    dbbca\"sv,\"aadbbbaccc\"sv);\n    check(\"\"sv,\"\"sv,\"\"sv);\n    assert(sequence_interleaving(\"\
    aabcc\"sv,\"dbbca\"sv,\"aadbbcbcac\"sv).embeddings>0);\n    assert(!sequence_interleaving(\"\
    aabcc\"sv,\"dbbca\"sv,\"aadbbbaccc\"sv).embeddings);\n    std::mt19937 rng(81193);\n\
    \    for (int t=0;t<6100;++t) {\n        std::vector<int> a(rng()%8),b(rng()%8),target;\n\
    \        for (auto& x:a) x=int(rng()%4)-2;\n        for (auto& x:b) x=int(rng()%4)-2;\n\
    \        for (Z i=0,j=0;i<a.size() || j<b.size();) {\n            if (i<a.size()\
    \ && (j==b.size() || rng()%2)) target.push_back(a[i++]);\n            else target.push_back(b[j++]);\n\
    \        }\n        if (!target.empty() && t%3==0) target[rng()%target.size()]=int(rng()%5)-2;\n\
    \        if (t%31==0) target.push_back(100);\n        check(a,b,target);\n   \
    \ }\n    auto exact=sequence_interleaving(std::string(33,'a'),std::string(34,'a'),std::string(67,'a'));\n\
    \    assert(!exact.overflow && exact.embeddings==14226520737620288370ULL && exact.min_switches==1);\n\
    \    auto wide=sequence_interleaving(std::string(34,'a'),std::string(34,'a'),std::string(68,'a'));\n\
    \    assert(wide.overflow && wide.embeddings==std::numeric_limits<U>::max() &&\
    \ wide.min_switches==1);\n    auto stress=sequence_interleaving(std::string(1200,'a'),std::string(1200,'a'),std::string(2400,'a'));\n\
    \    assert(stress.overflow && stress.min_switches==1 && stress.source.size()==2400);\n\
    \    auto thin=sequence_interleaving(std::string(\"b\"),std::string(200000,'a'),\n\
    \                                    std::string(200000,'a')+\"b\",false);\n \
    \   assert(thin.embeddings==1 && thin.min_switches==1 && thin.source.empty());\n\
    }\n"
  code: "#include \"../daily/string/SequenceInterleaving.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <random>\n#include <string>\n#include <string_view>\nusing\
    \ namespace eez::daily;\nusing Z=std::size_t;\nusing U=std::uint64_t;\n\ntemplate<class\
    \ T>\nvoid check(const T& a,const T& b,const T& target) {\n    const auto n=a.size(),m=b.size();\n\
    \    U count=0;\n    std::optional<Z> changes;\n    if (n+m==target.size()) for\
    \ (unsigned mask=0;mask<(1U<<(n+m));++mask) {\n        if (Z(std::popcount(mask))!=m)\
    \ continue;\n        Z i=0,j=0,delta=0;\n        bool ok=true;\n        for (Z\
    \ k=0;k<n+m;++k) {\n            const auto s=(mask>>k)&1U;\n            if ((s?b[j++]:a[i++])!=target[k])\
    \ {ok=false;break;}\n            if (k && s!=((mask>>(k-1))&1U)) ++delta;\n  \
    \      }\n        if (ok) {\n            ++count;\n            if (!changes ||\
    \ delta<*changes) changes=delta;\n        }\n    }\n    auto out=sequence_interleaving(a,b,target);\n\
    \    auto compact=sequence_interleaving(a,b,target,false);\n    assert(!out.overflow\
    \ && out.embeddings==count && out.min_switches==changes);\n    assert(!compact.overflow\
    \ && compact.embeddings==count && compact.min_switches==changes && compact.source.empty());\n\
    \    if (!changes) { assert(out.source.empty()); return; }\n    assert(out.source.size()==n+m);\n\
    \    Z i=0,j=0,delta=0;\n    for (Z k=0;k<n+m;++k) {\n        const auto s=out.source[k];\n\
    \        assert(s<=1 && (s?j<m:i<n));\n        assert((s?b[j++]:a[i++])==target[k]);\n\
    \        if (k && s!=out.source[k-1]) ++delta;\n    }\n    assert(i==n && j==m\
    \ && delta==*changes);\n}\nint main() {\n    using namespace std::literals;\n\
    \    check(\"aabcc\"sv,\"dbbca\"sv,\"aadbbcbcac\"sv);\n    check(\"aabcc\"sv,\"\
    dbbca\"sv,\"aadbbbaccc\"sv);\n    check(\"\"sv,\"\"sv,\"\"sv);\n    assert(sequence_interleaving(\"\
    aabcc\"sv,\"dbbca\"sv,\"aadbbcbcac\"sv).embeddings>0);\n    assert(!sequence_interleaving(\"\
    aabcc\"sv,\"dbbca\"sv,\"aadbbbaccc\"sv).embeddings);\n    std::mt19937 rng(81193);\n\
    \    for (int t=0;t<6100;++t) {\n        std::vector<int> a(rng()%8),b(rng()%8),target;\n\
    \        for (auto& x:a) x=int(rng()%4)-2;\n        for (auto& x:b) x=int(rng()%4)-2;\n\
    \        for (Z i=0,j=0;i<a.size() || j<b.size();) {\n            if (i<a.size()\
    \ && (j==b.size() || rng()%2)) target.push_back(a[i++]);\n            else target.push_back(b[j++]);\n\
    \        }\n        if (!target.empty() && t%3==0) target[rng()%target.size()]=int(rng()%5)-2;\n\
    \        if (t%31==0) target.push_back(100);\n        check(a,b,target);\n   \
    \ }\n    auto exact=sequence_interleaving(std::string(33,'a'),std::string(34,'a'),std::string(67,'a'));\n\
    \    assert(!exact.overflow && exact.embeddings==14226520737620288370ULL && exact.min_switches==1);\n\
    \    auto wide=sequence_interleaving(std::string(34,'a'),std::string(34,'a'),std::string(68,'a'));\n\
    \    assert(wide.overflow && wide.embeddings==std::numeric_limits<U>::max() &&\
    \ wide.min_switches==1);\n    auto stress=sequence_interleaving(std::string(1200,'a'),std::string(1200,'a'),std::string(2400,'a'));\n\
    \    assert(stress.overflow && stress.min_switches==1 && stress.source.size()==2400);\n\
    \    auto thin=sequence_interleaving(std::string(\"b\"),std::string(200000,'a'),\n\
    \                                    std::string(200000,'a')+\"b\",false);\n \
    \   assert(thin.embeddings==1 && thin.min_switches==1 && thin.source.empty());\n\
    }\n"
  dependsOn:
  - daily/string/SequenceInterleaving.hpp
  isVerificationFile: false
  path: tests/daily_sequence_interleaving.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sequence_interleaving.cpp
layout: document
redirect_from:
- /library/tests/daily_sequence_interleaving.cpp
- /library/tests/daily_sequence_interleaving.cpp.html
title: tests/daily_sequence_interleaving.cpp
---
