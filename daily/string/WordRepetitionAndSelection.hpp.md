---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_08.cpp
    title: tests/sequence_text2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordRepetitionAndSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepetitionAndSelection.hpp
  bundledCode: "#line 2 \"daily/string/WordRepetitionAndSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordRepetitionAndSelection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace word_selection_exact {\ninline void add(std::uint64_t&\
    \ x,std::uint64_t y){\n    if(y>std::numeric_limits<std::uint64_t>::max()-x)throw\
    \ std::overflow_error(\"exact word count exceeds uint64\");\n    x+=y;\n}\n}\n\
    // Duplicate each individual source byte zero or one extra time.\ninline std::string\
    \ smallest_optional_duplication(std::string_view s) {\n    std::string out;\n\
    \    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n\
    \        out.append(s.substr(l,r-l));\n        if(r<s.size()&&static_cast<unsigned\
    \ char>(s[l])<static_cast<unsigned char>(s[r]))out.append(s.substr(l,r-l));\n\
    \        l=r;}\n    return out;\n}\n\ninline std::optional<std::pair<std::string,std::string>>\
    \ split_sum_avoiding_digits(std::string_view number,std::string_view forbidden=\"\
    4\"){\n    if(number.empty()||(number.size()>1&&number[0]=='0'))throw std::invalid_argument(\"\
    canonical decimal required\");\n    for(char c:number)if(c<'0'||c>'9')throw std::invalid_argument(\"\
    decimal digit required\");\n    std::array<bool,10> allowed;allowed.fill(true);\n\
    \    for(char c:forbidden){if(c<'1'||c>'9')throw std::invalid_argument(\"only\
    \ nonzero digits may be forbidden\");allowed[c-'0']=false;}\n    struct From{unsigned\
    \ char prev=255,pair=0;};std::vector<std::array<From,8>> hist(number.size()+1);hist[0][0].prev=0;\n\
    \    for(std::size_t i=0;i<number.size();++i){auto d=number[number.size()-1-i]-'0';\n\
    \        for(unsigned st=0;st<8;++st)if(hist[i][st].prev!=255)\n            for(int\
    \ x=0;x<10;++x)if(allowed[x])for(int y=0;y<10;++y)if(allowed[y]){\n          \
    \      auto sum=x+y+int(st&1);if(sum%10!=d)continue;\n                auto nxt=(sum/10)|(int(st)&6)|(x?2:0)|(y?4:0);\n\
    \                if(hist[i+1][nxt].prev==255)hist[i+1][nxt]={static_cast<unsigned\
    \ char>(st),static_cast<unsigned char>(10*x+y)};}}\n    if(hist.back()[6].prev==255)return\
    \ {};\n    std::string x,y;unsigned st=6;for(auto i=number.size();i>0;--i){auto\
    \ p=hist[i][st];x+=char('0'+p.pair/10);y+=char('0'+p.pair%10);st=p.prev;}\n  \
    \  x.erase(0,x.find_first_not_of('0'));y.erase(0,y.find_first_not_of('0'));return\
    \ std::pair{std::move(x),std::move(y)};\n}\n\nstruct BinaryPreferenceChoice {std::uint64_t\
    \ cost;std::string word;};\n// Minimize total Hamming distance to explicit preferences,\
    \ excluding explicit forbidden words.\ninline std::optional<BinaryPreferenceChoice>\
    \ least_complaint_unlisted_word(std::size_t length,const std::vector<std::string>&\
    \ preferences,\n                                                             \
    \             const std::set<std::string>& forbidden){\n    std::vector<std::size_t>\
    \ one(length);\n    auto check=[&](const std::string& w){if(w.size()!=length||w.find_first_not_of(\"\
    01\")!=w.npos)throw std::invalid_argument(\"equal-length binary words required\"\
    );};\n    for(auto& w:preferences){check(w);for(std::size_t i=0;i<length;++i)one[i]+=w[i]=='1';}\n\
    \    for(auto& w:forbidden)check(w);\n    if(length&&preferences.size()>std::numeric_limits<std::uint64_t>::max()/length)throw\
    \ std::length_error(\"cost cap\");\n    using Candidate=std::pair<std::uint64_t,std::string>;std::vector<Candidate>\
    \ current{{0,\"\"}};\n    for(std::size_t i=0;i<length;++i){std::vector<Candidate>\
    \ next;\n        for(auto& [cost,w]:current){next.emplace_back(cost+one[i],w+'0');next.emplace_back(cost+preferences.size()-one[i],w+'1');}\n\
    \        std::sort(next.begin(),next.end());if(next.size()>forbidden.size()+1)next.resize(forbidden.size()+1);current=std::move(next);}\n\
    \    for(auto& [c,w]:current)if(!forbidden.contains(w))return BinaryPreferenceChoice{c,std::move(w)};\n\
    \    return {};\n}\n\n// Keep only paths having no proper ancestor among the listed\
    \ absolute paths.\ninline std::vector<std::string> minimal_listed_directory_roots(const\
    \ std::vector<std::string>& paths){\n    std::vector<std::string> keys;for(auto&\
    \ p:paths){\n        if(p.empty()||p[0]!='/'||(p.size()>1&&p.back()=='/')||p.find(\"\
    //\")!=p.npos)throw std::invalid_argument(\"canonical absolute components required\"\
    );\n        for(std::size_t l=1;l<p.size();){auto r=p.find('/',l);if(r==p.npos)r=p.size();auto\
    \ piece=std::string_view(p).substr(l,r-l);\n            if(piece==\".\"||piece==\"\
    ..\")throw std::invalid_argument(\"dot components are not canonical\");\n    \
    \        l=r+1;}\n        keys.push_back(p==\"/\"?p:p+\"/\");}\n    std::sort(keys.begin(),keys.end());std::vector<std::string>\
    \ ans;std::string last;\n    for(auto& key:keys)if(last.empty()||!key.starts_with(last)){\n\
    \        ans.push_back(key==\"/\"?key:key.substr(0,key.size()-1));last=key;}\n\
    \    return ans;\n}\n\n// Distinct nonempty binary subsequences in canonical notation:\
    \ only \"0\" may begin with 0.\ninline std::uint32_t distinct_canonical_binary_subsequences(std::string_view\
    \ s) {\n    constexpr std::uint32_t mod=1000000007;std::uint32_t zero=0,one=0,standalone=0;\n\
    \    for(char c:s){auto n=(zero+one)%mod;if(c=='1')one=(n+1)%mod;\n        else\
    \ if(c=='0'){zero=n;standalone=1;}else throw std::invalid_argument(\"two binary\
    \ digits required\");}\n    return ((zero+one)%mod+standalone)%mod;\n}\n\ninline\
    \ std::uint64_t single_substitution_substring_pairs(std::string_view a,std::string_view\
    \ b){\n    std::uint64_t count=0;\n    auto diagonal=[&](std::size_t i,std::size_t\
    \ j){std::uint64_t equal=0,one=0;\n        for(;i<a.size()&&j<b.size();++i,++j){\n\
    \            if(a[i]==b[j])++equal;else{one=equal+1;equal=0;}word_selection_exact::add(count,one);}\n\
    \    };\n    if(a.empty()||b.empty())return 0;\n    for(std::size_t i=0;i<a.size();++i)diagonal(i,0);\n\
    \    for(std::size_t j=1;j<b.size();++j)diagonal(0,j);\n    return count;\n}\n\
    \ninline std::size_t longest_two_source_palindromic_subsequence(std::string_view\
    \ a,std::string_view b){\n    if(a.empty()||b.empty())return 0;\n    std::string\
    \ s(a);s+=b;std::vector<std::size_t> dp(s.size());std::size_t best=0;\n    for(auto\
    \ i=s.size();i>0;){--i;std::size_t inner=0;dp[i]=1;\n        for(auto j=i+1;j<s.size();++j){auto\
    \ old=dp[j];if(s[i]==s[j]){\n            dp[j]=inner+2;if(i<a.size()&&j>=a.size())best=std::max(best,dp[j]);}\n\
    \            else dp[j]=std::max(old,dp[j-1]);\n            inner=old;}}\n   \
    \ return best;\n}\n\n// For every nonempty substring, sum the maximum number of\
    \ ordered, nonoverlapping\n// copies of pattern obtainable as subsequences (positions\
    \ may be skipped).\ninline std::uint64_t sum_substring_pattern_harvest(std::string_view\
    \ s,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    empty pattern would be unbounded\");\n    std::vector<std::uint64_t> count(pattern.size()),next(count.size());std::uint64_t\
    \ ending=0,sum=0;\n    for(char c:s){++count[0];std::fill(next.begin(),next.end(),0);\n\
    \        for(std::size_t phase=0;phase<count.size();++phase){\n            auto\
    \ q=phase;if(c==pattern[phase]&&++q==pattern.size()){q=0;word_selection_exact::add(ending,count[phase]);}\n\
    \            next[q]+=count[phase];\n        }\n        word_selection_exact::add(sum,ending);count.swap(next);}\n\
    \    return sum;\n}\n\n// Score ()=1, (A)=2*score(A), AB=score(A)+score(B).\n\
    inline std::uint64_t nested_pair_reduction_score(std::string_view s){\n    std::size_t\
    \ depth=0;bool was_open=false;std::uint64_t ans=0;\n    for(char c:s){if(c=='('){++depth;was_open=true;}\n\
    \        else if(c==')'&&depth){--depth;if(was_open){if(depth>=64)throw std::overflow_error(\"\
    parenthesis score exceeds uint64\");\n                word_selection_exact::add(ans,std::uint64_t(1)<<depth);}was_open=false;}\n\
    \        else throw std::invalid_argument(\"unbalanced parentheses\");}\n    if(depth)throw\
    \ std::invalid_argument(\"unbalanced parentheses\");\n    return ans;\n}\n\ninline\
    \ std::string strip_outer_primitive_pairs(std::string_view s){\n    std::size_t\
    \ depth=0;std::string out;for(char c:s){if(c=='('){if(depth++)out+=c;}\n     \
    \   else if(c==')'&&depth){if(--depth)out+=c;}else throw std::invalid_argument(\"\
    unbalanced parentheses\");}\n    if(depth)throw std::invalid_argument(\"unbalanced\
    \ parentheses\");\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordRepetitionAndSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordRepetitionAndSelection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace word_selection_exact {\ninline void add(std::uint64_t&\
    \ x,std::uint64_t y){\n    if(y>std::numeric_limits<std::uint64_t>::max()-x)throw\
    \ std::overflow_error(\"exact word count exceeds uint64\");\n    x+=y;\n}\n}\n\
    // Duplicate each individual source byte zero or one extra time.\ninline std::string\
    \ smallest_optional_duplication(std::string_view s) {\n    std::string out;\n\
    \    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n\
    \        out.append(s.substr(l,r-l));\n        if(r<s.size()&&static_cast<unsigned\
    \ char>(s[l])<static_cast<unsigned char>(s[r]))out.append(s.substr(l,r-l));\n\
    \        l=r;}\n    return out;\n}\n\ninline std::optional<std::pair<std::string,std::string>>\
    \ split_sum_avoiding_digits(std::string_view number,std::string_view forbidden=\"\
    4\"){\n    if(number.empty()||(number.size()>1&&number[0]=='0'))throw std::invalid_argument(\"\
    canonical decimal required\");\n    for(char c:number)if(c<'0'||c>'9')throw std::invalid_argument(\"\
    decimal digit required\");\n    std::array<bool,10> allowed;allowed.fill(true);\n\
    \    for(char c:forbidden){if(c<'1'||c>'9')throw std::invalid_argument(\"only\
    \ nonzero digits may be forbidden\");allowed[c-'0']=false;}\n    struct From{unsigned\
    \ char prev=255,pair=0;};std::vector<std::array<From,8>> hist(number.size()+1);hist[0][0].prev=0;\n\
    \    for(std::size_t i=0;i<number.size();++i){auto d=number[number.size()-1-i]-'0';\n\
    \        for(unsigned st=0;st<8;++st)if(hist[i][st].prev!=255)\n            for(int\
    \ x=0;x<10;++x)if(allowed[x])for(int y=0;y<10;++y)if(allowed[y]){\n          \
    \      auto sum=x+y+int(st&1);if(sum%10!=d)continue;\n                auto nxt=(sum/10)|(int(st)&6)|(x?2:0)|(y?4:0);\n\
    \                if(hist[i+1][nxt].prev==255)hist[i+1][nxt]={static_cast<unsigned\
    \ char>(st),static_cast<unsigned char>(10*x+y)};}}\n    if(hist.back()[6].prev==255)return\
    \ {};\n    std::string x,y;unsigned st=6;for(auto i=number.size();i>0;--i){auto\
    \ p=hist[i][st];x+=char('0'+p.pair/10);y+=char('0'+p.pair%10);st=p.prev;}\n  \
    \  x.erase(0,x.find_first_not_of('0'));y.erase(0,y.find_first_not_of('0'));return\
    \ std::pair{std::move(x),std::move(y)};\n}\n\nstruct BinaryPreferenceChoice {std::uint64_t\
    \ cost;std::string word;};\n// Minimize total Hamming distance to explicit preferences,\
    \ excluding explicit forbidden words.\ninline std::optional<BinaryPreferenceChoice>\
    \ least_complaint_unlisted_word(std::size_t length,const std::vector<std::string>&\
    \ preferences,\n                                                             \
    \             const std::set<std::string>& forbidden){\n    std::vector<std::size_t>\
    \ one(length);\n    auto check=[&](const std::string& w){if(w.size()!=length||w.find_first_not_of(\"\
    01\")!=w.npos)throw std::invalid_argument(\"equal-length binary words required\"\
    );};\n    for(auto& w:preferences){check(w);for(std::size_t i=0;i<length;++i)one[i]+=w[i]=='1';}\n\
    \    for(auto& w:forbidden)check(w);\n    if(length&&preferences.size()>std::numeric_limits<std::uint64_t>::max()/length)throw\
    \ std::length_error(\"cost cap\");\n    using Candidate=std::pair<std::uint64_t,std::string>;std::vector<Candidate>\
    \ current{{0,\"\"}};\n    for(std::size_t i=0;i<length;++i){std::vector<Candidate>\
    \ next;\n        for(auto& [cost,w]:current){next.emplace_back(cost+one[i],w+'0');next.emplace_back(cost+preferences.size()-one[i],w+'1');}\n\
    \        std::sort(next.begin(),next.end());if(next.size()>forbidden.size()+1)next.resize(forbidden.size()+1);current=std::move(next);}\n\
    \    for(auto& [c,w]:current)if(!forbidden.contains(w))return BinaryPreferenceChoice{c,std::move(w)};\n\
    \    return {};\n}\n\n// Keep only paths having no proper ancestor among the listed\
    \ absolute paths.\ninline std::vector<std::string> minimal_listed_directory_roots(const\
    \ std::vector<std::string>& paths){\n    std::vector<std::string> keys;for(auto&\
    \ p:paths){\n        if(p.empty()||p[0]!='/'||(p.size()>1&&p.back()=='/')||p.find(\"\
    //\")!=p.npos)throw std::invalid_argument(\"canonical absolute components required\"\
    );\n        for(std::size_t l=1;l<p.size();){auto r=p.find('/',l);if(r==p.npos)r=p.size();auto\
    \ piece=std::string_view(p).substr(l,r-l);\n            if(piece==\".\"||piece==\"\
    ..\")throw std::invalid_argument(\"dot components are not canonical\");\n    \
    \        l=r+1;}\n        keys.push_back(p==\"/\"?p:p+\"/\");}\n    std::sort(keys.begin(),keys.end());std::vector<std::string>\
    \ ans;std::string last;\n    for(auto& key:keys)if(last.empty()||!key.starts_with(last)){\n\
    \        ans.push_back(key==\"/\"?key:key.substr(0,key.size()-1));last=key;}\n\
    \    return ans;\n}\n\n// Distinct nonempty binary subsequences in canonical notation:\
    \ only \"0\" may begin with 0.\ninline std::uint32_t distinct_canonical_binary_subsequences(std::string_view\
    \ s) {\n    constexpr std::uint32_t mod=1000000007;std::uint32_t zero=0,one=0,standalone=0;\n\
    \    for(char c:s){auto n=(zero+one)%mod;if(c=='1')one=(n+1)%mod;\n        else\
    \ if(c=='0'){zero=n;standalone=1;}else throw std::invalid_argument(\"two binary\
    \ digits required\");}\n    return ((zero+one)%mod+standalone)%mod;\n}\n\ninline\
    \ std::uint64_t single_substitution_substring_pairs(std::string_view a,std::string_view\
    \ b){\n    std::uint64_t count=0;\n    auto diagonal=[&](std::size_t i,std::size_t\
    \ j){std::uint64_t equal=0,one=0;\n        for(;i<a.size()&&j<b.size();++i,++j){\n\
    \            if(a[i]==b[j])++equal;else{one=equal+1;equal=0;}word_selection_exact::add(count,one);}\n\
    \    };\n    if(a.empty()||b.empty())return 0;\n    for(std::size_t i=0;i<a.size();++i)diagonal(i,0);\n\
    \    for(std::size_t j=1;j<b.size();++j)diagonal(0,j);\n    return count;\n}\n\
    \ninline std::size_t longest_two_source_palindromic_subsequence(std::string_view\
    \ a,std::string_view b){\n    if(a.empty()||b.empty())return 0;\n    std::string\
    \ s(a);s+=b;std::vector<std::size_t> dp(s.size());std::size_t best=0;\n    for(auto\
    \ i=s.size();i>0;){--i;std::size_t inner=0;dp[i]=1;\n        for(auto j=i+1;j<s.size();++j){auto\
    \ old=dp[j];if(s[i]==s[j]){\n            dp[j]=inner+2;if(i<a.size()&&j>=a.size())best=std::max(best,dp[j]);}\n\
    \            else dp[j]=std::max(old,dp[j-1]);\n            inner=old;}}\n   \
    \ return best;\n}\n\n// For every nonempty substring, sum the maximum number of\
    \ ordered, nonoverlapping\n// copies of pattern obtainable as subsequences (positions\
    \ may be skipped).\ninline std::uint64_t sum_substring_pattern_harvest(std::string_view\
    \ s,std::string_view pattern){\n    if(pattern.empty())throw std::invalid_argument(\"\
    empty pattern would be unbounded\");\n    std::vector<std::uint64_t> count(pattern.size()),next(count.size());std::uint64_t\
    \ ending=0,sum=0;\n    for(char c:s){++count[0];std::fill(next.begin(),next.end(),0);\n\
    \        for(std::size_t phase=0;phase<count.size();++phase){\n            auto\
    \ q=phase;if(c==pattern[phase]&&++q==pattern.size()){q=0;word_selection_exact::add(ending,count[phase]);}\n\
    \            next[q]+=count[phase];\n        }\n        word_selection_exact::add(sum,ending);count.swap(next);}\n\
    \    return sum;\n}\n\n// Score ()=1, (A)=2*score(A), AB=score(A)+score(B).\n\
    inline std::uint64_t nested_pair_reduction_score(std::string_view s){\n    std::size_t\
    \ depth=0;bool was_open=false;std::uint64_t ans=0;\n    for(char c:s){if(c=='('){++depth;was_open=true;}\n\
    \        else if(c==')'&&depth){--depth;if(was_open){if(depth>=64)throw std::overflow_error(\"\
    parenthesis score exceeds uint64\");\n                word_selection_exact::add(ans,std::uint64_t(1)<<depth);}was_open=false;}\n\
    \        else throw std::invalid_argument(\"unbalanced parentheses\");}\n    if(depth)throw\
    \ std::invalid_argument(\"unbalanced parentheses\");\n    return ans;\n}\n\ninline\
    \ std::string strip_outer_primitive_pairs(std::string_view s){\n    std::size_t\
    \ depth=0;std::string out;for(char c:s){if(c=='('){if(depth++)out+=c;}\n     \
    \   else if(c==')'&&depth){if(--depth)out+=c;}else throw std::invalid_argument(\"\
    unbalanced parentheses\");}\n    if(depth)throw std::invalid_argument(\"unbalanced\
    \ parentheses\");\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordRepetitionAndSelection.hpp
  requiredBy:
  - tests/sequence_text2_08.cpp
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordRepetitionAndSelection.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u53CD\u5FA9\u30FB\u90E8\u5206\u5217\u9078\u629E\u30FB\
  \u7E2E\u7D04"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-optional-double-smallest-word"></a>

