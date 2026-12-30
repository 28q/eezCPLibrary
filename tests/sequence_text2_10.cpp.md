---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/WordTrainAndFrontier.hpp
    title: "\u5404\u6587\u5B57\u3092\u9023\u7D9A\u533A\u9593\u306B\u3059\u308B\u9023\
      \u7D50\u30FB\u8F9E\u66F8\u9806\u69CB\u6210\u30FB\u4E21\u7AEF\u633F\u5165"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordTrainAndFrontier.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordTrainAndFrontier.hpp.html\n\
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
    #line 2 \"daily/math/SignedDecimalInteger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SignedDecimalInteger.hpp.html\n\
    #include <compare>\n#line 5 \"daily/math/SignedDecimalInteger.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#line 12 \"daily/math/SignedDecimalInteger.hpp\"\
    \n\nnamespace eez::daily {\n\n// Signed decimal I/O and ordinary integer arithmetic.\
    \ Multiplication is schoolbook.\nclass SignedDecimalInteger {\n    using U=std::uint32_t;\n\
    \    using W=std::uint64_t;\n    static constexpr U base=1'000'000'000;\n    std::vector<U>\
    \ limbs_;\n    bool negative_=false;\n    void normalize() {\n        while(!limbs_.empty()&&!limbs_.back())limbs_.pop_back();\n\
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
    \ namespace eez::daily\n#line 5 \"daily/string/WordTrainAndFrontier.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#line 10 \"daily/string/WordTrainAndFrontier.hpp\"\
    \n#include <deque>\n#line 12 \"daily/string/WordTrainAndFrontier.hpp\"\n#include\
    \ <map>\n#include <optional>\n#include <set>\n#line 20 \"daily/string/WordTrainAndFrontier.hpp\"\
    \n\nnamespace eez::daily {\n// Each word index at most once; each nonempty witnessing\
    \ common suffix at most once.\ninline std::size_t most_words_with_distinct_rhymes(const\
    \ std::vector<std::string>& words){\n    struct Node{std::size_t parent=0,available=0;std::map<unsigned\
    \ char,std::size_t> next;};\n    std::vector<Node> tree(1);\n    for(auto& w:words){std::size_t\
    \ v=0;for(auto it=w.rbegin();it!=w.rend();++it){auto [edge,fresh]=tree[v].next.try_emplace(static_cast<unsigned\
    \ char>(*it),tree.size());\n        auto target=edge->second;if(fresh){Node node;node.parent=v;tree.push_back(std::move(node));}v=target;}++tree[v].available;}\n\
    \    std::size_t used=0;for(auto z=tree.size();z>1;){--z;auto& t=tree[z];if(t.available>=2){used+=2;t.available-=2;}tree[t.parent].available+=t.available;}\n\
    \    return used;\n}\n\n// Every byte must form a single run across the concatenation\
    \ of all input blocks.\ninline std::optional<std::vector<std::size_t>> single_run_word_train(const\
    \ std::vector<std::string>& blocks){\n    const auto none=blocks.size();std::array<std::size_t,256>\
    \ prev,next,seen{};prev.fill(none);next.fill(none);\n    std::array<bool,256>\
    \ internal{};std::array<std::vector<std::size_t>,256> pure;std::vector<std::size_t>\
    \ order;\n    for(std::size_t i=0;i<blocks.size();++i){const auto&w=blocks[i];if(w.empty()){order.push_back(i);continue;}\n\
    \        std::string runs;std::array<bool,256> inside{};for(unsigned char c:w)if(runs.empty()||static_cast<unsigned\
    \ char>(runs.back())!=c){\n            if(inside[c])return {};\n            inside[c]=true;++seen[c];runs+=char(c);}\n\
    \        auto a=static_cast<unsigned char>(runs.front()),b=static_cast<unsigned\
    \ char>(runs.back());\n        if(runs.size()==1)pure[a].push_back(i);else{\n\
    \            if(next[a]!=none||prev[b]!=none)return {};\n            next[a]=prev[b]=i;for(std::size_t\
    \ j=1;j+1<runs.size();++j)internal[static_cast<unsigned char>(runs[j])]=true;}}\n\
    \    for(std::size_t c=0;c<256;++c)if(internal[c]&&seen[c]>1)return {};\n    for(std::size_t\
    \ start=0;start<256;++start)if(prev[start]==none&&(!pure[start].empty()||next[start]!=none)){\n\
    \        auto c=start;for(;;){order.insert(order.end(),pure[c].begin(),pure[c].end());auto\
    \ i=next[c];if(i==none)break;\n            order.push_back(i);c=static_cast<unsigned\
    \ char>(blocks[i].back());}}\n    if(order.size()!=blocks.size())return {};\n\
    \    return order;\n}\n\ninline std::string greatest_front_back_insertion_word(std::string_view\
    \ s){\n    std::deque<char> d;for(unsigned char c:s)if(d.empty()||c>=static_cast<unsigned\
    \ char>(d.front()))d.push_front(char(c));else d.push_back(char(c));\n    return\
    \ {d.begin(),d.end()};\n}\n\n// Lexicographically smallest unlisted word using\
    \ only columnwise observed symbols (unsigned byte order).\ninline std::optional<std::string>\
    \ first_missing_column_word(const std::vector<std::string>& observed){\n    if(observed.empty())return\
    \ {};\n    const auto n=observed.front().size();std::set<std::string> present;std::vector<std::set<unsigned\
    \ char>> columns(n);\n    for(auto&w:observed){if(w.size()!=n)throw std::invalid_argument(\"\
    equal word lengths required\");\n        present.insert(w);for(std::size_t i=0;i<n;++i)columns[i].insert(static_cast<unsigned\
    \ char>(w[i]));}\n    std::vector<std::vector<unsigned char>> chars;for(auto&\
    \ c:columns)chars.emplace_back(c.begin(),c.end());\n    std::vector<std::size_t>\
    \ at(n);std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=char(chars[i][0]);\n\
    \    for(;;){if(!present.contains(w))return w;std::size_t i=n;while(i&&at[i-1]+1==chars[i-1].size()){\n\
    \            --i;at[i]=0;w[i]=char(chars[i][0]);}\n        if(!i)return {};\n\
    \        --i;w[i]=char(chars[i][++at[i]]);}\n}\n\ninline std::uint32_t count_pattern_free_lex_interval(std::string_view\
    \ low,std::string_view high,std::string_view forbidden){\n    constexpr std::uint32_t\
    \ mod=1000000007;\n    if(low.size()!=high.size()||low>high)throw std::invalid_argument(\"\
    invalid lexical interval\");\n    for(auto w:{low,high,forbidden})for(char c:w)if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase letters required\");\n    if(forbidden.empty())return\
    \ 0;\n    auto pi=prefix_function(forbidden);std::vector<std::array<std::size_t,26>>\
    \ jump(pi.size());\n    for(std::size_t p=0;p<pi.size();++p)for(int c=0;c<26;++c)jump[p][c]=forbidden[p]==char('a'+c)?p+1:p?jump[pi[p-1]][c]:0;\n\
    \    std::vector<std::array<std::uint32_t,4>> dp(pi.size()),nx=dp;dp[0][3]=1;\n\
    \    for(std::size_t i=0;i<low.size();++i){std::fill(nx.begin(),nx.end(),std::array<std::uint32_t,4>{});\n\
    \        for(std::size_t p=0;p<dp.size();++p)for(unsigned flags=0;flags<4;++flags)if(dp[p][flags]){\n\
    \            auto a=flags&1?low[i]:'a',b=flags&2?high[i]:'z';\n            for(char\
    \ c=a;c<=b;++c){auto q=jump[p][c-'a'];if(q==pi.size())continue;\n            \
    \    auto f=(flags&unsigned(c==low[i]))|((flags&2)*unsigned(c==high[i]));auto&\
    \ v=nx[q][f];\n                v+=dp[p][flags];if(v>=mod)v-=mod;}}\n        dp.swap(nx);}\n\
    \    std::uint32_t ans=0;for(auto& v:dp)for(auto x:v){ans+=x;if(ans>=mod)ans-=mod;}return\
    \ ans;\n}\n\ninline std::optional<std::string> smallest_subsequence_with_quota(std::string_view\
    \ s,std::size_t length,unsigned char symbol,std::size_t required){\n    std::size_t\
    \ remaining=0;for(unsigned char c:s)remaining+=c==symbol;\n    if(length>s.size()||required>length||remaining<required)return\
    \ {};\n    std::string out;std::size_t chosen=0;for(std::size_t i=0;i<s.size();++i){auto\
    \ c=static_cast<unsigned char>(s[i]);\n        while(!out.empty()&&static_cast<unsigned\
    \ char>(out.back())>c&&s.size()-i>=length-(out.size()-1)){\n            bool tag=static_cast<unsigned\
    \ char>(out.back())==symbol;if(tag&&chosen-1+remaining<required)break;\n     \
    \       out.pop_back();chosen-=tag;}\n        if(out.size()<length&&(c==symbol||length-out.size()>(chosen<required?required-chosen:0))){out+=char(c);chosen+=c==symbol;}\n\
    \        remaining-=c==symbol;}\n    return out;\n}\n\ninline std::string longest_unequal_adjacent_pairs(std::string_view\
    \ s){\n    std::string out;for(char c:s){if(out.size()%2==0||out.back()!=c)out+=c;}\n\
    \    if(out.size()%2)out.pop_back();\n    return out;\n}\n\nstruct UniformEraseRounds\
    \ {std::size_t rounds;std::optional<unsigned char> retained;};\ninline UniformEraseRounds\
    \ min_independent_delete_rounds(std::string_view s){\n    if(s.empty())return\
    \ {0,{}};\n    std::array<bool,256> used{};for(unsigned char c:s)used[c]=true;\n\
    \    UniformEraseRounds ans{s.size(),{}};\n    for(unsigned b=0;b<256;++b)if(used[b]){std::size_t\
    \ gap=0,mx=0;\n        for(unsigned char c:s){if(c==b)gap=0;else mx=std::max(mx,++gap);}auto\
    \ rounds=std::size_t(std::bit_width(mx));\n        if(!ans.retained||rounds<ans.rounds)ans={rounds,static_cast<unsigned\
    \ char>(b)};}\n    return ans;\n}\n\n// Sum values of all expressions formed by\
    \ inserting '+' in any subset of digit gaps.\ninline std::uint32_t sum_all_plus_insertions_mod(std::string_view\
    \ s,std::uint32_t mod=998244353){\n    if(!mod||s.empty())throw std::invalid_argument(\"\
    positive modulus and nonempty digit word required\");\n    std::uint64_t count=1%mod,sum=0,last=0;for(std::size_t\
    \ i=0;i<s.size();++i){char c=s[i];if(c<'0'||c>'9')throw std::invalid_argument(\"\
    decimal digits required\");\n        auto d=static_cast<unsigned>(c-'0');if(!i){sum=last=d%mod;continue;}auto\
    \ both=2*count*d;\n        sum=(2*sum+9*last+both)%mod;last=(10*last+both)%mod;count=2*count%mod;}\n\
    \    return std::uint32_t(sum);\n}\ninline std::string sum_all_plus_insertions_exact(std::string_view\
    \ s){\n    if(s.empty())throw std::invalid_argument(\"nonempty digit word required\"\
    );\n    using B=SignedDecimalInteger;B count(\"1\"),sum,last;const B two(\"2\"\
    ),nine(\"9\"),ten(\"10\");\n    for(std::size_t i=0;i<s.size();++i){if(s[i]<'0'||s[i]>'9')throw\
    \ std::invalid_argument(\"decimal digits required\");\n        B d(s.substr(i,1));if(!i){sum=last=d;continue;}auto\
    \ both=two*d*count;\n        sum=two*sum+nine*last+both;last=ten*last+both;count=count+count;}\n\
    \    return sum.str();\n}\n\n// Starting from a seed, repeatedly append a one-place\
    \ right rotation of the entire word.\ninline char rotated_append_tape_byte(std::string_view\
    \ s,std::uint64_t k){\n    if(s.empty()||!k)throw std::invalid_argument(\"nonempty\
    \ seed and one-based position required\");\n    std::uint64_t len=s.size();while(len<=\
    \ (k-1)/2)len*=2;\n    for(;;){if(k>len){auto j=k-len;k=j==1?len:j-1;}\n     \
    \   if(len==s.size())break;\n        len/=2;}\n    return s[std::size_t(k-1)];\n\
    }\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_10.cpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#line 5 \"tests/sequence_text2_10.cpp\"\n#include\
    \ <random>\nusing namespace eez::daily;using S=std::string;using W=std::vector<S>;using\
    \ U=std::uint64_t;static std::size_t tests;\ntemplate<class F>static void words(const\
    \ S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic S\
    \ pick(const S&s,unsigned m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return\
    \ w;}\nstatic bool train_ok(const S&s){std::set<char> seen;for(std::size_t i=0;i<s.size();++i)if(!i||s[i]!=s[i-1]){if(!seen.insert(s[i]).second)return\
    \ false;}return true;}\nstatic void buses(){\n    W atoms{\"\",\"a\",\"b\",\"\
    c\",\"aa\",\"ab\",\"bc\",\"ba\",\"aba\",\"abc\",\"cab\",\"ac\",\"ca\"};std::mt19937\
    \ rng(187924);\n    for(int z=0;z<5000;++z){W w(rng()%7);for(auto& x:w)x=atoms[rng()%atoms.size()];std::vector<std::size_t>\
    \ at(w.size());std::iota(at.begin(),at.end(),0);\n        auto good=[&](auto ids){S\
    \ s;for(auto i:ids)s+=w[i];return train_ok(s);};\n        bool pos=false;do{pos|=good(at);}while(!pos&&std::next_permutation(at.begin(),at.end()));\n\
    \        auto got=single_run_word_train(w);assert(bool(got)==pos);if(got){assert(got->size()==w.size()&&good(*got));auto\
    \ v=*got;std::sort(v.begin(),v.end());for(std::size_t i=0;i<v.size();++i)assert(v[i]==i);}++tests;\n\
    \        std::set<S> used;auto brute=[&](auto&& rec,unsigned mask)->int{if(!mask)return\
    \ 0;int i=std::countr_zero(mask);unsigned rest=mask^(1u<<i);int best=rec(rec,rest);\n\
    \            for(unsigned j=unsigned(i+1);j<w.size();++j)if(rest>>j&1){\n    \
    \            for(std::size_t len=1;len<=std::min(w[i].size(),w[j].size());++len){S\
    \ suffix=w[i].substr(w[i].size()-len);\n                    if(w[j].ends_with(suffix)&&used.insert(suffix).second){best=std::max(best,2+rec(rec,rest^(1u<<j)));used.erase(suffix);}}}\n\
    \            return best;};\n        assert(most_words_with_distinct_rhymes(w)==std::size_t(brute(brute,(1u<<w.size())-1)));++tests;\n\
    \    }\n}\nstatic void cols(){\n    for(int n=1;n<=3;++n){W w;words(\"ab\",n,[&](const\
    \ S&s){if(int(s.size())==n)w.push_back(s);});for(unsigned m=1;m<(1u<<w.size());++m){\n\
    \        W a;for(unsigned j=0;j<w.size();++j)if(m>>j&1)a.push_back(w[j]);std::optional<S>\
    \ best;\n        for(auto& t:w){bool ok=std::find(a.begin(),a.end(),t)==a.end();for(int\
    \ j=0;j<n;++j)ok&=std::any_of(a.begin(),a.end(),[&](const S&s){return s[j]==t[j];});if(ok){best=t;break;}}\n\
    \        assert(first_missing_column_word(a)==best);++tests;}}\n    W all;auto\
    \ upper=S(\"abcdefghijklmnopqrstuvwxyz\");words(upper,2,[&](const S&s){if(s.size()==2)all.push_back(s);});\n\
    \    std::mt19937 g(1313);for(int j=0;j<12000;++j){auto l=g()%all.size(),r=g()%all.size();if(r<l)std::swap(l,r);\n\
    \        S ban=j%4?S(1,\"abcde\"[g()%5]):S(\"ab\");int count=0;for(auto i=l;i<=r;++i)count+=all[i].find(ban)==S::npos;\n\
    \        assert(std::uint32_t(count)==count_pattern_free_lex_interval(all[l],all[r],ban));++tests;}\n\
    }\nstatic void stack(){\n    words(\"abc\",7,[](const S&s){S best;\n        std::vector<std::vector<std::optional<S>>>\
    \ quotas(s.size()+1,std::vector<std::optional<S>>(s.size()+2));\n        std::size_t\
    \ max_len=0;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w.insert(w.begin(),s[i]);else\
    \ w+=s[i];\n            best=std::max(best,w);w=pick(s,m);bool ok=w.size()%2==0;for(std::size_t\
    \ j=1;j<w.size();j+=2)ok&=w[j-1]!=w[j];\n            if(ok)max_len=std::max(max_len,w.size());\n\
    \            auto a=std::count(w.begin(),w.end(),'a');for(int k=0;k<=a;++k){auto&\
    \ target=quotas[w.size()][k];if(!target||w<*target)target=w;}}\n        assert(greatest_front_back_insertion_word(s)==best);++tests;\n\
    \        auto pairs=longest_unequal_adjacent_pairs(s);assert(pairs.size()==max_len);std::size_t\
    \ pos=0;for(char c:s)if(pos<pairs.size()&&c==pairs[pos])++pos;assert(pos==pairs.size());\n\
    \        for(std::size_t i=1;i<pairs.size();i+=2)assert(pairs[i]!=pairs[i-1]);\n\
    \        ++tests;\n        for(std::size_t len=0;len<=s.size();++len)for(std::size_t\
    \ k=0;k<=len+1;++k){assert(smallest_subsequence_with_quota(s,len,'a',k)==quotas[len][k]);++tests;}\n\
    \    });\n    std::map<std::pair<S,char>,int> memo;\n    auto rounds=[&](auto&&\
    \ f,const S&s,char target)->int{if(auto t=memo.find({s,target});t!=memo.end())return\
    \ t->second;\n        if(!s.empty()&&s.find_first_not_of(target)==S::npos)return\
    \ 0;\n        int best=99;for(unsigned del=1;del<(1u<<s.size())-1;++del)if(!(del&(del>>1))){S\
    \ t=pick(s,~del);best=std::min(best,1+f(f,t,target));}\n        return memo[{s,target}]=best;};\n\
    \    words(\"abc\",7,[&](const S&s){auto ans=min_independent_delete_rounds(s);if(s.empty()){assert(!ans.retained&&ans.rounds==0);return;}\n\
    \        int best=99;char t='a';for(char c:S(\"abc\")){int v=rounds(rounds,s,c);if(v<best){best=v;t=c;}}\n\
    \        assert(ans.retained&&*ans.retained==t&&ans.rounds==std::size_t(best));++tests;});\n\
    }\nstatic void numeric(){\n    words(\"017\",7,[](const S&s){if(s.empty())return;U\
    \ total=0;for(unsigned m=0;m<(1u<<(s.size()-1));++m){U cur=0,sum=0;\n        \
    \    for(std::size_t j=0;j<s.size();++j){cur=10*cur+s[j]-'0';if(j+1==s.size()||(m>>j&1)){sum+=cur;cur=0;}}total+=sum;}\n\
    \        assert(sum_all_plus_insertions_exact(s)==std::to_string(total));++tests;for(auto\
    \ mod:{1u,7u,998244353u,4294967295u}){assert(sum_all_plus_insertions_mod(s,mod)==total%mod);++tests;}\n\
    \    });\n    words(\"ab\",4,[](const S&s){if(s.empty())return;S t=s;while(t.size()<500){S\
    \ y=t;std::rotate(y.begin(),y.end()-1,y.end());t+=y;}\n        for(std::size_t\
    \ i=0;i<t.size();++i){assert(t[i]==rotated_append_tape_byte(s,i+1));++tests;}});\n\
    \    assert(rotated_append_tape_byte(\"z\",~U(0))=='z');\n}\nint main(){buses();cols();stack();numeric();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordTrainAndFrontier.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\nusing namespace eez::daily;using\
    \ S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t\
    \ tests;\ntemplate<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char\
    \ c:a)words(a,n-1,f,s+c);}\nstatic S pick(const S&s,unsigned m){S w;for(std::size_t\
    \ i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return w;}\nstatic bool train_ok(const\
    \ S&s){std::set<char> seen;for(std::size_t i=0;i<s.size();++i)if(!i||s[i]!=s[i-1]){if(!seen.insert(s[i]).second)return\
    \ false;}return true;}\nstatic void buses(){\n    W atoms{\"\",\"a\",\"b\",\"\
    c\",\"aa\",\"ab\",\"bc\",\"ba\",\"aba\",\"abc\",\"cab\",\"ac\",\"ca\"};std::mt19937\
    \ rng(187924);\n    for(int z=0;z<5000;++z){W w(rng()%7);for(auto& x:w)x=atoms[rng()%atoms.size()];std::vector<std::size_t>\
    \ at(w.size());std::iota(at.begin(),at.end(),0);\n        auto good=[&](auto ids){S\
    \ s;for(auto i:ids)s+=w[i];return train_ok(s);};\n        bool pos=false;do{pos|=good(at);}while(!pos&&std::next_permutation(at.begin(),at.end()));\n\
    \        auto got=single_run_word_train(w);assert(bool(got)==pos);if(got){assert(got->size()==w.size()&&good(*got));auto\
    \ v=*got;std::sort(v.begin(),v.end());for(std::size_t i=0;i<v.size();++i)assert(v[i]==i);}++tests;\n\
    \        std::set<S> used;auto brute=[&](auto&& rec,unsigned mask)->int{if(!mask)return\
    \ 0;int i=std::countr_zero(mask);unsigned rest=mask^(1u<<i);int best=rec(rec,rest);\n\
    \            for(unsigned j=unsigned(i+1);j<w.size();++j)if(rest>>j&1){\n    \
    \            for(std::size_t len=1;len<=std::min(w[i].size(),w[j].size());++len){S\
    \ suffix=w[i].substr(w[i].size()-len);\n                    if(w[j].ends_with(suffix)&&used.insert(suffix).second){best=std::max(best,2+rec(rec,rest^(1u<<j)));used.erase(suffix);}}}\n\
    \            return best;};\n        assert(most_words_with_distinct_rhymes(w)==std::size_t(brute(brute,(1u<<w.size())-1)));++tests;\n\
    \    }\n}\nstatic void cols(){\n    for(int n=1;n<=3;++n){W w;words(\"ab\",n,[&](const\
    \ S&s){if(int(s.size())==n)w.push_back(s);});for(unsigned m=1;m<(1u<<w.size());++m){\n\
    \        W a;for(unsigned j=0;j<w.size();++j)if(m>>j&1)a.push_back(w[j]);std::optional<S>\
    \ best;\n        for(auto& t:w){bool ok=std::find(a.begin(),a.end(),t)==a.end();for(int\
    \ j=0;j<n;++j)ok&=std::any_of(a.begin(),a.end(),[&](const S&s){return s[j]==t[j];});if(ok){best=t;break;}}\n\
    \        assert(first_missing_column_word(a)==best);++tests;}}\n    W all;auto\
    \ upper=S(\"abcdefghijklmnopqrstuvwxyz\");words(upper,2,[&](const S&s){if(s.size()==2)all.push_back(s);});\n\
    \    std::mt19937 g(1313);for(int j=0;j<12000;++j){auto l=g()%all.size(),r=g()%all.size();if(r<l)std::swap(l,r);\n\
    \        S ban=j%4?S(1,\"abcde\"[g()%5]):S(\"ab\");int count=0;for(auto i=l;i<=r;++i)count+=all[i].find(ban)==S::npos;\n\
    \        assert(std::uint32_t(count)==count_pattern_free_lex_interval(all[l],all[r],ban));++tests;}\n\
    }\nstatic void stack(){\n    words(\"abc\",7,[](const S&s){S best;\n        std::vector<std::vector<std::optional<S>>>\
    \ quotas(s.size()+1,std::vector<std::optional<S>>(s.size()+2));\n        std::size_t\
    \ max_len=0;for(unsigned m=0;m<(1u<<s.size());++m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w.insert(w.begin(),s[i]);else\
    \ w+=s[i];\n            best=std::max(best,w);w=pick(s,m);bool ok=w.size()%2==0;for(std::size_t\
    \ j=1;j<w.size();j+=2)ok&=w[j-1]!=w[j];\n            if(ok)max_len=std::max(max_len,w.size());\n\
    \            auto a=std::count(w.begin(),w.end(),'a');for(int k=0;k<=a;++k){auto&\
    \ target=quotas[w.size()][k];if(!target||w<*target)target=w;}}\n        assert(greatest_front_back_insertion_word(s)==best);++tests;\n\
    \        auto pairs=longest_unequal_adjacent_pairs(s);assert(pairs.size()==max_len);std::size_t\
    \ pos=0;for(char c:s)if(pos<pairs.size()&&c==pairs[pos])++pos;assert(pos==pairs.size());\n\
    \        for(std::size_t i=1;i<pairs.size();i+=2)assert(pairs[i]!=pairs[i-1]);\n\
    \        ++tests;\n        for(std::size_t len=0;len<=s.size();++len)for(std::size_t\
    \ k=0;k<=len+1;++k){assert(smallest_subsequence_with_quota(s,len,'a',k)==quotas[len][k]);++tests;}\n\
    \    });\n    std::map<std::pair<S,char>,int> memo;\n    auto rounds=[&](auto&&\
    \ f,const S&s,char target)->int{if(auto t=memo.find({s,target});t!=memo.end())return\
    \ t->second;\n        if(!s.empty()&&s.find_first_not_of(target)==S::npos)return\
    \ 0;\n        int best=99;for(unsigned del=1;del<(1u<<s.size())-1;++del)if(!(del&(del>>1))){S\
    \ t=pick(s,~del);best=std::min(best,1+f(f,t,target));}\n        return memo[{s,target}]=best;};\n\
    \    words(\"abc\",7,[&](const S&s){auto ans=min_independent_delete_rounds(s);if(s.empty()){assert(!ans.retained&&ans.rounds==0);return;}\n\
    \        int best=99;char t='a';for(char c:S(\"abc\")){int v=rounds(rounds,s,c);if(v<best){best=v;t=c;}}\n\
    \        assert(ans.retained&&*ans.retained==t&&ans.rounds==std::size_t(best));++tests;});\n\
    }\nstatic void numeric(){\n    words(\"017\",7,[](const S&s){if(s.empty())return;U\
    \ total=0;for(unsigned m=0;m<(1u<<(s.size()-1));++m){U cur=0,sum=0;\n        \
    \    for(std::size_t j=0;j<s.size();++j){cur=10*cur+s[j]-'0';if(j+1==s.size()||(m>>j&1)){sum+=cur;cur=0;}}total+=sum;}\n\
    \        assert(sum_all_plus_insertions_exact(s)==std::to_string(total));++tests;for(auto\
    \ mod:{1u,7u,998244353u,4294967295u}){assert(sum_all_plus_insertions_mod(s,mod)==total%mod);++tests;}\n\
    \    });\n    words(\"ab\",4,[](const S&s){if(s.empty())return;S t=s;while(t.size()<500){S\
    \ y=t;std::rotate(y.begin(),y.end()-1,y.end());t+=y;}\n        for(std::size_t\
    \ i=0;i<t.size();++i){assert(t[i]==rotated_append_tape_byte(s,i+1));++tests;}});\n\
    \    assert(rotated_append_tape_byte(\"z\",~U(0))=='z');\n}\nint main(){buses();cols();stack();numeric();std::cout<<tests<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordTrainAndFrontier.hpp
  - daily/string/PrefixFunction.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: tests/sequence_text2_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_10.cpp
- /library/tests/sequence_text2_10.cpp.html
title: tests/sequence_text2_10.cpp
---
