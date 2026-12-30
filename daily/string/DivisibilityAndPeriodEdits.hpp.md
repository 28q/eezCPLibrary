---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_13.cpp
    title: tests/sequence_text2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DivisibilityAndPeriodEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DivisibilityAndPeriodEdits.hpp
  bundledCode: "#line 2 \"daily/string/DivisibilityAndPeriodEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DivisibilityAndPeriodEdits.hpp.html\n\
    #line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Signed decimal I/O and ordinary\
    \ integer arithmetic. Multiplication is schoolbook.\nclass SignedDecimalInteger\
    \ {\n    using U=std::uint32_t;\n    using W=std::uint64_t;\n    static constexpr\
    \ U base=1'000'000'000;\n    std::vector<U> limbs_;\n    bool negative_=false;\n\
    \    void normalize() {\n        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();\n\
    \        if(limbs_.empty())negative_=false;\n    }\n    static std::strong_ordering\
    \ compare_abs(const SignedDecimalInteger& a,const SignedDecimalInteger& b) {\n\
    \        if(a.limbs_.size()!=b.limbs_.size())return a.limbs_.size()<=>b.limbs_.size();\n\
    \        for(auto i=a.limbs_.size();i-- >0;)if(a.limbs_[i]!=b.limbs_[i])return\
    \ a.limbs_[i]<=>b.limbs_[i];\n        return std::strong_ordering::equal;\n  \
    \  }\n    static void sub_abs(std::vector<U>& a,const std::vector<U>& b) {\n \
    \       U carry=0;\n        for(std::size_t i=0;i<a.size();++i){\n           \
    \ const U v=(i<b.size()?b[i]:0)+carry;\n            carry=a[i]<v;\n          \
    \  a[i]=a[i]+(carry?base:0)-v;\n        }\n    }\npublic:\n    SignedDecimalInteger()=default;\n\
    \    explicit SignedDecimalInteger(std::string_view s) {\n        std::size_t\
    \ begin=0;\n        if(!s.empty()&&(s[0]=='-'||s[0]=='+')){negative_=s[0]=='-';++begin;}\n\
    \        if(begin==s.size())throw std::invalid_argument(\"missing integer digits\"\
    );\n        for(auto end=s.size();end>begin;){\n            const auto first=end-begin>9?end-9:begin;\n\
    \            U v=0;\n            for(auto i=first;i<end;++i){\n              \
    \  if(s[i]<'0'||s[i]>'9')throw std::invalid_argument(\"invalid decimal digit\"\
    );\n                v=10*v+U(s[i]-'0');\n            }\n            limbs_.push_back(v);\n\
    \            end=first;\n        }\n        normalize();\n    }\n    std::string\
    \ str() const {\n        if(limbs_.empty())return \"0\";\n        std::string\
    \ out=negative_?\"-\":\"\";\n        out+=std::to_string(limbs_.back());\n   \
    \     for(auto i=limbs_.size()-1;i-- >0;){\n            const auto s=std::to_string(limbs_[i]);\n\
    \            out.append(9-s.size(),'0');out+=s;\n        }\n        return out;\n\
    \    }\n    friend bool operator==(const SignedDecimalInteger&,const SignedDecimalInteger&)=default;\n\
    \    friend std::strong_ordering operator<=>(const SignedDecimalInteger& a,const\
    \ SignedDecimalInteger& b){\n        if(a.negative_!=b.negative_)return a.negative_?std::strong_ordering::less:std::strong_ordering::greater;\n\
    \        const auto r=compare_abs(a,b);\n        return a.negative_?0<=>r:r;\n\
    \    }\n    SignedDecimalInteger operator-() const {\n        auto out=*this;\n\
    \        if(!limbs_.empty())out.negative_=!negative_;\n        return out;\n \
    \   }\n    friend SignedDecimalInteger operator+(SignedDecimalInteger a,SignedDecimalInteger\
    \ b){\n        if(a.negative_!=b.negative_){\n            if(compare_abs(a,b)<0)std::swap(a,b);\n\
    \            sub_abs(a.limbs_,b.limbs_);a.normalize();\n            return a;\n\
    \        }\n        if(a.limbs_.size()<b.limbs_.size())std::swap(a,b);\n     \
    \   U carry=0;\n        for(std::size_t i=0;i<a.limbs_.size();++i){\n        \
    \    const U x=a.limbs_[i]+(i<b.limbs_.size()?b.limbs_[i]:0)+carry;\n        \
    \    carry=x>=base;a.limbs_[i]=x-(carry?base:0);\n        }\n        if(carry)a.limbs_.push_back(carry);\n\
    \        return a;\n    }\n    friend SignedDecimalInteger operator-(const SignedDecimalInteger&\
    \ a,const SignedDecimalInteger& b){return a+(-b);}\n    friend SignedDecimalInteger\
    \ operator*(const SignedDecimalInteger& a,const SignedDecimalInteger& b){\n  \
    \      SignedDecimalInteger c;\n        if(a.limbs_.empty()||b.limbs_.empty())return\
    \ c;\n        if(a.limbs_.size()>c.limbs_.max_size()-b.limbs_.size())\n      \
    \      throw std::length_error(\"decimal product length overflow\");\n       \
    \ c.limbs_.resize(a.limbs_.size()+b.limbs_.size());\n        c.negative_=a.negative_!=b.negative_;\n\
    \        for(std::size_t i=0;i<a.limbs_.size();++i){\n            W carry=0;\n\
    \            for(std::size_t j=0;j<b.limbs_.size();++j){\n                const\
    \ W v=W(a.limbs_[i])*b.limbs_[j]+c.limbs_[i+j]+carry;\n                c.limbs_[i+j]=U(v%base);carry=v/base;\n\
    \            }\n            c.limbs_[i+b.limbs_.size()]=U(carry);\n        }\n\
    \        c.normalize();\n        return c;\n    }\n    std::pair<SignedDecimalInteger,std::int64_t>\
    \ divmod(U d) const {\n        if(!d)throw std::invalid_argument(\"integer division\
    \ by zero\");\n        auto a=*this;\n        W r=0;\n        for(auto i=a.limbs_.size();i--\
    \ >0;){\n            const W v=r*base+a.limbs_[i];\n            a.limbs_[i]=U(v/d);r=v%d;\n\
    \        }\n        a.normalize();\n        const auto signed_r=std::int64_t(r);\n\
    \        return {std::move(a),negative_?-signed_r:signed_r};\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 4 \"daily/string/DivisibilityAndPeriodEdits.hpp\"\
    \n#include <algorithm>\n#include <array>\n#line 9 \"daily/string/DivisibilityAndPeriodEdits.hpp\"\
    \n#include <optional>\n#line 15 \"daily/string/DivisibilityAndPeriodEdits.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>> uniform_by_nondivisible_overwrites(std::string_view\
    \ s,char target){\n    std::size_t n=s.size();using V=std::vector<std::size_t>;\n\
    \    if(s.find_first_not_of(target)==s.npos)return V{};\n    for(auto j=n;j>n/2;--j)if(s[j-1]==target)return\
    \ V{j};\n    if(n<3)return {};\n    return V{n,n-1};\n}\ninline std::optional<std::string>\
    \ least_word_with_divisible_frequencies(std::string_view s,std::size_t k){\n \
    \   if(!k)throw std::invalid_argument(\"positive multiplicity required\");\n \
    \   std::array<std::size_t,26> freq{};\n    for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase only\");++freq[c-'a'];}\n    if(s.size()%k)return\
    \ {};\n    // Track the number of partially filled groups and their occupancy\
    \ without summing 26*k.\n    std::size_t partial=0,occupied=0;\n    for(auto f:freq)if(auto\
    \ r=f%k){++partial;occupied+=r;}\n    auto update=[&](std::size_t idx,bool inc){\n\
    \        auto old=freq[idx]%k;\n        occupied-=old;partial-=old!=0;\n     \
    \   if(inc)++freq[idx];else --freq[idx];\n        auto r=freq[idx]%k;\n      \
    \  occupied+=r;partial+=r!=0;};\n    if(!partial)return std::string(s);\n    for(std::size_t\
    \ i=s.size();i-- >0;){\n        std::size_t old=s[i]-'a';update(old,false);\n\
    \        for(std::size_t d=old+1;d<26;++d){\n            update(d,true);std::size_t\
    \ left=s.size()-1-i;\n            // left+occupied <= N: occupied is a subset\
    \ of the fixed prefix's length.\n            if(partial<=(left+occupied)/k){\n\
    \                std::size_t more=(left+occupied)-partial*k;\n               \
    \ std::string out(s.substr(0,i));out+=char('a'+d);out.append(more,'a');\n    \
    \            for(std::size_t j=0;j<26;++j)if(auto r=freq[j]%k)out.append(k-r,char('a'+j));\n\
    \                return out;\n            }\n            update(d,false);\n  \
    \      }\n    }\n    return {};\n}\ninline std::optional<std::string> complete_all_balanced_windows(std::string\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive width required\"\
    );\n    if(s.find_first_not_of(\"01?\")!=s.npos)throw std::invalid_argument(\"\
    binary wildcard word required\");\n    if(k>s.size()){std::replace(s.begin(),s.end(),'?','0');return\
    \ s;}\n    if(k%2)return {};\n    std::string pattern(k,'?');for(std::size_t i=0;i<s.size();++i)if(s[i]!='?'){\n\
    \        char& t=pattern[i%k];if(t!='?'&&t!=s[i])return {};t=s[i];}\n    auto\
    \ z=static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'0'));\n\
    \    if(z>k/2||static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'1'))>k/2)return\
    \ {};\n    for(char& c:pattern)if(c=='?'){c=z<k/2?'0':'1';z+=c=='0';}\n    for(std::size_t\
    \ i=0;i<s.size();++i)s[i]=pattern[i%k];\n    return s;\n}\ninline std::vector<std::string>\
    \ words_with_consecutive_lcps(const std::vector<std::size_t>& lengths,std::size_t\
    \ output_cap=10'000'000){\n    std::size_t w=lengths.empty()?0:*std::max_element(lengths.begin(),lengths.end());\n\
    \    if(w==std::numeric_limits<std::size_t>::max()||lengths.size()>=output_cap/(w+1))throw\
    \ std::length_error(\"LCP witness output budget\");\n    ++w;std::vector<std::string>\
    \ a{std::string(w,'a')};\n    for(auto k:lengths){std::string s=a.back();s[k]=s[k]=='a'?'b':'a';a.push_back(std::move(s));}\n\
    \    return a;\n}\ninline std::string shortest_then_least_after_ten_deletions(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word required\");\n    auto l=s.find('1'),r=s.rfind('0');if(l==s.npos||r==s.npos||l>r)return\
    \ std::string(s);\n    std::string out(s.substr(0,l));out+='0';out+=s.substr(r+1);return\
    \ out;\n}\ninline std::vector<std::size_t> erase_next_to_alphabet_predecessor(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw\
    \ std::invalid_argument(\"lowercase only\");\n    auto n=s.size();std::vector<std::size_t>\
    \ pre(n),nxt(n),erased;\n    for(std::size_t i=0;i<n;++i){pre[i]=i?i-1:n;nxt[i]=i+1;}\n\
    \    std::vector<unsigned char> gone(n);for(char c='z';c>'a';--c){\n        std::vector<std::size_t>\
    \ q;\n        auto eligible=[&](std::size_t i){return i<n&&!gone[i]&&s[i]==c&&\n\
    \            ((pre[i]<n&&s[pre[i]]==c-1)||(nxt[i]<n&&s[nxt[i]]==c-1));};\n   \
    \     for(std::size_t i=0;i<n;++i)if(eligible(i))q.push_back(i);\n        while(!q.empty()){auto\
    \ i=q.back();q.pop_back();if(!eligible(i))continue;\n            gone[i]=1;erased.push_back(i);auto\
    \ l=pre[i],r=nxt[i];if(l<n)nxt[l]=r;if(r<n)pre[r]=l;\n            if(eligible(l))q.push_back(l);\n\
    \            if(eligible(r))q.push_back(r);\n        }\n    }\n    return erased;\n\
    }\nstruct InfinitePrefixCount {bool unbounded;std::size_t finite_count;};\ninline\
    \ InfinitePrefixCount count_repeated_word_prefix_balance(std::string_view s,std::int64_t\
    \ x){\n    if(s.empty()||s.size()>static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::invalid_argument(\"nonempty bounded period required\");\n    std::int64_t\
    \ delta=0;for(char c:s){if(c!='0'&&c!='1')throw std::invalid_argument(\"binary\
    \ word required\");delta+=c=='0'?1:-1;}\n    std::int64_t p=0;std::size_t count=0;\n\
    \    for(char c:s){if(!delta&&x==p)return {true,0};\n        using U=std::uint64_t;\n\
    \        if(delta>0&&x>=p&&(U(x)-U(p))%U(delta)==0)++count;\n        if(delta<0&&x<=p&&(U(p)-U(x))%U(-delta)==0)++count;\n\
    \        p+=c=='0'?1:-1;\n    }\n    return {false,count};\n}\ninline std::string\
    \ least_decimal_periodic_ceiling(std::string_view s,std::size_t k){\n    if(!k||k>s.size()||s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"nonempty decimal and valid\
    \ period required\");\n    std::string p(s.substr(0,k)),out(s.size(),'0');\n \
    \   auto extend=[&](){for(std::size_t i=0;i<s.size();++i)out[i]=p[i%k];};extend();\n\
    \    if(out<s){std::size_t i=k;while(i&&p[i-1]=='9')p[--i]='0';++p[i-1];extend();}\n\
    \    return out;\n}\ninline std::string word_with_1337_subsequence_count(std::uint64_t\
    \ n,std::size_t output_cap=100'000){\n    using U=std::uint64_t;std::vector<std::size_t>\
    \ js;\n    // Every emitted 7 contributes C(j,2) where j is the number of preceding\
    \ threes.\n    if(!n)return {};\n    if(output_cap<4)throw std::length_error(\"\
    1337 output budget\");\n    auto fits=[](U j,U x){U a=j,b=j-1;if(j%2)a=j,b/=2;else\
    \ a/=2;return !b||a<=x/b;};\n    auto tri=[](U j){return j%2?j*((j-1)/2):(j/2)*(j-1);};\n\
    \    while(n){U l=2,r=std::min<U>(output_cap,7'000'000'000ULL);\n        while(l<r){auto\
    \ m=l+(r-l+1)/2;if(fits(m,n))l=m;else r=m-1;}\n        if(l>=output_cap-1||js.size()>=output_cap-1-static_cast<std::size_t>(js.empty()?l:js.front()))throw\
    \ std::length_error(\"1337 output budget\");\n        js.push_back(static_cast<std::size_t>(l));n-=tri(l);}\n\
    \    std::string out=\"1\";std::size_t j=0;for(auto it=js.rbegin();it!=js.rend();++it){out.append(*it-j,'3');j=*it;out+='7';}\n\
    \    return out;\n}\nstruct MinimumDecimalSplit {std::size_t cut;std::string sum;};\n\
    inline std::optional<MinimumDecimalSplit> minimum_positive_decimal_split(std::string_view\
    \ s){\n    if(s.empty()||s[0]=='0'||s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"canonical positive decimal required\");\n    auto n=s.size(),best_width=n;\n\
    \    for(std::size_t i=1;i<n;++i)if(s[i]!='0')best_width=std::min(best_width,std::max(i,n-i));\n\
    \    std::optional<MinimumDecimalSplit> out;\n    for(std::size_t i=1;i<n;++i)if(s[i]!='0'&&std::max(i,n-i)-best_width<=1){\n\
    \        auto value=(SignedDecimalInteger(s.substr(0,i))+SignedDecimalInteger(s.substr(i))).str();\n\
    \        if(!out||value.size()<out->sum.size()||(value.size()==out->sum.size()&&value<out->sum))out=MinimumDecimalSplit{i,std::move(value)};\n\
    \    }\n    return out;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DivisibilityAndPeriodEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DivisibilityAndPeriodEdits.hpp.html\n\
    #include \"../math/SignedDecimalInteger.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>>\
    \ uniform_by_nondivisible_overwrites(std::string_view s,char target){\n    std::size_t\
    \ n=s.size();using V=std::vector<std::size_t>;\n    if(s.find_first_not_of(target)==s.npos)return\
    \ V{};\n    for(auto j=n;j>n/2;--j)if(s[j-1]==target)return V{j};\n    if(n<3)return\
    \ {};\n    return V{n,n-1};\n}\ninline std::optional<std::string> least_word_with_divisible_frequencies(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive multiplicity\
    \ required\");\n    std::array<std::size_t,26> freq{};\n    for(char c:s){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase only\");++freq[c-'a'];}\n    if(s.size()%k)return\
    \ {};\n    // Track the number of partially filled groups and their occupancy\
    \ without summing 26*k.\n    std::size_t partial=0,occupied=0;\n    for(auto f:freq)if(auto\
    \ r=f%k){++partial;occupied+=r;}\n    auto update=[&](std::size_t idx,bool inc){\n\
    \        auto old=freq[idx]%k;\n        occupied-=old;partial-=old!=0;\n     \
    \   if(inc)++freq[idx];else --freq[idx];\n        auto r=freq[idx]%k;\n      \
    \  occupied+=r;partial+=r!=0;};\n    if(!partial)return std::string(s);\n    for(std::size_t\
    \ i=s.size();i-- >0;){\n        std::size_t old=s[i]-'a';update(old,false);\n\
    \        for(std::size_t d=old+1;d<26;++d){\n            update(d,true);std::size_t\
    \ left=s.size()-1-i;\n            // left+occupied <= N: occupied is a subset\
    \ of the fixed prefix's length.\n            if(partial<=(left+occupied)/k){\n\
    \                std::size_t more=(left+occupied)-partial*k;\n               \
    \ std::string out(s.substr(0,i));out+=char('a'+d);out.append(more,'a');\n    \
    \            for(std::size_t j=0;j<26;++j)if(auto r=freq[j]%k)out.append(k-r,char('a'+j));\n\
    \                return out;\n            }\n            update(d,false);\n  \
    \      }\n    }\n    return {};\n}\ninline std::optional<std::string> complete_all_balanced_windows(std::string\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive width required\"\
    );\n    if(s.find_first_not_of(\"01?\")!=s.npos)throw std::invalid_argument(\"\
    binary wildcard word required\");\n    if(k>s.size()){std::replace(s.begin(),s.end(),'?','0');return\
    \ s;}\n    if(k%2)return {};\n    std::string pattern(k,'?');for(std::size_t i=0;i<s.size();++i)if(s[i]!='?'){\n\
    \        char& t=pattern[i%k];if(t!='?'&&t!=s[i])return {};t=s[i];}\n    auto\
    \ z=static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'0'));\n\
    \    if(z>k/2||static_cast<std::size_t>(std::count(pattern.begin(),pattern.end(),'1'))>k/2)return\
    \ {};\n    for(char& c:pattern)if(c=='?'){c=z<k/2?'0':'1';z+=c=='0';}\n    for(std::size_t\
    \ i=0;i<s.size();++i)s[i]=pattern[i%k];\n    return s;\n}\ninline std::vector<std::string>\
    \ words_with_consecutive_lcps(const std::vector<std::size_t>& lengths,std::size_t\
    \ output_cap=10'000'000){\n    std::size_t w=lengths.empty()?0:*std::max_element(lengths.begin(),lengths.end());\n\
    \    if(w==std::numeric_limits<std::size_t>::max()||lengths.size()>=output_cap/(w+1))throw\
    \ std::length_error(\"LCP witness output budget\");\n    ++w;std::vector<std::string>\
    \ a{std::string(w,'a')};\n    for(auto k:lengths){std::string s=a.back();s[k]=s[k]=='a'?'b':'a';a.push_back(std::move(s));}\n\
    \    return a;\n}\ninline std::string shortest_then_least_after_ten_deletions(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word required\");\n    auto l=s.find('1'),r=s.rfind('0');if(l==s.npos||r==s.npos||l>r)return\
    \ std::string(s);\n    std::string out(s.substr(0,l));out+='0';out+=s.substr(r+1);return\
    \ out;\n}\ninline std::vector<std::size_t> erase_next_to_alphabet_predecessor(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=s.npos)throw\
    \ std::invalid_argument(\"lowercase only\");\n    auto n=s.size();std::vector<std::size_t>\
    \ pre(n),nxt(n),erased;\n    for(std::size_t i=0;i<n;++i){pre[i]=i?i-1:n;nxt[i]=i+1;}\n\
    \    std::vector<unsigned char> gone(n);for(char c='z';c>'a';--c){\n        std::vector<std::size_t>\
    \ q;\n        auto eligible=[&](std::size_t i){return i<n&&!gone[i]&&s[i]==c&&\n\
    \            ((pre[i]<n&&s[pre[i]]==c-1)||(nxt[i]<n&&s[nxt[i]]==c-1));};\n   \
    \     for(std::size_t i=0;i<n;++i)if(eligible(i))q.push_back(i);\n        while(!q.empty()){auto\
    \ i=q.back();q.pop_back();if(!eligible(i))continue;\n            gone[i]=1;erased.push_back(i);auto\
    \ l=pre[i],r=nxt[i];if(l<n)nxt[l]=r;if(r<n)pre[r]=l;\n            if(eligible(l))q.push_back(l);\n\
    \            if(eligible(r))q.push_back(r);\n        }\n    }\n    return erased;\n\
    }\nstruct InfinitePrefixCount {bool unbounded;std::size_t finite_count;};\ninline\
    \ InfinitePrefixCount count_repeated_word_prefix_balance(std::string_view s,std::int64_t\
    \ x){\n    if(s.empty()||s.size()>static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::invalid_argument(\"nonempty bounded period required\");\n    std::int64_t\
    \ delta=0;for(char c:s){if(c!='0'&&c!='1')throw std::invalid_argument(\"binary\
    \ word required\");delta+=c=='0'?1:-1;}\n    std::int64_t p=0;std::size_t count=0;\n\
    \    for(char c:s){if(!delta&&x==p)return {true,0};\n        using U=std::uint64_t;\n\
    \        if(delta>0&&x>=p&&(U(x)-U(p))%U(delta)==0)++count;\n        if(delta<0&&x<=p&&(U(p)-U(x))%U(-delta)==0)++count;\n\
    \        p+=c=='0'?1:-1;\n    }\n    return {false,count};\n}\ninline std::string\
    \ least_decimal_periodic_ceiling(std::string_view s,std::size_t k){\n    if(!k||k>s.size()||s.find_first_not_of(\"\
    0123456789\")!=s.npos)throw std::invalid_argument(\"nonempty decimal and valid\
    \ period required\");\n    std::string p(s.substr(0,k)),out(s.size(),'0');\n \
    \   auto extend=[&](){for(std::size_t i=0;i<s.size();++i)out[i]=p[i%k];};extend();\n\
    \    if(out<s){std::size_t i=k;while(i&&p[i-1]=='9')p[--i]='0';++p[i-1];extend();}\n\
    \    return out;\n}\ninline std::string word_with_1337_subsequence_count(std::uint64_t\
    \ n,std::size_t output_cap=100'000){\n    using U=std::uint64_t;std::vector<std::size_t>\
    \ js;\n    // Every emitted 7 contributes C(j,2) where j is the number of preceding\
    \ threes.\n    if(!n)return {};\n    if(output_cap<4)throw std::length_error(\"\
    1337 output budget\");\n    auto fits=[](U j,U x){U a=j,b=j-1;if(j%2)a=j,b/=2;else\
    \ a/=2;return !b||a<=x/b;};\n    auto tri=[](U j){return j%2?j*((j-1)/2):(j/2)*(j-1);};\n\
    \    while(n){U l=2,r=std::min<U>(output_cap,7'000'000'000ULL);\n        while(l<r){auto\
    \ m=l+(r-l+1)/2;if(fits(m,n))l=m;else r=m-1;}\n        if(l>=output_cap-1||js.size()>=output_cap-1-static_cast<std::size_t>(js.empty()?l:js.front()))throw\
    \ std::length_error(\"1337 output budget\");\n        js.push_back(static_cast<std::size_t>(l));n-=tri(l);}\n\
    \    std::string out=\"1\";std::size_t j=0;for(auto it=js.rbegin();it!=js.rend();++it){out.append(*it-j,'3');j=*it;out+='7';}\n\
    \    return out;\n}\nstruct MinimumDecimalSplit {std::size_t cut;std::string sum;};\n\
    inline std::optional<MinimumDecimalSplit> minimum_positive_decimal_split(std::string_view\
    \ s){\n    if(s.empty()||s[0]=='0'||s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"canonical positive decimal required\");\n    auto n=s.size(),best_width=n;\n\
    \    for(std::size_t i=1;i<n;++i)if(s[i]!='0')best_width=std::min(best_width,std::max(i,n-i));\n\
    \    std::optional<MinimumDecimalSplit> out;\n    for(std::size_t i=1;i<n;++i)if(s[i]!='0'&&std::max(i,n-i)-best_width<=1){\n\
    \        auto value=(SignedDecimalInteger(s.substr(0,i))+SignedDecimalInteger(s.substr(i))).str();\n\
    \        if(!out||value.size()<out->sum.size()||(value.size()==out->sum.size()&&value<out->sum))out=MinimumDecimalSplit{i,std::move(value)};\n\
    \    }\n    return out;\n}\n}\n"
  dependsOn:
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/string/DivisibilityAndPeriodEdits.hpp
  requiredBy:
  - tests/sequence_text2_13.cpp
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DivisibilityAndPeriodEdits.hpp
layout: document
title: "\u500D\u6570\u4F4D\u7F6E\u30FB\u5468\u671F\u30FB\u6841\u306B\u5236\u7D04\u306E\
  \u3042\u308B\u6587\u5B57\u5217\u7DE8\u96C6"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-uniform-nonmultiple-overwrite"></a>

