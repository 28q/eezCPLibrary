---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_05.cpp
    title: tests/sequence_text2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordSelectionAndBrackets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionAndBrackets.hpp
  bundledCode: "#line 2 \"daily/string/WordSelectionAndBrackets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionAndBrackets.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#line 17 \"daily/string/WordSelectionAndBrackets.hpp\"\
    \n\nnamespace eez::daily {\n// One fixed-length word at distance <=1 from every\
    \ supplied byte word.\ninline std::optional<std::string> one_mismatch_consensus(const\
    \ std::vector<std::string>& a) {\n    if(a.empty())return std::string();\n   \
    \ for(const auto& w:a)if(w.size()!=a[0].size())throw std::invalid_argument(\"\
    unequal lengths\");\n    auto valid=[&](const std::string& x){for(const auto&\
    \ w:a){\n        int d=0;for(std::size_t i=0;i<x.size();++i)if(w[i]!=x[i]&&++d>1)return\
    \ false;}return true;};\n    for(const auto& w:a){std::vector<std::size_t> bad;\n\
    \        for(std::size_t i=0;i<w.size();++i)if(w[i]!=a[0][i]){if(bad.size()==2)return\
    \ {};bad.push_back(i);}\n        if(bad.size()==2){for(auto p:bad){auto x=a[0];x[p]=w[p];if(valid(x))return\
    \ x;}return {};}\n    }\n    return a[0];\n}\n\n// Shortest balanced parentheses\
    \ word containing both inputs as subsequences.\n// Compact predecessor flags make\
    \ memory proportional to visited-state capacity.\ninline std::string shortest_balanced_common_superword(std::string_view\
    \ a,std::string_view b,\n                                                    \
    \   std::size_t state_cap=32000000) {\n    auto check=[](std::string_view w){for(char\
    \ c:w)if(c!='('&&c!=')')throw std::invalid_argument(\"parenthesis required\");};\n\
    \    check(a);check(b);\n    auto max=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(a.size()>=max||b.size()>=max-a.size())throw std::length_error(\"state\
    \ dimensions\");\n    auto height=a.size()+b.size()+1, cols=b.size()+1,rows=a.size()+1;\n\
    \    state_cap=std::min<std::size_t>(state_cap,max);\n    if(cols>state_cap/height||rows>state_cap/(cols*height))throw\
    \ std::length_error(\"state budget exceeded\");\n    auto index=[&](auto i,auto\
    \ j,auto h){return std::uint32_t((i*cols+j)*height+h);};\n    auto src=index(0,0,0),end=index(a.size(),b.size(),0);\n\
    \    std::vector<unsigned char> parent(rows*cols*height,255);parent[src]=0;\n\
    \    std::vector<std::uint32_t> q{src};\n    for(std::size_t it=0;parent[end]==255&&it<q.size();++it){\n\
    \        auto at=q[it];std::size_t i=(at/height)/cols,j=(at/height)%cols,h=at%height;\n\
    \        for(int open=0;open<=1;++open){\n            if((open&&h+1==height)||(!open&&!h))continue;\n\
    \            char c=open?'(':')';bool x=i<a.size()&&a[i]==c,y=j<b.size()&&b[j]==c;\n\
    \            auto next=index(i+x,j+y,open?h+1:h-1);\n            if(parent[next]!=255)continue;\n\
    \            parent[next]=static_cast<unsigned char>(open+2*x+4*y);q.push_back(next);\n\
    \        }\n    }\n    std::string out;std::size_t i=a.size(),j=b.size(),h=0;\n\
    \    while(i||j||h){auto f=parent[index(i,j,h)];bool open=f&1;\n        out+=open?'(':')';i-=bool(f&2);j-=bool(f&4);h=open?h-1:h+1;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n\n// a^k b^m a^k subsequence,\
    \ allowing either exponent to be zero.\ninline std::size_t longest_three_block_mirror(std::string_view\
    \ s) {\n    std::array<std::vector<std::size_t>,256> pos;std::array<std::size_t,256>\
    \ total{};\n    for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned\
    \ char>(s[i]);pos[c].push_back(i);++total[c];}\n    auto best=*std::max_element(total.begin(),total.end());\n\
    \    for(const auto& p:pos)if(p.size()>=2){\n        auto count=total;std::size_t\
    \ l=0,r=s.size();\n        for(std::size_t k=1;k<=p.size()/2;++k){\n         \
    \   while(l<=p[k-1])--count[static_cast<unsigned char>(s[l++])];\n           \
    \ while(r>p[p.size()-k])--count[static_cast<unsigned char>(s[--r])];\n       \
    \     best=std::max(best,2*k+*std::max_element(count.begin(),count.end()));\n\
    \        }\n    }\n    return best;\n}\n\n// Colour matched pairs so each colour\
    \ is balanced and maximum depth is minimum.\ninline std::vector<std::size_t> balanced_depth_groups(std::string_view\
    \ s,std::size_t groups) {\n    if(!groups)throw std::invalid_argument(\"zero groups\"\
    );\n    std::size_t depth=0;std::vector<std::size_t> ans;ans.reserve(s.size());\n\
    \    for(char c:s){if(c=='('){ans.push_back(depth%groups);++depth;}\n        else\
    \ if(c==')'&&depth){--depth;ans.push_back(depth%groups);}\n        else throw\
    \ std::invalid_argument(\"not balanced\");}\n    if(depth)throw std::invalid_argument(\"\
    unclosed parentheses\");\n    return ans;\n}\n\n// May exchange any two letters\
    \ in the collection, including within a word.\ninline std::size_t max_palindromes_after_word_swaps(const\
    \ std::vector<std::string>& words) {\n    std::array<bool,256> odd{};std::size_t\
    \ pairs=0;std::vector<std::size_t> cost;\n    for(const auto& w:words){cost.push_back(w.size()/2);for(unsigned\
    \ char c:w){pairs+=odd[c];odd[c]=!odd[c];}}\n    std::sort(cost.begin(),cost.end());std::size_t\
    \ k=0;\n    for(auto c:cost){if(c>pairs)break;pairs-=c;++k;}return k;\n}\n\nclass\
    \ CaseVowelDictionary {\n    std::map<std::string,std::string> exact_,lower_,vowels_;\n\
    \    static std::pair<std::string,std::string> keys(std::string_view w){\n   \
    \     std::string l(w);for(auto& c:l){if('A'<=c&&c<='Z')c=char(c-'A'+'a');\n \
    \           else if(!(c>='a'&&c<='z'))throw std::invalid_argument(\"ASCII letters\
    \ required\");}\n        auto v=l;for(auto& c:v)if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u')c='*';\n\
    \        return {std::move(l),std::move(v)};\n    }\npublic:\n    explicit CaseVowelDictionary(const\
    \ std::vector<std::string>& words) {\n        for(auto& w:words){auto [l,v]=keys(w);exact_.try_emplace(w,w);lower_.try_emplace(l,w);vowels_.try_emplace(v,w);}\n\
    \    }\n    std::optional<std::string> lookup(std::string_view w) const {\n  \
    \      auto [l,v]=keys(w);\n        if(auto it=exact_.find(std::string(w));it!=exact_.end())return\
    \ it->second;\n        if(auto it=lower_.find(l);it!=lower_.end())return it->second;\n\
    \        if(auto it=vowels_.find(v);it!=vowels_.end())return it->second;\n   \
    \     return {};\n    }\n};\n\n// Fixed contest grammar: // to the end of line;\
    \ /* until */ ; no quoted strings,\n// escaping, or nested block comments. Join\
    \ across block comments, omit empty lines.\ninline std::vector<std::string> erase_literal_comment_lines(const\
    \ std::vector<std::string>& lines) {\n    std::vector<std::string> out;std::string\
    \ pending;bool block=false;\n    for(const auto& s:lines){\n        if(s.find('\\\
    n')!=s.npos)throw std::invalid_argument(\"one source line per element\");\n  \
    \      for(std::size_t i=0;i<s.size();++i){char c=s[i],n=i+1<s.size()?s[i+1]:'\\\
    0';\n            if(block){if(c=='*'&&n=='/'){block=false;++i;}}\n           \
    \ else if(c=='/'&&n=='/')break;\n            else if(c=='/'&&n=='*'){block=true;++i;}\n\
    \            else pending+=c;\n        }\n        if(!block&&!pending.empty()){out.push_back(std::move(pending));pending.clear();}\n\
    \    }\n    if(block)throw std::invalid_argument(\"unclosed block comment\");\n\
    \    return out;\n}\n\ninline std::vector<std::pair<std::size_t,std::size_t>>\n\
    pack_long_palindromic_spans(std::string_view s,std::size_t k) {\n    if(!k)throw\
    \ std::invalid_argument(\"positive minimum length required\");\n    if(k>s.size())return\
    \ {};\n    Manacher m(s);std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t\
    \ start=0;\n    for(std::size_t r=k;r<=s.size();++r){\n        if(r-start>=k&&m.is_palindrome(r-k,r)){out.emplace_back(r-k,r);start=r;}\n\
    \        else if(r-start>k&&m.is_palindrome(r-k-1,r)){out.emplace_back(r-k-1,r);start=r;}\n\
    \    }\n    return out;\n}\n\ninline std::size_t max_disjoint_letter_word_concat(const\
    \ std::vector<std::string>& words,std::size_t cap=22) {\n    std::vector<std::uint32_t>\
    \ allowed;\n    for(const auto& w:words){std::uint32_t mask=0;bool good=true;\n\
    \        for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters required\");\n            auto bit=std::uint32_t(1)<<(c-'a');good&=!(mask&bit);mask|=bit;}\n\
    \        if(good&&mask)allowed.push_back(mask);}\n    std::sort(allowed.begin(),allowed.end());allowed.erase(std::unique(allowed.begin(),allowed.end()),allowed.end());\n\
    \    if(allowed.size()>cap)throw std::length_error(\"subset budget exceeded\"\
    );\n    auto solve=[&](auto&& self,std::size_t i,std::uint32_t mask)->int{\n \
    \       int best=std::popcount(mask);\n        // Any successful recursion takes\
    \ at least one new letter: depth <= 26.\n        for(;i<allowed.size();++i)if(!(mask&allowed[i]))best=std::max(best,self(self,i+1,mask|allowed[i]));\n\
    \        return best;};\n    return std::size_t(solve(solve,0,0));\n}\n\n// Minimum\
    \ length-k word obtainable by repeatedly dropping the last character or\n// doubling\
    \ a nonempty word. Keep the extremal periodic prefix while scanning once.\ninline\
    \ std::string minimum_doubled_truncated_word(std::string_view s,std::size_t k)\
    \ {\n    if(!k)return {};\n    if(s.empty())throw std::invalid_argument(\"nonempty\
    \ seed required\");\n    std::size_t best=1;\n    // Once [0,i) is fixed, a smaller\
    \ next byte beats the incumbent periodic\n    // extension; a larger one disqualifies\
    \ ALL longer prefixes. An equal one\n    // never makes this prefix better than\
    \ the incumbent (whose primitive root\n    // is lexicographically maximal among\
    \ its own nontrivial rotations).\n    for(std::size_t i=1;i<std::min(s.size(),k);++i){\n\
    \        auto x=static_cast<unsigned char>(s[i]),y=static_cast<unsigned char>(s[i%best]);\n\
    \        if(x<y)best=i+1;else if(x>y)break;\n    }\n    std::string out(k,' ');for(std::size_t\
    \ i=0;i<k;++i)out[i]=s[i%best];return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionAndBrackets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordSelectionAndBrackets.hpp.html\n\
    #include \"Manacher.hpp\"\n#include <algorithm>\n#include <array>\n#include <bit>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// One fixed-length\
    \ word at distance <=1 from every supplied byte word.\ninline std::optional<std::string>\
    \ one_mismatch_consensus(const std::vector<std::string>& a) {\n    if(a.empty())return\
    \ std::string();\n    for(const auto& w:a)if(w.size()!=a[0].size())throw std::invalid_argument(\"\
    unequal lengths\");\n    auto valid=[&](const std::string& x){for(const auto&\
    \ w:a){\n        int d=0;for(std::size_t i=0;i<x.size();++i)if(w[i]!=x[i]&&++d>1)return\
    \ false;}return true;};\n    for(const auto& w:a){std::vector<std::size_t> bad;\n\
    \        for(std::size_t i=0;i<w.size();++i)if(w[i]!=a[0][i]){if(bad.size()==2)return\
    \ {};bad.push_back(i);}\n        if(bad.size()==2){for(auto p:bad){auto x=a[0];x[p]=w[p];if(valid(x))return\
    \ x;}return {};}\n    }\n    return a[0];\n}\n\n// Shortest balanced parentheses\
    \ word containing both inputs as subsequences.\n// Compact predecessor flags make\
    \ memory proportional to visited-state capacity.\ninline std::string shortest_balanced_common_superword(std::string_view\
    \ a,std::string_view b,\n                                                    \
    \   std::size_t state_cap=32000000) {\n    auto check=[](std::string_view w){for(char\
    \ c:w)if(c!='('&&c!=')')throw std::invalid_argument(\"parenthesis required\");};\n\
    \    check(a);check(b);\n    auto max=std::numeric_limits<std::uint32_t>::max();\n\
    \    if(a.size()>=max||b.size()>=max-a.size())throw std::length_error(\"state\
    \ dimensions\");\n    auto height=a.size()+b.size()+1, cols=b.size()+1,rows=a.size()+1;\n\
    \    state_cap=std::min<std::size_t>(state_cap,max);\n    if(cols>state_cap/height||rows>state_cap/(cols*height))throw\
    \ std::length_error(\"state budget exceeded\");\n    auto index=[&](auto i,auto\
    \ j,auto h){return std::uint32_t((i*cols+j)*height+h);};\n    auto src=index(0,0,0),end=index(a.size(),b.size(),0);\n\
    \    std::vector<unsigned char> parent(rows*cols*height,255);parent[src]=0;\n\
    \    std::vector<std::uint32_t> q{src};\n    for(std::size_t it=0;parent[end]==255&&it<q.size();++it){\n\
    \        auto at=q[it];std::size_t i=(at/height)/cols,j=(at/height)%cols,h=at%height;\n\
    \        for(int open=0;open<=1;++open){\n            if((open&&h+1==height)||(!open&&!h))continue;\n\
    \            char c=open?'(':')';bool x=i<a.size()&&a[i]==c,y=j<b.size()&&b[j]==c;\n\
    \            auto next=index(i+x,j+y,open?h+1:h-1);\n            if(parent[next]!=255)continue;\n\
    \            parent[next]=static_cast<unsigned char>(open+2*x+4*y);q.push_back(next);\n\
    \        }\n    }\n    std::string out;std::size_t i=a.size(),j=b.size(),h=0;\n\
    \    while(i||j||h){auto f=parent[index(i,j,h)];bool open=f&1;\n        out+=open?'(':')';i-=bool(f&2);j-=bool(f&4);h=open?h-1:h+1;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n\n// a^k b^m a^k subsequence,\
    \ allowing either exponent to be zero.\ninline std::size_t longest_three_block_mirror(std::string_view\
    \ s) {\n    std::array<std::vector<std::size_t>,256> pos;std::array<std::size_t,256>\
    \ total{};\n    for(std::size_t i=0;i<s.size();++i){auto c=static_cast<unsigned\
    \ char>(s[i]);pos[c].push_back(i);++total[c];}\n    auto best=*std::max_element(total.begin(),total.end());\n\
    \    for(const auto& p:pos)if(p.size()>=2){\n        auto count=total;std::size_t\
    \ l=0,r=s.size();\n        for(std::size_t k=1;k<=p.size()/2;++k){\n         \
    \   while(l<=p[k-1])--count[static_cast<unsigned char>(s[l++])];\n           \
    \ while(r>p[p.size()-k])--count[static_cast<unsigned char>(s[--r])];\n       \
    \     best=std::max(best,2*k+*std::max_element(count.begin(),count.end()));\n\
    \        }\n    }\n    return best;\n}\n\n// Colour matched pairs so each colour\
    \ is balanced and maximum depth is minimum.\ninline std::vector<std::size_t> balanced_depth_groups(std::string_view\
    \ s,std::size_t groups) {\n    if(!groups)throw std::invalid_argument(\"zero groups\"\
    );\n    std::size_t depth=0;std::vector<std::size_t> ans;ans.reserve(s.size());\n\
    \    for(char c:s){if(c=='('){ans.push_back(depth%groups);++depth;}\n        else\
    \ if(c==')'&&depth){--depth;ans.push_back(depth%groups);}\n        else throw\
    \ std::invalid_argument(\"not balanced\");}\n    if(depth)throw std::invalid_argument(\"\
    unclosed parentheses\");\n    return ans;\n}\n\n// May exchange any two letters\
    \ in the collection, including within a word.\ninline std::size_t max_palindromes_after_word_swaps(const\
    \ std::vector<std::string>& words) {\n    std::array<bool,256> odd{};std::size_t\
    \ pairs=0;std::vector<std::size_t> cost;\n    for(const auto& w:words){cost.push_back(w.size()/2);for(unsigned\
    \ char c:w){pairs+=odd[c];odd[c]=!odd[c];}}\n    std::sort(cost.begin(),cost.end());std::size_t\
    \ k=0;\n    for(auto c:cost){if(c>pairs)break;pairs-=c;++k;}return k;\n}\n\nclass\
    \ CaseVowelDictionary {\n    std::map<std::string,std::string> exact_,lower_,vowels_;\n\
    \    static std::pair<std::string,std::string> keys(std::string_view w){\n   \
    \     std::string l(w);for(auto& c:l){if('A'<=c&&c<='Z')c=char(c-'A'+'a');\n \
    \           else if(!(c>='a'&&c<='z'))throw std::invalid_argument(\"ASCII letters\
    \ required\");}\n        auto v=l;for(auto& c:v)if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u')c='*';\n\
    \        return {std::move(l),std::move(v)};\n    }\npublic:\n    explicit CaseVowelDictionary(const\
    \ std::vector<std::string>& words) {\n        for(auto& w:words){auto [l,v]=keys(w);exact_.try_emplace(w,w);lower_.try_emplace(l,w);vowels_.try_emplace(v,w);}\n\
    \    }\n    std::optional<std::string> lookup(std::string_view w) const {\n  \
    \      auto [l,v]=keys(w);\n        if(auto it=exact_.find(std::string(w));it!=exact_.end())return\
    \ it->second;\n        if(auto it=lower_.find(l);it!=lower_.end())return it->second;\n\
    \        if(auto it=vowels_.find(v);it!=vowels_.end())return it->second;\n   \
    \     return {};\n    }\n};\n\n// Fixed contest grammar: // to the end of line;\
    \ /* until */ ; no quoted strings,\n// escaping, or nested block comments. Join\
    \ across block comments, omit empty lines.\ninline std::vector<std::string> erase_literal_comment_lines(const\
    \ std::vector<std::string>& lines) {\n    std::vector<std::string> out;std::string\
    \ pending;bool block=false;\n    for(const auto& s:lines){\n        if(s.find('\\\
    n')!=s.npos)throw std::invalid_argument(\"one source line per element\");\n  \
    \      for(std::size_t i=0;i<s.size();++i){char c=s[i],n=i+1<s.size()?s[i+1]:'\\\
    0';\n            if(block){if(c=='*'&&n=='/'){block=false;++i;}}\n           \
    \ else if(c=='/'&&n=='/')break;\n            else if(c=='/'&&n=='*'){block=true;++i;}\n\
    \            else pending+=c;\n        }\n        if(!block&&!pending.empty()){out.push_back(std::move(pending));pending.clear();}\n\
    \    }\n    if(block)throw std::invalid_argument(\"unclosed block comment\");\n\
    \    return out;\n}\n\ninline std::vector<std::pair<std::size_t,std::size_t>>\n\
    pack_long_palindromic_spans(std::string_view s,std::size_t k) {\n    if(!k)throw\
    \ std::invalid_argument(\"positive minimum length required\");\n    if(k>s.size())return\
    \ {};\n    Manacher m(s);std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t\
    \ start=0;\n    for(std::size_t r=k;r<=s.size();++r){\n        if(r-start>=k&&m.is_palindrome(r-k,r)){out.emplace_back(r-k,r);start=r;}\n\
    \        else if(r-start>k&&m.is_palindrome(r-k-1,r)){out.emplace_back(r-k-1,r);start=r;}\n\
    \    }\n    return out;\n}\n\ninline std::size_t max_disjoint_letter_word_concat(const\
    \ std::vector<std::string>& words,std::size_t cap=22) {\n    std::vector<std::uint32_t>\
    \ allowed;\n    for(const auto& w:words){std::uint32_t mask=0;bool good=true;\n\
    \        for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ letters required\");\n            auto bit=std::uint32_t(1)<<(c-'a');good&=!(mask&bit);mask|=bit;}\n\
    \        if(good&&mask)allowed.push_back(mask);}\n    std::sort(allowed.begin(),allowed.end());allowed.erase(std::unique(allowed.begin(),allowed.end()),allowed.end());\n\
    \    if(allowed.size()>cap)throw std::length_error(\"subset budget exceeded\"\
    );\n    auto solve=[&](auto&& self,std::size_t i,std::uint32_t mask)->int{\n \
    \       int best=std::popcount(mask);\n        // Any successful recursion takes\
    \ at least one new letter: depth <= 26.\n        for(;i<allowed.size();++i)if(!(mask&allowed[i]))best=std::max(best,self(self,i+1,mask|allowed[i]));\n\
    \        return best;};\n    return std::size_t(solve(solve,0,0));\n}\n\n// Minimum\
    \ length-k word obtainable by repeatedly dropping the last character or\n// doubling\
    \ a nonempty word. Keep the extremal periodic prefix while scanning once.\ninline\
    \ std::string minimum_doubled_truncated_word(std::string_view s,std::size_t k)\
    \ {\n    if(!k)return {};\n    if(s.empty())throw std::invalid_argument(\"nonempty\
    \ seed required\");\n    std::size_t best=1;\n    // Once [0,i) is fixed, a smaller\
    \ next byte beats the incumbent periodic\n    // extension; a larger one disqualifies\
    \ ALL longer prefixes. An equal one\n    // never makes this prefix better than\
    \ the incumbent (whose primitive root\n    // is lexicographically maximal among\
    \ its own nontrivial rotations).\n    for(std::size_t i=1;i<std::min(s.size(),k);++i){\n\
    \        auto x=static_cast<unsigned char>(s[i]),y=static_cast<unsigned char>(s[i%best]);\n\
    \        if(x<y)best=i+1;else if(x>y)break;\n    }\n    std::string out(k,' ');for(std::size_t\
    \ i=0;i<k;++i)out[i]=s[i%best];return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/WordSelectionAndBrackets.hpp
  requiredBy:
  - tests/sequence_text2_05.cpp
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordSelectionAndBrackets.hpp
layout: document
title: "\u62EC\u5F27\u30FB\u8A9E\u306E\u9078\u629E\u30FB\u8F9E\u66F8\u7167\u5408"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-one-error-consensus"></a>

