---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/WordEditsAndPagination.hpp
    title: "\u6587\u5B57\u5217\u306E\u96A3\u63A5\u524A\u9664\u30FB\u90E8\u5206\u5217\
      \u30FB\u5206\u5272\u3068\u6574\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordEditsAndPagination.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordEditsAndPagination.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Remove adjacent ab or ba for their respective nonnegative rewards.\n\
    // Other bytes separate independent blocks.\ninline std::uint64_t opposite_pair_erase_gain(std::string_view\
    \ s, char a, char b,\n                                               std::uint64_t\
    \ ab, std::uint64_t ba) {\n    if (a == b) throw std::invalid_argument(\"two different\
    \ symbols required\");\n    if (ab < ba) { std::swap(ab, ba); std::swap(a, b);\
    \ }\n    std::size_t left = 0, right = 0;\n    std::uint64_t ans = 0;\n    auto\
    \ add = [&](std::size_t n, std::uint64_t value) {\n        if (value && n > (std::numeric_limits<std::uint64_t>::max()\
    \ - ans) / value)\n            throw std::overflow_error(\"pair score\");\n  \
    \      ans += n * value;\n    };\n    for (char c : s) {\n        if (c == a)\
    \ ++left;\n        else if (c == b && left) { --left; add(1,ab); }\n        else\
    \ if (c == b) ++right;\n        else { add(std::min(left, right),ba); left = right\
    \ = 0; }\n    }\n    add(std::min(left, right),ba);\n    return ans;\n}\n\n//\
    \ Lexicographically smallest index sequence spelling t with at most one mismatch.\n\
    inline std::optional<std::vector<std::size_t>> one_mismatch_subsequence_indices(\n\
    \        std::string_view s, std::string_view t) {\n    const auto m = t.size(),\
    \ n = s.size();\n    if (m > n) return std::nullopt;\n    std::vector<std::size_t>\
    \ latest(m + 1, n), answer;\n    std::size_t j = m;\n    for (std::size_t i =\
    \ n; i && j;) { --i; if (s[i] == t[j-1]) latest[--j] = i; }\n    j = 0;\n    bool\
    \ used = false;\n    for (std::size_t i=0; i<n && j<m; ++i) {\n        if (s[i]\
    \ != t[j]) {\n            if (used || (j+1 < m && (latest[j+1] == n || latest[j+1]\
    \ <= i))) continue;\n            used = true;\n        }\n        ++j; answer.push_back(i);\n\
    \    }\n    if (j != m) return std::nullopt;\n    return answer;\n}\n\n// Split\
    \ nonempty content with <index/total> suffixes. All nonfinal pieces\n// have exactly\
    \ width bytes; the final piece has positive payload.\ninline std::optional<std::vector<std::string>>\
    \ split_numbered_message(\n        std::string_view s, std::size_t width) {\n\
    \    if (s.empty()) return std::vector<std::string>{};\n    const auto digits\
    \ = [](std::size_t x) { std::size_t d=1; while (x>=10) { x/=10; ++d; } return\
    \ d; };\n    std::size_t prev_d = 0, remain = s.size();\n    for (std::size_t\
    \ k=1; k<=s.size(); ++k) {\n        const auto d=digits(k);\n        if (width\
    \ <= 3+2*d) break;\n        if (prev_d != d) {\n            remain = s.size();\n\
    \            for (std::size_t i=1; i<k; ++i) remain -= std::min(remain, width-3-d-digits(i));\n\
    \            prev_d = d;\n        }\n        const auto available = width-3-2*d;\n\
    \        if (remain && remain <= available) {\n            std::vector<std::string>\
    \ result;\n            const auto denominator=std::to_string(k);\n           \
    \ std::size_t pos=0;\n            for (std::size_t i=1; i<=k; ++i) {\n       \
    \         auto suffix=\"<\"+std::to_string(i)+\"/\"+denominator+\">\";\n     \
    \           const auto take=std::min(s.size()-pos,width-suffix.size());\n    \
    \            result.push_back(std::string(s.substr(pos,take))+suffix); pos+=take;\n\
    \            }\n            return result;\n        }\n        remain -= std::min(remain,available);\n\
    \    }\n    return std::nullopt;\n}\n\n// Maximize number of mutually distinct\
    \ nonempty factors; return exclusive ends.\n// A separate resource error is never\
    \ reported as \"no partition\".\ninline std::vector<std::size_t> distinct_factor_partition(\n\
    \        std::string_view s, std::size_t max_length=22) {\n    if (s.size() >\
    \ max_length) throw std::length_error(\"distinct partition cap\");\n    std::vector<std::size_t>\
    \ ends, best;\n    std::vector<std::string_view> pieces;\n    auto dfs=[&](auto&&\
    \ self, std::size_t i)->void {\n        if (ends.size() + (s.size()-i) <= best.size())\
    \ return;\n        if (i == s.size()) { if (ends.size()>best.size()) best=ends;\
    \ return; }\n        for (auto j=i+1; j<=s.size(); ++j) {\n            auto p=s.substr(i,j-i);\n\
    \            if (std::find(pieces.begin(),pieces.end(),p)!=pieces.end()) continue;\n\
    \            pieces.push_back(p); ends.push_back(j); self(self,j);\n         \
    \   ends.pop_back(); pieces.pop_back();\n        }\n    };\n    dfs(dfs,0);\n\
    \    return best;\n}\n\n// Decode a digit sequence as a list of positive integers\
    \ in [1,bound].\ninline std::uint64_t bounded_decimal_partitions(std::string_view\
    \ s, std::uint64_t bound,\n                                               std::uint64_t\
    \ mod=1000000007) {\n    if (!mod) throw std::invalid_argument(\"positive modulus\
    \ required\");\n    for (char c:s) if(c<'0'||c>'9') throw std::invalid_argument(\"\
    decimal digits required\");\n    std::vector<std::uint64_t> count(s.size()+1);\n\
    \    count[0]=1%mod;\n    for (std::size_t i=0;i<s.size();++i) if(s[i]!='0' &&\
    \ count[i]) {\n        std::uint64_t x=0;\n        for(std::size_t j=i;j<s.size();++j)\
    \ {\n            const auto d=std::uint64_t(s[j]-'0');\n            if(d>bound\
    \ || x>(bound-d)/10) break;\n            x=10*x+d;\n            auto& dst=count[j+1];\n\
    \            dst=dst>=mod-count[i] ? dst-(mod-count[i]) : dst+count[i];\n    \
    \    }\n    }\n    return count.back();\n}\n\n// Greedily pack maximal word prefixes;\
    \ spread extra spaces leftmost first.\n// Last and single-word lines are left\
    \ aligned and padded to width bytes.\ninline std::vector<std::string> justify_packed_words(std::span<const\
    \ std::string> words, std::size_t width) {\n    for (const auto& w:words)\n  \
    \      if(w.empty() || w.size()>width || w.find(' ')!=std::string::npos)\n   \
    \         throw std::invalid_argument(\"expected nonempty fitting words without\
    \ spaces\");\n    std::vector<std::string> lines;\n    for(std::size_t i=0; i<words.size();)\
    \ {\n        std::size_t j=i+1, used=words[i].size();\n        while(j<words.size()\
    \ && used<width && words[j].size() <= width-used-1) {\n            used+=words[j].size()+1;\
    \ ++j;\n        }\n        const auto gaps=j-i-1, extra=width-used;\n        std::string\
    \ line;\n        line.reserve(width);\n        for(std::size_t k=i;k<j;++k) {\n\
    \            if(k>i) line.append(1+(j<words.size()?extra/gaps+(k-i<=extra%gaps):0),'\
    \ ');\n            line+=words[k];\n        }\n        line.append(width-line.size(),'\
    \ '); lines.push_back(std::move(line)); i=j;\n    }\n    return lines;\n}\n\n\
    // Push the next input byte or pop the stack to output; minimize unsigned byte\
    \ order.\ninline std::string lexicographic_stack_print(std::string_view s) {\n\
    \    std::vector<unsigned> suffix(s.size()+1,256);\n    for(std::size_t i=s.size();i--;)\
    \ suffix[i]=std::min(suffix[i+1],unsigned(static_cast<unsigned char>(s[i])));\n\
    \    std::string buffer, out;\n    for(std::size_t i=0;i<s.size();++i) {\n   \
    \     buffer.push_back(s[i]);\n        while(!buffer.empty() && static_cast<unsigned\
    \ char>(buffer.back())<=suffix[i+1]) {\n            out.push_back(buffer.back());\
    \ buffer.pop_back();\n        }\n    }\n    return out;\n}\n\n// One simultaneous\
    \ operation promotes any chosen lowercase ASCII letters by one\n// (z -> a). Return\
    \ lexicographically earliest indices and promoted positions.\nstruct CyclicPromotionSubsequence\
    \ { std::vector<std::size_t> indices, promoted; };\ninline std::optional<CyclicPromotionSubsequence>\
    \ cyclic_promotion_subsequence(std::string_view s,std::string_view t) {\n    for(auto\
    \ word:{s,t}) for(char c:word) if(c<'a'||c>'z') throw std::invalid_argument(\"\
    lowercase required\");\n    CyclicPromotionSubsequence plan;\n    std::size_t\
    \ j=0;\n    for(std::size_t i=0; i<s.size() && j<t.size(); ++i) {\n        if(s[i]!=t[j])\
    \ {\n            if(char('a'+(s[i]-'a'+1)%26)!=t[j]) continue;\n            plan.promoted.push_back(i);\n\
    \        }\n        plan.indices.push_back(i); ++j;\n    }\n    if(j!=t.size())\
    \ return std::nullopt;\n    return plan;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"tests/sequence_text2_01.cpp\"\n#include <bit>\n#include <cassert>\n#include\
    \ <iostream>\n#include <map>\n#include <set>\n\nusing namespace eez::daily;\n\
    using V = std::vector<std::size_t>;\nusing S = std::string;\nusing U = std::uint64_t;\n\
    static std::size_t checks;\ntemplate<class F> static void words(S a, int n, F\
    \ f, S s={}) {\n    f(s);\n    if(n) for(char c:a) words(a,n-1,f,s+c);\n}\nstatic\
    \ U gain(const S& s,U x,U y) {\n    U v=0;\n    for(std::size_t i=1;i<s.size();++i)\
    \ {\n        auto p=s.substr(i-1,2);\n        if(p==\"ab\"||p==\"ba\")\n     \
    \       v=std::max(v,gain(s.substr(0,i-1)+s.substr(i+1),x,y)+(p==\"ab\"?x:y));\n\
    \    }\n    return v;\n}\nstatic std::optional<V> indices(const S& s,const S&\
    \ t,bool mismatch) {\n    std::optional<V> best;\n    for(unsigned mask=0;mask<(1u<<s.size());++mask)\
    \ {\n        if(static_cast<std::size_t>(std::popcount(mask))!=t.size()) continue;\n\
    \        V pos;\n        unsigned bad=0; bool wraps=true;\n        for(std::size_t\
    \ i=0;i<s.size();++i) if(mask>>i&1u) {\n            auto c=t[pos.size()];\n  \
    \          if(c!=s[i]) { ++bad; wraps &= c==(s[i]=='z'?'a':s[i]+1); }\n      \
    \      pos.push_back(i);\n        }\n        if((mismatch?bad<=1:wraps)&&(!best||pos<*best))\
    \ best=pos;\n    }\n    return best;\n}\nstatic void sub() {\n    words(\"abz\"\
    ,6,[](const S& s){ words(\"abz\",4,[&](const S& t){\n        assert(one_mismatch_subsequence_indices(s,t)==indices(s,t,true));\
    \ ++checks;\n        auto p=cyclic_promotion_subsequence(s,t); auto expected=indices(s,t,false);\n\
    \        assert(bool(p)==bool(expected));\n        if(p) {\n            assert(p->indices==*expected);\n\
    \            auto ed=s;\n            for(auto i:p->promoted) ed[i]=(ed[i]=='z'?'a':char(ed[i]+1));\n\
    \            S replay; for(auto i:p->indices) replay+=ed[i]; assert(replay==t);\n\
    \        }\n        ++checks;\n    });});\n}\nstatic std::optional<std::size_t>\
    \ parts(std::size_t n,std::size_t w) {\n    if(!n)return 0;\n    for(std::size_t\
    \ k=1;k<=n;++k) {\n        std::size_t done=0;\n        for(std::size_t i=1; i<=k;++i)\
    \ {\n            auto meta=std::to_string(i).size()+std::to_string(k).size()+3;\n\
    \            if(meta>=w||done>=n)break;\n            auto room=w-meta;\n     \
    \       if(i==k && n-done<=room) return k;\n            done+=std::min(n-done,room);\n\
    \        }\n    }\n    return {};\n}\nstatic void pag() {\n    for(std::size_t\
    \ n=0;n<=260;++n) for(std::size_t w=0;w<=18;++w) {\n        S s; for(std::size_t\
    \ j=0;j<n;++j) s+=char(j);\n        auto got=split_numbered_message(s,w); auto\
    \ want=parts(n,w);\n        assert(bool(got)==bool(want));\n        if(got) {\n\
    \            assert(got->size()==*want);\n            S combined;\n          \
    \  for(std::size_t j=0;j<*want;++j) {\n                auto suffix=\"<\"+std::to_string(j+1)+\"\
    /\"+std::to_string(*want)+\">\";\n                const auto& part=got->at(j);\n\
    \                assert(part.ends_with(suffix)&&part.size()>suffix.size()&&part.size()<=w);\n\
    \                assert(j+1==*want||part.size()==w); combined+=part.substr(0,part.size()-suffix.size());\n\
    \            }\n            assert(combined==s);\n        }\n        ++checks;\n\
    \    }\n}\nstatic void cut() {\n    words(\"abc\",7,[](const S& s){\n        std::size_t\
    \ best=0;\n        if(!s.empty()) for(unsigned m=0;m<(1u<<(s.size()-1));++m) {\n\
    \            std::set<S> seen;\n            std::size_t from=0;\n            for(std::size_t\
    \ i=1;i<=s.size();++i) if(i==s.size()||(m>>(i-1)&1u)) {\n                if(!seen.insert(s.substr(from,i-from)).second)\
    \ break;\n                from=i;\n            }\n            if(from==s.size())\
    \ best=std::max(best,seen.size());\n        }\n        auto ends=distinct_factor_partition(s);\
    \ std::set<S> seen;\n        std::size_t from=0;\n        for(auto i:ends) { assert(from<i\
    \ && i<=s.size()); seen.insert(s.substr(from,i-from)); from=i; }\n        assert(from==s.size()&&ends.size()==seen.size()&&ends.size()==best);\
    \ ++checks;\n    });\n    words(\"013\",7,[](const S& s){\n        for(U b:{0,3,10,31,3123})\
    \ {\n            U count=s.empty();\n            if(!s.empty()) for(unsigned mask=0;mask<(1u<<(s.size()-1));++mask)\
    \ {\n                std::size_t from=0;\n                for(std::size_t j=1;j<=s.size();++j)\
    \ if(j==s.size()||(mask>>(j-1)&1u)) {\n                    if(s[from]=='0'||std::stoull(s.substr(from,j-from))>b)\
    \ break;\n                    from=j;\n                }\n                count+=from==s.size();\n\
    \            }\n            for(U mod:{U(1),U(3),U(1000000007),~U(0)}) { assert(bounded_decimal_partitions(s,b,mod)==count%mod);\
    \ ++checks; }\n        }\n    });\n}\nstatic S print(const S& s,std::size_t i,const\
    \ S& buf) {\n    if(i==s.size()) return S(buf.rbegin(),buf.rend());\n    S ans=print(s,i+1,buf+s[i]);\n\
    \    if(!buf.empty()) ans=std::min(ans,buf.back()+print(s,i,buf.substr(0,buf.size()-1)));\n\
    \    return ans;\n}\nstatic void justify() {\n    words(\"123\",6,[](const S&\
    \ lens){\n        std::vector<S> input;\n        for(char c:lens) input.emplace_back(c-'0',c);\n\
    \        for(std::size_t w=3;w<=10;++w) {\n            auto lines=justify_packed_words(input,w);\n\
    \            std::size_t j=0;\n            for(std::size_t k=0;k<lines.size();++k)\
    \ {\n                const auto& line=lines[k];\n                assert(line.size()==w);\n\
    \                std::size_t i=0,begin=j; V gaps;\n                while(i<w)\
    \ {\n                    std::size_t h=i; while(i<w&&line[i]!=' ')++i;\n     \
    \               assert(i>h&&j<input.size()&&line.substr(h,i-h)==input[j++]);\n\
    \                    h=i; while(i<w&&line[i]==' ')++i; if(i<w)gaps.push_back(i-h);\n\
    \                }\n                assert(j>begin); std::size_t total=j-begin-1;\n\
    \                for(auto t=begin;t<j;++t)total+=input[t].size();\n          \
    \      if(j<input.size()) assert(total+1+input[j].size()>w);\n               \
    \ if(k+1<lines.size() && !gaps.empty()) {\n                    assert(line.back()!='\
    \ ' && std::is_sorted(gaps.rbegin(),gaps.rend()));\n                    assert(gaps.front()-gaps.back()<=1);\n\
    \                } else for(auto gap:gaps)assert(gap==1);\n            }\n   \
    \         assert(j==input.size()); ++checks;\n        }\n    });\n}\nint main()\
    \ {\n    words(\"abc\",8,[](const S& s){\n        for(U x:{0,2,3}) for(U y:{0,1,3})\
    \ {assert(opposite_pair_erase_gain(s,'a','b',x,y)==gain(s,x,y)); ++checks;}\n\
    \    });\n    words(\"abc\",7,[](const S& s){ assert(lexicographic_stack_print(s)==print(s,0,\"\
    \")); ++checks; });\n    assert(lexicographic_stack_print(S(\"\\xff\\x01\\x80\"\
    ,3))==S(\"\\x01\\x80\\xff\",3));\n    sub(); pag(); cut(); justify();\n    assert(opposite_pair_erase_gain(\"\
    cdbcbbaaabab\",'a','b',4,5)==19);\n    assert(opposite_pair_erase_gain(\"aabbaaxybbaabb\"\
    ,'a','b',5,4)==20);\n    assert(one_mismatch_subsequence_indices(\"vbcca\",\"\
    abc\")==V({0,1,2}));\n    assert(split_numbered_message(\"short message\",15)->at(0)==\"\
    short mess<1/2>\");\n    assert(distinct_factor_partition(\"ababccc\").size()==5);\n\
    \    assert(bounded_decimal_partitions(\"1000\",10000)==1 && bounded_decimal_partitions(\"\
    1000\",10)==0);\n    assert(bounded_decimal_partitions(\"1317\",2000)==8);\n \
    \   std::vector<S> example{\"This\",\"is\",\"an\",\"example\",\"of\",\"text\"\
    ,\"justification.\"};\n    assert(justify_packed_words(example,16)==std::vector<S>({\"\
    This    is    an\",\"example  of text\",\"justification.  \"}));\n    assert(lexicographic_stack_print(\"\
    zza\")==\"azz\"&&lexicographic_stack_print(\"bac\")==\"abc\"&&lexicographic_stack_print(\"\
    bdda\")==\"addb\");\n    assert(cyclic_promotion_subsequence(\"abc\",\"ad\")&&cyclic_promotion_subsequence(\"\
    zc\",\"ad\")&&!cyclic_promotion_subsequence(\"ab\",\"d\"));\n    bool over=false;\
    \ try{(void)opposite_pair_erase_gain(\"abab\",'a','b',~U(0),0);}catch(const std::overflow_error&){over=true;}\
    \ assert(over);\n    bool invalid=false; try{(void)opposite_pair_erase_gain(\"\
    aba\",'a','a',1,2);}catch(const std::invalid_argument&){invalid=true;} assert(invalid);\n\
    \    bool capped=false; try{(void)distinct_factor_partition(\"abc\",2);}catch(const\
    \ std::length_error&){capped=true;} assert(capped);\n    assert(split_numbered_message(\"\
    x\",~std::size_t(0))->front()==\"x<1/1>\");\n    assert(bounded_decimal_partitions(\"\
    18446744073709551615\",~U(0),~U(0))==\n           1+bounded_decimal_partitions(\"\
    18446744073709551615\",~U(0)-1,~U(0)));\n    std::cout<<\"Independent checks:\
    \ \"<<checks<<\"\\n\";\n}\n"
  code: "#include \"../daily/string/WordEditsAndPagination.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <set>\n\nusing\
    \ namespace eez::daily;\nusing V = std::vector<std::size_t>;\nusing S = std::string;\n\
    using U = std::uint64_t;\nstatic std::size_t checks;\ntemplate<class F> static\
    \ void words(S a, int n, F f, S s={}) {\n    f(s);\n    if(n) for(char c:a) words(a,n-1,f,s+c);\n\
    }\nstatic U gain(const S& s,U x,U y) {\n    U v=0;\n    for(std::size_t i=1;i<s.size();++i)\
    \ {\n        auto p=s.substr(i-1,2);\n        if(p==\"ab\"||p==\"ba\")\n     \
    \       v=std::max(v,gain(s.substr(0,i-1)+s.substr(i+1),x,y)+(p==\"ab\"?x:y));\n\
    \    }\n    return v;\n}\nstatic std::optional<V> indices(const S& s,const S&\
    \ t,bool mismatch) {\n    std::optional<V> best;\n    for(unsigned mask=0;mask<(1u<<s.size());++mask)\
    \ {\n        if(static_cast<std::size_t>(std::popcount(mask))!=t.size()) continue;\n\
    \        V pos;\n        unsigned bad=0; bool wraps=true;\n        for(std::size_t\
    \ i=0;i<s.size();++i) if(mask>>i&1u) {\n            auto c=t[pos.size()];\n  \
    \          if(c!=s[i]) { ++bad; wraps &= c==(s[i]=='z'?'a':s[i]+1); }\n      \
    \      pos.push_back(i);\n        }\n        if((mismatch?bad<=1:wraps)&&(!best||pos<*best))\
    \ best=pos;\n    }\n    return best;\n}\nstatic void sub() {\n    words(\"abz\"\
    ,6,[](const S& s){ words(\"abz\",4,[&](const S& t){\n        assert(one_mismatch_subsequence_indices(s,t)==indices(s,t,true));\
    \ ++checks;\n        auto p=cyclic_promotion_subsequence(s,t); auto expected=indices(s,t,false);\n\
    \        assert(bool(p)==bool(expected));\n        if(p) {\n            assert(p->indices==*expected);\n\
    \            auto ed=s;\n            for(auto i:p->promoted) ed[i]=(ed[i]=='z'?'a':char(ed[i]+1));\n\
    \            S replay; for(auto i:p->indices) replay+=ed[i]; assert(replay==t);\n\
    \        }\n        ++checks;\n    });});\n}\nstatic std::optional<std::size_t>\
    \ parts(std::size_t n,std::size_t w) {\n    if(!n)return 0;\n    for(std::size_t\
    \ k=1;k<=n;++k) {\n        std::size_t done=0;\n        for(std::size_t i=1; i<=k;++i)\
    \ {\n            auto meta=std::to_string(i).size()+std::to_string(k).size()+3;\n\
    \            if(meta>=w||done>=n)break;\n            auto room=w-meta;\n     \
    \       if(i==k && n-done<=room) return k;\n            done+=std::min(n-done,room);\n\
    \        }\n    }\n    return {};\n}\nstatic void pag() {\n    for(std::size_t\
    \ n=0;n<=260;++n) for(std::size_t w=0;w<=18;++w) {\n        S s; for(std::size_t\
    \ j=0;j<n;++j) s+=char(j);\n        auto got=split_numbered_message(s,w); auto\
    \ want=parts(n,w);\n        assert(bool(got)==bool(want));\n        if(got) {\n\
    \            assert(got->size()==*want);\n            S combined;\n          \
    \  for(std::size_t j=0;j<*want;++j) {\n                auto suffix=\"<\"+std::to_string(j+1)+\"\
    /\"+std::to_string(*want)+\">\";\n                const auto& part=got->at(j);\n\
    \                assert(part.ends_with(suffix)&&part.size()>suffix.size()&&part.size()<=w);\n\
    \                assert(j+1==*want||part.size()==w); combined+=part.substr(0,part.size()-suffix.size());\n\
    \            }\n            assert(combined==s);\n        }\n        ++checks;\n\
    \    }\n}\nstatic void cut() {\n    words(\"abc\",7,[](const S& s){\n        std::size_t\
    \ best=0;\n        if(!s.empty()) for(unsigned m=0;m<(1u<<(s.size()-1));++m) {\n\
    \            std::set<S> seen;\n            std::size_t from=0;\n            for(std::size_t\
    \ i=1;i<=s.size();++i) if(i==s.size()||(m>>(i-1)&1u)) {\n                if(!seen.insert(s.substr(from,i-from)).second)\
    \ break;\n                from=i;\n            }\n            if(from==s.size())\
    \ best=std::max(best,seen.size());\n        }\n        auto ends=distinct_factor_partition(s);\
    \ std::set<S> seen;\n        std::size_t from=0;\n        for(auto i:ends) { assert(from<i\
    \ && i<=s.size()); seen.insert(s.substr(from,i-from)); from=i; }\n        assert(from==s.size()&&ends.size()==seen.size()&&ends.size()==best);\
    \ ++checks;\n    });\n    words(\"013\",7,[](const S& s){\n        for(U b:{0,3,10,31,3123})\
    \ {\n            U count=s.empty();\n            if(!s.empty()) for(unsigned mask=0;mask<(1u<<(s.size()-1));++mask)\
    \ {\n                std::size_t from=0;\n                for(std::size_t j=1;j<=s.size();++j)\
    \ if(j==s.size()||(mask>>(j-1)&1u)) {\n                    if(s[from]=='0'||std::stoull(s.substr(from,j-from))>b)\
    \ break;\n                    from=j;\n                }\n                count+=from==s.size();\n\
    \            }\n            for(U mod:{U(1),U(3),U(1000000007),~U(0)}) { assert(bounded_decimal_partitions(s,b,mod)==count%mod);\
    \ ++checks; }\n        }\n    });\n}\nstatic S print(const S& s,std::size_t i,const\
    \ S& buf) {\n    if(i==s.size()) return S(buf.rbegin(),buf.rend());\n    S ans=print(s,i+1,buf+s[i]);\n\
    \    if(!buf.empty()) ans=std::min(ans,buf.back()+print(s,i,buf.substr(0,buf.size()-1)));\n\
    \    return ans;\n}\nstatic void justify() {\n    words(\"123\",6,[](const S&\
    \ lens){\n        std::vector<S> input;\n        for(char c:lens) input.emplace_back(c-'0',c);\n\
    \        for(std::size_t w=3;w<=10;++w) {\n            auto lines=justify_packed_words(input,w);\n\
    \            std::size_t j=0;\n            for(std::size_t k=0;k<lines.size();++k)\
    \ {\n                const auto& line=lines[k];\n                assert(line.size()==w);\n\
    \                std::size_t i=0,begin=j; V gaps;\n                while(i<w)\
    \ {\n                    std::size_t h=i; while(i<w&&line[i]!=' ')++i;\n     \
    \               assert(i>h&&j<input.size()&&line.substr(h,i-h)==input[j++]);\n\
    \                    h=i; while(i<w&&line[i]==' ')++i; if(i<w)gaps.push_back(i-h);\n\
    \                }\n                assert(j>begin); std::size_t total=j-begin-1;\n\
    \                for(auto t=begin;t<j;++t)total+=input[t].size();\n          \
    \      if(j<input.size()) assert(total+1+input[j].size()>w);\n               \
    \ if(k+1<lines.size() && !gaps.empty()) {\n                    assert(line.back()!='\
    \ ' && std::is_sorted(gaps.rbegin(),gaps.rend()));\n                    assert(gaps.front()-gaps.back()<=1);\n\
    \                } else for(auto gap:gaps)assert(gap==1);\n            }\n   \
    \         assert(j==input.size()); ++checks;\n        }\n    });\n}\nint main()\
    \ {\n    words(\"abc\",8,[](const S& s){\n        for(U x:{0,2,3}) for(U y:{0,1,3})\
    \ {assert(opposite_pair_erase_gain(s,'a','b',x,y)==gain(s,x,y)); ++checks;}\n\
    \    });\n    words(\"abc\",7,[](const S& s){ assert(lexicographic_stack_print(s)==print(s,0,\"\
    \")); ++checks; });\n    assert(lexicographic_stack_print(S(\"\\xff\\x01\\x80\"\
    ,3))==S(\"\\x01\\x80\\xff\",3));\n    sub(); pag(); cut(); justify();\n    assert(opposite_pair_erase_gain(\"\
    cdbcbbaaabab\",'a','b',4,5)==19);\n    assert(opposite_pair_erase_gain(\"aabbaaxybbaabb\"\
    ,'a','b',5,4)==20);\n    assert(one_mismatch_subsequence_indices(\"vbcca\",\"\
    abc\")==V({0,1,2}));\n    assert(split_numbered_message(\"short message\",15)->at(0)==\"\
    short mess<1/2>\");\n    assert(distinct_factor_partition(\"ababccc\").size()==5);\n\
    \    assert(bounded_decimal_partitions(\"1000\",10000)==1 && bounded_decimal_partitions(\"\
    1000\",10)==0);\n    assert(bounded_decimal_partitions(\"1317\",2000)==8);\n \
    \   std::vector<S> example{\"This\",\"is\",\"an\",\"example\",\"of\",\"text\"\
    ,\"justification.\"};\n    assert(justify_packed_words(example,16)==std::vector<S>({\"\
    This    is    an\",\"example  of text\",\"justification.  \"}));\n    assert(lexicographic_stack_print(\"\
    zza\")==\"azz\"&&lexicographic_stack_print(\"bac\")==\"abc\"&&lexicographic_stack_print(\"\
    bdda\")==\"addb\");\n    assert(cyclic_promotion_subsequence(\"abc\",\"ad\")&&cyclic_promotion_subsequence(\"\
    zc\",\"ad\")&&!cyclic_promotion_subsequence(\"ab\",\"d\"));\n    bool over=false;\
    \ try{(void)opposite_pair_erase_gain(\"abab\",'a','b',~U(0),0);}catch(const std::overflow_error&){over=true;}\
    \ assert(over);\n    bool invalid=false; try{(void)opposite_pair_erase_gain(\"\
    aba\",'a','a',1,2);}catch(const std::invalid_argument&){invalid=true;} assert(invalid);\n\
    \    bool capped=false; try{(void)distinct_factor_partition(\"abc\",2);}catch(const\
    \ std::length_error&){capped=true;} assert(capped);\n    assert(split_numbered_message(\"\
    x\",~std::size_t(0))->front()==\"x<1/1>\");\n    assert(bounded_decimal_partitions(\"\
    18446744073709551615\",~U(0),~U(0))==\n           1+bounded_decimal_partitions(\"\
    18446744073709551615\",~U(0)-1,~U(0)));\n    std::cout<<\"Independent checks:\
    \ \"<<checks<<\"\\n\";\n}\n"
  dependsOn:
  - daily/string/WordEditsAndPagination.hpp
  isVerificationFile: false
  path: tests/sequence_text2_01.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_01.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_01.cpp
- /library/tests/sequence_text2_01.cpp.html
title: tests/sequence_text2_01.cpp
---