## 指定整数の倍数添字以外への一括代入による等値化の最小回数

語と目標文字に対し、正整数を選び、その倍数でない位置を目標文字にする操作の最少回数と操作列を求める。

- **API:** `uniform_by_nondivisible_overwrites(s,target)`。この操作に限り位置は1始まり。空語は0手。戻り値は optional<vector<size_t>>。
- **根拠:** 1手で終わるには、選ぶ数の最大の倍数（後半にある）が既に目標文字であることが必要。その後半位置自体を選べば十分。該当しない場合も $N\ge3$ なら $N,N-1$ の順で全位置を書ける。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-divisible-letter-frequency-ceiling"></a>

## 各文字数が指定数の倍数となる次の語を求める

英小文字列と正整数に対し、同じ長さで入力以上かつ各文字の出現数が指定数の倍数となる辞書順最小の語を求める。

- **API:** `least_word_with_divisible_frequencies(s,k)`。半角英小文字、正の k。長さ0なら空語。
- **根拠:** 長さが倍数でなければ不可能。各接頭辞を維持し、右端から最初に増やせる字を試す。端数を埋めるのに必要な総字数を定数時間で更新し、残りは a、各不足分は昇順に並べる。
- **計算量:** $O(26N)$ 時間、出力を除き $O(26)$ 空間。

