---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TeachOneSharedLanguage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeachOneSharedLanguage.hpp
  bundledCode: "#line 2 \"daily/algorithm/TeachOneSharedLanguage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TeachOneSharedLanguage.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SharedLanguagePlan{std::optional<std::size_t>\
    \ language;std::vector<std::size_t> teach;};\ninline std::optional<SharedLanguagePlan>\
    \ teach_one_shared_language(std::size_t languages,std::span<const std::vector<std::size_t>>\
    \ known,std::span<const std::pair<std::size_t,std::size_t>> friends_){\n    std::vector<std::vector<std::size_t>>\
    \ a(known.begin(),known.end());for(auto&v:a){for(auto x:v)if(x>=languages)throw\
    \ std::out_of_range(\"language\");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());}\n\
    \    std::vector<bool> need(a.size());for(auto [u,v]:friends_){if(u>=a.size()||v>=a.size())throw\
    \ std::out_of_range(\"friend\");\n        std::size_t i=0,j=0;while(i<a[u].size()&&j<a[v].size()&&a[u][i]!=a[v][j]){if(a[u][i]<a[v][j])++i;else\
    \ ++j;}if(i==a[u].size()||j==a[v].size()){need[u]=true;need[v]=true;}}\n    if(std::none_of(need.begin(),need.end(),[](bool\
    \ x){return x;}))return SharedLanguagePlan{};\n    if(!languages)return std::nullopt;\n\
    \    std::vector<std::size_t> count(languages);for(std::size_t i=0;i<a.size();++i)if(need[i])for(auto\
    \ x:a[i])++count[x];\n    auto lang=std::size_t(std::max_element(count.begin(),count.end())-count.begin());SharedLanguagePlan\
    \ out{lang,{}};for(std::size_t i=0;i<a.size();++i)if(need[i]&&!std::binary_search(a[i].begin(),a[i].end(),lang))out.teach.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeachOneSharedLanguage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TeachOneSharedLanguage.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SharedLanguagePlan{std::optional<std::size_t>\
    \ language;std::vector<std::size_t> teach;};\ninline std::optional<SharedLanguagePlan>\
    \ teach_one_shared_language(std::size_t languages,std::span<const std::vector<std::size_t>>\
    \ known,std::span<const std::pair<std::size_t,std::size_t>> friends_){\n    std::vector<std::vector<std::size_t>>\
    \ a(known.begin(),known.end());for(auto&v:a){for(auto x:v)if(x>=languages)throw\
    \ std::out_of_range(\"language\");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());}\n\
    \    std::vector<bool> need(a.size());for(auto [u,v]:friends_){if(u>=a.size()||v>=a.size())throw\
    \ std::out_of_range(\"friend\");\n        std::size_t i=0,j=0;while(i<a[u].size()&&j<a[v].size()&&a[u][i]!=a[v][j]){if(a[u][i]<a[v][j])++i;else\
    \ ++j;}if(i==a[u].size()||j==a[v].size()){need[u]=true;need[v]=true;}}\n    if(std::none_of(need.begin(),need.end(),[](bool\
    \ x){return x;}))return SharedLanguagePlan{};\n    if(!languages)return std::nullopt;\n\
    \    std::vector<std::size_t> count(languages);for(std::size_t i=0;i<a.size();++i)if(need[i])for(auto\
    \ x:a[i])++count[x];\n    auto lang=std::size_t(std::max_element(count.begin(),count.end())-count.begin());SharedLanguagePlan\
    \ out{lang,{}};for(std::size_t i=0;i<a.size();++i)if(need[i]&&!std::binary_search(a[i].begin(),a[i].end(),lang))out.teach.push_back(i);return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TeachOneSharedLanguage.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TeachOneSharedLanguage.hpp
layout: document
title: "\u6307\u5B9A\u30DA\u30A2\u3059\u3079\u3066\u306E\u96C6\u5408\u3092\u5171\u901A\
  \u8981\u7D20\u4ED8\u304D\u306B\u3059\u308B\u5358\u4E00\u30E9\u30D9\u30EB\u306E\u6700\
  \u5C11\u8FFD\u52A0"
---

各人が習得済みの言語集合と、会話したい友人対がある。全計画で一つだけ言語を選び、任意の人に追加で教えられる。 全友人対が共通語を持つための最少人数、選ぶ言語、教える人の一覧を返す。

## API

`teach_one_shared_language(language_count,known,friends)`。人・言語は0始まり。既に全対が会話できるとき `language` は未設定、教える人は空。言語が0で不可能なら `nullopt`。

~~~cpp
#include "daily/algorithm/TeachOneSharedLanguage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> a{ {0},{1},{0,1} }; std::vector<std::pair<std::size_t,std::size_t>> f{ {0,1},{1,2} }; auto p=teach_one_shared_language(2,a,f); assert(p && p->teach.size()==1);
}
~~~

## 正当性と計算量

既に共通語がある対には教えなくてよい。残りの各対の両端は最終的に選んだ一言語を両方が持つしかない。したがって端点集合だけを集め、もともと知っている端点数が最大の言語を選べば、残る未習得者への授業が必要十分。

人・言語・対を $N,L,E$、既習言語記載を $S$、一人当たり最大言語数を $D$ として時間 $O(N+L+S\log(D+2)+ED)$、空間 $O(N+L+S)$。
