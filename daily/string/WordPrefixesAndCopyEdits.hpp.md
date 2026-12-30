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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_20.cpp
    title: tests/sequence_text2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_20_samples.cpp
    title: tests/sequence_text2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordPrefixesAndCopyEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrefixesAndCopyEdits.hpp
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
    \    return best;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrefixesAndCopyEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordPrefixesAndCopyEdits.hpp.html\n\
    #include \"AhoCorasick.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\nnamespace eez::daily {\ninline std::optional<char> nested_least_deletions_tape_letter(std::string_view\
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
    \    return best;\n}\n}\n"
  dependsOn:
  - daily/string/AhoCorasick.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/WordPrefixesAndCopyEdits.hpp
  requiredBy:
  - tests/sequence_text2_20.cpp
  - tests/sequence_text2_20_samples.cpp
  timestamp: '2026-12-27 03:10:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordPrefixesAndCopyEdits.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u95A2\u6570\u306E\u8FFD\u8A18\u30FB\u533A\u9593\u30BD\u30FC\
  \u30C8\u30FB\u6587\u5B57\u5217\u306E\u69CB\u6210"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-read-minimum-deletion-chain-tape"></a>

## 辞書順最小となる一字削除を反復した全中間文字列の連結から指定文字を照会

語に対し、残りから1字消して辞書順最小にすることを繰り返し、元語から長さ1まで順に連結したテープの指定位置の文字を求める。

- **API:** `nested_least_deletions_tape_letter(s,pos)`。0始まりのuint64添字。二次長のテープは展開しない。
- **根拠:** 1回の最良削除は最初に下降する左字、下降がなければ末尾。同じ選択を繰り返した指定長の語は、残り削除数の間だけ直前の大きい字を落とす単調スタックで得る。削除数が余れば末尾から切る。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-canonical-sorted-binary-copy-intervals"></a>

## 各指定区間だけを昇順ソートする相異なる結果数

二進語と複数の区間に対し、各区間を元語の別々のコピーで昇順整列したとき、得られる異なる全体語の個数を求める。

- **API:** `distinct_independently_sorted_binary_intervals(s,intervals)`。各編集は元語に独立。空区間は変化なし。
- **根拠:** 変化する区間では最初の1と最後の0が逆転している。この両位置は結果の最初と最後の変更位置であり、間のソート結果は一意。変化なしは一つにまとめて、正規化した両端の対を数える。
- **計算量:** 質問数 $Q$ に対し $O(N+Q\log Q)$ 時間、$O(N+Q)$ 空間。

<a id="text-temporary-suffix-prefix-function-queries"></a>

## 共通の基底語へ一時追記した部分の接頭辞関数を求める

基底語と各問い合わせ語に対し、問い合わせ語を基底語の末尾に一時的に足したとき、新たな各位置の最長真境界長を求める。

- **API:** `TemporaryPrefixExtensionIndex(base); after(suffix)`。毎回同じ基底に戻す。英小文字。空の基底・問い合わせにも対応。
- **根拠:** 基底内の状態遷移を全字について表にする。境界が追記域へ入ればその追記で計算した失敗辺をたどり、基底内へ戻れば表で1回遷移する。追記域での後退は、その域へ前進した総数以下。
- **計算量:** 基底長 $N$ で構築 $O(26N)$ 時間・空間、追記長 $M$ ごとに $O(M)$ 時間・空間。

<a id="text-shortest-windows-with-requested-occurrence-counts"></a>

## 各検索語が指定回数出現する最短区間を一括で求める

本文と複数の検索語・必要回数の組に対し、各語が必要回数以上現れる最短の連続区間を求める。

- **API:** `minimum_windows_by_pattern_multiplicity(s,requests)`。英小文字、パターン非空。重なった出現も区別する。必要回数0なら空区間。
- **根拠:** 辞書の全出現を終点順に得る。最後の出現を決めれば、対象語の直近 $k$ 出現の最初から現在の終点までが最短。語ごとのキューでこの幅を比較する。
- **計算量:** 本文長 $N$、語数 $Q$、辞書総長 $T$、状態数 $V$、列挙出現総数 $H$ として $O(N+T+Q+26V+H)$ 時間。キューの合計長は最大で観測済み出現総数と必要回数の合計の小さい方。

<a id="text-least-minimum-hamming-histogram-repair"></a>

## 文字頻度を指定した最小置換回数の辞書順最小列

語と同じ総長の目標ヒストグラムに対し、目標頻数を満たすための置換数を最小化し、その中の辞書順最小語を求める。