<a id="text-balanced-every-window-fill"></a>

## 全固定長区間で0と1の個数が等しい二値列補完

0・1・疑問符の列と窓幅に対し、各窓の0と1が同数になる辞書順最小の補完を求める。

- **API:** `complete_all_balanced_windows(s,k)`。幅が長さを超えるなら条件は空で、穴は全て0にする。幅0はエラー。
- **根拠:** 隣り合う窓の1の数が等しいので $s_i=s_{i+k}$。各剰余類の固定値をまとめ、最初の窓の0が半数になるように前から埋める。
- **計算量:** $O(N)$ 時間、結果を含め $O(N)$ 空間。

<a id="text-construct-adjacent-lcp-schedule"></a>

## 隣接語の共通接頭辞長を指定して語列を構成する

非負整数列に対し、隣接する各語対の最長共通接頭辞長が順に指定値となる二文字アルファベットの等長語列を構成する。

- **API:** `words_with_consecutive_lcps(lengths,output_cap)`。幅は最大指定値+1、指定なしは幅1の1語。出力総長が上限を超えれば length_error。
- **根拠:** 全て a の語から始め、次の語では指定位置の文字だけを反転する。それより前は同一でその位置は異なるので、LCPが指定値と一致する。
- **計算量:** 要求数 $M$、出力長 $Z$ に対し $O(M+Z)$ 時間、$O(Z)$ 空間。

