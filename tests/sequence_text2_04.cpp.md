---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  - icon: ':warning:'
    path: daily/string/DecimalAndBinaryWordChanges.hpp
    title: "\u5341\u9032\u30FB\u4E8C\u9032\u8A9E\u306E\u5909\u63DB\u3068\u5206\u5272"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \  return {std::move(mx),std::move(mn),std::move(diff)};\n}\n} // namespace eez::daily\n\
    #line 2 \"tests/sequence_text2_04.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <map>\n#include <set>\nusing namespace eez::daily;using S=std::string;\n\
    static std::size_t checks;\ntemplate<class F>static void words(const S&a,int n,F\
    \ f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const\
    \ S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic bool game(const\
    \ S&s,bool alice,std::map<std::pair<S,bool>,bool>&memo) {\n    if(auto t=memo.find({s,alice});t!=memo.end())return\
    \ t->second;\n    bool full=true;\n    for(std::size_t i=0;i<s.size();++i)if(s[i]=='?'){\n\
    \        full=false;for(char c='0';c<='9';++c){S w=s;w[i]=c;if(game(w,!alice,memo)==alice)return\
    \ memo[{s,alice}]=alice;}\n    }\n    if(!full)return memo[{s,alice}]=!alice;\n\
    \    int d=0;for(std::size_t i=0;i<s.size();++i)d+=((i<s.size()/2)?1:-1)*(s[i]-'0');return\
    \ d!=0;\n}\nint main(){\n    for(int n=0;n<=20000;++n){\n        int x=n;for(int\
    \ d=1;;++d){if(n>=d&&pal(std::to_string(n-d))){x=n-d;break;}if(pal(std::to_string(n+d))){x=n+d;break;}}\n\
    \        assert(nearest_other_decimal_palindrome(std::to_string(n))==std::to_string(x));++checks;\n\
    \        if(n){int hi=n,lo=n;for(char i='0';i<='9';++i)for(char j='0';j<='9';++j){\n\
    \            S t=std::to_string(n);std::replace(t.begin(),t.end(),i,j);if(t[0]!='0'){int\
    \ v=std::stoi(t);hi=std::max(hi,v);lo=std::min(lo,v);}}\n            auto got=nonzero_digit_remap_extremes(std::to_string(n));assert(got.maximum==std::to_string(hi)&&got.minimum==std::to_string(lo)&&got.difference==std::to_string(hi-lo));++checks;}\n\
    \    }\n    words(\"012\",7,[](const S&s){if(s.empty())return;\n        bool have=false;std::vector<std::size_t>\
    \ witness;unsigned ways[9][9]={};\n        for(unsigned mask=1;mask<(1u<<(s.size()-1));++mask){\n\
    \            std::size_t p=0;int prev=-1;bool ok=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(mask>>(i-1)&1u)){\n                int\
    \ v=std::stoi(s.substr(p,i-p));if(prev>=0&&prev!=v+1)ok=false;prev=v;p=i;}\n \
    \           have|=ok;\n        }\n        auto got=descending_unit_decimal_cuts(s);assert(bool(got)==have);\n\
    \        if(got){assert(got->size()>=2&&got->back()==s.size());std::size_t p=0;int\
    \ prev=-1;\n            for(auto e:*got){assert(e>p&&e<=s.size());int v=std::stoi(s.substr(p,e-p));assert(prev<0||prev==v+1);prev=v;p=e;}}\n\
    \        ++checks;\n        for(unsigned m=0;m<(1u<<(s.size()-1));++m){unsigned\
    \ cnt=0,shortest=8;std::size_t p=0;bool ok=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){\n                ok&=s[p]=='2'&&s[i-1]!='2';++cnt;shortest=std::min(shortest,unsigned(i-p));p=i;}\n\
    \            if(ok)for(unsigned d=1;d<=shortest;++d)++ways[cnt][d];\n        }\n\
    \        for(unsigned k=0;k<=s.size();++k)for(unsigned d=1;d<=s.size();++d){assert(prime_head_decimal_partitions(s,k,d)==ways[k][d]);++checks;}\n\
    \    });\n    std::map<S,S> reachable;\n    auto best=[&](auto&& self,const S&s)->S{if(reachable.count(s))return\
    \ reachable[s];\n        S out=s;for(std::size_t i=1;i<s.size();++i)if(s[i]=='0'){S\
    \ t=s;if(t[i-1]=='0')t[i-1]='1';else std::swap(t[i-1],t[i]);out=std::max(out,self(self,t));}return\
    \ reachable[s]=out;};\n    words(\"01\",12,[&](const S&s){\n        assert(maximal_binary_pair_rewrite(s)==best(best,s));++checks;\n\
    \        unsigned ways=0;for(std::size_t i=1;i<s.size();++i)for(std::size_t j=i+1;j<s.size();++j){\n\
    \            const auto a=std::count(s.begin(),s.begin()+i,'1'),b=std::count(s.begin()+i,s.begin()+j,'1'),c=std::count(s.begin()+j,s.end(),'1');ways+=a==b&&b==c;}\n\
    \        assert(ways==three_equal_onecount_splits(s));++checks;\n        if(!s.empty()&&s[0]=='1'){auto\
    \ n=std::stoul(s,nullptr,2);std::size_t steps=0;while(n>1){n=n%2?n+1:n/2;++steps;}\n\
    \            assert(binary_increment_halve_steps(s)==steps);++checks;}\n    });\n\
    \    S w=\"0\";for(unsigned i=1;i<=15;++i){for(std::size_t k=1;k<=w.size();++k){assert(reflected_inverted_word_bit(i,k)==(w[k-1]=='1'));++checks;}\n\
    \        auto t=S(w.rbegin(),w.rend());for(auto& c:t)c=c=='1'?'0':'1';w+=\"1\"\
    +t;}\n    assert(reflected_inverted_word_bit(65,~std::uint64_t(0))==reflected_inverted_word_bit(64,~std::uint64_t(0)));\n\
    \    std::map<std::pair<S,bool>,bool> memo;words(\"01?9\",4,[&](const S&s){if(s.size()%2==0){assert(unequal_halves_game_first_wins(s)==game(s,true,memo));++checks;}});\n\
    \    words(\"012\",7,[](S s){if(s.empty())return;std::sort(s.begin(),s.end());S\
    \ best;\n        do{for(std::size_t len=1;len<=s.size();++len){auto t=s.substr(0,len);if((len==1||t[0]!='0')&&pal(t)&&(len>best.size()||(len==best.size()&&t>best)))best=t;}}while(std::next_permutation(s.begin(),s.end()));\n\
    \        assert(greatest_digit_bag_palindrome(s)==best);++checks;});\n    assert(nearest_other_decimal_palindrome(\"\
    1\"+S(1200,'0'))==S(1200,'9'));\n    std::cout<<checks<<\" independent checks\\\
    n\";\n}\n"
  code: "#include \"../daily/string/DecimalAndBinaryWordChanges.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;\nstatic std::size_t checks;\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool\
    \ pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic bool\
    \ game(const S&s,bool alice,std::map<std::pair<S,bool>,bool>&memo) {\n    if(auto\
    \ t=memo.find({s,alice});t!=memo.end())return t->second;\n    bool full=true;\n\
    \    for(std::size_t i=0;i<s.size();++i)if(s[i]=='?'){\n        full=false;for(char\
    \ c='0';c<='9';++c){S w=s;w[i]=c;if(game(w,!alice,memo)==alice)return memo[{s,alice}]=alice;}\n\
    \    }\n    if(!full)return memo[{s,alice}]=!alice;\n    int d=0;for(std::size_t\
    \ i=0;i<s.size();++i)d+=((i<s.size()/2)?1:-1)*(s[i]-'0');return d!=0;\n}\nint\
    \ main(){\n    for(int n=0;n<=20000;++n){\n        int x=n;for(int d=1;;++d){if(n>=d&&pal(std::to_string(n-d))){x=n-d;break;}if(pal(std::to_string(n+d))){x=n+d;break;}}\n\
    \        assert(nearest_other_decimal_palindrome(std::to_string(n))==std::to_string(x));++checks;\n\
    \        if(n){int hi=n,lo=n;for(char i='0';i<='9';++i)for(char j='0';j<='9';++j){\n\
    \            S t=std::to_string(n);std::replace(t.begin(),t.end(),i,j);if(t[0]!='0'){int\
    \ v=std::stoi(t);hi=std::max(hi,v);lo=std::min(lo,v);}}\n            auto got=nonzero_digit_remap_extremes(std::to_string(n));assert(got.maximum==std::to_string(hi)&&got.minimum==std::to_string(lo)&&got.difference==std::to_string(hi-lo));++checks;}\n\
    \    }\n    words(\"012\",7,[](const S&s){if(s.empty())return;\n        bool have=false;std::vector<std::size_t>\
    \ witness;unsigned ways[9][9]={};\n        for(unsigned mask=1;mask<(1u<<(s.size()-1));++mask){\n\
    \            std::size_t p=0;int prev=-1;bool ok=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(mask>>(i-1)&1u)){\n                int\
    \ v=std::stoi(s.substr(p,i-p));if(prev>=0&&prev!=v+1)ok=false;prev=v;p=i;}\n \
    \           have|=ok;\n        }\n        auto got=descending_unit_decimal_cuts(s);assert(bool(got)==have);\n\
    \        if(got){assert(got->size()>=2&&got->back()==s.size());std::size_t p=0;int\
    \ prev=-1;\n            for(auto e:*got){assert(e>p&&e<=s.size());int v=std::stoi(s.substr(p,e-p));assert(prev<0||prev==v+1);prev=v;p=e;}}\n\
    \        ++checks;\n        for(unsigned m=0;m<(1u<<(s.size()-1));++m){unsigned\
    \ cnt=0,shortest=8;std::size_t p=0;bool ok=true;\n            for(std::size_t\
    \ i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){\n                ok&=s[p]=='2'&&s[i-1]!='2';++cnt;shortest=std::min(shortest,unsigned(i-p));p=i;}\n\
    \            if(ok)for(unsigned d=1;d<=shortest;++d)++ways[cnt][d];\n        }\n\
    \        for(unsigned k=0;k<=s.size();++k)for(unsigned d=1;d<=s.size();++d){assert(prime_head_decimal_partitions(s,k,d)==ways[k][d]);++checks;}\n\
    \    });\n    std::map<S,S> reachable;\n    auto best=[&](auto&& self,const S&s)->S{if(reachable.count(s))return\
    \ reachable[s];\n        S out=s;for(std::size_t i=1;i<s.size();++i)if(s[i]=='0'){S\
    \ t=s;if(t[i-1]=='0')t[i-1]='1';else std::swap(t[i-1],t[i]);out=std::max(out,self(self,t));}return\
    \ reachable[s]=out;};\n    words(\"01\",12,[&](const S&s){\n        assert(maximal_binary_pair_rewrite(s)==best(best,s));++checks;\n\
    \        unsigned ways=0;for(std::size_t i=1;i<s.size();++i)for(std::size_t j=i+1;j<s.size();++j){\n\
    \            const auto a=std::count(s.begin(),s.begin()+i,'1'),b=std::count(s.begin()+i,s.begin()+j,'1'),c=std::count(s.begin()+j,s.end(),'1');ways+=a==b&&b==c;}\n\
    \        assert(ways==three_equal_onecount_splits(s));++checks;\n        if(!s.empty()&&s[0]=='1'){auto\
    \ n=std::stoul(s,nullptr,2);std::size_t steps=0;while(n>1){n=n%2?n+1:n/2;++steps;}\n\
    \            assert(binary_increment_halve_steps(s)==steps);++checks;}\n    });\n\
    \    S w=\"0\";for(unsigned i=1;i<=15;++i){for(std::size_t k=1;k<=w.size();++k){assert(reflected_inverted_word_bit(i,k)==(w[k-1]=='1'));++checks;}\n\
    \        auto t=S(w.rbegin(),w.rend());for(auto& c:t)c=c=='1'?'0':'1';w+=\"1\"\
    +t;}\n    assert(reflected_inverted_word_bit(65,~std::uint64_t(0))==reflected_inverted_word_bit(64,~std::uint64_t(0)));\n\
    \    std::map<std::pair<S,bool>,bool> memo;words(\"01?9\",4,[&](const S&s){if(s.size()%2==0){assert(unequal_halves_game_first_wins(s)==game(s,true,memo));++checks;}});\n\
    \    words(\"012\",7,[](S s){if(s.empty())return;std::sort(s.begin(),s.end());S\
    \ best;\n        do{for(std::size_t len=1;len<=s.size();++len){auto t=s.substr(0,len);if((len==1||t[0]!='0')&&pal(t)&&(len>best.size()||(len==best.size()&&t>best)))best=t;}}while(std::next_permutation(s.begin(),s.end()));\n\
    \        assert(greatest_digit_bag_palindrome(s)==best);++checks;});\n    assert(nearest_other_decimal_palindrome(\"\
    1\"+S(1200,'0'))==S(1200,'9'));\n    std::cout<<checks<<\" independent checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/string/DecimalAndBinaryWordChanges.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: tests/sequence_text2_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_04.cpp
- /library/tests/sequence_text2_04.cpp.html
title: tests/sequence_text2_04.cpp
---
