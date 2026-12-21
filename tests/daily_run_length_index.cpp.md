---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/RunLengthIndex.hpp
    title: "\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\u5727\u7E2E\u5217\u306E\u500B\u6570\
      \u30FB\u51FA\u73FE\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/string/RunLengthPatternMatching.hpp
    title: "\u30E9\u30F3\u30EC\u30F3\u30B0\u30B9\u5727\u7E2E\u306E\u307E\u307E\u30D1\
      \u30BF\u30FC\u30F3\u3092\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/RunLengthIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunLengthIndex.hpp.html\n\
    #line 2 \"daily/string/RunLengthPatternMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/string/RunLengthPatternMatching.hpp\"\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#line 11\
    \ \"daily/string/RunLengthPatternMatching.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nstruct TextRun {\n    T symbol;\n    std::uint64_t length;\n\
    \    friend bool operator==(const TextRun&, const TextRun&) = default;\n};\n\n\
    namespace run_length_pattern_detail {\ntemplate<class T>\nstd::pair<std::vector<TextRun<T>>,\
    \ std::vector<std::uint64_t>> normalized(std::span<const TextRun<T>> input) {\n\
    \    std::vector<TextRun<T>> runs;\n    std::vector<std::uint64_t> ends{0};\n\
    \    for (const auto& r : input) {\n        if (!r.length) continue;\n       \
    \ if (r.length > std::numeric_limits<std::uint64_t>::max() - ends.back())\n  \
    \          throw std::length_error(\"decoded length too large\");\n        if\
    \ (!runs.empty() && runs.back().symbol == r.symbol) {\n            runs.back().length\
    \ += r.length;\n            ends.back() += r.length;\n        } else {\n     \
    \       runs.push_back(r);\n            ends.push_back(ends.back() + r.length);\n\
    \        }\n    }\n    return {std::move(runs), std::move(ends)};\n}\n} // namespace\
    \ run_length_pattern_detail\n\n// Result consists of inclusive intervals of starting\
    \ positions, in order.\ntemplate<class T>\nstd::vector<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nrun_length_occurrences(std::span<const TextRun<T>> text, std::span<const\
    \ TextRun<T>> pattern) {\n    const auto [t, ends] = run_length_pattern_detail::normalized(text);\n\
    \    const auto [p, pends] = run_length_pattern_detail::normalized(pattern);\n\
    \    if (p.empty()) return {{0, ends.back()}};\n    if (pends.back() > ends.back())\
    \ return {};\n    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;\n\
    \    if (p.size() == 1) {\n        for (std::size_t i = 0; i < t.size(); ++i)\n\
    \            if (t[i].symbol == p[0].symbol && t[i].length >= p[0].length)\n \
    \               result.emplace_back(ends[i], ends[i + 1] - p[0].length);\n   \
    \     return result;\n    }\n    const auto mid = std::span<const TextRun<T>>(p).subspan(1,\
    \ p.size() - 2);\n    for (const auto j : kmp_occurrences(t, mid)) {\n       \
    \ const std::size_t k = j + mid.size();\n        if (j == 0 || k == t.size())\
    \ continue;\n        if (t[j - 1].symbol == p.front().symbol && t[j - 1].length\
    \ >= p.front().length &&\n            t[k].symbol == p.back().symbol && t[k].length\
    \ >= p.back().length) {\n            const auto start = ends[j] - p.front().length;\n\
    \            result.emplace_back(start, start);\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 4 \"daily/string/RunLengthIndex.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/string/RunLengthIndex.hpp\"\n#include\
    \ <functional>\n#line 9 \"daily/string/RunLengthIndex.hpp\"\n#include <map>\n\
    #include <optional>\n#line 14 \"daily/string/RunLengthIndex.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class Token,class Less=std::less<Token>>\nclass RunLengthIndex\
    \ {\npublic:\n    using U=std::uint64_t;\n    struct Block { Token symbol; U begin,end;\
    \ };\n\nprivate:\n    struct Post { U begin,end,total; };\n    U size_=0;\n  \
    \  std::vector<Block> blocks_;\n    std::map<Token,std::vector<Post>,Less> post_;\n\
    \n    std::size_t locate(U p) const {\n        return std::partition_point(blocks_.begin(),blocks_.end(),\n\
    \            [p](const Block& b){return b.end<=p;})-blocks_.begin();\n    }\n\
    public:\n    explicit RunLengthIndex(std::span<const TextRun<Token>> runs,Less\
    \ less={}) : post_(less) {\n        for (const auto& x:runs) {\n            if\
    \ (!x.length) continue;\n            if (x.length>std::numeric_limits<U>::max()-size_)\n\
    \                throw std::overflow_error(\"run length total exceeds uint64\"\
    );\n            if (!blocks_.empty() && !less(blocks_.back().symbol,x.symbol)\
    \ &&\n                !less(x.symbol,blocks_.back().symbol)) blocks_.back().end=size_+x.length;\n\
    \            else blocks_.push_back({x.symbol,size_,size_+x.length});\n      \
    \      size_+=x.length;\n        }\n        for (const auto& [symbol,l,r]:blocks_)\
    \ {\n            auto& v=post_[symbol];\n            const auto prior=v.empty()?0:v.back().total;\n\
    \            v.push_back({l,r,prior+(r-l)});\n        }\n    }\n    U size() const\
    \ { return size_; }\n    std::size_t runs() const { return blocks_.size(); }\n\
    \n    const Block& run_at(U p) const {\n        if (p>=size_) throw std::out_of_range(\"\
    run length index position\");\n        return blocks_[locate(p)];\n    }\n   \
    \ const Token& at(U p) const { return run_at(p).symbol; }\n\n    U rank(const\
    \ Token& symbol,U end) const {\n        if (end>size_) throw std::out_of_range(\"\
    run length rank prefix\");\n        const auto p=post_.find(symbol);\n       \
    \ if (p==post_.end()) return 0;\n        const auto& v=p->second;\n        const\
    \ auto i=std::partition_point(v.begin(),v.end(),\n            [end](Post x){return\
    \ x.end<end;});\n        if (i==v.end()) return v.back().total;\n        const\
    \ U prior=i->total-(i->end-i->begin);\n        return prior+(end>i->begin?end-i->begin:0);\n\
    \    }\n    std::optional<U> select(const Token& symbol,U k) const {\n       \
    \ const auto p=post_.find(symbol);\n        if (p==post_.end()) return std::nullopt;\n\
    \        const auto& v=p->second;\n        const auto i=std::partition_point(v.begin(),v.end(),\n\
    \            [k](Post x){return x.total<=k;});\n        if (i==v.end()) return\
    \ std::nullopt;\n        const U prior=i->total-(i->end-i->begin);\n        return\
    \ i->begin+(k-prior);\n    }\n\n    U count(const Token& symbol,U l,U r) const\
    \ {\n        if (l>r || r>size_) throw std::out_of_range(\"run length interval\"\
    );\n        return rank(symbol,r)-rank(symbol,l);\n    }\n    std::optional<U>\
    \ select_in(const Token& symbol,U l,U r,U k) const {\n        if (l>r || r>size_)\
    \ throw std::out_of_range(\"run length interval\");\n        const U start=rank(symbol,l),end=rank(symbol,r);\n\
    \        if (k>=end-start) return std::nullopt;\n        return select(symbol,start+k);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_run_length_index.cpp\"\
    \n#include <cassert>\n#include <random>\n#line 5 \"tests/daily_run_length_index.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nint main() {\n    std::mt19937 rng(81066);\n    for (int t=0;t<3600;++t) {\n\
    \        std::vector<TextRun<I>> runs;\n        std::vector<I> plain;\n      \
    \  const auto n=rng()%26;\n        for (unsigned i=0;i<n;++i) {\n            const\
    \ I c=int(rng()%7)-3;\n            const U len=rng()%6;\n            runs.push_back({c,len});\n\
    \            plain.insert(plain.end(),len,c);\n        }\n        const RunLengthIndex<I>\
    \ idx(runs);\n        assert(idx.size()==plain.size());\n        for (std::size_t\
    \ i=0;i<plain.size();++i) {\n            const auto& r=idx.run_at(i);\n      \
    \      assert(r.symbol==plain[i] && r.begin<=i && i<r.end && idx.at(i)==plain[i]);\n\
    \            assert(!r.begin || plain[r.begin-1]!=r.symbol);\n            assert(r.end==plain.size()\
    \ || plain[r.end]!=r.symbol);\n        }\n        for (I c=-4;c<=4;++c) {\n  \
    \          U seen=0;\n            for (std::size_t i=0;i<plain.size();++i) {\n\
    \                assert(idx.rank(c,i)==seen);\n                if (plain[i]==c)\
    \ assert(idx.select(c,seen++)==i);\n            }\n            assert(idx.rank(c,plain.size())==seen\
    \ && !idx.select(c,seen));\n        }\n        for (int q=0;q<75;++q) {\n    \
    \        auto a=rng()%(plain.size()+1),b=rng()%(plain.size()+1);\n           \
    \ if (a>b) std::swap(a,b);\n            const I c=int(rng()%9)-4;\n          \
    \  std::vector<U> want;\n            for (auto x=a;x<b;++x) if (plain[x]==c) want.push_back(x);\n\
    \            assert(idx.count(c,a,b)==want.size());\n            for (std::size_t\
    \ k=0;k<want.size();++k) assert(idx.select_in(c,a,b,k)==want[k]);\n          \
    \  assert(!idx.select_in(c,a,b,want.size()));\n        }\n    }\n    constexpr\
    \ U max=std::numeric_limits<U>::max();\n    const TextRun<int> huge[]={{4,max-11},{7,7},{4,4}};\n\
    \    const RunLengthIndex<int> idx(huge);\n    assert(idx.size()==max && idx.rank(4,max)==max-7\
    \ && idx.select(4,max-8)==max-1);\n    assert(idx.rank(7,max-7)==4 && idx.select(7,6)==max-5);\n\
    \    assert(idx.count(7,max-14,max-1)==7);\n    assert(idx.select_in(7,max-14,max-1,6)==max-5);\n\
    \    assert(idx.select_in(4,0,max,max-8)==max-1);\n    assert(!idx.select_in(4,0,max,max));\n\
    \    try { idx.at(max); assert(false); } catch (const std::out_of_range&) {}\n\
    \    const TextRun<int> bad[]={{1,max},{2,1}};\n    try { RunLengthIndex<int>\
    \ fail(bad); assert(false); } catch (const std::overflow_error&) {}\n    const\
    \ auto abs_less=[](int x,int y){return std::abs(x)<std::abs(y);};\n    const TextRun<int>\
    \ eq[]={{7,1},{-7,2},{4,0},{7,3}};\n    const RunLengthIndex<int,decltype(abs_less)>\
    \ combined(eq,abs_less);\n    assert(combined.runs()==1 && combined.rank(-7,6)==6\
    \ && combined.at(5)==7);\n}\n"
  code: "#include \"../daily/string/RunLengthIndex.hpp\"\n#include <cassert>\n#include\
    \ <random>\n#include <vector>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\n\nint main() {\n    std::mt19937 rng(81066);\n    for\
    \ (int t=0;t<3600;++t) {\n        std::vector<TextRun<I>> runs;\n        std::vector<I>\
    \ plain;\n        const auto n=rng()%26;\n        for (unsigned i=0;i<n;++i) {\n\
    \            const I c=int(rng()%7)-3;\n            const U len=rng()%6;\n   \
    \         runs.push_back({c,len});\n            plain.insert(plain.end(),len,c);\n\
    \        }\n        const RunLengthIndex<I> idx(runs);\n        assert(idx.size()==plain.size());\n\
    \        for (std::size_t i=0;i<plain.size();++i) {\n            const auto& r=idx.run_at(i);\n\
    \            assert(r.symbol==plain[i] && r.begin<=i && i<r.end && idx.at(i)==plain[i]);\n\
    \            assert(!r.begin || plain[r.begin-1]!=r.symbol);\n            assert(r.end==plain.size()\
    \ || plain[r.end]!=r.symbol);\n        }\n        for (I c=-4;c<=4;++c) {\n  \
    \          U seen=0;\n            for (std::size_t i=0;i<plain.size();++i) {\n\
    \                assert(idx.rank(c,i)==seen);\n                if (plain[i]==c)\
    \ assert(idx.select(c,seen++)==i);\n            }\n            assert(idx.rank(c,plain.size())==seen\
    \ && !idx.select(c,seen));\n        }\n        for (int q=0;q<75;++q) {\n    \
    \        auto a=rng()%(plain.size()+1),b=rng()%(plain.size()+1);\n           \
    \ if (a>b) std::swap(a,b);\n            const I c=int(rng()%9)-4;\n          \
    \  std::vector<U> want;\n            for (auto x=a;x<b;++x) if (plain[x]==c) want.push_back(x);\n\
    \            assert(idx.count(c,a,b)==want.size());\n            for (std::size_t\
    \ k=0;k<want.size();++k) assert(idx.select_in(c,a,b,k)==want[k]);\n          \
    \  assert(!idx.select_in(c,a,b,want.size()));\n        }\n    }\n    constexpr\
    \ U max=std::numeric_limits<U>::max();\n    const TextRun<int> huge[]={{4,max-11},{7,7},{4,4}};\n\
    \    const RunLengthIndex<int> idx(huge);\n    assert(idx.size()==max && idx.rank(4,max)==max-7\
    \ && idx.select(4,max-8)==max-1);\n    assert(idx.rank(7,max-7)==4 && idx.select(7,6)==max-5);\n\
    \    assert(idx.count(7,max-14,max-1)==7);\n    assert(idx.select_in(7,max-14,max-1,6)==max-5);\n\
    \    assert(idx.select_in(4,0,max,max-8)==max-1);\n    assert(!idx.select_in(4,0,max,max));\n\
    \    try { idx.at(max); assert(false); } catch (const std::out_of_range&) {}\n\
    \    const TextRun<int> bad[]={{1,max},{2,1}};\n    try { RunLengthIndex<int>\
    \ fail(bad); assert(false); } catch (const std::overflow_error&) {}\n    const\
    \ auto abs_less=[](int x,int y){return std::abs(x)<std::abs(y);};\n    const TextRun<int>\
    \ eq[]={{7,1},{-7,2},{4,0},{7,3}};\n    const RunLengthIndex<int,decltype(abs_less)>\
    \ combined(eq,abs_less);\n    assert(combined.runs()==1 && combined.rank(-7,6)==6\
    \ && combined.at(5)==7);\n}\n"
  dependsOn:
  - daily/string/RunLengthIndex.hpp
  - daily/string/RunLengthPatternMatching.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/daily_run_length_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_run_length_index.cpp
layout: document
redirect_from:
- /library/tests/daily_run_length_index.cpp
- /library/tests/daily_run_length_index.cpp.html
title: tests/daily_run_length_index.cpp
---