<a id="text-delete-ten-inversion-shortlex"></a>

## 隣接10のうち1文字を削除する反復操作の最短辞書順最小列

二進語に対し、隣接する10からどちらか1字を消す操作で到達する最短の語のうち、辞書順最小のものを求める。

- **API:** `shortest_then_least_after_ten_deletions(s)`。空語可。
- **根拠:** 先頭の0列と末尾の1列は消せない。その間の1から0までの非空部分は少なくとも1字残る。隣接10の1を消すか、0の連続部を左の1で減らせば最後の0だけを残せる。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-erase-alphabet-neighbor-exposure"></a>

## 直前のアルファベット文字に隣接する文字を最多消去する

英小文字列に対し、直前のアルファベット文字が左右に隣接する文字だけ消せるとき、最多消去を達成する手順を求める。

- **API:** `erase_next_to_alphabet_predecessor(s)`。元の添字を返すので、消去後の添字変化を意識せずに扱える。
- **根拠:** 大きな文字から処理する。小さい文字を消す前に露出した大きい文字を消しても、小さい文字の消去に必要な隣の文字を奪わない。途中により小さい文字が介在する場合、その区間の最小文字は大きい両端だけでは消せないため、同じ段に新たな接触機会は生まれない。
- **計算量:** $O(26N)$ 時間、$O(N)$ 空間。

