---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_04.cpp
    title: tests/sequence_text2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DecimalAndBinaryWordChanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalAndBinaryWordChanges.hpp
  bundledCode: "#line 2 \"daily/string/DecimalAndBinaryWordChanges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DecimalAndBinaryWordChanges.hpp.html\n\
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
    \ namespace eez::daily\n#line 4 \"daily/string/DecimalAndBinaryWordChanges.hpp\"\
    \n#include <algorithm>\n#include <array>\n#line 9 \"daily/string/DecimalAndBinaryWordChanges.hpp\"\
    \n#include <optional>\n#line 15 \"daily/string/DecimalAndBinaryWordChanges.hpp\"\
    \n\nnamespace eez::daily {\nnamespace digit_change_detail {\ninline void decimal(std::string_view\
    \ s,bool canonical=false) {\n    if(s.empty()||(canonical&&s.size()>1&&s.front()=='0')||\n\
    \       !std::all_of(s.begin(),s.end(),[](char c){return '0'<=c&&c<='9';}))\n\
    \        throw std::invalid_argument(\"invalid decimal word\");\n}\ninline void\
    \ binary(std::string_view s) {\n    for(char c:s)if(c!='0'&&c!='1')throw std::invalid_argument(\"\
    binary word required\");\n}\n}\n// Nearest DIFFERENT nonnegative canonical decimal\
    \ palindrome; tie -> smaller.\ninline std::string nearest_other_decimal_palindrome(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s,true);\n    const auto n=s.size(),h=n/2+n%2;\n\
    \    using Big=SignedDecimalInteger;\n    const Big value(s),one(\"1\"),pref(s.substr(0,h)),zero;\n\
    \    std::optional<Big> best,dist;\n    auto offer=[&](const Big& cand){\n   \
    \     if(cand==value||cand<zero)return;\n        const auto gap=cand>value?cand-value:value-cand;\n\
    \        if(!dist||gap<*dist||(gap==*dist&&cand<*best)){best=cand;dist=gap;}\n\
    \    };\n    offer(Big(n==1?\"0\":std::string(n-1,'9')));offer(Big(\"1\"+std::string(n-1,'0')+\"\
    1\"));\n    for(const auto& v:{pref-one,pref,pref+one})if(v>=zero){\n        auto\
    \ p=v.str();if(p.size()!=h||(p==\"0\"&&n>1))continue;\n        auto w=p+p.substr(0,n/2);std::reverse(w.begin()+h,w.end());offer(Big(w));\n\
    \    }\n    return best->str();\n}\n\n// Split into at least two unsigned decimal\
    \ numbers, each predecessor minus one.\n// Leading zeroes belong to the individual\
    \ original factors.\ninline std::optional<std::vector<std::size_t>> descending_unit_decimal_cuts(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s);\n    const SignedDecimalInteger zero,one(\"\
    1\");\n    for(std::size_t p=1;p<s.size();++p) {\n        SignedDecimalInteger\
    \ prev(s.substr(0,p));std::vector<std::size_t> ends{p};\n        std::size_t i=p;\n\
    \        while(prev>zero&&i<s.size()){\n            prev=prev-one;\n         \
    \   if(prev==zero) {\n                if(s.find_first_not_of('0',i)==std::string_view::npos){ends.push_back(s.size());return\
    \ ends;}\n                break;\n            }\n            while(i<s.size()&&s[i]=='0')++i;\n\
    \            auto t=prev.str();if(!s.substr(i).starts_with(t))break;\n       \
    \     i+=t.size();ends.push_back(i);\n        }\n        if(ends.size()>1&&ends.back()==s.size())return\
    \ ends;\n    }\n    return {};\n}\n\n// k nonempty parts, each length >= min_len,\
    \ first digit in {2,3,5,7},\n// final digit outside. Count modulo 1e9+7.\ninline\
    \ std::uint32_t prime_head_decimal_partitions(std::string_view s,std::size_t k,std::size_t\
    \ min_len) {\n    constexpr std::uint32_t mod=1000000007;\n    for(char c:s)if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal digits required\");\n    if(!min_len)throw std::invalid_argument(\"\
    positive part length required\");\n    if(!k)return s.empty();\n    if(k>s.size()/min_len)return\
    \ 0;\n    auto prime=[](char c){return c=='2'||c=='3'||c=='5'||c=='7';};\n   \
    \ std::vector<std::uint32_t> dp(s.size()+1),next(dp.size());dp[0]=1;\n    for(std::size_t\
    \ j=0;j<k;++j){\n        std::uint32_t ways=0;std::fill(next.begin(),next.end(),0u);\n\
    \        for(std::size_t end=min_len;end<=s.size();++end){\n            auto l=end-min_len;\n\
    \            if(prime(s[l])){ways+=dp[l];if(ways>=mod)ways-=mod;}\n          \
    \  if(!prime(s[end-1]))next[end]=ways;\n        }\n        dp.swap(next);\n  \
    \  }\n    return dp.back();\n}\n\n// Repeatedly halve even numbers and add one\
    \ to odd numbers until 1.\ninline std::size_t binary_increment_halve_steps(std::string_view\
    \ bits) {\n    digit_change_detail::binary(bits);\n    if(bits.empty()||bits[0]!='1')throw\
    \ std::invalid_argument(\"positive canonical binary word required\");\n    std::size_t\
    \ ans=0; unsigned carry=0;\n    auto add=[&](std::size_t n){if(ans>std::numeric_limits<std::size_t>::max()-n)throw\
    \ std::overflow_error(\"step count\");ans+=n;};\n    for(auto i=bits.size();i>1;){--i;\
    \ auto b=unsigned(bits[i]-'0')+carry;add(1+(b==1));carry=(b!=0);}\n    add(carry);return\
    \ ans;\n}\n\n// On a binary word allow local rules 00 -> 10 and 10 -> 01. Return\
    \ max word.\ninline std::string maximal_binary_pair_rewrite(std::string_view s)\
    \ {\n    digit_change_detail::binary(s);auto first=s.find('0');\n    if(first==std::string_view::npos)return\
    \ std::string(s);\n    auto z=std::count(s.begin(),s.end(),'0');std::string out(s.size(),'1');out[first+std::size_t(z)-1]='0';return\
    \ out;\n}\n\n// W1=0; W(i+1)=W(i) 1 reverse(complement(W(i))). Query one-based\
    \ position\n// without computing 2^level; valid for every positive level and uint64\
    \ position.\ninline bool reflected_inverted_word_bit(std::size_t level,std::uint64_t\
    \ k) {\n    if(!level||!k||(level<64&&k>=(std::uint64_t(1)<<level)))throw std::out_of_range(\"\
    word level/position\");\n    level=std::min<std::size_t>(64,level);bool flip=false;\n\
    \    while(level>1) {\n        auto mid=std::uint64_t(1)<<(level-1);\n       \
    \ if(k==mid)return !flip;\n        if(k>mid){k=mid-(k-mid);flip=!flip;}\n    \
    \    --level;\n    }\n    return flip;\n}\n\n// Alice and Bob alternate filling\
    \ one '?' with a digit; Alice wants different\n// half sums, Bob wants equal half\
    \ sums. Alice moves first.\ninline bool unequal_halves_game_first_wins(std::string_view\
    \ s) {\n    if(s.size()%2)throw std::invalid_argument(\"even length required\"\
    );\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/18))throw\
    \ std::length_error(\"sum game cap\");\n    std::int64_t balance=0,holes=0;\n\
    \    for(std::size_t i=0;i<s.size();++i){\n        int sign=i<s.size()/2?1:-1;\n\
    \        if(s[i]=='?')holes+=sign;\n        else if(s[i]>='0'&&s[i]<='9')balance+=sign*(s[i]-'0');\n\
    \        else throw std::invalid_argument(\"decimal digit or ? required\");\n\
    \    }\n    return holes%2!=0 || 2*balance+9*holes!=0;\n}\n\n// Use any nonempty\
    \ submultiset of the digit supply, no leading zero unless just \"0\".\ninline\
    \ std::string greatest_digit_bag_palindrome(std::string_view digits) {\n    digit_change_detail::decimal(digits);\n\
    \    std::array<std::size_t,10> have{};for(char c:digits)++have[c-'0'];\n    std::string\
    \ left;\n    for(int i=9;i>=0;--i)if(i||!left.empty()){left.append(have[i]/2,char('0'+i));have[i]%=2;}\n\
    \    auto out=left;\n    for(int i=9;i>=0;--i)if(have[i]){out+=char('0'+i);break;}\n\
    \    out.append(left.rbegin(),left.rend());return out;\n}\n\n// Exactly three\
    \ nonempty pieces with equal numbers of one-bits.\ninline std::uint32_t three_equal_onecount_splits(std::string_view\
    \ s) {\n    constexpr std::uint64_t mod=1000000007;\n    digit_change_detail::binary(s);\n\
    \    if(s.size()<3)return 0;\n    const auto total=std::size_t(std::count(s.begin(),s.end(),'1'));\n\
    \    if(total%3)return 0;\n    if(!total){std::uint64_t a=s.size()-1,b=s.size()-2;\
    \ if(a%2==0)a/=2;else b/=2;return std::uint32_t((a%mod)*(b%mod)%mod);}\n    //\
    \ Counts of prefix-boundary positions with exactly total/3 and 2total/3 ones.\n\
    \    std::size_t sum=0,a=0,b=0;\n    for(auto c:s){sum+=c=='1';a+=sum==total/3;b+=sum==2*(total/3);}\n\
    \    return std::uint32_t((a%mod)*(b%mod)%mod);\n}\n\n// Choose one source digit\
    \ and change all copies to one chosen digit;\n// independently maximize/minimize\
    \ the resulting canonical positive decimal word.\nstruct GlobalDigitExtremes {std::string\
    \ maximum,minimum,difference;};\ninline GlobalDigitExtremes nonzero_digit_remap_extremes(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s,true);\n    if(s==\"0\")throw std::invalid_argument(\"\
    positive input required\");\n    std::string mx(s),mn(s);\n    auto i=s.find_first_not_of('9');if(i!=s.npos)std::replace(mx.begin(),mx.end(),s[i],'9');\n\
    \    if(s[0]!='1')std::replace(mn.begin(),mn.end(),s[0],'1');\n    else {auto\
    \ j=s.find_first_not_of(\"01\");if(j!=s.npos)std::replace(mn.begin(),mn.end(),s[j],'0');}\n\
    \    auto diff=(SignedDecimalInteger(mx)-SignedDecimalInteger(mn)).str();\n  \
    \  return {std::move(mx),std::move(mn),std::move(diff)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DecimalAndBinaryWordChanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DecimalAndBinaryWordChanges.hpp.html\n\
    #include \"../math/SignedDecimalInteger.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace digit_change_detail\
    \ {\ninline void decimal(std::string_view s,bool canonical=false) {\n    if(s.empty()||(canonical&&s.size()>1&&s.front()=='0')||\n\
    \       !std::all_of(s.begin(),s.end(),[](char c){return '0'<=c&&c<='9';}))\n\
    \        throw std::invalid_argument(\"invalid decimal word\");\n}\ninline void\
    \ binary(std::string_view s) {\n    for(char c:s)if(c!='0'&&c!='1')throw std::invalid_argument(\"\
    binary word required\");\n}\n}\n// Nearest DIFFERENT nonnegative canonical decimal\
    \ palindrome; tie -> smaller.\ninline std::string nearest_other_decimal_palindrome(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s,true);\n    const auto n=s.size(),h=n/2+n%2;\n\
    \    using Big=SignedDecimalInteger;\n    const Big value(s),one(\"1\"),pref(s.substr(0,h)),zero;\n\
    \    std::optional<Big> best,dist;\n    auto offer=[&](const Big& cand){\n   \
    \     if(cand==value||cand<zero)return;\n        const auto gap=cand>value?cand-value:value-cand;\n\
    \        if(!dist||gap<*dist||(gap==*dist&&cand<*best)){best=cand;dist=gap;}\n\
    \    };\n    offer(Big(n==1?\"0\":std::string(n-1,'9')));offer(Big(\"1\"+std::string(n-1,'0')+\"\
    1\"));\n    for(const auto& v:{pref-one,pref,pref+one})if(v>=zero){\n        auto\
    \ p=v.str();if(p.size()!=h||(p==\"0\"&&n>1))continue;\n        auto w=p+p.substr(0,n/2);std::reverse(w.begin()+h,w.end());offer(Big(w));\n\
    \    }\n    return best->str();\n}\n\n// Split into at least two unsigned decimal\
    \ numbers, each predecessor minus one.\n// Leading zeroes belong to the individual\
    \ original factors.\ninline std::optional<std::vector<std::size_t>> descending_unit_decimal_cuts(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s);\n    const SignedDecimalInteger zero,one(\"\
    1\");\n    for(std::size_t p=1;p<s.size();++p) {\n        SignedDecimalInteger\
    \ prev(s.substr(0,p));std::vector<std::size_t> ends{p};\n        std::size_t i=p;\n\
    \        while(prev>zero&&i<s.size()){\n            prev=prev-one;\n         \
    \   if(prev==zero) {\n                if(s.find_first_not_of('0',i)==std::string_view::npos){ends.push_back(s.size());return\
    \ ends;}\n                break;\n            }\n            while(i<s.size()&&s[i]=='0')++i;\n\
    \            auto t=prev.str();if(!s.substr(i).starts_with(t))break;\n       \
    \     i+=t.size();ends.push_back(i);\n        }\n        if(ends.size()>1&&ends.back()==s.size())return\
    \ ends;\n    }\n    return {};\n}\n\n// k nonempty parts, each length >= min_len,\
    \ first digit in {2,3,5,7},\n// final digit outside. Count modulo 1e9+7.\ninline\
    \ std::uint32_t prime_head_decimal_partitions(std::string_view s,std::size_t k,std::size_t\
    \ min_len) {\n    constexpr std::uint32_t mod=1000000007;\n    for(char c:s)if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal digits required\");\n    if(!min_len)throw std::invalid_argument(\"\
    positive part length required\");\n    if(!k)return s.empty();\n    if(k>s.size()/min_len)return\
    \ 0;\n    auto prime=[](char c){return c=='2'||c=='3'||c=='5'||c=='7';};\n   \
    \ std::vector<std::uint32_t> dp(s.size()+1),next(dp.size());dp[0]=1;\n    for(std::size_t\
    \ j=0;j<k;++j){\n        std::uint32_t ways=0;std::fill(next.begin(),next.end(),0u);\n\
    \        for(std::size_t end=min_len;end<=s.size();++end){\n            auto l=end-min_len;\n\
    \            if(prime(s[l])){ways+=dp[l];if(ways>=mod)ways-=mod;}\n          \
    \  if(!prime(s[end-1]))next[end]=ways;\n        }\n        dp.swap(next);\n  \
    \  }\n    return dp.back();\n}\n\n// Repeatedly halve even numbers and add one\
    \ to odd numbers until 1.\ninline std::size_t binary_increment_halve_steps(std::string_view\
    \ bits) {\n    digit_change_detail::binary(bits);\n    if(bits.empty()||bits[0]!='1')throw\
    \ std::invalid_argument(\"positive canonical binary word required\");\n    std::size_t\
    \ ans=0; unsigned carry=0;\n    auto add=[&](std::size_t n){if(ans>std::numeric_limits<std::size_t>::max()-n)throw\
    \ std::overflow_error(\"step count\");ans+=n;};\n    for(auto i=bits.size();i>1;){--i;\
    \ auto b=unsigned(bits[i]-'0')+carry;add(1+(b==1));carry=(b!=0);}\n    add(carry);return\
    \ ans;\n}\n\n// On a binary word allow local rules 00 -> 10 and 10 -> 01. Return\
    \ max word.\ninline std::string maximal_binary_pair_rewrite(std::string_view s)\
    \ {\n    digit_change_detail::binary(s);auto first=s.find('0');\n    if(first==std::string_view::npos)return\
    \ std::string(s);\n    auto z=std::count(s.begin(),s.end(),'0');std::string out(s.size(),'1');out[first+std::size_t(z)-1]='0';return\
    \ out;\n}\n\n// W1=0; W(i+1)=W(i) 1 reverse(complement(W(i))). Query one-based\
    \ position\n// without computing 2^level; valid for every positive level and uint64\
    \ position.\ninline bool reflected_inverted_word_bit(std::size_t level,std::uint64_t\
    \ k) {\n    if(!level||!k||(level<64&&k>=(std::uint64_t(1)<<level)))throw std::out_of_range(\"\
    word level/position\");\n    level=std::min<std::size_t>(64,level);bool flip=false;\n\
    \    while(level>1) {\n        auto mid=std::uint64_t(1)<<(level-1);\n       \
    \ if(k==mid)return !flip;\n        if(k>mid){k=mid-(k-mid);flip=!flip;}\n    \
    \    --level;\n    }\n    return flip;\n}\n\n// Alice and Bob alternate filling\
    \ one '?' with a digit; Alice wants different\n// half sums, Bob wants equal half\
    \ sums. Alice moves first.\ninline bool unequal_halves_game_first_wins(std::string_view\
    \ s) {\n    if(s.size()%2)throw std::invalid_argument(\"even length required\"\
    );\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/18))throw\
    \ std::length_error(\"sum game cap\");\n    std::int64_t balance=0,holes=0;\n\
    \    for(std::size_t i=0;i<s.size();++i){\n        int sign=i<s.size()/2?1:-1;\n\
    \        if(s[i]=='?')holes+=sign;\n        else if(s[i]>='0'&&s[i]<='9')balance+=sign*(s[i]-'0');\n\
    \        else throw std::invalid_argument(\"decimal digit or ? required\");\n\
    \    }\n    return holes%2!=0 || 2*balance+9*holes!=0;\n}\n\n// Use any nonempty\
    \ submultiset of the digit supply, no leading zero unless just \"0\".\ninline\
    \ std::string greatest_digit_bag_palindrome(std::string_view digits) {\n    digit_change_detail::decimal(digits);\n\
    \    std::array<std::size_t,10> have{};for(char c:digits)++have[c-'0'];\n    std::string\
    \ left;\n    for(int i=9;i>=0;--i)if(i||!left.empty()){left.append(have[i]/2,char('0'+i));have[i]%=2;}\n\
    \    auto out=left;\n    for(int i=9;i>=0;--i)if(have[i]){out+=char('0'+i);break;}\n\
    \    out.append(left.rbegin(),left.rend());return out;\n}\n\n// Exactly three\
    \ nonempty pieces with equal numbers of one-bits.\ninline std::uint32_t three_equal_onecount_splits(std::string_view\
    \ s) {\n    constexpr std::uint64_t mod=1000000007;\n    digit_change_detail::binary(s);\n\
    \    if(s.size()<3)return 0;\n    const auto total=std::size_t(std::count(s.begin(),s.end(),'1'));\n\
    \    if(total%3)return 0;\n    if(!total){std::uint64_t a=s.size()-1,b=s.size()-2;\
    \ if(a%2==0)a/=2;else b/=2;return std::uint32_t((a%mod)*(b%mod)%mod);}\n    //\
    \ Counts of prefix-boundary positions with exactly total/3 and 2total/3 ones.\n\
    \    std::size_t sum=0,a=0,b=0;\n    for(auto c:s){sum+=c=='1';a+=sum==total/3;b+=sum==2*(total/3);}\n\
    \    return std::uint32_t((a%mod)*(b%mod)%mod);\n}\n\n// Choose one source digit\
    \ and change all copies to one chosen digit;\n// independently maximize/minimize\
    \ the resulting canonical positive decimal word.\nstruct GlobalDigitExtremes {std::string\
    \ maximum,minimum,difference;};\ninline GlobalDigitExtremes nonzero_digit_remap_extremes(std::string_view\
    \ s) {\n    digit_change_detail::decimal(s,true);\n    if(s==\"0\")throw std::invalid_argument(\"\
    positive input required\");\n    std::string mx(s),mn(s);\n    auto i=s.find_first_not_of('9');if(i!=s.npos)std::replace(mx.begin(),mx.end(),s[i],'9');\n\
    \    if(s[0]!='1')std::replace(mn.begin(),mn.end(),s[0],'1');\n    else {auto\
    \ j=s.find_first_not_of(\"01\");if(j!=s.npos)std::replace(mn.begin(),mn.end(),s[j],'0');}\n\
    \    auto diff=(SignedDecimalInteger(mx)-SignedDecimalInteger(mn)).str();\n  \
    \  return {std::move(mx),std::move(mn),std::move(diff)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/string/DecimalAndBinaryWordChanges.hpp
  requiredBy:
  - tests/sequence_text2_04.cpp
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DecimalAndBinaryWordChanges.hpp
layout: document
title: "\u5341\u9032\u30FB\u4E8C\u9032\u8A9E\u306E\u5909\u63DB\u3068\u5206\u5272"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-nearest-other-palindrome"></a>

## 数値差が最小の別の十進回文を求める

非負整数の正規十進表記に対し、自身とは異なる非負回文のうち数値差の絶対値が最小のものを求める。

- **API:** `nearest_other_decimal_palindrome(s)`。機械整数で表せない桁数も可。余分な先頭ゼロや数字以外は invalid_argument。
- **根拠:** 同じ桁数の回文は先頭半分と同じ順序に並ぶ。入力の先頭半分、1小さい値、1大きい値を鏡写しにし、桁数が変わる両端（9の連続と1…01）も比較すればよい。
- **計算量:** 十進桁数 $N$ に対し $O(N)$ 時間・空間。

<a id="text-descending-unit-decimal-cuts"></a>

## 1ずつ減少する数列へ十進文字列を切断

十進文字列に対し、先頭ゼロを許して、ちょうど1ずつ減少する非負整数2個以上の列へ分割できるか求める。

- **API:** `descending_unit_decimal_cuts(s)`。数字以外・空列は invalid_argument。構成した各片の元の先頭ゼロを保つ。
- **根拠:** 最初の切れ目を全て試す。次の値は直前から一意で、正なら先頭ゼロ全部の直後に正規表記が必要。次が0なら残りはすべて0でここが最終片となる。
- **計算量:** 保守的に $O(N^3)$ 時間、$O(N)$ 空間。

<a id="text-prime-head-decimal-segments"></a>

## 素数数字で始まり非素数数字で終わる分割数

数字列と片数・最短片長に対し、各片の先頭が2,3,5,7で末尾がそれ以外となる分割の通り数を求める。

- **API:** `prime_head_decimal_partitions(s,k,min_len)`。空列は k=0 のみ1通り。最短長は正。
- **根拠:** 前段の開始候補は、終端を右に1つ進めるたび最短長の制約を初めて満たす位置だけ加えればよい。開始文字を検査した累積和を非素数末尾にだけ置く。
- **計算量:** $O(KN+N)$ 時間、$O(N)$ 空間。

<a id="text-binary-increment-halve-steps"></a>

## 奇数 +1・偶数 /2 の反復で1に達する操作回数

正整数の二進表記に対し、偶数を2で割り奇数に1を加える規則で1に至る手数を求める。

- **API:** `binary_increment_halve_steps(bits)`。先頭1の二進語のみ。手数が size_t 超なら overflow_error。
- **根拠:** 最下位から処理すると現在ビットと繰り上がりの和が1のときだけ加算が必要で、各非最上位ビットには必ず1回の半減が必要。最後に残る繰り上がりも数える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-binary-two-rule-maximum"></a>

## 00→10 と10→01 の反復書換えによる辞書順最大二値列

二進列に対し、00を10にする操作と10を01にする操作を任意回用いて得られる辞書順最大列を求める。

- **API:** `maximal_binary_pair_rewrite(s)`。非二進列は invalid_argument。
- **根拠:** 左端の0と後続の0を10→01で隣接させ、00→10で左端の0を1位置右へ進める。0は1個減りこの操作を反復できる。逆に0を減らす1回につき最初の0は高々1つしか右へ動かず最後の0は消えないので、構成結果が上界を達成する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-middle-bit-mirror-word"></a>

## S→S 1 reverse(not S) の反復による指定位置のビット

0から始め、現語・1・現語の逆順補数を連結する規則を段階的に適用した語に対し、指定位置のビットを求める。

- **API:** `reflected_inverted_word_bit(level,k)`。初期語を第1段、位置 k は1始まりの uint64_t。範囲外は out_of_range。
- **根拠:** 中央は1、左半分は前段。右にいれば鏡位置へ移り補数フラグを反転。表現可能な照会位置は第64段の範囲に収まるため、それ以降の段を飛ばせる。
- **計算量:** $O(\min(64,\mathrm{level}))$ 時間、$O(1)$ 空間。

<a id="text-unequal-digit-halves-game"></a>

## 十進各桁への交互代入で前半・後半の桁和が異なるゲームの勝敗

偶数長の十進数字列の一部が未定である。二人が交互に任意の未定位置へ0,…,9の整数を代入する。前半と後半の桁和が異なれば先手の勝利とするとき、最善プレイの勝敗を判定する。

- **API:** `unequal_halves_game_first_wins(s)`。後手は桁和を等しくしたい。奇数長・不正文字は invalid_argument。
- **根拠:** 穴が奇数なら最後の先手が和をずらせる。偶数なら左右に1つずつの穴は同じ数字の応答で、片側の2穴は和9の応答で相殺できる。既知の左和−右和を $d$、左右の穴数の差を $h$ として $2d+9h=0$ の場合だけ後手が相殺を維持できる。それ以外では先手が符号に沿って左を9または右を0（負なら逆）にし、後手の修正でも符号を消せない。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-maximum-digit-supply-palindrome"></a>

## 与えられた桁の一部から最大の回文数を組み立てる

空でない十進桁の袋に対し、一部または全部を任意順に使い、先頭ゼロのない最大の回文数を求める。

- **API:** `greatest_digit_bag_palindrome(digits)`。0単独は可、空出力は不可。不正な桁は invalid_argument。
- **根拠:** 非零の対があれば可能な全対を使うことが桁数最大。左半分を降順にし、余った最大の桁を中央へ置く。左に非零対を置けなければ0の対も使えない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-three-equal-onecount-splits"></a>

## 1の個数が等しい3連続区間への二値列分割数

二進列に対し、1の個数が等しい3個の非空連続片へ切る方法数を求める。

- **API:** `three_equal_onecount_splits(s)`。空列・長さ2以下は0。非二進列は invalid_argument。
- **根拠:** 全て0なら内部境界を2個選ぶ。1があるなら全個数の3分の1と3分の2に達する境界数の積で、両境界は必ず正しい順に並ぶ。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-single-global-digit-remap-extremes"></a>

## 同じ桁の一斉置換で得られる数の最大差

正整数の十進表記に対し、1種類の桁の全出現を1種類に置換して得られる正規表記の最大・最小とその差を求める。

- **API:** `nonzero_digit_remap_extremes(s)`。最大側と最小側は独立に置換を選ぶ。恒等置換可。先頭ゼロや0全体は禁止。
- **根拠:** 最大化では最初の9でない桁を全て9にする。最小化では先頭が1でないならその桁を1へ、先頭が1なら最初の0/1以外の桁を0へ変える。最初に変わる位置が数値の比較を決める。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/DecimalAndBinaryWordChanges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nearest_other_decimal_palindrome("1000")=="999");
    assert(descending_unit_decimal_cuts("050043"));
    assert(prime_head_decimal_partitions("23542185131",3,2)==3);
    assert(binary_increment_halve_steps("1101")==6);
    assert(maximal_binary_pair_rewrite("000110")=="111011");
    assert(reflected_inverted_word_bit(4,11));
    assert(!unequal_halves_game_first_wins("5023"));
    assert(greatest_digit_bag_palindrome("444947137")=="7449447");
    assert(three_equal_onecount_splits("10101")==4);
    assert(nonzero_digit_remap_extremes("555").difference=="888");
}
~~~
