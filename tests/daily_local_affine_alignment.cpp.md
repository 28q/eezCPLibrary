---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AffineGapAlignment.hpp
    title: "\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\u30D7\u8CBB\u7528\u3067\u306E\
      \u5927\u57DF\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
  - icon: ':warning:'
    path: daily/string/LocalAffineAlignment.hpp
    title: "\u30D0\u30A4\u30C8\u5217\u306E\u30A2\u30D5\u30A3\u30F3\u30AE\u30E3\u30C3\
      \u30D7\u5C40\u6240\u30A2\u30E9\u30A4\u30F3\u30E1\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/LocalAffineAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html\n\
    #line 2 \"daily/string/AffineGapAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AffineGapAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class AlignmentColumn { pair, first_only, second_only\
    \ };\nstruct AffineGapCosts {\n    std::uint64_t mismatch, open, extend;\n};\n\
    struct AffineGapAlignment {\n    std::uint64_t cost;\n    std::vector<AlignmentColumn>\
    \ columns;\n};\n\n// A consecutive gap of length l costs open+(l-1)*extend.\n\
    inline AffineGapAlignment affine_gap_alignment(std::string_view a, std::string_view\
    \ b,\n                                               AffineGapCosts c, bool traceback\
    \ = true) {\n    using U = std::uint64_t;\n    using Row = std::array<U, 3>;\n\
    \    constexpr U inf = std::numeric_limits<U>::max();\n    const std::size_t n\
    \ = a.size(), m = b.size();\n    const U max_cost = std::max({c.mismatch, c.open,\
    \ c.extend});\n    if (n == std::numeric_limits<std::size_t>::max() || m == std::numeric_limits<std::size_t>::max()\
    \ ||\n        (max_cost && (n > (inf - 1) / max_cost || m > (inf - 1) / max_cost\
    \ - n)))\n        throw std::length_error(\"affine alignment length/cost overflow\"\
    );\n    std::vector<unsigned char> table;\n    if (traceback) {\n        if (n\
    \ + 1 > table.max_size() / (m + 1))\n            throw std::length_error(\"affine\
    \ alignment trace too large\");\n        table.resize((n + 1) * (m + 1));\n  \
    \  }\n    const Row unreachable{inf, inf, inf};\n    std::vector<Row> prev(m +\
    \ 1, unreachable), cur = prev;\n    const auto add = [&](U v, U x) { return v\
    \ == inf ? inf : v + x; };\n    for (std::size_t i = 0; i <= n; ++i) {\n     \
    \   for (std::size_t j = 0; j <= m; ++j) {\n            if (!i && !j) {\n    \
    \            cur[0] = {0, inf, inf};\n                continue;\n            }\n\
    \            unsigned char code = 0;\n            for (unsigned state = 0; state\
    \ < 3; ++state) {\n                cur[j][state] = inf;\n                if ((state\
    \ != 2 && !i) || (state != 1 && !j)) continue;\n                const Row& src\
    \ = state == 0 ? prev[j - 1] : state == 1 ? prev[j] : cur[j - 1];\n          \
    \      for (unsigned from = 0; from < 3; ++from) {\n                    const\
    \ U delta = state == 0 ? (a[i - 1] == b[j - 1] ? 0 : c.mismatch)\n           \
    \                                    : from == state ? c.extend : c.open;\n  \
    \                  if (const U x = add(src[from], delta); x < cur[j][state]) {\n\
    \                        cur[j][state] = x;\n                        code = static_cast<unsigned\
    \ char>((code & ~(3u << (2 * state))) | (from << (2 * state)));\n            \
    \        }\n                }\n            }\n            if (traceback) table[i\
    \ * (m + 1) + j] = code;\n        }\n        cur.swap(prev);\n    }\n    const\
    \ auto best = std::min_element(prev[m].begin(), prev[m].end());\n    AffineGapAlignment\
    \ out{*best, {}};\n    if (traceback) {\n        unsigned state = unsigned(best\
    \ - prev[m].begin());\n        for (std::size_t i = n, j = m; i || j;) {\n   \
    \         const auto from = (table[i * (m + 1) + j] >> (2 * state)) & 3u;\n  \
    \          out.columns.push_back(static_cast<AlignmentColumn>(state));\n     \
    \       if (state != 2) --i;\n            if (state != 1) --j;\n            state\
    \ = from;\n        }\n        std::reverse(out.columns.begin(), out.columns.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 10 \"daily/string/LocalAffineAlignment.hpp\"\
    \n#include <utility>\n#line 12 \"daily/string/LocalAffineAlignment.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct LocalAffineScore {\n    std::int64_t match=2,mismatch=-1;\n\
    \    std::int64_t operator()(unsigned char a,unsigned char b) const {\n      \
    \  return a==b ? match : mismatch;\n    }\n};\nstruct LocalAffineGaps {\n    std::int64_t\
    \ first_open=2,first_extend=1,second_open=2,second_extend=1;\n};\nstruct LocalAffineAlignment\
    \ {\n    std::int64_t score=0;\n    std::pair<std::size_t,std::size_t> first_range{},second_range{};\n\
    \    std::vector<AlignmentColumn> columns;\n};\n\ntemplate<class PairScore=LocalAffineScore>\n\
    LocalAffineAlignment local_affine_alignment(std::string_view a,std::string_view\
    \ b,\n                                           PairScore pair_score={},LocalAffineGaps\
    \ gap={},\n                                           bool traceback=true) {\n\
    \    using Id=std::size_t;\n    using I=std::int64_t;\n    constexpr I max_value=1000000000000LL;\n\
    \    const Id n=a.size(),m=b.size();\n    if (n>9000000 || m>9000000-n)\n    \
    \    throw std::length_error(\"local affine alignment length limit\");\n    for\
    \ (I x:{gap.first_open,gap.first_extend,gap.second_open,gap.second_extend})\n\
    \        if (x<0 || x>max_value) throw std::invalid_argument(\"local affine gap\
    \ cost outside [0,1e12]\");\n    LocalAffineAlignment out;\n    if (n==0 || m==0)\
    \ return out;\n\n    struct Entry { I score=0; std::uint32_t first=0,second=0;\
    \ };\n    using Row=std::array<Entry,3>;\n    std::vector<Row> previous(m+1),current(m+1);\n\
    \    std::vector<unsigned char> trace;\n    if (traceback) {\n        if (n+1>trace.max_size()/(m+1))\
    \ throw std::length_error(\"local affine alignment trace too large\");\n     \
    \   trace.resize((n+1)*(m+1));\n    }\n    unsigned end=3;\n    for (Id i=1;i<=n;++i)\
    \ {\n        current[0]={};\n        for (Id j=1;j<=m;++j) {\n            const\
    \ auto raw=pair_score(static_cast<unsigned char>(a[i-1]),static_cast<unsigned\
    \ char>(b[j-1]));\n            if (!std::in_range<I>(raw))\n                throw\
    \ std::invalid_argument(\"local affine pair score outside [-1e12,1e12]\");\n \
    \           const I gain=raw;\n            if (gain < -max_value || gain > max_value)\n\
    \                throw std::invalid_argument(\"local affine pair score outside\
    \ [-1e12,1e12]\");\n            unsigned code=0;\n            for (unsigned type=0;type<3;++type)\
    \ {\n                const auto& from=type==0 ? previous[j-1] : type==1 ? previous[j]\
    \ : current[j-1];\n                Entry best{};\n                unsigned pred=3;\n\
    \                if (!type && gain>0)\n                    best={gain,static_cast<std::uint32_t>(i-1),static_cast<std::uint32_t>(j-1)};\n\
    \                for (unsigned k=0;k<3;++k) if (from[k].score>0) {\n         \
    \           const I change=type==0 ? gain :\n                        type==1 ?\
    \ -(k==type ? gap.first_extend : gap.first_open)\n                           \
    \     : -(k==type ? gap.second_extend : gap.second_open);\n                  \
    \  const I value=from[k].score+change;\n                    if (value>best.score)\
    \ {\n                        best={value,from[k].first,from[k].second};\n    \
    \                    pred=k;\n                    }\n                }\n     \
    \           current[j][type]=best;\n                code|=pred<<(2*type);\n  \
    \              if (best.score>out.score) {\n                    out.score=best.score;\n\
    \                    out.first_range={best.first,i};\n                    out.second_range={best.second,j};\n\
    \                    end=type;\n                }\n            }\n           \
    \ if (traceback) trace[i*(m+1)+j]=static_cast<unsigned char>(code);\n        }\n\
    \        current.swap(previous);\n    }\n\n    if (traceback && end!=3) {\n  \
    \      Id i=out.first_range.second,j=out.second_range.second;\n        for (unsigned\
    \ type=end;type!=3;) {\n            out.columns.push_back(static_cast<AlignmentColumn>(type));\n\
    \            const unsigned pred=(trace[i*(m+1)+j]>>(2*type))&3u;\n          \
    \  if (type!=2) --i;\n            if (type!=1) --j;\n            type=pred;\n\
    \        }\n        std::reverse(out.columns.begin(),out.columns.end());\n   \
    \ }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_local_affine_alignment.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nusing I=std::int64_t;\nusing Id=std::size_t;\n\ntemplate<class\
    \ Score>\nstatic I brute(std::string_view a,std::string_view b,Score pair,LocalAffineGaps\
    \ g) {\n    I best=0;\n    const auto visit=[&](auto&& self,Id i,Id j,int last,I\
    \ score)->void {\n        best=std::max(best,score);\n        if (i<a.size() &&\
    \ j<b.size()) self(self,i+1,j+1,0,score+pair(a[i],b[j]));\n        if (i<a.size())\
    \ self(self,i+1,j,1,score-(last==1 ? g.first_extend : g.first_open));\n      \
    \  if (j<b.size()) self(self,i,j+1,2,score-(last==2 ? g.second_extend : g.second_open));\n\
    \    };\n    for (Id i=0;i<=a.size();++i)\n        for (Id j=0;j<=b.size();++j)\
    \ visit(visit,i,j,-1,0);\n    return best;\n}\n\ntemplate<class Score>\nstatic\
    \ void verify(std::string_view a,std::string_view b,Score pair,LocalAffineGaps\
    \ g) {\n    const auto got=local_affine_alignment(a,b,pair,g);\n    const auto\
    \ rolled=local_affine_alignment(a,b,pair,g,false);\n    assert(got.score==brute(a,b,pair,g)\
    \ && got.score==rolled.score);\n    assert(got.first_range==rolled.first_range\
    \ && got.second_range==rolled.second_range && rolled.columns.empty());\n    const\
    \ auto [as,ae]=got.first_range;\n    const auto [bs,be]=got.second_range;\n  \
    \  Id i=as,j=bs;\n    I score=0;\n    int previous=-1;\n    for (const auto type:got.columns)\
    \ {\n        const int t=static_cast<int>(type);\n        if (type==AlignmentColumn::pair)\
    \ {\n            assert(i<a.size() && j<b.size());\n            score+=pair(a[i++],b[j++]);\n\
    \        } else if (type==AlignmentColumn::first_only) {\n            ++i;\n \
    \           score-=previous==t ? g.first_extend : g.first_open;\n        } else\
    \ {\n            ++j;\n            score-=previous==t ? g.second_extend : g.second_open;\n\
    \        }\n        previous=t;\n    }\n    assert(i==ae && j==be && ae<=a.size()\
    \ && be<=b.size() && score==got.score);\n    if (!score) assert(!ae && !be &&\
    \ got.columns.empty());\n}\n\nint main() {\n    const auto a=local_affine_alignment(\"\
    xxABC\",\"ABCyy\");\n    assert(a.score==6 && a.first_range==std::make_pair(Id(2),Id(5))\
    \ &&\n           a.second_range==std::make_pair(Id(0),Id(3)));\n    const auto\
    \ gaps=LocalAffineGaps{1,0,7,6};\n    const auto b=local_affine_alignment(\"aXXXb\"\
    ,\"ab\",LocalAffineScore{5,-6},gaps);\n    assert(b.score==9 && b.columns.size()==5);\n\
    \    verify(\"aXXXb\",\"ab\",LocalAffineScore{5,-6},gaps);\n    verify(\"\",\"\
    \",LocalAffineScore{5,-6},gaps);\n    verify(\"\",\"abc\",LocalAffineScore{5,-6},gaps);\n\
    \    verify(\"aaa\",\"aaa\",LocalAffineScore{-1,-2},gaps);\n    verify(\"axxxa\"\
    ,\"ayyyya\",LocalAffineScore{100,-900},{1,1,1,1});\n\n    std::mt19937 rng(63272);\n\
    \    for (int t=0;t<9500;++t) {\n        std::string a(rng()%7,'a'),b(rng()%7,'a');\n\
    \        for (auto& c:a) c+=rng()%4;\n        for (auto& c:b) c+=rng()%4;\n  \
    \      std::array<I,16> weights{};\n        for (auto& w:weights)\n          \
    \  w=t%7 ? I(rng()%17)-8 : (I(rng()%3)-1)*1000000000000LL;\n        const auto\
    \ del=[&]() -> I {return t%7 ? rng()%9 : I(rng()%2)*1000000000000LL;};\n     \
    \   verify(a,b,[&](unsigned char x,unsigned char y){return weights[4*(x-'a')+(y-'a')];},\n\
    \               {del(),del(),del(),del()});\n    }\n    bool caught=false;\n \
    \   try { (void)local_affine_alignment(\"a\",\"b\",LocalAffineScore{},LocalAffineGaps{-1,0,0,0});\
    \ }\n    catch(const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void)local_affine_alignment(\"a\",\"b\",[](unsigned\
    \ char,unsigned char){return ~std::uint64_t(0);}); }\n    catch(const std::invalid_argument&)\
    \ { caught=true; }\n    assert(caught);\n    const std::string x(1500,'a'),y(1400,'a');\n\
    \    const auto stress=local_affine_alignment(x,y,LocalAffineScore{1000000000000LL,0},{},false);\n\
    \    assert(stress.score==1400000000000000LL && stress.columns.empty());\n}\n"
  code: "#include \"../daily/string/LocalAffineAlignment.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Id=std::size_t;\n\ntemplate<class Score>\nstatic I brute(std::string_view\
    \ a,std::string_view b,Score pair,LocalAffineGaps g) {\n    I best=0;\n    const\
    \ auto visit=[&](auto&& self,Id i,Id j,int last,I score)->void {\n        best=std::max(best,score);\n\
    \        if (i<a.size() && j<b.size()) self(self,i+1,j+1,0,score+pair(a[i],b[j]));\n\
    \        if (i<a.size()) self(self,i+1,j,1,score-(last==1 ? g.first_extend : g.first_open));\n\
    \        if (j<b.size()) self(self,i,j+1,2,score-(last==2 ? g.second_extend :\
    \ g.second_open));\n    };\n    for (Id i=0;i<=a.size();++i)\n        for (Id\
    \ j=0;j<=b.size();++j) visit(visit,i,j,-1,0);\n    return best;\n}\n\ntemplate<class\
    \ Score>\nstatic void verify(std::string_view a,std::string_view b,Score pair,LocalAffineGaps\
    \ g) {\n    const auto got=local_affine_alignment(a,b,pair,g);\n    const auto\
    \ rolled=local_affine_alignment(a,b,pair,g,false);\n    assert(got.score==brute(a,b,pair,g)\
    \ && got.score==rolled.score);\n    assert(got.first_range==rolled.first_range\
    \ && got.second_range==rolled.second_range && rolled.columns.empty());\n    const\
    \ auto [as,ae]=got.first_range;\n    const auto [bs,be]=got.second_range;\n  \
    \  Id i=as,j=bs;\n    I score=0;\n    int previous=-1;\n    for (const auto type:got.columns)\
    \ {\n        const int t=static_cast<int>(type);\n        if (type==AlignmentColumn::pair)\
    \ {\n            assert(i<a.size() && j<b.size());\n            score+=pair(a[i++],b[j++]);\n\
    \        } else if (type==AlignmentColumn::first_only) {\n            ++i;\n \
    \           score-=previous==t ? g.first_extend : g.first_open;\n        } else\
    \ {\n            ++j;\n            score-=previous==t ? g.second_extend : g.second_open;\n\
    \        }\n        previous=t;\n    }\n    assert(i==ae && j==be && ae<=a.size()\
    \ && be<=b.size() && score==got.score);\n    if (!score) assert(!ae && !be &&\
    \ got.columns.empty());\n}\n\nint main() {\n    const auto a=local_affine_alignment(\"\
    xxABC\",\"ABCyy\");\n    assert(a.score==6 && a.first_range==std::make_pair(Id(2),Id(5))\
    \ &&\n           a.second_range==std::make_pair(Id(0),Id(3)));\n    const auto\
    \ gaps=LocalAffineGaps{1,0,7,6};\n    const auto b=local_affine_alignment(\"aXXXb\"\
    ,\"ab\",LocalAffineScore{5,-6},gaps);\n    assert(b.score==9 && b.columns.size()==5);\n\
    \    verify(\"aXXXb\",\"ab\",LocalAffineScore{5,-6},gaps);\n    verify(\"\",\"\
    \",LocalAffineScore{5,-6},gaps);\n    verify(\"\",\"abc\",LocalAffineScore{5,-6},gaps);\n\
    \    verify(\"aaa\",\"aaa\",LocalAffineScore{-1,-2},gaps);\n    verify(\"axxxa\"\
    ,\"ayyyya\",LocalAffineScore{100,-900},{1,1,1,1});\n\n    std::mt19937 rng(63272);\n\
    \    for (int t=0;t<9500;++t) {\n        std::string a(rng()%7,'a'),b(rng()%7,'a');\n\
    \        for (auto& c:a) c+=rng()%4;\n        for (auto& c:b) c+=rng()%4;\n  \
    \      std::array<I,16> weights{};\n        for (auto& w:weights)\n          \
    \  w=t%7 ? I(rng()%17)-8 : (I(rng()%3)-1)*1000000000000LL;\n        const auto\
    \ del=[&]() -> I {return t%7 ? rng()%9 : I(rng()%2)*1000000000000LL;};\n     \
    \   verify(a,b,[&](unsigned char x,unsigned char y){return weights[4*(x-'a')+(y-'a')];},\n\
    \               {del(),del(),del(),del()});\n    }\n    bool caught=false;\n \
    \   try { (void)local_affine_alignment(\"a\",\"b\",LocalAffineScore{},LocalAffineGaps{-1,0,0,0});\
    \ }\n    catch(const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void)local_affine_alignment(\"a\",\"b\",[](unsigned\
    \ char,unsigned char){return ~std::uint64_t(0);}); }\n    catch(const std::invalid_argument&)\
    \ { caught=true; }\n    assert(caught);\n    const std::string x(1500,'a'),y(1400,'a');\n\
    \    const auto stress=local_affine_alignment(x,y,LocalAffineScore{1000000000000LL,0},{},false);\n\
    \    assert(stress.score==1400000000000000LL && stress.columns.empty());\n}\n"
  dependsOn:
  - daily/string/LocalAffineAlignment.hpp
  - daily/string/AffineGapAlignment.hpp
  isVerificationFile: false
  path: tests/daily_local_affine_alignment.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_local_affine_alignment.cpp
layout: document
redirect_from:
- /library/tests/daily_local_affine_alignment.cpp
- /library/tests/daily_local_affine_alignment.cpp.html
title: tests/daily_local_affine_alignment.cpp
---
