---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_03.cpp
    title: tests/sequence_text2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_03_samples.cpp
    title: tests/sequence_text2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndFactors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndFactors.hpp
  bundledCode: "#line 2 \"daily/string/WordSplicesAndFactors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndFactors.hpp.html\n\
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
    #line 4 \"daily/string/WordSplicesAndFactors.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#line 7 \"daily/string/WordSplicesAndFactors.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#line 10 \"daily/string/WordSplicesAndFactors.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <unordered_map>\n#line 17 \"daily/string/WordSplicesAndFactors.hpp\"\
    \n\nnamespace eez::daily {\n\n// Recover a word A whose reverse was inserted at\
    \ cut p of A. Source has length 2|A|.\nstruct ReverseInsertionSource { std::string\
    \ word; std::size_t cut; };\ninline std::optional<ReverseInsertionSource> undo_reverse_word_insert(std::string_view\
    \ s) {\n    if (s.size()%2) return {};\n    auto n=s.size()/2;\n    std::string\
    \ rev(s.substr(n)); std::reverse(rev.begin(),rev.end());\n    auto at=kmp_occurrences(rev+rev,s.substr(0,n));\n\
    \    if(at.empty())return {};\n    auto p=n-at.front(); // first occurrence starts\
    \ in [0,n]\n    return ReverseInsertionSource{std::string(s.substr(0,p))+std::string(s.substr(p+n)),p};\n\
    }\n\n// At cut i take i prefix bytes and |t|-i suffix bytes of s;\n// a literal\
    \ wildcard may stand for any one byte in either input.\ninline std::vector<std::size_t>\
    \ wildcard_end_splice_cuts(std::string_view s,std::string_view t,char wild='?')\
    \ {\n    const auto n=s.size(),m=t.size();\n    if(n<m)return {};\n    auto same=[&](char\
    \ a,char b){return a==b||a==wild||b==wild;};\n    std::size_t l=0,r=m;\n    while(l<m&&same(s[l],t[l]))++l;\n\
    \    while(r&&same(s[n-m+r-1],t[r-1]))--r;\n    std::vector<std::size_t> ans;\n\
    \    if(r<=l){ans.resize(l-r+1);std::iota(ans.begin(),ans.end(),r);}\n    return\
    \ ans;\n}\n\n// Count ordered pairs of supplied words (same index allowed) whose\
    \ concatenation\n// contains all of target as a subsequence. Equal words still\
    \ have distinct indices.\ninline std::uint64_t ordered_join_subsequence_pairs(std::span<const\
    \ std::string> words,std::string_view target) {\n    const auto m=target.size();\n\
    \    std::vector<std::size_t> left(m+1),right(m+1);\n    for(const auto& w:words)\
    \ {\n        std::size_t j=0;for(char c:w)if(j<m&&c==target[j])++j; ++left[j];\n\
    \        j=m;for(auto i=w.size();i--;)if(j&&w[i]==target[j-1])--j;\n        ++right[m-j];\n\
    \    }\n    for(std::size_t i=m;i;--i)right[i-1]+=right[i];\n    std::uint64_t\
    \ out=0;\n    for(std::size_t i=0;i<=m;++i) {\n        const auto a=left[i],b=right[m-i];\n\
    \        if(a&&b>(std::numeric_limits<std::uint64_t>::max()-out)/a)throw std::overflow_error(\"\
    ordered pair count\");\n        out+=std::uint64_t(a)*b;\n    }\n    return out;\n\
    }\n\n// Number of DISTINCT words obtained by inserting k letters from a fixed\n\
    // alphabet into one length-n source, modulo the specified contest prime.\ninline\
    \ std::uint32_t distinct_insertion_superwords(std::size_t n,std::size_t k,std::uint32_t\
    \ alphabet) {\n    constexpr std::uint64_t mod=1000000007;\n    if(!alphabet)throw\
    \ std::invalid_argument(\"positive alphabet required\");\n    if(n>=mod||k>=mod-n)throw\
    \ std::length_error(\"n+k must be below 1000000007\");\n    const std::uint64_t\
    \ a=alphabet%mod,b=(alphabet-1)%mod;\n    std::vector<std::uint64_t> power(k+1,1),inv(k+1,1);\n\
    \    for(std::size_t i=1;i<=k;++i) {\n        power[i]=power[i-1]*a%mod;\n   \
    \     if(i>1)inv[i]=mod-(mod/i)*inv[mod%i]%mod;\n    }\n    if(!n)return static_cast<std::uint32_t>(power[k]);\n\
    \    std::uint64_t comb=1,unmatched=1,ans=0;\n    for(std::size_t i=0;i<=k;++i){\n\
    \        ans=(ans+comb*unmatched%mod*power[k-i])%mod;\n        if(i!=k){comb=comb*(n+i)%mod*inv[i+1]%mod;unmatched=unmatched*b%mod;}\n\
    \    }\n    return static_cast<std::uint32_t>(ans);\n}\n\n// Erase all intervals\
    \ enclosed by matched parentheses. Unmatched delimiters remain.\ninline std::string\
    \ erase_matched_parenthetical_blocks(std::string_view s) {\n    std::string out;\
    \ std::vector<std::size_t> positions;\n    for(char c:s) {\n        if(c==')'&&!positions.empty())\
    \ {out.resize(positions.back());positions.pop_back();}\n        else {if(c=='(')positions.push_back(out.size());out.push_back(c);}\n\
    \    }\n    return out;\n}\n\nstruct RepeatedPatternRun { bool unbounded; std::size_t\
    \ copies, start; };\ninline RepeatedPatternRun longest_periodic_word_run(std::string_view\
    \ period,std::string_view pattern) {\n    if(period.empty()||pattern.empty())throw\
    \ std::invalid_argument(\"nonempty words required\");\n    const auto n=period.size(),m=pattern.size();\n\
    \    if(n>std::numeric_limits<std::size_t>::max()-(m-1))throw std::length_error(\"\
    virtual text length\");\n    std::vector<bool> match(n),seen(n);\n    auto pi=prefix_function(pattern);\n\
    \    for(std::size_t i=0,j=0,p=0;i<n+(m-1);++i) {\n        char c=period[p]; if(++p==n)p=0;\n\
    \        while(j&&c!=pattern[j])j=pi[j-1];\n        j+=c==pattern[j];if(j==m){match[i+1-m]=true;j=pi[j-1];}\n\
    \    }\n    const auto step=m%n;\n    auto next=[&](std::size_t i){return i>=n-step?i-(n-step):i+step;};\n\
    \    RepeatedPatternRun best{false,0,0};\n    for(std::size_t base=0;base<n;++base)\
    \ if(!seen[base]) {\n        auto j=base,miss=n;\n        do {seen[j]=true;if(!match[j])miss=j;j=next(j);}while(j!=base);\n\
    \        if(miss==n)return {true,0,base};\n        std::size_t len=0,start=0;\n\
    \        for(j=next(miss);j!=miss;j=next(j)) {\n            if(!match[j]){len=0;continue;}\n\
    \            if(!len)start=j;\n            if(++len>best.copies)best={false,len,start};\n\
    \        }\n    }\n    return best;\n}\n\n// Maximize number of chunks equal in\
    \ symmetric pairs (one central chunk allowed).\ninline std::vector<std::size_t>\
    \ mirrored_chunk_partition(std::string_view s) {\n    std::vector<std::size_t>\
    \ ends,widths;\n    std::size_t l=0,r=s.size();\n    while(l<r) {\n        std::size_t\
    \ d=1;\n        while(d<=(r-l)/2 && s.substr(l,d)!=s.substr(r-d,d)) ++d;\n   \
    \     if(d>(r-l)/2){ends.push_back(r);break;}\n        l+=d;r-=d;ends.push_back(l);widths.push_back(d);\n\
    \    }\n    for(auto i=widths.size();i--;)ends.push_back(ends.back()+widths[i]);\n\
    \    return ends;\n}\n\n// Partition into fewest nonempty factors with no repeated\
    \ byte INSIDE any factor.\ninline std::vector<std::size_t> unique_bytes_per_factor(std::string_view\
    \ s) {\n    std::array<std::size_t,256> last{}; std::vector<std::size_t> ends;\n\
    \    std::size_t start=0;\n    for(std::size_t i=0;i<s.size();++i) {\n       \
    \ auto& j=last[static_cast<unsigned char>(s[i])];\n        if(j>start){ends.push_back(i);start=i;}\n\
    \        j=i+1;\n    }\n    if(!s.empty())ends.push_back(s.size());\n    return\
    \ ends;\n}\n\n// Longest subsequence (leading zeroes allowed) with base-two value\
    \ at most bound.\ninline std::vector<std::size_t> bounded_binary_subsequence(std::string_view\
    \ s,std::uint64_t bound) {\n    std::vector<std::size_t> out;std::uint64_t value=0,place=1;\n\
    \    for(auto i=s.size();i--;) {\n        if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument(\"\
    binary word required\");\n        if(s[i]=='1') {\n            if(!place||place>bound-value)continue;\n\
    \            value+=place;\n        }\n        out.push_back(i); place=place>bound/2?0:place*2;\n\
    \    }\n    std::reverse(out.begin(),out.end());return out;\n}\n\n// Minimum number\
    \ of decimal summands containing only digits 0 and 1.\ninline std::vector<std::string>\
    \ decibinary_layers(std::string_view s) {\n    if(s.empty())throw std::invalid_argument(\"\
    decimal word required\");\n    int hi=0;\n    for(char c:s){if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal word required\");hi=std::max(hi,c-'0');}\n \
    \   std::vector<std::string> out(hi);\n    for(int d=1;d<=hi;++d)for(char c:s){\n\
    \        if(c-'0'>=d)out[d-1]+='1';\n        else if(!out[d-1].empty())out[d-1]+='0';\n\
    \    }\n    return out;\n}\n\n// Keep the request name when available, otherwise\
    \ append the least positive\n// parenthesized integer suffix yielding an unused\
    \ result. Existing suffixes are literal.\ninline std::vector<std::string> unique_suffix_names(std::span<const\
    \ std::string> requests) {\n    std::unordered_map<std::string,std::size_t> next;std::vector<std::string>\
    \ out;\n    for(const auto& s:requests) {\n        auto [it,fresh]=next.try_emplace(s,1);\n\
    \        if(fresh){out.push_back(s);continue;}\n        auto k=it->second; std::string\
    \ name;\n        do {name=s+\"(\"+std::to_string(k++)+\")\";}while(next.contains(name));\n\
    \        it->second=k;next.emplace(name,1);out.push_back(std::move(name));\n \
    \   }\n    return out;\n}\n\n// Longest subsequence of lowercase letters whose\
    \ successive ranks differ by <= limit.\ninline std::vector<std::size_t> bounded_letter_steps(std::string_view\
    \ s,unsigned limit) {\n    std::array<std::size_t,26> len{},end{};std::vector<std::size_t>\
    \ prev(s.size(),s.size());\n    limit=std::min(limit,25u);\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        if(s[i]<'a'||s[i]>'z')throw std::invalid_argument(\"\
    lowercase required\");\n        const auto x=unsigned(s[i]-'a');std::size_t best=0,at=s.size();\n\
    \        for(unsigned j=x>limit?x-limit:0;j<=std::min(25u,x+limit);++j)\n    \
    \        if(len[j]>best){best=len[j];at=end[j];}\n        prev[i]=at;len[x]=best+1;end[x]=i;\n\
    \    }\n    auto best=std::max_element(len.begin(),len.end());std::vector<std::size_t>\
    \ out;\n    if(*best)for(auto i=end[best-len.begin()];i<s.size();i=prev[i])out.push_back(i);\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndFactors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndFactors.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <unordered_map>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Recover a word A whose reverse was inserted at cut p of A. Source has\
    \ length 2|A|.\nstruct ReverseInsertionSource { std::string word; std::size_t\
    \ cut; };\ninline std::optional<ReverseInsertionSource> undo_reverse_word_insert(std::string_view\
    \ s) {\n    if (s.size()%2) return {};\n    auto n=s.size()/2;\n    std::string\
    \ rev(s.substr(n)); std::reverse(rev.begin(),rev.end());\n    auto at=kmp_occurrences(rev+rev,s.substr(0,n));\n\
    \    if(at.empty())return {};\n    auto p=n-at.front(); // first occurrence starts\
    \ in [0,n]\n    return ReverseInsertionSource{std::string(s.substr(0,p))+std::string(s.substr(p+n)),p};\n\
    }\n\n// At cut i take i prefix bytes and |t|-i suffix bytes of s;\n// a literal\
    \ wildcard may stand for any one byte in either input.\ninline std::vector<std::size_t>\
    \ wildcard_end_splice_cuts(std::string_view s,std::string_view t,char wild='?')\
    \ {\n    const auto n=s.size(),m=t.size();\n    if(n<m)return {};\n    auto same=[&](char\
    \ a,char b){return a==b||a==wild||b==wild;};\n    std::size_t l=0,r=m;\n    while(l<m&&same(s[l],t[l]))++l;\n\
    \    while(r&&same(s[n-m+r-1],t[r-1]))--r;\n    std::vector<std::size_t> ans;\n\
    \    if(r<=l){ans.resize(l-r+1);std::iota(ans.begin(),ans.end(),r);}\n    return\
    \ ans;\n}\n\n// Count ordered pairs of supplied words (same index allowed) whose\
    \ concatenation\n// contains all of target as a subsequence. Equal words still\
    \ have distinct indices.\ninline std::uint64_t ordered_join_subsequence_pairs(std::span<const\
    \ std::string> words,std::string_view target) {\n    const auto m=target.size();\n\
    \    std::vector<std::size_t> left(m+1),right(m+1);\n    for(const auto& w:words)\
    \ {\n        std::size_t j=0;for(char c:w)if(j<m&&c==target[j])++j; ++left[j];\n\
    \        j=m;for(auto i=w.size();i--;)if(j&&w[i]==target[j-1])--j;\n        ++right[m-j];\n\
    \    }\n    for(std::size_t i=m;i;--i)right[i-1]+=right[i];\n    std::uint64_t\
    \ out=0;\n    for(std::size_t i=0;i<=m;++i) {\n        const auto a=left[i],b=right[m-i];\n\
    \        if(a&&b>(std::numeric_limits<std::uint64_t>::max()-out)/a)throw std::overflow_error(\"\
    ordered pair count\");\n        out+=std::uint64_t(a)*b;\n    }\n    return out;\n\
    }\n\n// Number of DISTINCT words obtained by inserting k letters from a fixed\n\
    // alphabet into one length-n source, modulo the specified contest prime.\ninline\
    \ std::uint32_t distinct_insertion_superwords(std::size_t n,std::size_t k,std::uint32_t\
    \ alphabet) {\n    constexpr std::uint64_t mod=1000000007;\n    if(!alphabet)throw\
    \ std::invalid_argument(\"positive alphabet required\");\n    if(n>=mod||k>=mod-n)throw\
    \ std::length_error(\"n+k must be below 1000000007\");\n    const std::uint64_t\
    \ a=alphabet%mod,b=(alphabet-1)%mod;\n    std::vector<std::uint64_t> power(k+1,1),inv(k+1,1);\n\
    \    for(std::size_t i=1;i<=k;++i) {\n        power[i]=power[i-1]*a%mod;\n   \
    \     if(i>1)inv[i]=mod-(mod/i)*inv[mod%i]%mod;\n    }\n    if(!n)return static_cast<std::uint32_t>(power[k]);\n\
    \    std::uint64_t comb=1,unmatched=1,ans=0;\n    for(std::size_t i=0;i<=k;++i){\n\
    \        ans=(ans+comb*unmatched%mod*power[k-i])%mod;\n        if(i!=k){comb=comb*(n+i)%mod*inv[i+1]%mod;unmatched=unmatched*b%mod;}\n\
    \    }\n    return static_cast<std::uint32_t>(ans);\n}\n\n// Erase all intervals\
    \ enclosed by matched parentheses. Unmatched delimiters remain.\ninline std::string\
    \ erase_matched_parenthetical_blocks(std::string_view s) {\n    std::string out;\
    \ std::vector<std::size_t> positions;\n    for(char c:s) {\n        if(c==')'&&!positions.empty())\
    \ {out.resize(positions.back());positions.pop_back();}\n        else {if(c=='(')positions.push_back(out.size());out.push_back(c);}\n\
    \    }\n    return out;\n}\n\nstruct RepeatedPatternRun { bool unbounded; std::size_t\
    \ copies, start; };\ninline RepeatedPatternRun longest_periodic_word_run(std::string_view\
    \ period,std::string_view pattern) {\n    if(period.empty()||pattern.empty())throw\
    \ std::invalid_argument(\"nonempty words required\");\n    const auto n=period.size(),m=pattern.size();\n\
    \    if(n>std::numeric_limits<std::size_t>::max()-(m-1))throw std::length_error(\"\
    virtual text length\");\n    std::vector<bool> match(n),seen(n);\n    auto pi=prefix_function(pattern);\n\
    \    for(std::size_t i=0,j=0,p=0;i<n+(m-1);++i) {\n        char c=period[p]; if(++p==n)p=0;\n\
    \        while(j&&c!=pattern[j])j=pi[j-1];\n        j+=c==pattern[j];if(j==m){match[i+1-m]=true;j=pi[j-1];}\n\
    \    }\n    const auto step=m%n;\n    auto next=[&](std::size_t i){return i>=n-step?i-(n-step):i+step;};\n\
    \    RepeatedPatternRun best{false,0,0};\n    for(std::size_t base=0;base<n;++base)\
    \ if(!seen[base]) {\n        auto j=base,miss=n;\n        do {seen[j]=true;if(!match[j])miss=j;j=next(j);}while(j!=base);\n\
    \        if(miss==n)return {true,0,base};\n        std::size_t len=0,start=0;\n\
    \        for(j=next(miss);j!=miss;j=next(j)) {\n            if(!match[j]){len=0;continue;}\n\
    \            if(!len)start=j;\n            if(++len>best.copies)best={false,len,start};\n\
    \        }\n    }\n    return best;\n}\n\n// Maximize number of chunks equal in\
    \ symmetric pairs (one central chunk allowed).\ninline std::vector<std::size_t>\
    \ mirrored_chunk_partition(std::string_view s) {\n    std::vector<std::size_t>\
    \ ends,widths;\n    std::size_t l=0,r=s.size();\n    while(l<r) {\n        std::size_t\
    \ d=1;\n        while(d<=(r-l)/2 && s.substr(l,d)!=s.substr(r-d,d)) ++d;\n   \
    \     if(d>(r-l)/2){ends.push_back(r);break;}\n        l+=d;r-=d;ends.push_back(l);widths.push_back(d);\n\
    \    }\n    for(auto i=widths.size();i--;)ends.push_back(ends.back()+widths[i]);\n\
    \    return ends;\n}\n\n// Partition into fewest nonempty factors with no repeated\
    \ byte INSIDE any factor.\ninline std::vector<std::size_t> unique_bytes_per_factor(std::string_view\
    \ s) {\n    std::array<std::size_t,256> last{}; std::vector<std::size_t> ends;\n\
    \    std::size_t start=0;\n    for(std::size_t i=0;i<s.size();++i) {\n       \
    \ auto& j=last[static_cast<unsigned char>(s[i])];\n        if(j>start){ends.push_back(i);start=i;}\n\
    \        j=i+1;\n    }\n    if(!s.empty())ends.push_back(s.size());\n    return\
    \ ends;\n}\n\n// Longest subsequence (leading zeroes allowed) with base-two value\
    \ at most bound.\ninline std::vector<std::size_t> bounded_binary_subsequence(std::string_view\
    \ s,std::uint64_t bound) {\n    std::vector<std::size_t> out;std::uint64_t value=0,place=1;\n\
    \    for(auto i=s.size();i--;) {\n        if(s[i]!='0'&&s[i]!='1')throw std::invalid_argument(\"\
    binary word required\");\n        if(s[i]=='1') {\n            if(!place||place>bound-value)continue;\n\
    \            value+=place;\n        }\n        out.push_back(i); place=place>bound/2?0:place*2;\n\
    \    }\n    std::reverse(out.begin(),out.end());return out;\n}\n\n// Minimum number\
    \ of decimal summands containing only digits 0 and 1.\ninline std::vector<std::string>\
    \ decibinary_layers(std::string_view s) {\n    if(s.empty())throw std::invalid_argument(\"\
    decimal word required\");\n    int hi=0;\n    for(char c:s){if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal word required\");hi=std::max(hi,c-'0');}\n \
    \   std::vector<std::string> out(hi);\n    for(int d=1;d<=hi;++d)for(char c:s){\n\
    \        if(c-'0'>=d)out[d-1]+='1';\n        else if(!out[d-1].empty())out[d-1]+='0';\n\
    \    }\n    return out;\n}\n\n// Keep the request name when available, otherwise\
    \ append the least positive\n// parenthesized integer suffix yielding an unused\
    \ result. Existing suffixes are literal.\ninline std::vector<std::string> unique_suffix_names(std::span<const\
    \ std::string> requests) {\n    std::unordered_map<std::string,std::size_t> next;std::vector<std::string>\
    \ out;\n    for(const auto& s:requests) {\n        auto [it,fresh]=next.try_emplace(s,1);\n\
    \        if(fresh){out.push_back(s);continue;}\n        auto k=it->second; std::string\
    \ name;\n        do {name=s+\"(\"+std::to_string(k++)+\")\";}while(next.contains(name));\n\
    \        it->second=k;next.emplace(name,1);out.push_back(std::move(name));\n \
    \   }\n    return out;\n}\n\n// Longest subsequence of lowercase letters whose\
    \ successive ranks differ by <= limit.\ninline std::vector<std::size_t> bounded_letter_steps(std::string_view\
    \ s,unsigned limit) {\n    std::array<std::size_t,26> len{},end{};std::vector<std::size_t>\
    \ prev(s.size(),s.size());\n    limit=std::min(limit,25u);\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        if(s[i]<'a'||s[i]>'z')throw std::invalid_argument(\"\
    lowercase required\");\n        const auto x=unsigned(s[i]-'a');std::size_t best=0,at=s.size();\n\
    \        for(unsigned j=x>limit?x-limit:0;j<=std::min(25u,x+limit);++j)\n    \
    \        if(len[j]>best){best=len[j];at=end[j];}\n        prev[i]=at;len[x]=best+1;end[x]=i;\n\
    \    }\n    auto best=std::max_element(len.begin(),len.end());std::vector<std::size_t>\
    \ out;\n    if(*best)for(auto i=end[best-len.begin()];i<s.size();i=prev[i])out.push_back(i);\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/WordSplicesAndFactors.hpp
  requiredBy:
  - tests/sequence_text2_03_samples.cpp
  - tests/sequence_text2_03.cpp
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordSplicesAndFactors.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u9023\u7D50\u30FB\u5468\u671F\u53CD\u5FA9\u30FB\u5207\
  \u65AD\u3068\u5FA9\u5143"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-undo-reverse-word-insertion"></a>

## 逆語を一度挿入した列から原語を復元

ある語の切れ目に語全体の逆順を挿入してできたバイト列に対し、元の語と挿入位置を1組求める。

- **API:** `undo_reverse_word_insert(s)`。奇数長なら不可能。空入力には空語と位置0。
- **根拠:** 半分を $P$、後半の逆順を $U$ とする。切れ目 $i$ が成立する条件は $P$ が $U$ の末尾 $i$ 文字と残る先頭部分の連結になること。$U+U$ の中で KMP により $P$ を探す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-wildcard-ends-splice-cuts"></a>

## 元列の接頭辞と接尾辞を連結して目標ワイルドカード列に一致する切断位置

2本のバイト列に対し、元列の先頭と末尾を目標長へつなぎ、両側のワイルドカードを埋めて一致できる全ての境界を求める。

- **API:** `wildcard_end_splice_cuts(s,t,wild='?')`。先頭から i 文字、末尾から M-i 文字を使う。元列が短ければ空。
- **根拠:** 先頭からの最長適合長と末尾からの最長適合長は独立。両条件を同時に満たす切れ目は1区間なので全境界を列挙できる。
- **計算量:** $O(M+K)$ 時間、出力以外 $O(1)$ 空間。$M$ は目標長、$K$ は解数。

<a id="text-ordered-joins-embed-target"></a>

## 連結すると目標文字列を部分列に含む順序付き2添字の個数

語のリストと目標語に対し、選んだ2語を順に連結すると目標を部分列として含む添字対の個数を求める。

- **API:** `ordered_join_subsequence_pairs(words,target)`。同じ添字を2回選択可。語の重複も別添字。uint64_t 超過は overflow_error。
- **根拠:** 一語ごとに目標の先頭と末尾をそれぞれ最大何文字まで部分列にできるか求める。2語の対応する値の和が目標長以上なら接合可能。末尾長の累積度数で対を数える。
- **計算量:** 全入力語長 $L$、語数 $D$、目標長 $M$ で $O(L+D+M)$ 時間、$O(M)$ 空間。

<a id="text-insert-distinct-superwords"></a>

## 指定個数の文字挿入で得られる相異なる文字列数

固定アルファベット上の1語に対し、指定個数の文字を任意位置に挿入して得られる異なる語の個数を求める。

- **API:** `distinct_insertion_superwords(n,k,alphabet)`。語の内容によらず長さ n のみを渡す。正の文字種数と n+k が法未満であることが必要。範囲外は例外。
- **根拠:** 目標を左から貪欲に照合し、最後の必要文字の前で失敗した比較の個数を $i$ とする。成功 n 回の最後を固定すると失敗位置は二項係数で数えられ、失敗は各 $A-1$ 通り、残る自由位置は各 $A$ 通り。末尾までの $i=0,\dots,k$ を足す。
- **計算量:** $O(K+1)$ 時間・空間（$K$ は追加文字数）。

<a id="text-erase-matched-parenthetical-blocks"></a>

## 対応する括弧で囲まれた本文を全て除去

不整合も許す括弧混じりのバイト列に対し、対応する括弧とその内側を削除して残った本文を求める。

- **API:** `erase_matched_parenthetical_blocks(s)`。括弧は丸括弧のみ。対応しない開き括弧や閉じ括弧は通常の文字として残す。
- **根拠:** 開き括弧を置いた出力長をスタックに記録。対応する閉じ括弧でその長さへ切り詰めれば、入れ子も既に処理済みで各文字は高々1回消える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-periodic-word-consecutive-copies"></a>

## 周期無限文字列の指定文字列の連続反復回数最大化

非空の周期語と非空の指定語に対し、周期語を無限反復した列のある位置から指定語を連続何個読めるかの最大とその開始位置を求める。

- **API:** `longest_periodic_word_run(period,pattern)`。結果は unbounded, copies, start。無限なら copies は未使用。空語は invalid_argument。
- **根拠:** KMPで全ての開始位相の単語一致を検出。次の位相は語長だけ進めた時計の置換でサイクルに分かれる。全点一致サイクルなら無限、それ以外は不一致点の直後から各サイクルを一周し最長連続一致を求める。
- **計算量:** 周期長 $P$、語長 $M$ で $O(P+M)$ 時間・空間。

<a id="text-mirrored-chunk-partition"></a>

## 対称位置の部分文字列が等しい最大分割数

バイト列に対し、対称位置の断片が同一となる非空連続片への分割のうち、最大片数のものを求める。

- **API:** `mirrored_chunk_partition(s)`。中央の1片は任意の文字列。各片自体が回文である必要はない。
- **根拠:** 両端で等しい非重複の最短片を切る。その最短境界は無境界語であり、より長い等しい両端片の内部でも先頭と末尾に非重複で現れる。従って長い両端片を細分でき、最適分割では最短片を採れる。残りで繰り返す。
- **計算量:** 厳密なバイト比較で $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-unique-bytes-per-factor"></a>

## 各区間内の文字がすべて相異なる最小分割数

バイト列に対し、どの片の内部にも同じ文字が2回現れないよう、連続部分文字列へ最少個数で分ける。

- **API:** `unique_bytes_per_factor(s)`。異なる片同士は同一文字列でもよい。空列の結果は空。
- **根拠:** 各片を最初の重複直前まで伸ばす。どの実現可能解もそれより右では最初に切れず、最長の先頭片を使っても残りの分割片数は増えない。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間（バイト集合固定）。

<a id="text-bounded-binary-value-subsequence"></a>

## 二進数として値上限以下の最長部分列

二進列と値の上限に対し、二進整数として上限以下になる最長部分列の位置を求める。

- **API:** `bounded_binary_subsequence(s,bound)`。先頭ゼロ可、空部分列の数値は0。bound は uint64_t。非二進列は invalid_argument。
- **根拠:** 全ての0を残す最適解が存在する。抜けた0より前で最後に選んだ1をその0と交換でき、前に1がなければ先頭ゼロとして追加できる。選ぶ1の個数が固定なら最も右にあるものから採用するのが値を最小にする。右から値を追跡し、上限内の1のみ採る。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-decibinary-digit-layers"></a>

## 0と1だけの十進数の和で最少項分解

非負の十進文字列に対し、十進表記が0と1だけの正整数の和として表す最少個数の分解を求める。

- **API:** `decibinary_layers(s)`。先頭の余分な0を許す。値0は空の和。空列や数字以外は invalid_argument。
- **根拠:** 最大桁 d 個の層を用意し、値が j 以上の桁を層 j に置けば成立する。d 未満は9個未満なのでどの桁も繰り上がらず最大桁を実現できない。
- **計算量:** 出力長 $L$、最大桁 $D\le9$ として $O(ND+N)$ 時間、出力以外 $O(D+1)$ 空間。

<a id="text-parenthesized-name-allocation"></a>

## 衝突を避ける最小番号接尾辞で名前を割り当てる

名前の要求列に対し、既使用なら最小の正整数を括弧付きで末尾に加え、各時点で一意になる実際の名前を求める。

- **API:** `unique_suffix_names(requests)`。元の名前自体が末尾に (1) 等を持つ場合も文字通り扱い、再帰的に解釈しない。
- **根拠:** 基底名ごとに最後に試した番号の次を保存する。試行した候補は二度と試さず、異なる基底・番号で生じる標準末尾付き候補は相異なるため、総試行回数は要求数に線形。
- **計算量:** 生成・参照した名前候補の総バイト長を $B$、要求数を $Q$ として期待 $O(B+Q)$ 時間、保持する名前の総バイト数と $Q$ に線形の空間。

<a id="text-bounded-letter-rank-steps"></a>

## 隣接選択文字のアルファベット順位差に上限がある最長部分列

英小文字列と差の上限に対し、隣り合う採用文字のアルファベット順位差が常に上限以下の最長部分列を構成する。

- **API:** `bounded_letter_steps(s,limit)`。a と z は隣接しない。空入力可、英小文字以外は invalid_argument。
- **根拠:** 終端文字ごとの最長値を持ち、許容範囲内の終端に今の文字を付けて更新。更新元の位置を保存すれば最適列を戻せる。
- **計算量:** アルファベットの大きさ $A=26$ として $O(AN)$ 時間、$O(N+A)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSplicesAndFactors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto w=undo_reverse_word_insert("abba"); assert(w && w->word.size()==2);
    assert(wildcard_end_splice_cuts("aXYZb","a?b")==std::vector<std::size_t>({1,2}));
    std::vector<std::string> words{"a","b","ab"}; assert(ordered_join_subsequence_pairs(words,"ab")==6);
    assert(distinct_insertion_superwords(1,1,2)==3);
    assert(erase_matched_parenthetical_blocks("a(x(y))b(")=="ab(");
    assert(longest_periodic_word_run("abb","ab").copies==1);
    assert(mirrored_chunk_partition("abXab").size()==3);
    assert(unique_bytes_per_factor("aaaa").size()==4);
    assert(bounded_binary_subsequence("1001010",5).size()==5);
    assert(decibinary_layers("32").size()==3);
    std::vector<std::string> req{"x","x(1)","x"}; assert(unique_suffix_names(req).back()=="x(2)");
    assert(bounded_letter_steps("acfgbd",2).size()==4);
}
~~~
