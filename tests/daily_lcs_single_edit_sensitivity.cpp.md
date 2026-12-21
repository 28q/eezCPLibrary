---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/LcsSingleEditSensitivity.hpp
    title: "\u4E00\u6587\u5B57\u306E\u633F\u5165\u30FB\u524A\u9664\u30FB\u7F6E\u63DB\
      \u5F8C\u306E\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/LcsSingleEditSensitivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LcsSingleEditSensitivity.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <string_view>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass LcsSingleEditSensitivity {\npublic:\n    LcsSingleEditSensitivity(std::string_view\
    \ source,std::string_view target)\n        : n_(source.size()) {\n        const\
    \ Id m=target.size();\n        if (n_==std::numeric_limits<Id>::max() || m==std::numeric_limits<Id>::max()\
    \ ||\n            std::min(n_,m)>=std::numeric_limits<V>::max())\n           \
    \ throw std::length_error(\"LCS single-edit sensitivity length\");\n        symbol_.fill(none);\n\
    \        for (const unsigned char c:target) if (symbol_[c]==none) symbol_[c]=alphabet_++;\n\
    \        if (!alphabet_) return;\n\n        std::vector<V> pref;\n        if (n_+1>pref.max_size()/(m+1)\
    \ || n_+1>insert_.max_size()/alphabet_)\n            throw std::length_error(\"\
    LCS single-edit sensitivity storage\");\n        pref.resize((n_+1)*(m+1));\n\
    \        const auto f=[&](Id i,Id j)->V& {return pref[i*(m+1)+j];};\n        for\
    \ (Id i=0;i<n_;++i)\n            for (Id j=0;j<m;++j)\n                f(i+1,j+1)=std::max({f(i,j+1),f(i+1,j),V(f(i,j)+(source[i]==target[j]))});\n\
    \        baseline_=f(n_,m);\n        insert_.resize((n_+1)*alphabet_);\n     \
    \   replace_.resize(n_*alphabet_);\n        erase_.resize(n_);\n        std::vector<V>\
    \ suffix(m+1),cur(m+1);\n        for (Id i=n_+1;i-- >0;) {\n            if (i<n_)\
    \ {\n                auto& removed=erase_[i];\n                removed=f(i,m);\n\
    \                for (Id j=0;j<m;++j) {\n                    removed=std::max(removed,V(f(i,j)+suffix[j]));\n\
    \                    auto& cell=replace_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                    cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \                }\n                for (Id j=m;j-- >0;)\n                   \
    \ cur[j]=std::max({suffix[j],cur[j+1],V(suffix[j+1]+(source[i]==target[j]))});\n\
    \                suffix.swap(cur);\n            }\n            for (Id j=0;j<m;++j)\
    \ {\n                auto& cell=insert_[i*alphabet_+symbol_[static_cast<unsigned\
    \ char>(target[j])]];\n                cell=std::max(cell,V(f(i,j)+1+suffix[j+1]));\n\
    \            }\n        }\n    }\n\n    std::size_t source_size() const { return\
    \ n_; }\n    std::uint32_t baseline() const { return baseline_; }\n\n    std::uint32_t\
    \ after_insert(std::size_t i,unsigned char c) const {\n        if (i>n_) throw\
    \ std::out_of_range(\"LCS single-edit insertion position\");\n        const auto\
    \ k=symbol_[c];\n        return k==none ? baseline_ : std::max(baseline_,insert_[i*alphabet_+k]);\n\
    \    }\n    std::uint32_t after_erase(std::size_t i) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"LCS single-edit deletion position\");\n        return\
    \ alphabet_ ? erase_[i] : 0;\n    }\n    std::uint32_t after_replace(std::size_t\
    \ i,unsigned char c) const {\n        const auto skipped=after_erase(i);\n   \
    \     const auto k=symbol_[c];\n        return k==none ? skipped : std::max(skipped,replace_[i*alphabet_+k]);\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using V=std::uint32_t;\n  \
    \  static constexpr Id none=256;\n    Id n_,alphabet_=0;\n    V baseline_=0;\n\
    \    std::array<Id,256> symbol_{};\n    std::vector<V> insert_,replace_,erase_;\n\
    };\n\n} // namespace eez::daily\n#line 2 \"tests/daily_lcs_single_edit_sensitivity.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nusing Id=std::size_t;\nusing V=std::uint32_t;\n\nstatic V lcs(std::string_view\
    \ a,std::string_view b) {\n    std::vector<V> row(b.size()+1);\n    for (auto\
    \ i=a.size();i-- >0;) {\n        V diagonal=0;\n        for (auto j=b.size();j--\
    \ >0;) {\n            const auto old=row[j];\n            if (a[i]==b[j]) row[j]=diagonal+1;\n\
    \            else row[j]=std::max(row[j],row[j+1]);\n            diagonal=old;\n\
    \        }\n    }\n    return row.front();\n}\n\nstatic void verify(const std::string&\
    \ a,const std::string& b,std::string_view candidates) {\n    const LcsSingleEditSensitivity\
    \ index(a,b);\n    assert(index.baseline()==lcs(a,b) && index.source_size()==a.size());\n\
    \    for (Id i=0;i<=a.size();++i) {\n        for (const auto c:candidates) {\n\
    \            auto edited=a;\n            edited.insert(i,1,c);\n            assert(index.after_insert(i,static_cast<unsigned\
    \ char>(c))==lcs(edited,b));\n        }\n        if (i==a.size()) break;\n   \
    \     auto erased=a;\n        erased.erase(i,1);\n        assert(index.after_erase(i)==lcs(erased,b));\n\
    \        for (const auto c:candidates) {\n            auto edited=a;\n       \
    \     edited[i]=c;\n            assert(index.after_replace(i,static_cast<unsigned\
    \ char>(c))==lcs(edited,b));\n        }\n    }\n}\n\nint main() {\n    verify(\"\
    \",\"\",{});\n    verify(\"\",\"abc\",\"abc\");\n    verify(\"abc\",\"\",\"abcd\"\
    );\n    verify(\"ac\",\"abc\",\"abc\");\n    for (unsigned u=1;u<32;++u) {\n \
    \       std::string a;\n        for (auto x=u;x>1;x>>=1) a.push_back('a'+(x&1));\n\
    \        for (unsigned v=1;v<32;++v) {\n            std::string b;\n         \
    \   for (auto x=v;x>1;x>>=1) b.push_back('a'+(x&1));\n            verify(a,b,\"\
    abc\");\n        }\n    }\n    std::mt19937 rng(67274);\n    for (int t=0;t<3700;++t)\
    \ {\n        const auto c=[&]() {return t%4==0 ? char(rng()%256) : char('a'+rng()%5);};\n\
    \        std::string a(rng()%20,'a'),b(rng()%20,'a'),test(5,'a');\n        for\
    \ (auto& x:a) x=c();\n        for (auto& x:b) x=c();\n        for (auto& x:test)\
    \ x=c();\n        verify(a,b,test);\n    }\n    std::string all;\n    for (int\
    \ x=0;x<256;++x) all.push_back(static_cast<char>(x));\n    auto reverse=all;\n\
    \    std::reverse(reverse.begin(),reverse.end());\n    verify(reverse.substr(0,11),all,std::string(\"\
    \\0\\xff\\xef\",3));\n    const LcsSingleEditSensitivity index(\"aaaa\",all);\n\
    \    bool threw=false;\n    try { (void)index.after_replace(4,'a'); } catch (const\
    \ std::out_of_range&) { threw=true; }\n    assert(threw);\n    threw=false;\n\
    \    try { (void)index.after_insert(5,'a'); } catch (const std::out_of_range&)\
    \ { threw=true; }\n    assert(threw);\n\n    const LcsSingleEditSensitivity long_text(std::string(1400,'a'),std::string(1500,'a'));\n\
    \    assert(long_text.baseline()==1400 && long_text.after_insert(1400,'a')==1401);\n\
    \    assert(long_text.after_erase(1337)==1399 && long_text.after_replace(728,'b')==1399);\n\
    }\n"
  code: "#include \"../daily/string/LcsSingleEditSensitivity.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using V=std::uint32_t;\n\nstatic V lcs(std::string_view a,std::string_view b)\
    \ {\n    std::vector<V> row(b.size()+1);\n    for (auto i=a.size();i-- >0;) {\n\
    \        V diagonal=0;\n        for (auto j=b.size();j-- >0;) {\n            const\
    \ auto old=row[j];\n            if (a[i]==b[j]) row[j]=diagonal+1;\n         \
    \   else row[j]=std::max(row[j],row[j+1]);\n            diagonal=old;\n      \
    \  }\n    }\n    return row.front();\n}\n\nstatic void verify(const std::string&\
    \ a,const std::string& b,std::string_view candidates) {\n    const LcsSingleEditSensitivity\
    \ index(a,b);\n    assert(index.baseline()==lcs(a,b) && index.source_size()==a.size());\n\
    \    for (Id i=0;i<=a.size();++i) {\n        for (const auto c:candidates) {\n\
    \            auto edited=a;\n            edited.insert(i,1,c);\n            assert(index.after_insert(i,static_cast<unsigned\
    \ char>(c))==lcs(edited,b));\n        }\n        if (i==a.size()) break;\n   \
    \     auto erased=a;\n        erased.erase(i,1);\n        assert(index.after_erase(i)==lcs(erased,b));\n\
    \        for (const auto c:candidates) {\n            auto edited=a;\n       \
    \     edited[i]=c;\n            assert(index.after_replace(i,static_cast<unsigned\
    \ char>(c))==lcs(edited,b));\n        }\n    }\n}\n\nint main() {\n    verify(\"\
    \",\"\",{});\n    verify(\"\",\"abc\",\"abc\");\n    verify(\"abc\",\"\",\"abcd\"\
    );\n    verify(\"ac\",\"abc\",\"abc\");\n    for (unsigned u=1;u<32;++u) {\n \
    \       std::string a;\n        for (auto x=u;x>1;x>>=1) a.push_back('a'+(x&1));\n\
    \        for (unsigned v=1;v<32;++v) {\n            std::string b;\n         \
    \   for (auto x=v;x>1;x>>=1) b.push_back('a'+(x&1));\n            verify(a,b,\"\
    abc\");\n        }\n    }\n    std::mt19937 rng(67274);\n    for (int t=0;t<3700;++t)\
    \ {\n        const auto c=[&]() {return t%4==0 ? char(rng()%256) : char('a'+rng()%5);};\n\
    \        std::string a(rng()%20,'a'),b(rng()%20,'a'),test(5,'a');\n        for\
    \ (auto& x:a) x=c();\n        for (auto& x:b) x=c();\n        for (auto& x:test)\
    \ x=c();\n        verify(a,b,test);\n    }\n    std::string all;\n    for (int\
    \ x=0;x<256;++x) all.push_back(static_cast<char>(x));\n    auto reverse=all;\n\
    \    std::reverse(reverse.begin(),reverse.end());\n    verify(reverse.substr(0,11),all,std::string(\"\
    \\0\\xff\\xef\",3));\n    const LcsSingleEditSensitivity index(\"aaaa\",all);\n\
    \    bool threw=false;\n    try { (void)index.after_replace(4,'a'); } catch (const\
    \ std::out_of_range&) { threw=true; }\n    assert(threw);\n    threw=false;\n\
    \    try { (void)index.after_insert(5,'a'); } catch (const std::out_of_range&)\
    \ { threw=true; }\n    assert(threw);\n\n    const LcsSingleEditSensitivity long_text(std::string(1400,'a'),std::string(1500,'a'));\n\
    \    assert(long_text.baseline()==1400 && long_text.after_insert(1400,'a')==1401);\n\
    \    assert(long_text.after_erase(1337)==1399 && long_text.after_replace(728,'b')==1399);\n\
    }\n"
  dependsOn:
  - daily/string/LcsSingleEditSensitivity.hpp
  isVerificationFile: false
  path: tests/daily_lcs_single_edit_sensitivity.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_lcs_single_edit_sensitivity.cpp
layout: document
redirect_from:
- /library/tests/daily_lcs_single_edit_sensitivity.cpp
- /library/tests/daily_lcs_single_edit_sensitivity.cpp.html
title: tests/daily_lcs_single_edit_sensitivity.cpp
---