## 各文字を高々一度複製する辞書順最小語

バイト列に対し、各位置の文字をその場に1個追加するか、そのままにするか選んで得られる辞書順最小語を求める。

- **API:** `smallest_optional_duplication(s)`。符号なしバイト順、空文字可。
- **根拠:** 同じ文字のラン内の複製位置は区別できない。次の異字より小さいランは全部倍化し、大きいランは増やさない方が最初の異字で有利。末尾ランは短い方が小さい。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-sum-two-avoiding-decimal-summands"></a>

## 禁止桁を含まない二つの正整数の和に分解

非負整数の十進表記と禁止する非零桁集合に対し、禁止桁を含まない2つの正整数の和に書けるか判定し、一例を求める。

- **API:** `split_sum_avoiding_digits(number,forbidden="4")`。入力は先頭ゼロのない十進数。0は禁止できない。禁止値を変えてもカードは1件。
- **根拠:** 下位桁から2個の許可数字を選んで出力桁を合わせ、繰上がりと両数の非零桁の有無を記録する。最後は繰上がり0・両方非零のみ受理。先頭の0は使えるので最後に除いてよい。
- **計算量:** 十進基数固定で $O(N)$ 時間・空間。

<a id="text-unlisted-binary-preference-optimum"></a>

## 禁止文字列を除く二値列のハミング距離和最小化