- **API:** `least_word_with_target_histogram(s,want)`。wantは256バイトの個数。辞書順は符号なしバイト。
- **根拠:** 残りで維持できる最大一致数は各字の元残数と目標残数の小さい方の和。各位置で小さい候補から選び、既定の一致数にまだ届くかをこの和の定数個の修正で判定する。
- **計算量:** $O(256N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-min-replacements-for-ternary-no-palindrome-range"></a>

## 三文字アルファベットの区間で非自明回文をなくす最少置換を答える

三種類の文字からなる語に対し、各指定区間を長さ2以上の回文がない語に変える最少の文字置換数を求める。

- **API:** `TernaryNoPalindromeReplacementIndex(s,alphabet); minimum(l,r)`。alphabetは異なる3字。各照会は独立。
- **根拠:** 非自明回文の中心は長さ2か3の回文。避けるには直前2字のどちらとも異なる字を置く必要があり、三文字では次字が強制される。従って6種類の周期3語の区間との不一致数の最小値が答え。
- **計算量:** 構築 $O(6N)$ 時間・空間、1照会 $O(6)$ 時間。

<a id="text-budgeted-global-predecessor-demotions"></a>

## 同一文字の全出現の一括辞書順減少による予算内の辞書順最小列

英小文字列と予算に対し、指定した一種類の文字を全箇所でアルファベットの直前の文字に置換する操作で得られる辞書順最小語を求める。

- **API:** `minimum_word_with_global_letter_demotions(s,budget)`。aの前はzとする原問題でも最適解にこの繰り戻しは不要。
- **根拠:** aからzへの操作を省けばaは最小に留まる。選んだ下降辺を降順に1回ずつ実行すると、同じ辺を使う他のスケジュール以下の文字を全位置に与えられる。先頭から今の文字を最小にするために未使用辺に予算を払い、既に選んだ辺は共有する。
- **計算量:** $O(26N)$ 時間、出力以外 $O(26)$ 空間。

<a id="text-count-chaotic-interleavings-of-two-factors"></a>

## 二語から部分語を一つずつ選び同字を隣接させずマージする

二語に対し、各語から非空の連続部分語を選び、各部分語内の順序を保って混ぜた結果に隣接同字がない選び方を求める。

- **API:** `chaotic_substring_interleaving_count(x,y,mod)`。同じ綴りでも採った元の区間・順序が異なれば別。
- **根拠:** 両方の右端と、最後の字がどちらから来たかを状態とする。同じ元または別の元から1字進め、直前との不一致を確認する。もう片側から初めて字を採る遷移は、一方だけの隣接異字な接尾辞数から始める。
- **計算量:** $O(NM)$ 時間、$O(\min(N,M))$ 空間。

<a id="text-least-greater-fixed-width-observed-alphabet"></a>

## 元にある文字だけを使う指定長の厳密な辞書順後続語を求める

語と目標長に対し、元語に現れた字だけで作るちょうどその長さの語の中から、元語より厳密に大きい最小語を求める。

- **API:** `least_longer_rank_in_observed_alphabet(s,k)`。符号なしバイト。目標長0や空の元語には候補なし。
- **根拠:** 長くする場合は元語の後ろに最小字を足せばよい。それ以外では先頭から目標長だけを取り、より大きい許可字がある右端を最小限だけ増やし、残りを最小字にする。
- **計算量:** $O(N+K+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-nearest-dictionary-by-delete-and-append"></a>

## 任意位置削除と末尾追加の最小回数による辞書最近傍文字列

元語と目標語一覧に対し、元語から任意位置を1字消すか末尾に1字加える操作の最小回数が最も小さい目標を求める。

- **API:** `nearest_by_deletion_and_right_appends(s,dict)`。同点は辞書順序で早いもの。空辞書は不可能。2の累乗への適用では目標1を使う上界から長さ $2N+1$ 桁までの累乗で足りる。
- **根拠:** 元の文字で最後まで残る列は目標語の接頭辞であり、残りは右に足す。元語の出現位置表で各目標の最長の埋込み可能な接頭辞を探し、削除数と追記数を加える。
- **計算量:** 辞書総長 $T$、語数 $M$ に対し $O(N+M+T\log(N+2))$ 時間、最長語長 $L$ として $O(N+L+256)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordPrefixesAndCopyEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nested_least_deletions_tape_letter("cab",5)=='a');
    std::vector<std::pair<std::size_t,std::size_t>> q{ {0,3},{0,2},{1,2} };
    assert(distinct_independently_sorted_binary_intervals("100",q)==3);
    assert(TemporaryPrefixExtensionIndex("aba").after("b")[0]==2);
    std::vector<MultiplicityWindowRequest> requests{ {"aa",3} };
    assert(minimum_windows_by_pattern_multiplicity("aaaaa",requests)[0]->second==4);
    std::array<std::size_t,256> counts{}; counts['a']=counts['b']=1;
    assert(least_word_with_target_histogram("bb",counts).word=="ab");
    assert(TernaryNoPalindromeReplacementIndex("aaa").minimum(0,3)==2);
    assert(minimum_word_with_global_letter_demotions("cba",2).result=="aaa");
    assert(chaotic_substring_interleaving_count("a","b")==2);
    assert(least_longer_rank_in_observed_alphabet("abc",3)=="aca");
    assert(nearest_by_deletion_and_right_appends("1052",{"1024"})->cost==2);
}
~~~
