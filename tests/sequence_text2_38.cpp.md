---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
    title: "\u8F9E\u66F8\u306B\u3088\u308B\u7BC4\u56F2\u7DE8\u96C6\u30FB\u93E1\u533A\
      \u9593\u306E\u4E00\u62EC\u53CD\u8EE2\u30FB\u8A9E\u306E\u4E8C\u5206\u62BD\u51FA"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <algorithm>\n\
    #line 7 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <cstdint>\n\
    #line 9 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include <optional>\n\
    #include <span>\n#line 12 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\
    \n#include <string>\n#line 16 \"daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\
    \nnamespace eez::daily {\n// A fixed contest format, not an HTML renderer or sanitizer.\n\
    inline std::string decode_six_named_byte_references(std::string_view text){\n\
    \    constexpr std::array<std::string_view,6> source{\"&quot;\",\"&apos;\",\"\
    &amp;\",\"&gt;\",\"&lt;\",\"&frasl;\"};\n    constexpr char dest[6]={char(34),char(39),'&','>','<','/'};\n\
    \    std::string result;result.reserve(text.size());\n    for(std::size_t i=0;i<text.size();){\n\
    \        bool match=false;\n        if(text[i]=='&'){\n            for(std::size_t\
    \ j=0;j<source.size();++j){\n                if(text.substr(i,source[j].size())==source[j]){result+=dest[j];i+=source[j].size();match=true;break;}\n\
    \            }\n        }\n        if(!match)result+=text[i++];\n    }\n    return\
    \ result;\n}\n\ninline std::string advance_leftmost_lucky_digit_rewrite(std::string\
    \ s,std::uint64_t k){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw\
    \ std::invalid_argument(\"decimal\");\n    for(std::size_t i=0;k&&i+1<s.size();++i){if(s[i]!='4'||s[i+1]!='7')continue;bool\
    \ even=i%2==0;\n        bool loop=even?(i+2<s.size()&&s[i+2]=='7'):(i&&s[i-1]=='4');if(!loop||k%2)s[even?i+1:i]=even?'4':'7';if(loop)break;--k;\n\
    \    }return s;\n}\ninline std::pair<std::size_t,std::size_t> longest_vowel_limited_factor_count(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw\
    \ std::length_error(\"score\");\n    std::vector<std::int64_t> sum{0};std::vector<std::size_t>\
    \ lows{0};for(char c:s){if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')))throw std::invalid_argument(\"\
    ASCII letters\");\n        bool vowel=std::string_view(\"aeiouAEIOU\").find(c)!=s.npos;sum.push_back(sum.back()+(vowel?-1:2));if(sum.back()<sum[lows.back()])lows.push_back(sum.size()-1);}\n\
    \    std::size_t best=0;for(auto r=sum.size();r-->0;){while(!lows.empty()&&sum[lows.back()]<=sum[r]){auto\
    \ i=lows.back();if(i<=r)best=std::max(best,r-i);lows.pop_back();}}\n    std::size_t\
    \ count=0;if(best)for(auto r=best;r<sum.size();++r)count+=sum[r]>=sum[r-best];return\
    \ {best,count};\n}\ninline std::string recolor_original_forbidden_letter_coverage(std::string\
    \ s,const std::vector<std::string>& patterns,char preferred){\n    auto lower=[](char\
    \ c)->char{if(c>='a'&&c<='z')return c;if(c>='A'&&c<='Z')return char(c-'A'+'a');throw\
    \ std::invalid_argument(\"ASCII word\");};\n    preferred=lower(preferred);auto\
    \ words=patterns;for(auto& w:words){if(w.empty())throw std::invalid_argument(\"\
    nonempty patterns\");for(char& c:w)c=lower(c);}\n    AhoCorasick ac(words);std::vector<std::size_t>\
    \ lens(ac.states());for(std::size_t j=0;j<words.size();++j){auto v=ac.terminal_state(j);lens[v]=words[j].size();}\n\
    \    for(int v:ac.bfs_order())lens[v]=std::max(lens[v],lens[ac.failure(v)]);\n\
    \    std::vector<std::size_t> reach(s.size());int v=0;for(std::size_t i=0;i<s.size();++i){v=ac.advance(v,lower(s[i]));auto\
    \ len=lens[v];if(len){auto l=i+1-len;reach[l]=std::max(reach[l],i+1);}}\n    std::size_t\
    \ end=0;for(std::size_t i=0;i<s.size();++i){end=std::max(end,reach[i]);if(i>=end)continue;auto\
    \ x=lower(s[i])==preferred?(preferred=='a'?'b':'a'):preferred;s[i]=s[i]>='a'?x:char(x-'a'+'A');}return\
    \ s;\n}\nstruct TwoFactorSpelling{std::size_t l1,r1,l2,r2;};\ninline std::optional<TwoFactorSpelling>\
    \ spell_word_by_two_ordered_disjoint_factors(std::string_view text,std::string_view\
    \ word){\n    auto m=word.size(),n=text.size();if(m<2||m>n)return {};\n    auto\
    \ earliest=[](std::string_view t,std::string_view p){auto fail=prefix_function(p);std::vector<std::size_t>\
    \ first(p.size()+1,t.size()+1);std::size_t k=0;\n        for(std::size_t i=0;i<t.size();++i){while(k&&t[i]!=p[k])k=fail[k-1];if(t[i]==p[k])++k;if(k)first[k]=std::min(first[k],i+1);if(k==p.size())k=fail[k-1];}return\
    \ first;};\n    auto left=earliest(text,word);std::string a(text.rbegin(),text.rend()),b(word.rbegin(),word.rend());auto\
    \ rev=earliest(a,b);\n    for(std::size_t k=1;k<m;++k)if(left[k]<=n&&rev[m-k]<=n-left[k]){auto\
    \ l=n-rev[m-k];return TwoFactorSpelling{left[k]-k,left[k],l,l+m-k};}\n    return\
    \ {};\n}\ninline std::pair<std::size_t,std::size_t> longest_factor_avoiding_all_dictionary_literals(std::string_view\
    \ s,const std::vector<std::string>& patterns){\n    struct Byte{unsigned operator()(char\
    \ c)const{return static_cast<unsigned char>(c);}};\n    for(auto& w:patterns)if(w.empty())throw\
    \ std::invalid_argument(\"nonempty forbidden literals\");\n    AhoCorasick<256,Byte>\
    \ ac(patterns);std::vector<std::size_t> lens(ac.states(),s.npos);for(std::size_t\
    \ j=0;j<patterns.size();++j)lens[ac.terminal_state(j)]=patterns[j].size();\n \
    \   for(int v:ac.bfs_order())lens[v]=std::min(lens[v],lens[ac.failure(v)]);\n\
    \    std::size_t l=0;std::pair<std::size_t,std::size_t> best{};int v=0;for(std::size_t\
    \ i=0;i<s.size();++i){v=ac.advance(v,s[i]);if(lens[v]<=i+1)l=std::max(l,i+2-lens[v]);\n\
    \        if(i+1-l>best.second-best.first)best={l,i+1};}return best;\n}\ninline\
    \ std::optional<std::pair<std::size_t,std::size_t>> all_single_erase_positions_for_target(std::string_view\
    \ word,std::string_view target){\n    if(word.empty()||word.size()-1!=target.size())return\
    \ {};\n    std::size_t pref=0,suf=0;while(pref<target.size()&&word[pref]==target[pref])++pref;while(suf<target.size()&&word[word.size()-1-suf]==target[target.size()-1-suf])++suf;\n\
    \    auto lo=target.size()-suf;if(lo>pref)return {};return std::pair{lo,pref+1};\n\
    }\ninline std::optional<std::vector<std::string>> maximin_equal_length_palindrome_collection(std::string_view\
    \ s,std::size_t k){\n    if(!k)throw std::invalid_argument(\"positive word count\"\
    );\n    if(k>s.size())return {};\n    std::array<std::size_t,256> f{};for(unsigned\
    \ char c:s)++f[c];std::size_t pairs=0;for(auto v:f)pairs+=v/2;auto h=pairs/k;bool\
    \ center=(s.size()-2*h*k>=k);\n    std::vector<std::string> out(k);unsigned c=0;for(auto&\
    \ w:out)for(std::size_t j=0;j<h;++j){while(f[c]<2)++c;w+=char(c);f[c]-=2;}\n \
    \   c=0;for(auto& w:out){auto left=w;if(center){while(!f[c])++c;w+=char(c);--f[c];}w.append(left.rbegin(),left.rend());}return\
    \ out;\n}\ninline std::optional<std::string> greatest_even_decimal_by_one_swap(std::string\
    \ s){\n    if(s.empty()||s.front()=='0'||s.find_first_not_of(\"0123456789\")!=s.npos||(s.back()-'0')%2==0)throw\
    \ std::invalid_argument(\"canonical positive odd decimal\");\n    std::size_t\
    \ p=s.size();for(std::size_t i=0;i+1<s.size();++i)if((s[i]-'0')%2==0){p=i;if(s[i]<s.back())break;}\n\
    \    if(p==s.size())return {};\n    std::swap(s[p],s.back());return s;\n}\ninline\
    \ std::vector<std::uint64_t> factor_diversity_histogram(std::string_view s){\n\
    \    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    64-bit histogram\");\n    std::array<std::size_t,256> last{};std::vector<unsigned\
    \ char> recency;std::vector<std::uint64_t> out(1);\n    for(std::size_t r=0;r<s.size();++r){auto\
    \ c=static_cast<unsigned char>(s[r]);auto it=std::find(recency.begin(),recency.end(),c);if(it!=recency.end())recency.erase(it);else\
    \ out.push_back(0);recency.insert(recency.begin(),c);last[c]=r+1;\n        for(std::size_t\
    \ j=0;j<recency.size();++j)out[j+1]+=last[recency[j]]-(j+1<recency.size()?last[recency[j+1]]:0);}\n\
    \    return out;\n}\ninline std::string apply_concentric_interval_reversals(std::string\
    \ s,std::span<const std::size_t> lefts){\n    auto h=s.size()/2;std::vector<bool>\
    \ flip(h+1);for(auto l:lefts){if(l>h)throw std::out_of_range(\"left endpoint beyond\
    \ center\");flip[l]=!flip[l];}\n    bool parity=false;for(std::size_t i=0;i<h;++i){parity^=flip[i];if(parity)std::swap(s[i],s[s.size()-i-1]);}return\
    \ s;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_38.cpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void basic(){\n    words(\"047\",7,[](S\
    \ s){auto w=s;for(int k=0;k<=22;++k){assert(w==advance_leftmost_lucky_digit_rewrite(s,k));auto\
    \ l=w.find(\"47\");if(l!=w.npos)w.replace(l,2,l%2?\"77\":\"44\");++checks;}});\n\
    \    words(\"aYB\",7,[](S s){Z best=0,count=0;for(Z l=0;l<s.size();++l){int vowels=0,other=0;for(auto\
    \ r=l;r<s.size();++r){if(s[r]=='a')++vowels;else ++other;if(vowels<=other*2){Z\
    \ length=r+1-l;if(length>best){best=length;count=0;}if(length==best)++count;}}}\n\
    \        assert(longest_vowel_limited_factor_count(s)==std::make_pair(best,count));++checks;});\n\
    \    std::mt19937 g(398);for(int z=0;z<1200;++z){std::vector<S> rules(g()%5);S\
    \ text;auto make=[&](int n){S w;while(n--)w+=\"aAbBcC\"[g()%6];return w;};text=make(g()%10);for(auto&\
    \ w:rules)w=make(1+g()%4);auto lower=[](S w){for(char& c:w)if(c<'a')c=char(c+'a'-'A');return\
    \ w;};\n        char preferred=char('a'+g()%3);auto flat=lower(text);std::vector<bool>paint(text.size());for(auto\
    \ p:rules){p=lower(p);for(Z i=0;i<text.size();++i)if(flat.substr(i,p.size())==p)for(Z\
    \ j=i;j<i+p.size();++j)paint[j]=true;}\n        auto expected=text;for(Z i=0;i<text.size();++i)if(paint[i]){std::pair<int,char>best{1,'z'};for(char\
    \ c='a';c<='z';++c)if(c!=flat[i])best=std::min(best,{c!=preferred,c});expected[i]=(text[i]<'a'?char(best.second+'A'-'a'):best.second);}\n\
    \        assert(recolor_original_forbidden_letter_coverage(text,rules,preferred)==expected);Z\
    \ best=0;for(Z l=0;l<=text.size();++l)for(auto r=l;r<=text.size();++r){auto w=text.substr(l,r-l);bool\
    \ ok=true;for(auto& p:rules)if(w.find(p)!=w.npos)ok=false;if(ok)best=std::max(best,r-l);}\n\
    \        auto [l,r]=longest_factor_avoiding_all_dictionary_literals(text,rules);assert(r-l==best);for(auto&\
    \ p:rules)assert(text.substr(l,r-l).find(p)==text.npos);checks+=2;}\n    words(\"\
    ab\",7,[](S s){std::set<S> fit;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)for(auto\
    \ x=r;x<s.size();++x)for(auto y=x+1;y<=s.size();++y)fit.insert(s.substr(l,r-l)+s.substr(x,y-x));\n\
    \        words(\"ab\",5,[&](S w){auto p=spell_word_by_two_ordered_disjoint_factors(s,w);assert(bool(p)==fit.contains(w));if(p)assert(p->l1<p->r1&&p->r1<=p->l2&&p->l2<p->r2&&p->r2<=s.size()&&s.substr(p->l1,p->r1-p->l1)+s.substr(p->l2,p->r2-p->l2)==w);\n\
    \            std::vector<Z> test;for(Z i=0;i<s.size();++i)if(s.substr(0,i)+s.substr(i+1)==w)test.push_back(i);auto\
    \ pos=all_single_erase_positions_for_target(s,w);assert(bool(pos)==!test.empty());if(pos)assert(pos->second-pos->first==test.size()&&pos->first==test.front());checks+=2;});});\n\
    }\nstatic void second(){\n    for(int a=0;a<=7;++a)for(int b=0;a+b<=7;++b)for(int\
    \ c=0;a+b+c<=7;++c){S s=S(a,'a')+S(b,'b')+S(c,'c');for(int k=1;k<=4;++k){std::vector<std::array<int,3>>\
    \ bags(k);int best=0;auto rec=[&](auto&& self,Z i)->void{\n            if(i==s.size()){int\
    \ h=100;for(auto f:bags){int n=f[0]+f[1]+f[2],odd=f[0]%2+f[1]%2+f[2]%2;h=std::min(h,n-std::max(0,odd-1));}best=std::max(h,best);return;}\n\
    \            for(int b0=0;b0<k;++b0){++bags[b0][s[i]-'a'];self(self,i+1);--bags[b0][s[i]-'a'];}};rec(rec,0);auto\
    \ p=maximin_equal_length_palindrome_collection(s,k);\n            assert(bool(p)==(best>0));if(p){auto\
    \ rest=s;assert(int(p->size())==k);for(auto& w:*p){assert(int(w.size())==best&&std::equal(w.begin(),w.end(),w.rbegin()));for(char\
    \ x:w){auto at=rest.find(x);assert(at!=rest.npos);rest.erase(at,1);}}}++checks;}}\n\
    \    words(\"0136\",6,[](S s){if(s.empty()||s.front()=='0'||(s.back()-'0')%2==0)return;std::optional<S>best;for(Z\
    \ i=0;i<s.size();++i)for(Z j=0;j<i;++j){auto t=s;std::swap(t[i],t[j]);if(t[0]!='0'&&(t.back()-'0')%2==0&&(!best||t>*best))best=t;}assert(greatest_even_decimal_by_one_swap(s)==best);++checks;});\n\
    \    words(\"abc\",7,[](S s){std::vector<std::uint64_t> out(1+std::set<char>(s.begin(),s.end()).size());for(Z\
    \ i=0;i<s.size();++i){std::set<char>k;for(auto j=i;j<s.size();++j){k.insert(s[j]);++out[k.size()];}}\n\
    \        assert(factor_diversity_histogram(s)==out);++checks;});\n    std::mt19937\
    \ g(202);for(int it=0;it<3000;++it){int n=g()%40,k=g()%20;S s;for(int j=0;j<n;++j)s+=char('a'+g()%26);auto\
    \ w=s;std::vector<Z> a(k);for(auto& l:a){l=g()%(n/2+1);std::reverse(w.begin()+l,w.end()-l);}assert(apply_concentric_interval_reversals(s,a)==w);++checks;}\n\
    }\nstatic void entity_oracle(){\n    const std::map<S,S> names={ {S(\"quot\"),S(1,char(34))},{S(\"\
    apos\"),S(1,char(39))},{\"amp\",\"&\"},{\"gt\",\">\"},{\"lt\",\"<\"},{\"frasl\"\
    ,\"/\"} };\n    std::vector<S> atoms={\"&\",\";\",\"&Amp;\",\"&amp\",\"&amp;lt;\"\
    ,\"&#34;\",\"a\",S(1,char(0)),S(1,char(255))};\n    for(auto& [name,out]:names){(void)out;atoms.push_back(\"\
    &\"+name+\";\");}\n    for(auto& a:atoms){for(auto& b:atoms){for(auto& c:atoms){\n\
    \        S s=a+b+c,expected;\n        for(std::size_t i=0;i<s.size();){\n    \
    \        if(s[i]=='&'){auto end=s.find(';',i+1);if(end!=S::npos){auto it=names.find(s.substr(i+1,end-i-1));if(it!=names.end()){expected+=it->second;i=end+1;continue;}}}\n\
    \            expected+=s[i++];\n        }\n        assert(decode_six_named_byte_references(s)==expected);++checks;\n\
    \    }}}\n}\nint main(){entity_oracle();basic();second();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <map>\n#include <random>\n#include\
    \ <set>\nusing namespace eez::daily;using S=std::string;using Z=std::size_t;static\
    \ Z checks;\ntemplate<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char\
    \ c:abc)words(abc,n-1,f,w+c);}\nstatic void basic(){\n    words(\"047\",7,[](S\
    \ s){auto w=s;for(int k=0;k<=22;++k){assert(w==advance_leftmost_lucky_digit_rewrite(s,k));auto\
    \ l=w.find(\"47\");if(l!=w.npos)w.replace(l,2,l%2?\"77\":\"44\");++checks;}});\n\
    \    words(\"aYB\",7,[](S s){Z best=0,count=0;for(Z l=0;l<s.size();++l){int vowels=0,other=0;for(auto\
    \ r=l;r<s.size();++r){if(s[r]=='a')++vowels;else ++other;if(vowels<=other*2){Z\
    \ length=r+1-l;if(length>best){best=length;count=0;}if(length==best)++count;}}}\n\
    \        assert(longest_vowel_limited_factor_count(s)==std::make_pair(best,count));++checks;});\n\
    \    std::mt19937 g(398);for(int z=0;z<1200;++z){std::vector<S> rules(g()%5);S\
    \ text;auto make=[&](int n){S w;while(n--)w+=\"aAbBcC\"[g()%6];return w;};text=make(g()%10);for(auto&\
    \ w:rules)w=make(1+g()%4);auto lower=[](S w){for(char& c:w)if(c<'a')c=char(c+'a'-'A');return\
    \ w;};\n        char preferred=char('a'+g()%3);auto flat=lower(text);std::vector<bool>paint(text.size());for(auto\
    \ p:rules){p=lower(p);for(Z i=0;i<text.size();++i)if(flat.substr(i,p.size())==p)for(Z\
    \ j=i;j<i+p.size();++j)paint[j]=true;}\n        auto expected=text;for(Z i=0;i<text.size();++i)if(paint[i]){std::pair<int,char>best{1,'z'};for(char\
    \ c='a';c<='z';++c)if(c!=flat[i])best=std::min(best,{c!=preferred,c});expected[i]=(text[i]<'a'?char(best.second+'A'-'a'):best.second);}\n\
    \        assert(recolor_original_forbidden_letter_coverage(text,rules,preferred)==expected);Z\
    \ best=0;for(Z l=0;l<=text.size();++l)for(auto r=l;r<=text.size();++r){auto w=text.substr(l,r-l);bool\
    \ ok=true;for(auto& p:rules)if(w.find(p)!=w.npos)ok=false;if(ok)best=std::max(best,r-l);}\n\
    \        auto [l,r]=longest_factor_avoiding_all_dictionary_literals(text,rules);assert(r-l==best);for(auto&\
    \ p:rules)assert(text.substr(l,r-l).find(p)==text.npos);checks+=2;}\n    words(\"\
    ab\",7,[](S s){std::set<S> fit;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)for(auto\
    \ x=r;x<s.size();++x)for(auto y=x+1;y<=s.size();++y)fit.insert(s.substr(l,r-l)+s.substr(x,y-x));\n\
    \        words(\"ab\",5,[&](S w){auto p=spell_word_by_two_ordered_disjoint_factors(s,w);assert(bool(p)==fit.contains(w));if(p)assert(p->l1<p->r1&&p->r1<=p->l2&&p->l2<p->r2&&p->r2<=s.size()&&s.substr(p->l1,p->r1-p->l1)+s.substr(p->l2,p->r2-p->l2)==w);\n\
    \            std::vector<Z> test;for(Z i=0;i<s.size();++i)if(s.substr(0,i)+s.substr(i+1)==w)test.push_back(i);auto\
    \ pos=all_single_erase_positions_for_target(s,w);assert(bool(pos)==!test.empty());if(pos)assert(pos->second-pos->first==test.size()&&pos->first==test.front());checks+=2;});});\n\
    }\nstatic void second(){\n    for(int a=0;a<=7;++a)for(int b=0;a+b<=7;++b)for(int\
    \ c=0;a+b+c<=7;++c){S s=S(a,'a')+S(b,'b')+S(c,'c');for(int k=1;k<=4;++k){std::vector<std::array<int,3>>\
    \ bags(k);int best=0;auto rec=[&](auto&& self,Z i)->void{\n            if(i==s.size()){int\
    \ h=100;for(auto f:bags){int n=f[0]+f[1]+f[2],odd=f[0]%2+f[1]%2+f[2]%2;h=std::min(h,n-std::max(0,odd-1));}best=std::max(h,best);return;}\n\
    \            for(int b0=0;b0<k;++b0){++bags[b0][s[i]-'a'];self(self,i+1);--bags[b0][s[i]-'a'];}};rec(rec,0);auto\
    \ p=maximin_equal_length_palindrome_collection(s,k);\n            assert(bool(p)==(best>0));if(p){auto\
    \ rest=s;assert(int(p->size())==k);for(auto& w:*p){assert(int(w.size())==best&&std::equal(w.begin(),w.end(),w.rbegin()));for(char\
    \ x:w){auto at=rest.find(x);assert(at!=rest.npos);rest.erase(at,1);}}}++checks;}}\n\
    \    words(\"0136\",6,[](S s){if(s.empty()||s.front()=='0'||(s.back()-'0')%2==0)return;std::optional<S>best;for(Z\
    \ i=0;i<s.size();++i)for(Z j=0;j<i;++j){auto t=s;std::swap(t[i],t[j]);if(t[0]!='0'&&(t.back()-'0')%2==0&&(!best||t>*best))best=t;}assert(greatest_even_decimal_by_one_swap(s)==best);++checks;});\n\
    \    words(\"abc\",7,[](S s){std::vector<std::uint64_t> out(1+std::set<char>(s.begin(),s.end()).size());for(Z\
    \ i=0;i<s.size();++i){std::set<char>k;for(auto j=i;j<s.size();++j){k.insert(s[j]);++out[k.size()];}}\n\
    \        assert(factor_diversity_histogram(s)==out);++checks;});\n    std::mt19937\
    \ g(202);for(int it=0;it<3000;++it){int n=g()%40,k=g()%20;S s;for(int j=0;j<n;++j)s+=char('a'+g()%26);auto\
    \ w=s;std::vector<Z> a(k);for(auto& l:a){l=g()%(n/2+1);std::reverse(w.begin()+l,w.end()-l);}assert(apply_concentric_interval_reversals(s,a)==w);++checks;}\n\
    }\nstatic void entity_oracle(){\n    const std::map<S,S> names={ {S(\"quot\"),S(1,char(34))},{S(\"\
    apos\"),S(1,char(39))},{\"amp\",\"&\"},{\"gt\",\">\"},{\"lt\",\"<\"},{\"frasl\"\
    ,\"/\"} };\n    std::vector<S> atoms={\"&\",\";\",\"&Amp;\",\"&amp\",\"&amp;lt;\"\
    ,\"&#34;\",\"a\",S(1,char(0)),S(1,char(255))};\n    for(auto& [name,out]:names){(void)out;atoms.push_back(\"\
    &\"+name+\";\");}\n    for(auto& a:atoms){for(auto& b:atoms){for(auto& c:atoms){\n\
    \        S s=a+b+c,expected;\n        for(std::size_t i=0;i<s.size();){\n    \
    \        if(s[i]=='&'){auto end=s.find(';',i+1);if(end!=S::npos){auto it=names.find(s.substr(i+1,end-i-1));if(it!=names.end()){expected+=it->second;i=end+1;continue;}}}\n\
    \            expected+=s[i++];\n        }\n        assert(decode_six_named_byte_references(s)==expected);++checks;\n\
    \    }}}\n}\nint main(){entity_oracle();basic();second();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_38.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:49:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_38.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_38.cpp
- /library/tests/sequence_text2_38.cpp.html
title: tests/sequence_text2_38.cpp
---