<a id="text-period-prefix-signed-balance"></a>

## 周期無限二値列の接頭辞の0個数−1個数が指定値になる個数

非空の二値列を無限に反復した列で、0の出現数−1の出現数が指定整数と等しい接頭辞の個数を求める。

- **API:** `count_repeated_word_prefix_balance(s,x)`。空接頭辞も含む。unbounded が真のとき finite_count は未使用（0）。
- **根拠:** 周期内の位置 $i$ ごとに収支は $p_i+tD$（$t\ge0$）。$D=0$ なら一致する位置が一つでもあれば無限、それ以外は位置ごとに非負整数解の存在を調べる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-periodic-decimal-ceiling"></a>

## 指定周期を持つ入力以上かつ等長の辞書順最小十進表記

非空の十進表記と周期に対し、入力以上かつ指定周期を持つ同じ文字数の辞書順最小表記を求める。

- **API:** `least_decimal_periodic_ceiling(s,k)`。$1\le k\le N$、先頭0可。周期は最小周期でなくてよい。
- **根拠:** 先頭 $k$ 桁を繰り返す。入力未満なら先頭ブロックを1増やしたものが次の候補。全桁9のブロックの場合は元より小さくならない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-construct-1337-embeddings"></a>

## 1337という部分列が指定数だけ現れる語を作る

