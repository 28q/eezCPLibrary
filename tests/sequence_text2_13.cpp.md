---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  - icon: ':warning:'
    path: daily/string/DivisibilityAndPeriodEdits.hpp
    title: "\u500D\u6570\u4F4D\u7F6E\u30FB\u5468\u671F\u30FB\u6841\u306B\u5236\u7D04\
      \u306E\u3042\u308B\u6587\u5B57\u5217\u7DE8\u96C6"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n    return out;\n}\n}\n#line 2 \"tests/sequence_text2_13.cpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily;using S=std::string;using V=std::vector<std::size_t>;\nstatic std::size_t\
    \ tests;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic std::set<S> closure(const S& s,bool binary){\n\
    \    std::set<S> all{s};std::vector<S> q{s};while(!q.empty()){\n        auto t=q.back();q.pop_back();for(std::size_t\
    \ j=0;j<t.size();++j){\n            bool ok=binary?((j&&t[j-1]=='1'&&t[j]=='0')||(j+1<t.size()&&t[j]=='1'&&t[j+1]=='0')):\n\
    \                ((j&&t[j-1]+1==t[j])||(j+1<t.size()&&t[j+1]+1==t[j]));\n    \
    \        if(ok){auto u=t;u.erase(j,1);if(all.insert(u).second)q.push_back(std::move(u));}\n\
    \        }}return all;\n}\nstatic void deletion(){\n    words(\"01\",9,[](auto\
    \ s){auto all=closure(s,true);auto best=*std::min_element(all.begin(),all.end(),[](auto&a,auto&b){return\
    \ std::pair{a.size(),a}<std::pair{b.size(),b};});\n        assert(shortest_then_least_after_ten_deletions(s)==best);++tests;});\n\
    \    words(\"abcd\",6,[](auto s){auto all=closure(s,false);std::size_t n=s.size();for(auto&\
    \ w:all)n=std::min(n,w.size());\n        auto e=erase_next_to_alphabet_predecessor(s);assert(e.size()+n==s.size());V\
    \ idx;for(std::size_t i=0;i<s.size();++i)idx.push_back(i);\n        for(auto j:e){auto\
    \ it=std::find(idx.begin(),idx.end(),j);assert(it!=idx.end());assert((it!=idx.begin()&&s[*(it-1)]+1==s[j])||(it+1!=idx.end()&&s[*(it+1)]+1==s[j]));idx.erase(it);}++tests;});\n\
    \    words(\"ab\",9,[](auto s){std::set<S> old{s},front{s};int d=0;S goal(s.size(),'a');while(!old.contains(goal)&&!front.empty()){\n\
    \        std::set<S> next;for(auto& w:front)for(std::size_t x=1;x<=s.size();++x){auto\
    \ t=w;for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';if(old.insert(t).second)next.insert(t);}\n\
    \        front=std::move(next);++d;}\n        auto plan=uniform_by_nondivisible_overwrites(s,'a');assert(bool(plan)==old.contains(goal));if(plan){assert(int(plan->size())==d);auto\
    \ t=s;for(auto x:*plan){assert(x>=1&&x<=s.size());for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';}assert(t==goal);}++tests;});\n\
    }\nstatic void construct(){\n    words(\"01?\",7,[](auto s){for(std::size_t k=1;k<=s.size()+1;++k){std::optional<S>\
    \ best;\n        const int lim=1<<std::count(s.begin(),s.end(),'?');for(int m=0;m<lim;++m){int\
    \ j=0;auto t=s;for(auto& c:t)if(c=='?')c=char('0'+((m>>j++)&1));\n           \
    \ bool ok=true;for(std::size_t i=0;i+k<=t.size();++i)if(2*std::size_t(std::count(t.begin()+i,t.begin()+i+k,'1'))!=k)ok=false;\n\
    \            if(ok&&(!best||t<*best))best=t;}\n        assert(complete_all_balanced_windows(s,k)==best);++tests;}});\n\
    \    words(\"0123\",5,[](auto s){V p;for(char c:s)p.push_back(c-'0');auto a=words_with_consecutive_lcps(p);assert(a.size()==p.size()+1);\n\
    \        for(std::size_t i=0;i<p.size();++i){auto len=std::mismatch(a[i].begin(),a[i].end(),a[i+1].begin()).first-a[i].begin();assert(static_cast<std::size_t>(len)==p[i]);}++tests;});\n\
    \    words(\"01\",7,[](auto s){if(s.empty())return;for(int x=-12;x<=12;++x){int\
    \ bal=0,first=0,second=0;\n        for(std::size_t i=0;i<s.size()*80;++i){if(bal==x)(i<s.size()*40?first:second)++;bal+=s[i%s.size()]=='0'?1:-1;}\n\
    \        auto ans=count_repeated_word_prefix_balance(s,x);assert(ans.unbounded==bool(second));if(!second)assert(ans.finite_count==std::size_t(first));++tests;}});\n\
    \    assert(count_repeated_word_prefix_balance(\"1\",std::numeric_limits<std::int64_t>::min()).finite_count==1);\n\
    \    assert(count_repeated_word_prefix_balance(\"0\",std::numeric_limits<std::int64_t>::max()).finite_count==1);\n\
    \    std::mt19937 rng(182);for(int z=0;z<180;++z){int n=1+int(rng()%5),k=1+int(rng()%5);S\
    \ s(n,'a');for(char& c:s)c=char('v'+rng()%5);\n        auto t=s;std::optional<S>\
    \ want;if(n%k==0)while(true){\n            std::array<int,26> cnt{};for(char c:t)++cnt[c-'a'];bool\
    \ ok=true;for(int v:cnt)if(v%k)ok=false;if(ok){want=t;break;}\n            auto\
    \ pos=t.find_last_not_of('z');if(pos==S::npos)break;++t[pos];for(++pos;pos<t.size();++pos)t[pos]='a';}\n\
    \        assert(least_word_with_divisible_frequencies(s,k)==want);++tests;}\n\
    }\nstatic void decimal(){\n    words(\"0189\",6,[](auto s){if(s.empty())return;for(std::size_t\
    \ k=1;k<=s.size();++k){\n        auto prefix=s.substr(0,k);std::optional<S> best;for(int\
    \ j=0;j<=1;++j){S t=s;for(std::size_t i=0;i<s.size();++i)t[i]=prefix[i%k];if(t>=s)best=best?std::min(*best,t):t;\n\
    \            auto v=std::stoll(prefix)+1;auto p=std::to_string(v);if(p.size()>k)break;prefix=S(k-p.size(),'0')+p;}\n\
    \        assert(best&&least_decimal_periodic_ceiling(s,k)==*best);++tests;}\n\
    \        if(s[0]!='0'){std::optional<std::pair<std::int64_t,std::size_t>> best;for(std::size_t\
    \ i=1;i<s.size();++i)if(s[i]!='0'){\n            std::pair<std::int64_t,std::size_t>\
    \ t{std::stoll(s.substr(0,i))+std::stoll(s.substr(i)),i};if(!best||t<*best)best=t;}\n\
    \            auto ans=minimum_positive_decimal_split(s);assert(bool(ans)==bool(best));if(ans)assert(ans->cut==best->second&&ans->sum==std::to_string(best->first));++tests;}});\n\
    \    for(std::uint64_t n=0;n<4000;++n){auto s=word_with_1337_subsequence_count(n);std::string\
    \ pat=\"1337\";std::array<std::uint64_t,5> dp{1,0,0,0,0};\n        for(auto c:s)for(std::size_t\
    \ j=4;j>0;--j)if(c==pat[j-1])dp[j]+=dp[j-1];\n        assert(dp[4]==n);if(n){assert(word_with_1337_subsequence_count(n,s.size())==s);bool\
    \ fail=false;try{(void)word_with_1337_subsequence_count(n,s.size()-1);}catch(const\
    \ std::length_error&){fail=true;}assert(fail);}++tests;}\n}\nint main(){deletion();construct();decimal();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  code: "#include \"../daily/string/DivisibilityAndPeriodEdits.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily;using\
    \ S=std::string;using V=std::vector<std::size_t>;\nstatic std::size_t tests;\n\
    template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic std::set<S> closure(const S& s,bool binary){\n\
    \    std::set<S> all{s};std::vector<S> q{s};while(!q.empty()){\n        auto t=q.back();q.pop_back();for(std::size_t\
    \ j=0;j<t.size();++j){\n            bool ok=binary?((j&&t[j-1]=='1'&&t[j]=='0')||(j+1<t.size()&&t[j]=='1'&&t[j+1]=='0')):\n\
    \                ((j&&t[j-1]+1==t[j])||(j+1<t.size()&&t[j+1]+1==t[j]));\n    \
    \        if(ok){auto u=t;u.erase(j,1);if(all.insert(u).second)q.push_back(std::move(u));}\n\
    \        }}return all;\n}\nstatic void deletion(){\n    words(\"01\",9,[](auto\
    \ s){auto all=closure(s,true);auto best=*std::min_element(all.begin(),all.end(),[](auto&a,auto&b){return\
    \ std::pair{a.size(),a}<std::pair{b.size(),b};});\n        assert(shortest_then_least_after_ten_deletions(s)==best);++tests;});\n\
    \    words(\"abcd\",6,[](auto s){auto all=closure(s,false);std::size_t n=s.size();for(auto&\
    \ w:all)n=std::min(n,w.size());\n        auto e=erase_next_to_alphabet_predecessor(s);assert(e.size()+n==s.size());V\
    \ idx;for(std::size_t i=0;i<s.size();++i)idx.push_back(i);\n        for(auto j:e){auto\
    \ it=std::find(idx.begin(),idx.end(),j);assert(it!=idx.end());assert((it!=idx.begin()&&s[*(it-1)]+1==s[j])||(it+1!=idx.end()&&s[*(it+1)]+1==s[j]));idx.erase(it);}++tests;});\n\
    \    words(\"ab\",9,[](auto s){std::set<S> old{s},front{s};int d=0;S goal(s.size(),'a');while(!old.contains(goal)&&!front.empty()){\n\
    \        std::set<S> next;for(auto& w:front)for(std::size_t x=1;x<=s.size();++x){auto\
    \ t=w;for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';if(old.insert(t).second)next.insert(t);}\n\
    \        front=std::move(next);++d;}\n        auto plan=uniform_by_nondivisible_overwrites(s,'a');assert(bool(plan)==old.contains(goal));if(plan){assert(int(plan->size())==d);auto\
    \ t=s;for(auto x:*plan){assert(x>=1&&x<=s.size());for(std::size_t j=0;j<t.size();++j)if((j+1)%x)t[j]='a';}assert(t==goal);}++tests;});\n\
    }\nstatic void construct(){\n    words(\"01?\",7,[](auto s){for(std::size_t k=1;k<=s.size()+1;++k){std::optional<S>\
    \ best;\n        const int lim=1<<std::count(s.begin(),s.end(),'?');for(int m=0;m<lim;++m){int\
    \ j=0;auto t=s;for(auto& c:t)if(c=='?')c=char('0'+((m>>j++)&1));\n           \
    \ bool ok=true;for(std::size_t i=0;i+k<=t.size();++i)if(2*std::size_t(std::count(t.begin()+i,t.begin()+i+k,'1'))!=k)ok=false;\n\
    \            if(ok&&(!best||t<*best))best=t;}\n        assert(complete_all_balanced_windows(s,k)==best);++tests;}});\n\
    \    words(\"0123\",5,[](auto s){V p;for(char c:s)p.push_back(c-'0');auto a=words_with_consecutive_lcps(p);assert(a.size()==p.size()+1);\n\
    \        for(std::size_t i=0;i<p.size();++i){auto len=std::mismatch(a[i].begin(),a[i].end(),a[i+1].begin()).first-a[i].begin();assert(static_cast<std::size_t>(len)==p[i]);}++tests;});\n\
    \    words(\"01\",7,[](auto s){if(s.empty())return;for(int x=-12;x<=12;++x){int\
    \ bal=0,first=0,second=0;\n        for(std::size_t i=0;i<s.size()*80;++i){if(bal==x)(i<s.size()*40?first:second)++;bal+=s[i%s.size()]=='0'?1:-1;}\n\
    \        auto ans=count_repeated_word_prefix_balance(s,x);assert(ans.unbounded==bool(second));if(!second)assert(ans.finite_count==std::size_t(first));++tests;}});\n\
    \    assert(count_repeated_word_prefix_balance(\"1\",std::numeric_limits<std::int64_t>::min()).finite_count==1);\n\
    \    assert(count_repeated_word_prefix_balance(\"0\",std::numeric_limits<std::int64_t>::max()).finite_count==1);\n\
    \    std::mt19937 rng(182);for(int z=0;z<180;++z){int n=1+int(rng()%5),k=1+int(rng()%5);S\
    \ s(n,'a');for(char& c:s)c=char('v'+rng()%5);\n        auto t=s;std::optional<S>\
    \ want;if(n%k==0)while(true){\n            std::array<int,26> cnt{};for(char c:t)++cnt[c-'a'];bool\
    \ ok=true;for(int v:cnt)if(v%k)ok=false;if(ok){want=t;break;}\n            auto\
    \ pos=t.find_last_not_of('z');if(pos==S::npos)break;++t[pos];for(++pos;pos<t.size();++pos)t[pos]='a';}\n\
    \        assert(least_word_with_divisible_frequencies(s,k)==want);++tests;}\n\
    }\nstatic void decimal(){\n    words(\"0189\",6,[](auto s){if(s.empty())return;for(std::size_t\
    \ k=1;k<=s.size();++k){\n        auto prefix=s.substr(0,k);std::optional<S> best;for(int\
    \ j=0;j<=1;++j){S t=s;for(std::size_t i=0;i<s.size();++i)t[i]=prefix[i%k];if(t>=s)best=best?std::min(*best,t):t;\n\
    \            auto v=std::stoll(prefix)+1;auto p=std::to_string(v);if(p.size()>k)break;prefix=S(k-p.size(),'0')+p;}\n\
    \        assert(best&&least_decimal_periodic_ceiling(s,k)==*best);++tests;}\n\
    \        if(s[0]!='0'){std::optional<std::pair<std::int64_t,std::size_t>> best;for(std::size_t\
    \ i=1;i<s.size();++i)if(s[i]!='0'){\n            std::pair<std::int64_t,std::size_t>\
    \ t{std::stoll(s.substr(0,i))+std::stoll(s.substr(i)),i};if(!best||t<*best)best=t;}\n\
    \            auto ans=minimum_positive_decimal_split(s);assert(bool(ans)==bool(best));if(ans)assert(ans->cut==best->second&&ans->sum==std::to_string(best->first));++tests;}});\n\
    \    for(std::uint64_t n=0;n<4000;++n){auto s=word_with_1337_subsequence_count(n);std::string\
    \ pat=\"1337\";std::array<std::uint64_t,5> dp{1,0,0,0,0};\n        for(auto c:s)for(std::size_t\
    \ j=4;j>0;--j)if(c==pat[j-1])dp[j]+=dp[j-1];\n        assert(dp[4]==n);if(n){assert(word_with_1337_subsequence_count(n,s.size())==s);bool\
    \ fail=false;try{(void)word_with_1337_subsequence_count(n,s.size()-1);}catch(const\
    \ std::length_error&){fail=true;}assert(fail);}++tests;}\n}\nint main(){deletion();construct();decimal();std::cout<<tests<<\"\
    \ independent comparisons\\n\";}\n"
  dependsOn:
  - daily/string/DivisibilityAndPeriodEdits.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: tests/sequence_text2_13.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_13.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_13.cpp
- /library/tests/sequence_text2_13.cpp.html
title: tests/sequence_text2_13.cpp
---