## 全候補と1文字以内で一致する共通語

等長の語の列に対し、各語と異なる位置が高々1個の語を1つ求める。

- **API:** `one_mismatch_consensus(words)`。バイト単位。空リストは空文字。長さ不一致は invalid_argument。
- **根拠:** 先頭語との相違が3個以上の語があれば三角不等式に反する。相違2個の語があれば、解は先頭語のその2位置の一方だけを相手に合わせた2候補に限られる。相違1以下しかなければ先頭語自身が解。
- **計算量:** $O(MN)$ 時間、出力を含め $O(N)$ 空間（$M$ 語・各長 $N$）。

<a id="text-two-subseq-balanced-superword"></a>

## 二つの括弧列を部分列に含む最短の正しい括弧列

二つの括弧列に対し、両方を部分列として含む正しい括弧列のうち最短のものを1つ求める。

- **API:** `shortest_balanced_common_superword(a,b,state_cap=32000000)`。丸括弧のみ。状態数が上限を超えれば length_error（不可能扱いにはしない）。
- **根拠:** 両部分列の消費位置と括弧の深さを状態とし、次の開閉1文字ごとに幅優先探索する。各入力の全記号は対応する開閉を1つずつ補えば2倍長で埋め込めるので、最短解の深さは長さの和以下。
- **計算量:** 時間・空間 $O((N+1)(M+1)(N+M+1))$。

