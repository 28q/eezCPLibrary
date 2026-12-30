---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/WordPrefixesAndCopyEdits.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u306E\u8FFD\u8A18\u30FB\u533A\u9593\u30BD\
      \u30FC\u30C8\u30FB\u6587\u5B57\u5217\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordPrefixesAndCopyEdits.hpp.html\n\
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
    #line 5 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\n#include <algorithm>\n\
    #line 8 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\n#include <cstdint>\n#include\
    \ <deque>\n#line 12 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\n#include <optional>\n\
    #include <set>\n#line 15 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\n#include\
    \ <string>\n#line 19 \"daily/string/WordPrefixesAndCopyEdits.hpp\"\nnamespace\
    \ eez::daily {\ninline std::optional<char> nested_least_deletions_tape_letter(std::string_view\
    \ s,std::uint64_t pos){\n    auto n=s.size(),w=n;while(w&&pos>=w){pos-=w;--w;}if(!w)return\
    \ {};\n    auto remove=n-w;std::string st;for(char c:s){while(remove&&!st.empty()&&static_cast<unsigned\
    \ char>(st.back())>static_cast<unsigned char>(c)){st.pop_back();--remove;}st+=c;}\n\
    \    return st[static_cast<std::size_t>(pos)];\n}\ninline std::size_t distinct_independently_sorted_binary_intervals(std::string_view\
    \ s,const std::vector<std::pair<std::size_t,std::size_t>>& q){\n    if(s.find_first_not_of(\"\
    01\")!=s.npos)throw std::invalid_argument(\"binary word required\");\n    auto\
    \ n=s.size();\n    std::vector<std::size_t> one(n+1,n),last(n+1,n);for(std::size_t\
    \ i=n;i-- >0;)one[i]=s[i]=='1'?i:one[i+1];for(std::size_t i=0;i<n;++i)last[i+1]=s[i]=='0'?i:last[i];\n\
    \    std::set<std::pair<std::size_t,std::size_t>> keys;for(auto [l,r]:q){if(l>r||r>n)throw\
    \ std::out_of_range(\"binary interval\");\n        auto a=one[l],b=last[r];if(a<r&&b<n&&a<b)keys.emplace(a,b);else\
    \ keys.emplace(n,n);}\n    return keys.size();\n}\nclass TemporaryPrefixExtensionIndex\
    \ {\n    std::string base_;std::vector<std::size_t> pi_;std::vector<std::array<std::size_t,26>>\
    \ jump_;\npublic:\n    explicit TemporaryPrefixExtensionIndex(std::string base):base_(std::move(base)),pi_(prefix_function(base_)),jump_(base_.size()){\n\
    \        if(base_.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\")!=base_.npos)throw\
    \ std::invalid_argument(\"lowercase base required\");\n        for(std::size_t\
    \ i=0;i<base_.size();++i)for(int c=0;c<26;++c)jump_[i][c]=base_[i]==char('a'+c)?i+1:i?jump_[pi_[i-1]][c]:0;}\n\
    \    std::vector<std::size_t> after(std::string_view t)const{\n        if(t.find_first_not_of(\"\
    abcdefghijklmnopqrstuvwxyz\")!=t.npos)throw std::invalid_argument(\"lowercase\
    \ query required\");\n        if(base_.empty())return prefix_function(t);\n  \
    \      auto n=base_.size();std::vector<std::size_t> added;added.reserve(t.size());auto\
    \ k=pi_.back();for(char c:t){\n            while(k>=n&&t[k-n]!=c)k=k==n?pi_.back():added[k-n-1];\n\
    \            k=k<n?jump_[k][c-'a']:k+1;added.push_back(k);}return added;}\n};\n\
    struct MultiplicityWindowRequest {std::string pattern;std::size_t copies;};\n\
    inline std::vector<std::optional<std::pair<std::size_t,std::size_t>>> minimum_windows_by_pattern_multiplicity(std::string_view\
    \ s,const std::vector<MultiplicityWindowRequest>& requests){\n    std::vector<std::string>\
    \ words;for(auto& q:requests){if(q.pattern.empty())throw std::invalid_argument(\"\
    nonempty query pattern\");words.push_back(q.pattern);}\n    AhoCorasick ac(words);std::vector<std::deque<std::size_t>>\
    \ last(words.size());std::vector<std::optional<std::pair<std::size_t,std::size_t>>>\
    \ best(words.size());\n    for(std::size_t i=0;i<requests.size();++i)if(!requests[i].copies)best[i]=std::pair<std::size_t,std::size_t>{0,0};\n\
    \    ac.for_each_match(s,[&](std::size_t id,std::size_t l,std::size_t r){auto\
    \ k=requests[id].copies;if(!k)return;auto& q=last[id];q.push_back(l);if(q.size()>k)q.pop_front();\n\
    \        if(q.size()==k&&(!best[id]||r-q.front()<best[id]->second-best[id]->first))best[id]=std::pair{q.front(),r};});\n\
    \    return best;\n}\nstruct MinimumQuotaReplacement {std::size_t changes;std::string\
    \ word;};\ninline MinimumQuotaReplacement least_word_with_target_histogram(std::string_view\
    \ s,std::array<std::size_t,256> want){\n    std::size_t left=s.size();for(auto\
    \ x:want){if(x>left)throw std::invalid_argument(\"histogram sum differs from source\
    \ length\");left-=x;}if(left)throw std::invalid_argument(\"histogram sum differs\
    \ from source length\");\n    std::array<std::size_t,256> have{};for(unsigned\
    \ char c:s)++have[c];std::size_t keep=0;for(std::size_t c=0;c<256;++c)keep+=std::min(have[c],want[c]);\n\
    \    MinimumQuotaReplacement out{s.size()-keep,{}};auto goal=keep;out.word.reserve(s.size());for(unsigned\
    \ char c:s){\n        keep-=have[c]<=want[c];--have[c];for(std::size_t d=0;d<256;++d)if(want[d]){\n\
    \            auto next_keep=keep-(want[d]<=have[d]);if(next_keep+std::size_t(c==d)!=goal)continue;\n\
    \            out.word+=static_cast<char>(d);--want[d];keep=goal=next_keep;break;}}\n\
    \    return out;\n}\nclass TernaryNoPalindromeReplacementIndex {\n    std::vector<std::array<std::size_t,6>>\
    \ pref_;\npublic:\n    explicit TernaryNoPalindromeReplacementIndex(std::string_view\
    \ s,std::string alphabet=\"abc\"):pref_(s.size()+1){\n        std::sort(alphabet.begin(),alphabet.end());if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||s.find_first_not_of(alphabet)!=s.npos)throw\
    \ std::invalid_argument(\"three-symbol alphabet required\");\n        int j=0;do{for(std::size_t\
    \ i=0;i<s.size();++i)pref_[i+1][j]=pref_[i][j]+(s[i]!=alphabet[i%3]);++j;}while(std::next_permutation(alphabet.begin(),alphabet.end()));}\n\
    \    std::size_t minimum(std::size_t l,std::size_t r)const{if(l>r||r>=pref_.size())throw\
    \ std::out_of_range(\"query range\");\n        auto best=r-l;for(int j=0;j<6;++j)best=std::min(best,pref_[r][j]-pref_[l][j]);return\
    \ best;}\n};\nstruct GlobalDemotionPlan {std::string result,operation_letters;};\n\
    inline GlobalDemotionPlan minimum_word_with_global_letter_demotions(std::string_view\
    \ s,std::size_t budget){\n    if(s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"lowercase word required\");\n    std::array<bool,26>\
    \ edge{};for(char c:s){int x=c-'a';while(x>0){if(!edge[x]){if(!budget)break;edge[x]=true;--budget;}--x;}}\n\
    \    GlobalDemotionPlan out{};for(int i=25;i>=1;--i)if(edge[i])out.operation_letters+=char('a'+i);\n\
    \    std::array<char,26> map{};map[0]='a';for(int i=1;i<26;++i)map[i]=edge[i]?map[i-1]:char('a'+i);for(char\
    \ c:s)out.result+=map[c-'a'];return out;\n}\ninline std::uint32_t chaotic_substring_interleaving_count(std::string_view\
    \ x,std::string_view y,std::uint32_t mod=998244353){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus\");\n    if(x.size()<y.size())std::swap(x,y);\n    using U=std::uint64_t;auto\
    \ m=y.size();std::vector<U> solo_y(m);for(std::size_t j=0;j<m;++j)solo_y[j]=j&&y[j]!=y[j-1]?(solo_y[j-1]+1)%mod:1%mod;\n\
    \    std::vector<U> a(m),b(m);U solo_x=0,ans=0;for(std::size_t i=0;i<x.size();++i){solo_x=i&&x[i]!=x[i-1]?(solo_x+1)%mod:1%mod;\n\
    \        U la=0,lb=0;for(std::size_t j=0;j<m;++j){\n            U aa=(i&&x[i]!=x[i-1]?a[j]:0)+(x[i]!=y[j]?b[j]+solo_y[j]:0);\n\
    \            U bb=(j&&y[j]!=y[j-1]?lb:0)+(x[i]!=y[j]?la+solo_x:0);\n         \
    \   a[j]=la=aa%mod;b[j]=lb=bb%mod;ans=(ans+la+lb)%mod;}}\n    return static_cast<std::uint32_t>(ans);\n\
    }\ninline std::optional<std::string> least_longer_rank_in_observed_alphabet(std::string_view\
    \ s,std::size_t k){\n    if(!k||s.empty())return {};\n    std::array<bool,256>\
    \ allowed{};for(unsigned char c:s)allowed[c]=true;\n    unsigned lo=0;while(!allowed[lo])++lo;\n\
    \    if(k>s.size()){std::string out(s);out.append(k-s.size(),static_cast<char>(lo));return\
    \ out;}\n    std::array<unsigned,256> next{};unsigned above=256;for(unsigned c=256;c--\
    \ >0;){next[c]=above;if(allowed[c])above=c;}\n    for(std::size_t j=k;j-- >0;){auto\
    \ d=next[static_cast<unsigned char>(s[j])];if(d<256){std::string out(s.substr(0,j));out+=static_cast<char>(d);out.append(k-j-1,static_cast<char>(lo));return\
    \ out;}}\n    return {};\n}\nstruct DeleteAppendDictionaryPlan {std::size_t cost,id;std::vector<std::size_t>\
    \ kept;std::string append;};\ninline std::optional<DeleteAppendDictionaryPlan>\
    \ nearest_by_deletion_and_right_appends(std::string_view s,const std::vector<std::string>&\
    \ dict){\n    std::array<std::vector<std::size_t>,256> pos;for(std::size_t i=0;i<s.size();++i)pos[static_cast<unsigned\
    \ char>(s[i])].push_back(i);\n    std::optional<DeleteAppendDictionaryPlan> best;for(std::size_t\
    \ id=0;id<dict.size();++id){auto& target=dict[id];std::vector<std::size_t> keep;std::size_t\
    \ from=0;\n        for(unsigned char c:target){auto& a=pos[c];auto j=std::lower_bound(a.begin(),a.end(),from);if(j==a.end())break;keep.push_back(*j);from=*j+1;}\n\
    \        auto h=keep.size(),extra=target.size()-h;if(extra>std::numeric_limits<std::size_t>::max()-(s.size()-h))throw\
    \ std::overflow_error(\"edit count\");\n        auto cost=s.size()-h+extra;if(!best||cost<best->cost)best=DeleteAppendDictionaryPlan{cost,id,std::move(keep),target.substr(h)};}\n\
    \    return best;\n}\n}\n#line 2 \"tests/sequence_text2_20.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void deletion(){\n    words(\"abc\",7,[](auto s){S tape,cur=s;while(!cur.empty()){tape+=cur;std::optional<S>\
    \ best;for(std::size_t i=0;i<cur.size();++i){auto x=cur;x.erase(i,1);if(!best||x<*best)best=x;}cur=*best;}\n\
    \        for(std::size_t j=0;j<=tape.size();++j){auto c=nested_least_deletions_tape_letter(s,j);assert(c==(j==tape.size()?std::nullopt:std::optional{tape[j]}));++tests;}});\n\
    \    std::mt19937 rng(894);for(int z=0;z<1400;++z){S s;for(unsigned i=0,n=rng()%10;i<n;++i)s+=char('0'+rng()%2);\n\
    \        std::set<S> result;std::vector<std::pair<std::size_t,std::size_t>> q;for(unsigned\
    \ j=0;j<20;++j){auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);if(l>r)std::swap(l,r);\n\
    \            q.emplace_back(l,r);auto w=s;std::sort(w.begin()+l,w.begin()+r);result.insert(w);}assert(distinct_independently_sorted_binary_intervals(s,q)==result.size());++tests;}\n\
    \    words(\"ab\",6,[](auto s){TemporaryPrefixExtensionIndex idx(s);words(\"ab\"\
    ,5,[&](auto q){auto w=s+q;auto p=idx.after(q);for(std::size_t j=0;j<q.size();++j){\n\
    \        std::size_t end=s.size()+j+1,k=end;while(k){--k;if(w.substr(0,k)==w.substr(end-k,k))break;}assert(p[j]==k);}++tests;});});\n\
    \    words(\"ab\",6,[](auto s){std::vector<MultiplicityWindowRequest> q;words(\"\
    ab\",3,[&](auto p){if(!p.empty())for(unsigned k=0;k<4;++k)q.push_back({p,k});});\n\
    \        auto got=minimum_windows_by_pattern_multiplicity(s,q);for(std::size_t\
    \ i=0;i<q.size();++i){std::optional<std::pair<std::size_t,std::size_t>> want;auto&\
    \ p=q[i].pattern;\n            for(std::size_t w=0;w<=s.size()&&!want;++w)for(std::size_t\
    \ l=0;l+w<=s.size();++l){std::size_t count=0;\n                for(std::size_t\
    \ j=l;j+p.size()<=l+w;++j)count+=s.substr(j,p.size())==p;\n                if(count>=q[i].copies){want={l,l+w};break;}}\n\
    \            assert(want==got[i]);++tests;}});\n}\nstatic void optimum(){\n  \
    \  std::mt19937 rng(897);for(int z=0;z<1850;++z){unsigned n=rng()%8;S source(n,'a'),dest(n,'a');for(char&\
    \ c:source)c=char('a'+rng()%4);for(char& c:dest)c=char('a'+rng()%4);\n       \
    \ std::sort(dest.begin(),dest.end());std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:dest)++counts[c];std::size_t best=n+1;S plan;\n        do{std::size_t\
    \ d=0;for(unsigned j=0;j<n;++j)d+=source[j]!=dest[j];if(d<best){best=d;plan=dest;}}while(std::next_permutation(dest.begin(),dest.end()));\n\
    \        auto p=least_word_with_target_histogram(source,counts);assert(p.changes==best&&p.word==plan);++tests;}\n\
    \    words(\"abc\",5,[](auto s){TernaryNoPalindromeReplacementIndex idx(s);\n\
    \        for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t\
    \ best=r-l;words(\"abc\",int(r-l),[&](auto t){if(t.size()!=r-l)return;std::size_t\
    \ d=0;\n            for(std::size_t j=0;j<t.size();++j){if(j&&t[j]==t[j-1])return;if(j>=2&&t[j]==t[j-2])return;d+=t[j]!=s[l+j];}best=std::min(best,d);});assert(idx.minimum(l,r)==best);++tests;}});\n\
    \    words(\"abcd\",5,[](auto s){std::set<S> all{s},front{s};for(std::size_t k=0;k<=3;++k){auto\
    \ p=minimum_word_with_global_letter_demotions(s,k);assert(p.result==*all.begin());auto\
    \ w=s;\n        for(char c:p.operation_letters){assert(w.find(c)!=w.npos);for(char&\
    \ x:w)if(x==c)x=c=='a'?'z':char(c-1);}assert(w==p.result&&p.operation_letters.size()<=k);\n\
    \        std::set<S> next;for(auto& b:front)for(char c:b){auto x=b;for(char& d:x)if(d==c)d=c=='a'?'z':char(c-1);if(all.insert(x).second)next.insert(x);}front=std::move(next);++tests;}});\n\
    }\nstatic void merge(){\n    words(\"ab\",4,[](auto a){words(\"ab\",4,[&](auto\
    \ b){U count=0;for(std::size_t l=0;l<a.size();++l)for(std::size_t r=l+1;r<=a.size();++r){\n\
    \        for(std::size_t x=0;x<b.size();++x)for(std::size_t y=x+1;y<=b.size();++y){auto\
    \ go=[&](auto&& self,std::size_t i,std::size_t j,char last)->void{\n         \
    \   if(i==r&&j==y){++count;return;}if(i<r&&a[i]!=last)self(self,i+1,j,a[i]);if(j<y&&b[j]!=last)self(self,i,j+1,b[j]);};go(go,l,x,'!');}}\n\
    \        assert(chaotic_substring_interleaving_count(a,b,31)==count%31);++tests;});});\n\
    \    words(\"abc\",4,[](auto s){S alphabet(s);std::sort(alphabet.begin(),alphabet.end());alphabet.erase(std::unique(alphabet.begin(),alphabet.end()),alphabet.end());\n\
    \        for(unsigned k=0;k<=5;++k){std::optional<S> best;words(alphabet,int(k),[&](auto\
    \ w){if(w.size()==k&&w>s&&(!best||w<*best))best=w;});assert(least_longer_rank_in_observed_alphabet(s,k)==best);++tests;}});\n\
    \    std::mt19937 rng(239);W words0;words(\"abc\",4,[&](auto s){words0.push_back(s);});\n\
    \    for(int z=0;z<2500;++z){S src=words0[rng()%words0.size()];W dict;for(unsigned\
    \ n=rng()%8;n--;)dict.push_back(words0[rng()%words0.size()]);\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;for(std::size_t i=0;i<dict.size();++i){for(unsigned m=0;m<(1u<<src.size());++m){S\
    \ w;\n            for(std::size_t j=0;j<src.size();++j)if(m>>j&1)w+=src[j];\n\
    \            if(!dict[i].starts_with(w))continue;\n            auto q=std::pair{src.size()+dict[i].size()-2*w.size(),i};if(!best||q<*best)best=q;}}\n\
    \        auto p=nearest_by_deletion_and_right_appends(src,dict);assert(bool(best)==bool(p));if(p){assert(p->cost==best->first&&p->id==best->second);S\
    \ w;for(auto j:p->kept)w+=src.at(j);assert(w+p->append==dict[p->id]);}++tests;}\n\
    }\nint main(){deletion();optimum();merge();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/WordPrefixesAndCopyEdits.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static void deletion(){\n    words(\"abc\",7,[](auto s){S tape,cur=s;while(!cur.empty()){tape+=cur;std::optional<S>\
    \ best;for(std::size_t i=0;i<cur.size();++i){auto x=cur;x.erase(i,1);if(!best||x<*best)best=x;}cur=*best;}\n\
    \        for(std::size_t j=0;j<=tape.size();++j){auto c=nested_least_deletions_tape_letter(s,j);assert(c==(j==tape.size()?std::nullopt:std::optional{tape[j]}));++tests;}});\n\
    \    std::mt19937 rng(894);for(int z=0;z<1400;++z){S s;for(unsigned i=0,n=rng()%10;i<n;++i)s+=char('0'+rng()%2);\n\
    \        std::set<S> result;std::vector<std::pair<std::size_t,std::size_t>> q;for(unsigned\
    \ j=0;j<20;++j){auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);if(l>r)std::swap(l,r);\n\
    \            q.emplace_back(l,r);auto w=s;std::sort(w.begin()+l,w.begin()+r);result.insert(w);}assert(distinct_independently_sorted_binary_intervals(s,q)==result.size());++tests;}\n\
    \    words(\"ab\",6,[](auto s){TemporaryPrefixExtensionIndex idx(s);words(\"ab\"\
    ,5,[&](auto q){auto w=s+q;auto p=idx.after(q);for(std::size_t j=0;j<q.size();++j){\n\
    \        std::size_t end=s.size()+j+1,k=end;while(k){--k;if(w.substr(0,k)==w.substr(end-k,k))break;}assert(p[j]==k);}++tests;});});\n\
    \    words(\"ab\",6,[](auto s){std::vector<MultiplicityWindowRequest> q;words(\"\
    ab\",3,[&](auto p){if(!p.empty())for(unsigned k=0;k<4;++k)q.push_back({p,k});});\n\
    \        auto got=minimum_windows_by_pattern_multiplicity(s,q);for(std::size_t\
    \ i=0;i<q.size();++i){std::optional<std::pair<std::size_t,std::size_t>> want;auto&\
    \ p=q[i].pattern;\n            for(std::size_t w=0;w<=s.size()&&!want;++w)for(std::size_t\
    \ l=0;l+w<=s.size();++l){std::size_t count=0;\n                for(std::size_t\
    \ j=l;j+p.size()<=l+w;++j)count+=s.substr(j,p.size())==p;\n                if(count>=q[i].copies){want={l,l+w};break;}}\n\
    \            assert(want==got[i]);++tests;}});\n}\nstatic void optimum(){\n  \
    \  std::mt19937 rng(897);for(int z=0;z<1850;++z){unsigned n=rng()%8;S source(n,'a'),dest(n,'a');for(char&\
    \ c:source)c=char('a'+rng()%4);for(char& c:dest)c=char('a'+rng()%4);\n       \
    \ std::sort(dest.begin(),dest.end());std::array<std::size_t,256> counts{};for(unsigned\
    \ char c:dest)++counts[c];std::size_t best=n+1;S plan;\n        do{std::size_t\
    \ d=0;for(unsigned j=0;j<n;++j)d+=source[j]!=dest[j];if(d<best){best=d;plan=dest;}}while(std::next_permutation(dest.begin(),dest.end()));\n\
    \        auto p=least_word_with_target_histogram(source,counts);assert(p.changes==best&&p.word==plan);++tests;}\n\
    \    words(\"abc\",5,[](auto s){TernaryNoPalindromeReplacementIndex idx(s);\n\
    \        for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){std::size_t\
    \ best=r-l;words(\"abc\",int(r-l),[&](auto t){if(t.size()!=r-l)return;std::size_t\
    \ d=0;\n            for(std::size_t j=0;j<t.size();++j){if(j&&t[j]==t[j-1])return;if(j>=2&&t[j]==t[j-2])return;d+=t[j]!=s[l+j];}best=std::min(best,d);});assert(idx.minimum(l,r)==best);++tests;}});\n\
    \    words(\"abcd\",5,[](auto s){std::set<S> all{s},front{s};for(std::size_t k=0;k<=3;++k){auto\
    \ p=minimum_word_with_global_letter_demotions(s,k);assert(p.result==*all.begin());auto\
    \ w=s;\n        for(char c:p.operation_letters){assert(w.find(c)!=w.npos);for(char&\
    \ x:w)if(x==c)x=c=='a'?'z':char(c-1);}assert(w==p.result&&p.operation_letters.size()<=k);\n\
    \        std::set<S> next;for(auto& b:front)for(char c:b){auto x=b;for(char& d:x)if(d==c)d=c=='a'?'z':char(c-1);if(all.insert(x).second)next.insert(x);}front=std::move(next);++tests;}});\n\
    }\nstatic void merge(){\n    words(\"ab\",4,[](auto a){words(\"ab\",4,[&](auto\
    \ b){U count=0;for(std::size_t l=0;l<a.size();++l)for(std::size_t r=l+1;r<=a.size();++r){\n\
    \        for(std::size_t x=0;x<b.size();++x)for(std::size_t y=x+1;y<=b.size();++y){auto\
    \ go=[&](auto&& self,std::size_t i,std::size_t j,char last)->void{\n         \
    \   if(i==r&&j==y){++count;return;}if(i<r&&a[i]!=last)self(self,i+1,j,a[i]);if(j<y&&b[j]!=last)self(self,i,j+1,b[j]);};go(go,l,x,'!');}}\n\
    \        assert(chaotic_substring_interleaving_count(a,b,31)==count%31);++tests;});});\n\
    \    words(\"abc\",4,[](auto s){S alphabet(s);std::sort(alphabet.begin(),alphabet.end());alphabet.erase(std::unique(alphabet.begin(),alphabet.end()),alphabet.end());\n\
    \        for(unsigned k=0;k<=5;++k){std::optional<S> best;words(alphabet,int(k),[&](auto\
    \ w){if(w.size()==k&&w>s&&(!best||w<*best))best=w;});assert(least_longer_rank_in_observed_alphabet(s,k)==best);++tests;}});\n\
    \    std::mt19937 rng(239);W words0;words(\"abc\",4,[&](auto s){words0.push_back(s);});\n\
    \    for(int z=0;z<2500;++z){S src=words0[rng()%words0.size()];W dict;for(unsigned\
    \ n=rng()%8;n--;)dict.push_back(words0[rng()%words0.size()]);\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ best;for(std::size_t i=0;i<dict.size();++i){for(unsigned m=0;m<(1u<<src.size());++m){S\
    \ w;\n            for(std::size_t j=0;j<src.size();++j)if(m>>j&1)w+=src[j];\n\
    \            if(!dict[i].starts_with(w))continue;\n            auto q=std::pair{src.size()+dict[i].size()-2*w.size(),i};if(!best||q<*best)best=q;}}\n\
    \        auto p=nearest_by_deletion_and_right_appends(src,dict);assert(bool(best)==bool(p));if(p){assert(p->cost==best->first&&p->id==best->second);S\
    \ w;for(auto j:p->kept)w+=src.at(j);assert(w+p->append==dict[p->id]);}++tests;}\n\
    }\nint main(){deletion();optimum();merge();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/WordPrefixesAndCopyEdits.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_20.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_20.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_20.cpp
- /library/tests/sequence_text2_20.cpp.html
title: tests/sequence_text2_20.cpp
---
