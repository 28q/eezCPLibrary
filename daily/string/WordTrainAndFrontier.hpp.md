---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/SignedDecimalInteger.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u591A\u500D\u9577\u6574\u6570"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_10.cpp
    title: tests/sequence_text2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_10_samples.cpp
    title: tests/sequence_text2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordTrainAndFrontier.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordTrainAndFrontier.hpp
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
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordTrainAndFrontier.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordTrainAndFrontier.hpp.html\n\
    #include \"PrefixFunction.hpp\"\n#include \"../math/SignedDecimalInteger.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <deque>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <set>\n#include <stdexcept>\n#include <string>\n#include\
    \ <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Each word index at most once; each nonempty witnessing common suffix at\
    \ most once.\ninline std::size_t most_words_with_distinct_rhymes(const std::vector<std::string>&\
    \ words){\n    struct Node{std::size_t parent=0,available=0;std::map<unsigned\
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
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  - daily/math/SignedDecimalInteger.hpp
  isVerificationFile: false
  path: daily/string/WordTrainAndFrontier.hpp
  requiredBy:
  - tests/sequence_text2_10_samples.cpp
  - tests/sequence_text2_10.cpp
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordTrainAndFrontier.hpp
layout: document
title: "\u5404\u6587\u5B57\u3092\u9023\u7D9A\u533A\u9593\u306B\u3059\u308B\u9023\u7D50\
  \u30FB\u8F9E\u66F8\u9806\u69CB\u6210\u30FB\u4E21\u7AEF\u633F\u5165"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-distinct-rhyming-suffix-matching"></a>

## 相異なる非空共通接尾辞を割り当てる文字列の最大ペア数

文字列群の一部の添字を、互いに添字が重ならないペアに分ける。各ペアに両文字列に共通の非空接尾辞を一つ割り当て、ペア間の指定接尾辞も互いに異ならせる。選択する文字列数を最大化する。

- **API:** `most_words_with_distinct_rhymes(words)`。同じ綴りも別添字として扱う。空語は使えない。
- **根拠:** 逆向きトライで深い接尾辞から処理し、各非根節点で残りが2つ以上なら1ペアを作る。そのペアを見送って祖先へ余分な2語を渡しても、各祖先で残数差は2か0で、追加の1ペアを作った時点で差は消える。深いところを先に採って最適。
- **計算量:** 語数 $M$・総長 $T$、バイト集合で $O(T+M)$ 時間、$O(T+1)$ 空間。

<a id="text-single-run-letter-train"></a>

## 文字列のブロック順変更で各文字の出現を連続区間にする構成

入力の文字列を壊さずに全て1回ずつ任意順で連結する。各文字の全出現が一つの連続区間をなす並べ替えを求める。

- **API:** `single_run_word_train(blocks)`。空語片可。結果は0始まりの添字列。
- **根拠:** 語片内のランが同字を再訪すれば不可能。異なる両端を持つ片は始字から終字への有向辺、内部字はその片に独占される。各字の入出辺は高々1個で、閉路は不可能。残る道をたどり各接続点に単文字片を挟めば全条件を満たす。
- **計算量:** 語数 $M$、総長 $T$ として $O(T+256M)$ 時間、$O(T+M+256)$ 空間。

<a id="text-greatest-online-deque-word"></a>

## 一文字ずつ前か後ろに付けて最大語を作る

文字列に対し、左から1文字ずつ取り、それまでの列の先頭か末尾に付けて得られる辞書順最大語を求める。

- **API:** `greatest_front_back_insertion_word(s)`。符号なしバイト順。元の読み順は変えない。
- **根拠:** 固定長の2候補の順序は同じ文字を前・後ろに付けても保たれるので、各段の最大語だけを持つ。その先頭は既出最大文字であり、新文字がそれ以上なら先頭へ、小さければ末尾へ置くのが有利。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-missing-column-alphabet-word"></a>

## 位置別使用文字制約付きの辞書にない辞書順最小文字列

非空の等長語辞書に対し、第i文字に辞書第i列に現れる文字のみを使い、辞書に含まれない辞書順最小の語を求める。

- **API:** `first_missing_column_word(observed)`。空辞書は nullopt。バイト順は符号なし。
- **根拠:** 各列の相異なる既出文字を昇順にし、直積を桁上がり順に1個ずつ生成する。初めて未掲載に当たるまでの成功照合は掲載語数以下なので、直積を作り切る必要はない。
- **計算量:** 辞書サイズ $M$、語長 $L$ で $O((M+1)(L+1)\log(M+2))$ 時間、バイト集合固定で $O((M+1)(L+1))$ 空間。

<a id="text-lex-interval-forbidden-factor-count"></a>

## 辞書順区間から禁止語を含まない列を数える

等長の英小文字列の下限・上限と禁止語に対し、辞書順閉区間内で禁止語が連続出現しない語の個数を求める。

- **API:** `count_pattern_free_lex_interval(low,high,forbidden)`。空の禁止語は全ての語で出現するため0。下限が上限を超えると invalid_argument。
- **根拠:** KMPで末尾と一致する禁止語接頭辞長を状態にし、禁止語が完成する遷移を除く。下限・上限にまだ一致するかを各1ビットで並行管理する。
- **計算量:** 長さ $N$・非空禁止語長 $M$ で $O(26M(N+1))$ 時間、$O(26M)$ 空間。

<a id="text-fixed-length-letter-quota-subsequence"></a>

## 特定文字の最低個数を満たす固定長最小部分列

文字列・抽出長・注目文字と最低個数に対し、注目文字を必要数以上含む固定長部分列の辞書順最小値を求める。

- **API:** `smallest_subsequence_with_quota(s,length,symbol,required)`。符号なしバイト順。required=0 可。
- **根拠:** 小さい文字を見るたび、残り長と注目文字供給が足りる限り大きな末尾を捨てる。非注目文字を積む際は残り必須数の枠を確保する。これら以外の交換不能な末尾を捨てれば完成条件を壊すため、貪欲が辞書順最小。
- **計算量:** $O(N)$ 時間、出力を含め $O(K)$ 空間。

<a id="text-delete-into-distinct-adjacent-pairs"></a>

## 各二文字組を異字にして最多のペアを残す

文字列に対し、位置を削除して偶数長にし、第1・2文字、第3・4文字のように区切った各組が異字となる最長部分列を求める。

- **API:** `longest_unequal_adjacent_pairs(s)`。空列可。異なるペアの境界では同じ文字も許す。
- **根拠:** 最も早い開始文字を残し、それと違う文字を最初に見つけた時点で1組を閉じる。それより早く最初の有効組を閉じることはできず、残りを最長に保てる。最後の未完成1文字は落とす。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-independent-round-uniform-erasure"></a>

## 重ならない非隣接位置の同時削除による等値化の最小回数

文字列の隣接しない添字を複数選び、その文字を同時に削除する。非空の同値列にする最少操作回数を求める。

- **API:** `min_independent_delete_rounds(s)`。各回後に列は詰まる。同率なら最小の符号なしバイトを選ぶ。
- **根拠:** 残す文字を固定するとその出現は全部残してよい。間の不要ラン長 $g$ は1回で少なくとも $\lfloor g/2\rfloor$ 残り、交互に消せば達成できる。最長ギャップのビット長だけの日数で全ランを並行処理できる。
- **計算量:** 出現文字種数 $A$ で $O(AN+256)$ 時間、$O(256)$ 空間。

<a id="text-sum-all-decimal-plus-placements"></a>

## 桁の隙間に加号を置く全式の値の総和

非空の十進桁列に対し、隙間ごとに加号を入れるか選んで作る全ての式について、値の総和を求める。

- **API:** `sum_all_plus_insertions_exact(s); sum_all_plus_insertions_mod(s,mod=998244353)`。先頭0の項も表記位置で区別する。法は正のuint32。
- **根拠:** 個数 $C$、式値総和 $S$、末項の総和 $L$ を持つ。新桁 $d$ を独立の項にする場合と末項に連結する場合を足すと、新値は $2S+9L+2Cd$、末項は $10L+2Cd$、個数は $2C$。
- **計算量:** 法版は $O(N)$ 時間・$O(1)$ 空間。正確版は定数倍の多倍長演算のみで $O(N^2)$ 桁時間・$O(N)$ 桁空間。

<a id="text-rotated-copy-tape-probe"></a>

## S→S+right_rotate(S,1) の反復による指定位置の文字

非空初期列に対し、現在の列を右に1つ巡回シフトした列を末尾に連結する操作を無限に繰り返す。1始まりの指定位置の文字を求める。

- **API:** `rotated_append_tape_byte(seed,k)`。位置は正の uint64。全展開長を整数に保存しない。
- **根拠:** 2倍区間の後半の第1字は前半末尾、それ以降の第j字は前半の第j−1字へ写る。倍化段を1つずつ戻せば初期語の位置になる。長さが位置より大きくなる直前で停止するため、境界近くでも倍の計算をあふれさせない。
- **計算量:** $O(\log(K+1))$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordTrainAndFrontier.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(most_words_with_distinct_rhymes({"CAT","HAT","BAT","SAT"})==4);
    auto train=single_run_word_train({"aa","ab","bc"}); assert(train && train->size()==3);
    assert(greatest_front_back_insertion_word("CAB")=="CAB");
    assert(first_missing_column_word({"ab","ba"})=="aa");
    assert(count_pattern_free_lex_interval("aa","az","b")==25);
    assert(smallest_subsequence_with_quota("leet",3,'e',1)=="eet");
    assert(longest_unequal_adjacent_pairs("aabcc")=="ab");
    assert(min_independent_delete_rounds("abca").rounds==2);
    assert(sum_all_plus_insertions_exact("125")=="176" && sum_all_plus_insertions_mod("125",7)==1);
    assert(rotated_append_tape_byte("abc",4)=='c');
}
~~~