等長の二値文字列群と禁止文字列集合に対し、各入力文字列とのハミング距離の和を最小化する禁止集合外の二値列を求める。

- **API:** `least_complaint_unlisted_word(length,preferences,forbidden)`。全語が0/1のみで指定長。全不満数の上界を uint64 内に制限。
- **根拠:** 各桁の不一致数は独立な費用。禁止数 $F$ なら各段で安い接頭辞を $F+1$ 個だけ残す。落とす接頭辞には同じ接尾辞を付けても常に先行する $F+1$ 候補があるので、最後に最適な禁止外の語を失わない。
- **計算量:** 長さ $L$・希望数 $P$・禁止数 $F$ で $O((P+F)L+(F+1)(L+1)^2\log(F+2))$ 時間、追加 $O((F+1)(L+1))$ 空間。

<a id="text-prune-listed-descendant-paths"></a>

## 一覧に祖先があるディレクトリをまとめて除去

絶対パスの一覧に対し、別の掲載パスの配下にあるものと重複を除き、根になる掲載パスだけを求める。

- **API:** `minimal_listed_directory_roots(paths)`。ファイル操作はしない。絶対表記、非空成分、. と .. 不使用、末尾 / はルートのみ。
- **根拠:** 終端にも / を付けたキーを用いると、祖先関係が成分境界つき接頭辞と一致する。辞書順では同じ接頭辞のキーが連続するため、直前に採用した根と比べればよい。
- **計算量:** パス数 $M$・最大長 $L$・総長 $T$ で $O(T+M(L+1)\log(M+2))$ 時間、$O(T+M)$ 空間。

