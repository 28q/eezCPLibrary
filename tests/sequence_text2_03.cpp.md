---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/WordSplicesAndFactors.hpp
    title: "\u6587\u5B57\u5217\u306E\u9023\u7D50\u30FB\u5468\u671F\u53CD\u5FA9\u30FB\
      \u5207\u65AD\u3068\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"tests/sequence_text2_03.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <set>\nusing namespace eez::daily;using S=std::string;using V=std::vector<std::size_t>;\n\
    static std::size_t checks;\ntemplate<class F>static void words(const S&a,int n,F\
    \ f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool sub(const\
    \ S&s,const S&t){std::size_t i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return\
    \ i==t.size();}\nstatic void splice(){\n    words(\"ab\",12,[](const S&s){\n \
    \       bool yes=false;const auto n=s.size()/2;\n        if(s.size()%2==0)for(std::size_t\
    \ p=0;p<=n;++p){S w=s.substr(0,p)+s.substr(p+n);yes|=s==s.substr(0,p)+S(w.rbegin(),w.rend())+s.substr(p+n);}\n\
    \        auto got=undo_reverse_word_insert(s);assert(bool(got)==yes);if(got){auto\
    \ [w,p]=*got;assert(p<=w.size()&&w.substr(0,p)+S(w.rbegin(),w.rend())+w.substr(p)==s);}++checks;\n\
    \    });\n    words(\"ab?\",5,[](const S&s){words(\"ab?\",4,[&](const S&t){\n\
    \        V want;if(t.size()<=s.size())for(std::size_t i=0;i<=t.size();++i){auto\
    \ x=s.substr(0,i)+s.substr(s.size()-(t.size()-i));bool ok=true;\n            for(std::size_t\
    \ j=0;j<t.size();++j)ok&=x[j]=='?'||t[j]=='?'||x[j]==t[j];\n            if(ok)want.push_back(i);}\n\
    \        assert(wildcard_end_splice_cuts(s,t)==want);++checks;\n    });});\n \
    \   std::vector<S> choices{\"\",\"a\",\"b\",\"aa\",\"aba\",\"ba\"};\n    auto\
    \ visit=[&](auto&& f,std::vector<S> w)->void{\n        words(\"ab\",4,[&](const\
    \ S&t){std::uint64_t n=0;for(auto& x:w)for(auto& y:w)n+=sub(x+y,t);\n        \
    \    assert(n==ordered_join_subsequence_pairs(w,t));++checks;});\n        if(w.size()<4)for(auto&\
    \ x:choices){auto v=w;v.push_back(x);f(f,std::move(v));}\n    };visit(visit,{});\n\
    \    for(S a:{\"a\",\"ab\",\"abc\"})words(a,4,[&](const S&s){\n        for(int\
    \ k=0;k<=3;++k){std::uint32_t n=0;words(a,int(s.size())+k,[&](const S&t){if(t.size()==s.size()+k)n+=sub(t,s);});\n\
    \            assert(n==distinct_insertion_superwords(s.size(),k,static_cast<unsigned>(a.size())));++checks;}\n\
    \    });\n}\nstatic void cut(){\n    words(\"abc\",7,[](const S&s){\n        std::size_t\
    \ max_n=0,min_n=s.size();\n        if(!s.empty())for(unsigned m=0;m<1u<<(s.size()-1);++m){\n\
    \            std::vector<S> a;std::size_t p=0;bool unique=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){\n                auto piece=s.substr(p,i-p);unique&=std::set<char>(piece.begin(),piece.end()).size()==piece.size();\
    \ a.push_back(piece);p=i;\n            }\n            if(std::equal(a.begin(),a.end(),a.rbegin()))max_n=std::max(max_n,a.size());\n\
    \            if(unique)min_n=std::min(min_n,a.size());\n        }\n        for(bool\
    \ mirrored:{true,false}){\n            auto ends=mirrored?mirrored_chunk_partition(s):unique_bytes_per_factor(s);\n\
    \            assert(ends.size()==(mirrored?max_n:min_n));std::size_t p=0;std::vector<S>\
    \ pieces;\n            for(auto i:ends){assert(p<i&&i<=s.size());auto piece=s.substr(p,i-p);pieces.push_back(piece);\n\
    \                if(!mirrored)assert(std::set<char>(piece.begin(),piece.end()).size()==piece.size());\n\
    \                p=i;}\n            assert(p==s.size()&&(!mirrored||std::equal(pieces.begin(),pieces.end(),pieces.rbegin())));++checks;\n\
    \        }\n    });\n    words(\"()ab\",7,[](const S&s){\n        auto w=s;std::size_t\
    \ p=0;\n        while(p<w.size()){\n            auto l=w.find('(',p);\n      \
    \      if(l==S::npos)break;\n            auto x=l+1;int d=1;for(;x<w.size()&&d;++x)d+=(w[x]=='(')-(w[x]==')');\n\
    \            if(!d)w.erase(l,x-l);else p=l+1;\n        }assert(w==erase_matched_parenthetical_blocks(s));++checks;\n\
    \    });\n    words(\"ab\",5,[](const S&s){if(s.empty())return;words(\"ab\",4,[&](const\
    \ S&t){if(t.empty())return;\n        std::size_t best=0;bool inf=false;\n    \
    \    std::vector<std::size_t> lengths;\n        for(std::size_t i=0;i<s.size();++i){std::size_t\
    \ k=0;for(;k<=s.size();++k){\n            bool ok=true;for(std::size_t j=0;j<t.size();++j)ok&=s[(i+k*t.size()+j)%s.size()]==t[j];\n\
    \            if(!ok)break;}\n            lengths.push_back(k);inf|=k>s.size();best=std::max(best,k);\n\
    \        }\n        auto g=longest_periodic_word_run(s,t);assert(g.unbounded==inf&&g.start<s.size());assert(inf?lengths[g.start]>s.size():g.copies==best&&lengths[g.start]==best);++checks;\n\
    \    });});\n}\nstatic void more(){\n    words(\"01\",9,[](const S&s){\n     \
    \   for(unsigned k=0;k<=24;++k){std::size_t best=0;\n            for(unsigned\
    \ m=0;m<1u<<s.size();++m){unsigned value=0;std::size_t len=0;\n              \
    \  for(std::size_t i=0;i<s.size();++i)if(m>>i&1u){value=2*value+(s[i]-'0');++len;}\n\
    \                if(value<=k)best=std::max(best,len);}\n            auto indices=bounded_binary_subsequence(s,k);unsigned\
    \ value=0;for(auto j:indices)value=2*value+(s[j]-'0');\n            assert(value<=k&&indices.size()==best&&std::is_sorted(indices.begin(),indices.end()));++checks;\n\
    \        }\n    });\n    std::vector<unsigned> add;\n    for(unsigned x=1;x<1000;++x)if(std::to_string(x).find_first_not_of(\"\
    01\")==S::npos)add.push_back(x);\n    std::vector<unsigned> dp(1000,1001);dp[0]=0;\n\
    \    for(unsigned x=1;x<1000;++x){for(auto a:add)if(a<=x)dp[x]=std::min(dp[x],dp[x-a]+1);\n\
    \        auto layers=decibinary_layers(\"00\"+std::to_string(x));assert(layers.size()==dp[x]);unsigned\
    \ sum=0;\n        for(auto& t:layers){assert(t.front()=='1'&&t.find_first_not_of(\"\
    01\")==S::npos);sum+=std::stoul(t);}assert(sum==x);++checks;}\n    std::vector<S>\
    \ names{\"\",\"x\",\"x(1)\",\"x(2)\",\"x(1)(1)\"};\n    auto go=[&](auto&& f,std::vector<S>\
    \ w)->void{\n        std::set<S> used; std::vector<S> expected;\n        for(auto\
    \ s:w){auto name=s;for(std::size_t i=1;used.contains(name);++i)name=s+\"(\"+std::to_string(i)+\"\
    )\";used.insert(name);expected.push_back(name);}\n        assert(unique_suffix_names(w)==expected);++checks;\n\
    \        if(w.size()<6)for(const auto& x:names){auto v=w;v.push_back(x);f(f,std::move(v));}\n\
    \    };go(go,{});\n    words(\"acdz\",6,[](const S&s){for(unsigned lim:{0,1,2,3,25,99}){std::size_t\
    \ best=0;\n        for(unsigned mask=0;mask<(1u<<s.size());++mask){S seq;for(std::size_t\
    \ i=0;i<s.size();++i)if(mask>>i&1u)seq+=s[i];\n            bool ok=true;for(std::size_t\
    \ j=1;j<seq.size();++j)ok&=unsigned(std::abs(seq[j]-seq[j-1]))<=lim;\n       \
    \     if(ok)best=std::max(best,seq.size());}\n        auto want=bounded_letter_steps(s,lim);assert(want.size()==best);for(std::size_t\
    \ j=1;j<want.size();++j)assert(want[j-1]<want[j]&&unsigned(std::abs(s[want[j-1]]-s[want[j]]))<=lim);++checks;\n\
    \    }});\n}\nint main(){splice();cut();more();assert(bounded_binary_subsequence(S(128,'1'),~std::uint64_t(0)).size()==64);\n\
    \    assert(longest_periodic_word_run(\"abc\",\"bcabca\").unbounded);\n    auto\
    \ s=S(200000,'x');assert(undo_reverse_word_insert(s)->word.size()==100000);\n\
    \    assert(mirrored_chunk_partition(\"ghiabcdefhelloadamhelloabcdefghi\").size()==7);\n\
    \    assert(mirrored_chunk_partition(\"merchant\").size()==1);\n    std::cout<<\"\
    Independent checks: \"<<checks<<\"\\n\";\n}\n"
  code: "#include \"../daily/string/WordSplicesAndFactors.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <set>\nusing namespace eez::daily;using S=std::string;using\
    \ V=std::vector<std::size_t>;\nstatic std::size_t checks;\ntemplate<class F>static\
    \ void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool sub(const S&s,const S&t){std::size_t i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return\
    \ i==t.size();}\nstatic void splice(){\n    words(\"ab\",12,[](const S&s){\n \
    \       bool yes=false;const auto n=s.size()/2;\n        if(s.size()%2==0)for(std::size_t\
    \ p=0;p<=n;++p){S w=s.substr(0,p)+s.substr(p+n);yes|=s==s.substr(0,p)+S(w.rbegin(),w.rend())+s.substr(p+n);}\n\
    \        auto got=undo_reverse_word_insert(s);assert(bool(got)==yes);if(got){auto\
    \ [w,p]=*got;assert(p<=w.size()&&w.substr(0,p)+S(w.rbegin(),w.rend())+w.substr(p)==s);}++checks;\n\
    \    });\n    words(\"ab?\",5,[](const S&s){words(\"ab?\",4,[&](const S&t){\n\
    \        V want;if(t.size()<=s.size())for(std::size_t i=0;i<=t.size();++i){auto\
    \ x=s.substr(0,i)+s.substr(s.size()-(t.size()-i));bool ok=true;\n            for(std::size_t\
    \ j=0;j<t.size();++j)ok&=x[j]=='?'||t[j]=='?'||x[j]==t[j];\n            if(ok)want.push_back(i);}\n\
    \        assert(wildcard_end_splice_cuts(s,t)==want);++checks;\n    });});\n \
    \   std::vector<S> choices{\"\",\"a\",\"b\",\"aa\",\"aba\",\"ba\"};\n    auto\
    \ visit=[&](auto&& f,std::vector<S> w)->void{\n        words(\"ab\",4,[&](const\
    \ S&t){std::uint64_t n=0;for(auto& x:w)for(auto& y:w)n+=sub(x+y,t);\n        \
    \    assert(n==ordered_join_subsequence_pairs(w,t));++checks;});\n        if(w.size()<4)for(auto&\
    \ x:choices){auto v=w;v.push_back(x);f(f,std::move(v));}\n    };visit(visit,{});\n\
    \    for(S a:{\"a\",\"ab\",\"abc\"})words(a,4,[&](const S&s){\n        for(int\
    \ k=0;k<=3;++k){std::uint32_t n=0;words(a,int(s.size())+k,[&](const S&t){if(t.size()==s.size()+k)n+=sub(t,s);});\n\
    \            assert(n==distinct_insertion_superwords(s.size(),k,static_cast<unsigned>(a.size())));++checks;}\n\
    \    });\n}\nstatic void cut(){\n    words(\"abc\",7,[](const S&s){\n        std::size_t\
    \ max_n=0,min_n=s.size();\n        if(!s.empty())for(unsigned m=0;m<1u<<(s.size()-1);++m){\n\
    \            std::vector<S> a;std::size_t p=0;bool unique=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){\n                auto piece=s.substr(p,i-p);unique&=std::set<char>(piece.begin(),piece.end()).size()==piece.size();\
    \ a.push_back(piece);p=i;\n            }\n            if(std::equal(a.begin(),a.end(),a.rbegin()))max_n=std::max(max_n,a.size());\n\
    \            if(unique)min_n=std::min(min_n,a.size());\n        }\n        for(bool\
    \ mirrored:{true,false}){\n            auto ends=mirrored?mirrored_chunk_partition(s):unique_bytes_per_factor(s);\n\
    \            assert(ends.size()==(mirrored?max_n:min_n));std::size_t p=0;std::vector<S>\
    \ pieces;\n            for(auto i:ends){assert(p<i&&i<=s.size());auto piece=s.substr(p,i-p);pieces.push_back(piece);\n\
    \                if(!mirrored)assert(std::set<char>(piece.begin(),piece.end()).size()==piece.size());\n\
    \                p=i;}\n            assert(p==s.size()&&(!mirrored||std::equal(pieces.begin(),pieces.end(),pieces.rbegin())));++checks;\n\
    \        }\n    });\n    words(\"()ab\",7,[](const S&s){\n        auto w=s;std::size_t\
    \ p=0;\n        while(p<w.size()){\n            auto l=w.find('(',p);\n      \
    \      if(l==S::npos)break;\n            auto x=l+1;int d=1;for(;x<w.size()&&d;++x)d+=(w[x]=='(')-(w[x]==')');\n\
    \            if(!d)w.erase(l,x-l);else p=l+1;\n        }assert(w==erase_matched_parenthetical_blocks(s));++checks;\n\
    \    });\n    words(\"ab\",5,[](const S&s){if(s.empty())return;words(\"ab\",4,[&](const\
    \ S&t){if(t.empty())return;\n        std::size_t best=0;bool inf=false;\n    \
    \    std::vector<std::size_t> lengths;\n        for(std::size_t i=0;i<s.size();++i){std::size_t\
    \ k=0;for(;k<=s.size();++k){\n            bool ok=true;for(std::size_t j=0;j<t.size();++j)ok&=s[(i+k*t.size()+j)%s.size()]==t[j];\n\
    \            if(!ok)break;}\n            lengths.push_back(k);inf|=k>s.size();best=std::max(best,k);\n\
    \        }\n        auto g=longest_periodic_word_run(s,t);assert(g.unbounded==inf&&g.start<s.size());assert(inf?lengths[g.start]>s.size():g.copies==best&&lengths[g.start]==best);++checks;\n\
    \    });});\n}\nstatic void more(){\n    words(\"01\",9,[](const S&s){\n     \
    \   for(unsigned k=0;k<=24;++k){std::size_t best=0;\n            for(unsigned\
    \ m=0;m<1u<<s.size();++m){unsigned value=0;std::size_t len=0;\n              \
    \  for(std::size_t i=0;i<s.size();++i)if(m>>i&1u){value=2*value+(s[i]-'0');++len;}\n\
    \                if(value<=k)best=std::max(best,len);}\n            auto indices=bounded_binary_subsequence(s,k);unsigned\
    \ value=0;for(auto j:indices)value=2*value+(s[j]-'0');\n            assert(value<=k&&indices.size()==best&&std::is_sorted(indices.begin(),indices.end()));++checks;\n\
    \        }\n    });\n    std::vector<unsigned> add;\n    for(unsigned x=1;x<1000;++x)if(std::to_string(x).find_first_not_of(\"\
    01\")==S::npos)add.push_back(x);\n    std::vector<unsigned> dp(1000,1001);dp[0]=0;\n\
    \    for(unsigned x=1;x<1000;++x){for(auto a:add)if(a<=x)dp[x]=std::min(dp[x],dp[x-a]+1);\n\
    \        auto layers=decibinary_layers(\"00\"+std::to_string(x));assert(layers.size()==dp[x]);unsigned\
    \ sum=0;\n        for(auto& t:layers){assert(t.front()=='1'&&t.find_first_not_of(\"\
    01\")==S::npos);sum+=std::stoul(t);}assert(sum==x);++checks;}\n    std::vector<S>\
    \ names{\"\",\"x\",\"x(1)\",\"x(2)\",\"x(1)(1)\"};\n    auto go=[&](auto&& f,std::vector<S>\
    \ w)->void{\n        std::set<S> used; std::vector<S> expected;\n        for(auto\
    \ s:w){auto name=s;for(std::size_t i=1;used.contains(name);++i)name=s+\"(\"+std::to_string(i)+\"\
    )\";used.insert(name);expected.push_back(name);}\n        assert(unique_suffix_names(w)==expected);++checks;\n\
    \        if(w.size()<6)for(const auto& x:names){auto v=w;v.push_back(x);f(f,std::move(v));}\n\
    \    };go(go,{});\n    words(\"acdz\",6,[](const S&s){for(unsigned lim:{0,1,2,3,25,99}){std::size_t\
    \ best=0;\n        for(unsigned mask=0;mask<(1u<<s.size());++mask){S seq;for(std::size_t\
    \ i=0;i<s.size();++i)if(mask>>i&1u)seq+=s[i];\n            bool ok=true;for(std::size_t\
    \ j=1;j<seq.size();++j)ok&=unsigned(std::abs(seq[j]-seq[j-1]))<=lim;\n       \
    \     if(ok)best=std::max(best,seq.size());}\n        auto want=bounded_letter_steps(s,lim);assert(want.size()==best);for(std::size_t\
    \ j=1;j<want.size();++j)assert(want[j-1]<want[j]&&unsigned(std::abs(s[want[j-1]]-s[want[j]]))<=lim);++checks;\n\
    \    }});\n}\nint main(){splice();cut();more();assert(bounded_binary_subsequence(S(128,'1'),~std::uint64_t(0)).size()==64);\n\
    \    assert(longest_periodic_word_run(\"abc\",\"bcabca\").unbounded);\n    auto\
    \ s=S(200000,'x');assert(undo_reverse_word_insert(s)->word.size()==100000);\n\
    \    assert(mirrored_chunk_partition(\"ghiabcdefhelloadamhelloabcdefghi\").size()==7);\n\
    \    assert(mirrored_chunk_partition(\"merchant\").size()==1);\n    std::cout<<\"\
    Independent checks: \"<<checks<<\"\\n\";\n}\n"
  dependsOn:
  - daily/string/WordSplicesAndFactors.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_03.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_03.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_03.cpp
- /library/tests/sequence_text2_03.cpp.html
title: tests/sequence_text2_03.cpp
---