<a id="text-three-run-mirror-subsequence"></a>

## 同一文字の左右同長部分と一種類の中央文字からなる最長部分列

バイト列に対し、同一文字の左右両翼と、1種類の中央文字からなる回文部分列の最長長を求める。

- **API:** `longest_three_block_mirror(s)`。形は $a^k b^m a^k$。片方の指数は0でもよい。
- **根拠:** 両翼文字と本数を固定すると、その文字の左端・右端から必要本数ずつを取るのが最も広く中央を空ける。中央で出現最多の文字を採用する。両端を動かしながら頻度を更新する。
- **計算量:** $O(256N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-balanced-depth-coloring"></a>

## 括弧列の正則部分列への彩色で最大括弧深さを最小化

正しい括弧列と色数に対し、各色の部分列が正しく、各色の最大深さの最大値が最小となる彩色を求める。

- **API:** `balanced_depth_groups(s,g)`。$g>0$。不正な括弧列は invalid_argument。色は0始まり。
- **根拠:** 各対の開く直前の高さを色数で割った余りを色にする。対応する閉じも同色。最深位置で重なる $D$ 対を $g$ 色に分ける下界 $\lceil D/g\rceil$ を達成する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-palindrome-count-word-redistribution"></a>

## 単語間で文字を交換して回文の個数を最大化

語列に対し、任意の二文字を入れ替えて各語の長さを変えずに作れる回文の最大個数を求める。

- **API:** `max_palindromes_after_word_swaps(words)`。バイト単位。空の語も回文として数える。
- **根拠:** 全体の同文字対を集める。長さ $L$ の語の回文には $\lfloor L/2\rfloor$ 対が必要十分。対を確保した残りは奇数長の中央や未採用語へ自由に分配できる。必要対数の昇順に採るのが最適。
- **計算量:** 総文字数 $T$、語数 $M$ に対し $O(T+M\log M)$ 時間、$O(M+256)$ 空間。

<a id="text-vowel-priority-dictionary"></a>

## 完全一致・大小文字・母音置換の順で辞書を補正

英字の辞書と照会語に対し、完全一致、大小無視、母音の同一視の優先順で辞書の最初の候補を返す。

- **API:** `CaseVowelDictionary(words).lookup(w)`。ASCII英字のみ。母音は a,e,i,o,u。空語可。
- **根拠:** 同じキーに対し登録順の最初だけ保存する写像を、原表記・小文字・母音マスクの3種類用意する。照会ではこの順に最初のヒットを返す。
- **計算量:** 最大語長 $L$・語数 $M$ で構築 $O(M L\log(M+2))$、照会 $O(L\log(M+2))$、格納 $O(M(L+1))$。

<a id="text-line-block-comment-erasure"></a>

## 行コメントと複数行コメントを取り除いて行を復元

ソース行の列に対し、固定規則の行コメントとブロックコメントを消去し、残った非空行を求める。

- **API:** `erase_literal_comment_lines(lines)`。競プロ用の限定文法。文字列リテラル・エスケープ・入れ子は解釈しない。1要素中の改行と閉じないブロックは invalid_argument。
- **根拠:** 通常とブロック内の2状態を走査する。通常時の // は行末まで破棄し、ブロックが終わるまでは行境界をまたいで出力バッファを保持する。
- **計算量:** 総文字数 $T$・行数 $M$ に対し $O(T+M)$ 時間、出力を含め $O(T+M)$ 空間。

<a id="text-minimum-length-palindrome-packing"></a>

## 長さ下限付き回文区間を非交差で最多採用

文字列と正の長さ下限に対し、互いに重ならない下限長以上の回文区間を最大個数選ぶ。

- **API:** `pack_long_palindromic_spans(s,k)`。$k>0$。候補がなければ空。
- **根拠:** 回文の両端を同じ回数ずつ落として長さ $k$ または $k+1$ にでき、他と干渉しない。Manacherでこの2長だけを検査し、終端が最も早い区間から貪欲に採用する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-disjoint-alphabet-word-selection"></a>

## 重複文字のない連結語を作る単語の選択

小文字語の列に対し、一部を入力順に連結し、どの文字も2度現れない語の最長長を求める。

- **API:** `max_disjoint_letter_word_concat(words,cap=22)`。同じ文字集合の有効語をまとめた後の候補数が cap を超えると length_error。小文字 a–z のみ。
- **根拠:** 内部重複のある語を除き、候補を26ビットの文字集合にする。互いに交わらない候補を全列挙し総ビット数を最大化。同じマスクを2枚同時に使えないので重複除去してよい。
- **計算量:** 総文字数 $T$、入力語数 $M$、有効異種数 $V$ として $O(T+M\log(M+2)+V 2^V)$ 時間、$O(M+26)$ 空間。

<a id="text-doubled-prefix-minimum"></a>

## 末尾削除と語の倍化で指定長の辞書順最小語

非空のバイト列と目標長に対し、末尾1文字の削除と現在の語の2回連結を繰り返し、指定長の辞書順最小列を求める。

- **API:** `minimum_doubled_truncated_word(s,k)`。辞書順は符号なしバイト順。$k=0$ は空文字。
- **根拠:** 各到達語は元の語の非空接頭辞の連結である（切り詰めと倍化で閉じる）。各接頭辞を無限反復した語の最小を $B$ とすると、どの接頭辞 $P$ にも $PB\ge B$ が成り立つため、これらを連結しても長さ $K$ の答えは $B$ の先頭 $K$ 文字を下回らない。一方、その最小接頭辞だけを倍化すれば達成できる。現候補の周期より小さい文字ならそこまでを新候補に、大きければ残りの接頭辞を打ち切る。等しい間、候補語の始点はその巡回シフトの中で最大なので、途中で切って先頭へ戻っても改善しない。
- **計算量:** $O(\min(N,K)+K)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSelectionAndBrackets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_mismatch_consensus({"abc","adc","acc"}) == "abc");
    assert(shortest_balanced_common_superword("(",")") == "()");
    assert(longest_three_block_mirror("abbbacc")==5);
    assert(balanced_depth_groups("(())",2)==std::vector<std::size_t>({0,1,1,0}));
    assert(max_palindromes_after_word_swaps({"ab","ba","z"})==3);
    assert(CaseVowelDictionary({"KiTe","kite"}).lookup("KETO")=="KiTe");
    assert(erase_literal_comment_lines({"a/*","*/b//c"})==std::vector<std::string>({"ab"}));
    assert(pack_long_palindromic_spans("abacc",2).size()==2);
    assert(max_disjoint_letter_word_concat({"un","iq","ue"})==4);
    assert(minimum_doubled_truncated_word("baac",7)=="baabaab");
}
~~~