<a id="text-count-canonical-binary-subseqs"></a>

## 部分列として作れる正規二進表記を重複なく数える

二進列に対し、文字を削除して得られる、0単独以外に先頭ゼロのない相異なる非空表記の個数を求める。

- **API:** `distinct_canonical_binary_subsequences(s)`。0単独は1種類。空語は数えない。
- **根拠:** 先頭1で末尾が0/1の相異なる語数を保持する。新しい桁を末尾に付けられる全ての語を数え直して、その桁で終わる語数だけを置き換える。1を読むと単独1も加え、単独0は最後に別に加える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-count-one-edit-window-pairs"></a>

## 一文字だけ違う部分文字列の位置対を数える

二語に対し、同じ長さの非空連続片をそれぞれから選び、相違位置がちょうど1個になる開始位置・長さの組を数える。

- **API:** `single_substitution_substring_pairs(a,b)`。同じ綴りでも位置が異なれば別。答えがuint64を超えれば overflow_error。
- **根拠:** 開始位置差を固定して対角線を走査する。同字なら相違1個の接尾辞数は維持され、完全一致接尾辞が1伸びる。異字ならそれまでの完全一致接尾辞に1字付けたものと現在の1字だけが該当する。
- **計算量:** 非空長 $N,M$ に対し $O(NM)$ 時間、$O(1)$ 空間。空入力は即座に0。