非負整数に対し、部分列1337の添字の選び方が指定数に等しい1・3・7だけの語を求める。

- **API:** `word_with_1337_subsequence_count(n,output_cap)`。最短性は要求しない。0には空語。作る語が上限を超えれば length_error。
- **根拠:** 先頭の1は1個。各7の直前までに3が $j$ 個あれば、その7は $\binom{j}{2}$ 個を加える。残数以下の最大三角数を順に引き、逆順に3を補って7を置く。
- **計算量:** 出力長 $Z$、置く7の個数 $G$、出力上限 $B$ に対し $O(Z+G\log B)$ 時間、$O(Z)$ 空間。

<a id="text-least-positive-decimal-split-sum"></a>

## 十進数字列の二分割による正整数和の最小化

先頭0のない正の十進表記に対し、両片を先頭0のない正整数にする一つの切れ目のうち、和を最小にするものを求める。

- **API:** `minimum_positive_decimal_split(s)`。同じ最小和なら最も左の切れ目。
- **根拠:** 二片の長い側の桁数について、実現可能な最小値を $L$ とする。その分割の和は $2\cdot10^L$ 未満で、長い側が $L+2$ 桁以上なら必ずそれを超える。従って $L,L+1$ 桁となる高々4境界だけを多倍長加算する。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/DivisibilityAndPeriodEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(uniform_by_nondivisible_overwrites("aba",'a')->size()==1);
    assert(least_word_with_divisible_frequencies("bbcd",2)=="bbdd");
    assert(complete_all_balanced_windows("?1?1",2)=="0101");
    assert(words_with_consecutive_lcps({1,0}).size()==3);
    assert(shortest_then_least_after_ten_deletions("1100")=="0");
    assert(erase_next_to_alphabet_predecessor("abc").size()==2);
    assert(count_repeated_word_prefix_balance("01",1).unbounded);
    assert(least_decimal_periodic_ceiling("12340",2)=="13131");
    assert(word_with_1337_subsequence_count(1)=="1337");
    assert(minimum_positive_decimal_split("1234")->sum=="46");
}
~~~