<a id="text-two-word-subsequence-palindrome"></a>

## 両語から非空部分列を選んで最長回文を作る

二つの語に対し、各語から非空の部分列を1つずつ選んで順に連結し、得られる回文の最長長を求める。

- **API:** `longest_two_source_palindromic_subsequence(a,b)`。両語から少なくとも1文字が必要。
- **根拠:** 連結上の区間最長回文部分列DPを1行で更新する。左端に第1語、右端に第2語の同じ文字を置く更新だけ答え候補とすれば、両側の非空性を満たす全回文が対象になる。
- **計算量:** 全長 $T$ で $O(T^2)$ 時間、$O(T)$ 空間。

<a id="text-substring-spelling-yield"></a>

## 各部分文字列内の非交差な目標部分列最大個数の全区間総和

文字列と非空パターンに対し、各非空連続区間に含まれる、互いに添字を共有せず順に抽出できるパターンの部分列の最大個数を求め、全区間で合計する。

- **API:** `sum_substring_pattern_harvest(s,pattern)`。各コピーの文字は飛び飛びでよいが、次のコピーは前のコピーの後から取る。uint64 超過は overflow_error。
- **根拠:** 1区間なら各文字を最も早く取る貪欲が、以後を最大に残す。右端を1文字進めるたび、同じ待機位置の開始点をまとめて遷移させ、完走した個数を現右端の得点に加える。
- **計算量:** パターン長 $M>0$、本文長 $N$ として $O(NM+M)$ 時間、$O(M)$ 空間。

<a id="text-score-nested-pair-reduction"></a>

## 括弧の基本対を1、入れ子を倍、連結を和として縮約

正しい括弧列に対し、基本対を1、非空列を1対で包むと倍、2列を連結すると和と定めた値を求める。

- **API:** `nested_pair_reduction_score(s)`。空列は0。不正な括弧は invalid_argument。値がuint64を超えれば overflow_error。
- **根拠:** 各基本対の寄与は、それを包む対の個数 $d$ に対する $2^d$。直前が開きだった閉じを検出し、その時点の深さで加算すればよい。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-remove-one-outer-layer-per-primitive"></a>

## 原始正則括弧列ごとの外側1対除去

正しい括弧列に対し、深さが0に戻るたびに得られる各原始ブロックから外側の1対だけを除いた列を求める。

- **API:** `strip_outer_primitive_pairs(s)`。不正な括弧列は invalid_argument。原始ブロックが () のとき、そのブロックの出力は空。
- **根拠:** 開き直前または閉じ直後の深さが0の記号に限って原始ブロック境界である。これだけを出力せず、他の記号は順に残す。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordRepetitionAndSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(smallest_optional_duplication("PEEL")=="PEEEEL");
    auto pair=split_sum_avoiding_digits("4"); assert(pair && std::stoi(pair->first)+std::stoi(pair->second)==4);
    std::vector<std::string> preferences(2, "00");
    preferences.emplace_back("11");
    const std::set<std::string> forbidden{"00"};
    auto choice=least_complaint_unlisted_word(2,preferences,forbidden);
    assert(choice && choice->word=="01" && choice->cost==3);
    assert(!least_complaint_unlisted_word(1,{},{"0","1"}));
    assert(minimal_listed_directory_roots({"/a","/a/x","/ab"})==std::vector<std::string>({"/a","/ab"}));
    assert(distinct_canonical_binary_subsequences("001")==2);
    assert(single_substitution_substring_pairs("aba","baba")==6);
    assert(longest_two_source_palindromic_subsequence("cacb","cbba")==5);
    assert(sum_substring_pattern_harvest("aaa","aa")==3);
    assert(nested_pair_reduction_score("(()(()))")==6);
    assert(strip_outer_primitive_pairs("(()())(())")=="()()()");
}
~~~
