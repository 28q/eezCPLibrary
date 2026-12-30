---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_06.cpp
    title: tests/sequence_text2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordSupplyAndMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSupplyAndMatching.hpp
  bundledCode: "#line 2 \"daily/string/WordSupplyAndMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSupplyAndMatching.hpp.html\n\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/WordSupplyAndMatching.hpp\"\
    \n#include <array>\n#include <bit>\n#line 8 \"daily/string/WordSupplyAndMatching.hpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <limits>\n#include <map>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#line 21 \"daily/string/WordSupplyAndMatching.hpp\"\
    \n\nnamespace eez::daily {\nstruct SuffixTape { std::string tape; std::vector<std::size_t>\
    \ offsets; };\n// A word is read from its start offset until the next delimiter.\n\
    inline SuffixTape minimum_suffix_word_tape(const std::vector<std::string>& words,char\
    \ delim='#') {\n    for(const auto& w:words)if(w.find(delim)!=w.npos)throw std::invalid_argument(\"\
    delimiter in word\");\n    std::vector<std::size_t> order(words.size());std::iota(order.begin(),order.end(),std::size_t(0));\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){auto& a=words[i];auto&\
    \ b=words[j];\n        return std::lexicographical_compare(b.rbegin(),b.rend(),a.rbegin(),a.rend());});\n\
    \    SuffixTape out;out.offsets.resize(words.size());std::optional<std::size_t>\
    \ prev;\n    for(auto i:order){\n        if(prev&&words[*prev].ends_with(words[i]))out.offsets[i]=out.offsets[*prev]+(words[*prev].size()-words[i].size());\n\
    \        else{out.offsets[i]=out.tape.size();out.tape+=words[i];out.tape+=delim;}\n\
    \        prev=i;\n    }\n    return out;\n}\n\ninline std::vector<std::pair<std::size_t,std::size_t>>\n\
    palindromic_ordered_join_pairs(const std::vector<std::string>& words) {\n    std::map<std::string,std::vector<std::size_t>>\
    \ indices;\n    for(std::size_t i=0;i<words.size();++i)indices[words[i]].push_back(i);\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;\n    for(std::size_t\
    \ i=0;i<words.size();++i){\n        const auto& w=words[i];Manacher pal(w);std::string\
    \ rev(w.rbegin(),w.rend());\n        for(std::size_t p=0;p<=w.size();++p){\n \
    \           if(pal.is_palindrome(0,p))if(auto it=indices.find(rev.substr(0,w.size()-p));it!=indices.end())\n\
    \                for(auto j:it->second)if(i!=j)out.emplace_back(j,i);\n      \
    \      if(p<w.size()&&pal.is_palindrome(p,w.size()))if(auto it=indices.find(rev.substr(w.size()-p));it!=indices.end())\n\
    \                for(auto j:it->second)if(i!=j)out.emplace_back(i,j);\n      \
    \  }\n    }\n    return out;\n}\n\nclass DictionaryRootShortener {\n    struct\
    \ Node {std::map<unsigned char,std::size_t> child;bool stop=false;};\n    std::vector<Node>\
    \ trie_{1};\npublic:\n    explicit DictionaryRootShortener(const std::vector<std::string>&\
    \ roots) {\n        for(const auto& w:roots){if(w.empty())throw std::invalid_argument(\"\
    empty dictionary root\");std::size_t v=0;\n            for(unsigned char c:w){auto\
    \ [it,new_edge]=trie_[v].child.try_emplace(c,trie_.size());\n                v=it->second;if(new_edge)trie_.emplace_back();}\n\
    \            trie_[v].stop=true;}\n    }\n    std::string shorten(std::string_view\
    \ w)const{\n        std::size_t v=0;for(std::size_t i=0;i<w.size();++i){auto t=trie_[v].child.find(static_cast<unsigned\
    \ char>(w[i]));\n            if(t==trie_[v].child.end())break;\n            v=t->second;if(trie_[v].stop)return\
    \ std::string(w.substr(0,i+1));}return std::string(w);\n    }\n};\n\ninline std::optional<std::string>\
    \ longest_prefix_buildable_word(const std::vector<std::string>& words) {\n   \
    \ std::vector<std::string> order(words);\n    std::sort(order.begin(),order.end(),[](const\
    \ auto&a,const auto&b){return a.size()!=b.size()?a.size()<b.size():a<b;});\n \
    \   std::set<std::string> good{\"\"};std::optional<std::string> ans;\n    for(const\
    \ auto& w:order)if(!w.empty()&&good.contains(w.substr(0,w.size()-1))){\n     \
    \   good.insert(w);if(!ans||w.size()>ans->size())ans=w;}\n    return ans;\n}\n\
    \ninline std::string lexicographic_run_limited_supply(std::string_view s,std::size_t\
    \ limit) {\n    if(!limit)return {};\n    std::array<std::size_t,256> count{};for(unsigned\
    \ char c:s)++count[c];\n    std::string out;int hi=255,sep=254;\n    while(hi>=0){\n\
    \        if(!count[hi]){--hi;continue;}\n        auto take=std::min(limit,count[hi]);out.append(take,char(static_cast<unsigned\
    \ char>(hi)));count[hi]-=take;\n        if(count[hi]){sep=std::min(hi-1,sep);while(sep>=0&&!count[sep])--sep;\n\
    \            if(sep<0)break;\n            out+=char(static_cast<unsigned char>(sep));--count[sep];}\n\
    \    }\n    return out;\n}\n\n// Change as few positions as possible so adjacent\
    \ lowercase ranks differ by >=2.\nstruct SpacedLetterReplacement {std::size_t\
    \ edits;std::string word;};\ninline SpacedLetterReplacement separate_almost_equal_neighbors(std::string_view\
    \ s) {\n    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ word required\");\n    auto close=[](int a,int b){return -1<=a-b&&a-b<=1;};\n\
    \    SpacedLetterReplacement out{0,std::string(s)};\n    for(std::size_t i=1;i<s.size();++i)if(close(out.word[i-1],out.word[i])){\n\
    \        for(char c='a';c<='z';++c)if(!close(out.word[i-1],c)&&(i+1==s.size()||!close(s[i+1],c))){out.word[i]=c;break;}\n\
    \        ++out.edits;\n    }\n    return out;\n}\n\nstruct FlexibleMatch { std::uint64_t\
    \ intervals;std::string chosen; };\n// For each chosen SOURCE byte, all its positions\
    \ can match arbitrary target bytes.\ninline FlexibleMatch maximize_flexible_match_intervals(std::string_view\
    \ a,std::string_view b,\n                                                    \
    \    std::size_t k,unsigned symbol_cap=20) {\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"unequal lengths\");\n    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"interval count cap\");\n    std::array<int,256> id;id.fill(-1);std::string\
    \ letters;\n    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]){auto c=static_cast<unsigned\
    \ char>(a[i]);if(id[c]<0){id[c]=int(letters.size());letters+=a[i];}}\n    std::uint64_t\
    \ n=a.size();if(k>=letters.size())return {n*(n+1)/2,letters};\n    if(letters.size()>symbol_cap||letters.size()>=32)throw\
    \ std::length_error(\"symbol-set budget exceeded\");\n    std::uint32_t best_mask=0;FlexibleMatch\
    \ best{0,{}};\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<letters.size());++m)if(std::size_t(std::popcount(m))==k){\n\
    \        std::uint64_t len=0,score=0;for(std::size_t i=0;i<a.size();++i){\n  \
    \          if(a[i]==b[i]||(m>>(id[static_cast<unsigned char>(a[i])])&1u)){++len;score+=len;}else\
    \ len=0;}\n        if(score>best.intervals){best.intervals=score;best_mask=m;}\n\
    \    }\n    for(std::size_t i=0;i<letters.size();++i)if(best_mask>>i&1u)best.chosen+=letters[i];\n\
    \    return best;\n}\n\n// Each component exactly once, one or more underscores\
    \ between consecutive words.\ninline std::optional<std::string> unlisted_joined_username(std::vector<std::string>\
    \ parts,\n        const std::set<std::string>& forbidden,std::size_t lower=3,std::size_t\
    \ upper=16) {\n    if(lower>upper)throw std::invalid_argument(\"invalid length\
    \ range\");\n    if(parts.size()>9||upper>32)throw std::length_error(\"username\
    \ search cap\");\n    if(parts.empty())return {};\n    std::size_t total=parts.size()-1;\n\
    \    for(auto& w:parts){if(w.empty()||!std::all_of(w.begin(),w.end(),[](char c){return\
    \ 'a'<=c&&c<='z';}))throw std::invalid_argument(\"nonempty lowercase components\
    \ required\");\n        if(w.size()>upper||total>upper-w.size())return {};\n \
    \       total+=w.size();}\n    std::sort(parts.begin(),parts.end());\n    do{\n\
    \        std::string current=parts[0];std::optional<std::string> ans;\n      \
    \  auto go=[&](auto&& self,std::size_t i,std::size_t spare)->bool{\n         \
    \   if(i==parts.size()){if(current.size()>=lower&&!forbidden.contains(current)){ans=current;return\
    \ true;}return false;}\n            auto old=current.size();\n            for(std::size_t\
    \ extra=0;extra<=spare;++extra){\n                current.append(1+extra,'_');current+=parts[i];if(self(self,i+1,spare-extra))return\
    \ true;current.resize(old);}\n            return false;};\n        if(go(go,1,upper-total))return\
    \ ans;\n    }while(std::next_permutation(parts.begin(),parts.end()));\n    return\
    \ {};\n}\n\ninline std::uint64_t max_product_two_odd_palindromes(std::string_view\
    \ s) {\n    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    product cap\");\n    if(s.size()<2)return 0;\n    Manacher m(s);std::vector<std::uint64_t>\
    \ pre(s.size(),1),suf=pre;\n    for(std::size_t i=0;i<s.size();++i){auto h=m.odd()[i]-1;auto\
    \ len=2*std::uint64_t(h)+1;\n        pre[i+h]=std::max(pre[i+h],len);suf[i-h]=std::max(suf[i-h],len);}\n\
    \    for(auto i=s.size()-1;i>0;--i)if(pre[i]>2)pre[i-1]=std::max(pre[i-1],pre[i]-2);\n\
    \    for(std::size_t i=0;i+1<s.size();++i)if(suf[i]>2)suf[i+1]=std::max(suf[i+1],suf[i]-2);\n\
    \    for(std::size_t i=1;i<s.size();++i)pre[i]=std::max(pre[i-1],pre[i]);\n  \
    \  for(auto i=s.size()-1;i>0;--i)suf[i-1]=std::max(suf[i-1],suf[i]);\n    std::uint64_t\
    \ best=0;for(std::size_t i=1;i<s.size();++i)best=std::max(best,pre[i-1]*suf[i]);return\
    \ best;\n}\n\nclass TimedBlockedWordComparison {\n    using Tick=std::uint64_t;using\
    \ Event=std::pair<Tick,std::size_t>;\n    std::array<std::string,2> w_;std::vector<Tick>\
    \ until_;\n    std::priority_queue<Event,std::vector<Event>,std::greater<Event>>\
    \ ends_;\n    Tick now_=0;std::size_t bad_=0;\n    std::size_t diff(std::size_t\
    \ p)const{return until_[p]==0&&w_[0][p]!=w_[1][p];}\n    void advance(Tick t){\n\
    \        if(t<now_)throw std::invalid_argument(\"time moved backwards\");\n  \
    \      now_=t;while(!ends_.empty()&&ends_.top().first<=t){auto [end,p]=ends_.top();ends_.pop();\n\
    \            if(until_[p]==end){until_[p]=0;bad_+=diff(p);}}\n    }\npublic:\n\
    \    TimedBlockedWordComparison(std::string a,std::string b):w_{std::move(a),std::move(b)},until_(w_[0].size()){\n\
    \        if(w_[0].size()!=w_[1].size())throw std::invalid_argument(\"unequal lengths\"\
    );\n        for(std::size_t i=0;i<until_.size();++i)bad_+=diff(i);\n    }\n  \
    \  void block(Tick t,std::size_t p,Tick duration) {\n        if(p>=until_.size())throw\
    \ std::out_of_range(\"position\");\n        if(duration>std::numeric_limits<Tick>::max()-t)throw\
    \ std::overflow_error(\"block deadline\");\n        advance(t);if(!duration)return;\n\
    \        auto end=t+duration;if(until_[p]>=end)return;\n        ends_.emplace(end,p);bad_-=diff(p);until_[p]=end;\n\
    \    }\n    void exchange(Tick t,unsigned row1,std::size_t p,unsigned row2,std::size_t\
    \ q){\n        if(row1>1||row2>1||p>=until_.size()||q>=until_.size())throw std::out_of_range(\"\
    cell\");\n        advance(t);bad_-=diff(p);if(p!=q)bad_-=diff(q);std::swap(w_[row1][p],w_[row2][q]);\n\
    \        bad_+=diff(p);if(p!=q)bad_+=diff(q);\n    }\n    bool equal(Tick t){advance(t);return\
    \ bad_==0;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSupplyAndMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordSupplyAndMatching.hpp.html\n\
    #include \"Manacher.hpp\"\n#include <algorithm>\n#include <array>\n#include <bit>\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include\
    \ <set>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct SuffixTape {\
    \ std::string tape; std::vector<std::size_t> offsets; };\n// A word is read from\
    \ its start offset until the next delimiter.\ninline SuffixTape minimum_suffix_word_tape(const\
    \ std::vector<std::string>& words,char delim='#') {\n    for(const auto& w:words)if(w.find(delim)!=w.npos)throw\
    \ std::invalid_argument(\"delimiter in word\");\n    std::vector<std::size_t>\
    \ order(words.size());std::iota(order.begin(),order.end(),std::size_t(0));\n \
    \   std::sort(order.begin(),order.end(),[&](auto i,auto j){auto& a=words[i];auto&\
    \ b=words[j];\n        return std::lexicographical_compare(b.rbegin(),b.rend(),a.rbegin(),a.rend());});\n\
    \    SuffixTape out;out.offsets.resize(words.size());std::optional<std::size_t>\
    \ prev;\n    for(auto i:order){\n        if(prev&&words[*prev].ends_with(words[i]))out.offsets[i]=out.offsets[*prev]+(words[*prev].size()-words[i].size());\n\
    \        else{out.offsets[i]=out.tape.size();out.tape+=words[i];out.tape+=delim;}\n\
    \        prev=i;\n    }\n    return out;\n}\n\ninline std::vector<std::pair<std::size_t,std::size_t>>\n\
    palindromic_ordered_join_pairs(const std::vector<std::string>& words) {\n    std::map<std::string,std::vector<std::size_t>>\
    \ indices;\n    for(std::size_t i=0;i<words.size();++i)indices[words[i]].push_back(i);\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> out;\n    for(std::size_t\
    \ i=0;i<words.size();++i){\n        const auto& w=words[i];Manacher pal(w);std::string\
    \ rev(w.rbegin(),w.rend());\n        for(std::size_t p=0;p<=w.size();++p){\n \
    \           if(pal.is_palindrome(0,p))if(auto it=indices.find(rev.substr(0,w.size()-p));it!=indices.end())\n\
    \                for(auto j:it->second)if(i!=j)out.emplace_back(j,i);\n      \
    \      if(p<w.size()&&pal.is_palindrome(p,w.size()))if(auto it=indices.find(rev.substr(w.size()-p));it!=indices.end())\n\
    \                for(auto j:it->second)if(i!=j)out.emplace_back(i,j);\n      \
    \  }\n    }\n    return out;\n}\n\nclass DictionaryRootShortener {\n    struct\
    \ Node {std::map<unsigned char,std::size_t> child;bool stop=false;};\n    std::vector<Node>\
    \ trie_{1};\npublic:\n    explicit DictionaryRootShortener(const std::vector<std::string>&\
    \ roots) {\n        for(const auto& w:roots){if(w.empty())throw std::invalid_argument(\"\
    empty dictionary root\");std::size_t v=0;\n            for(unsigned char c:w){auto\
    \ [it,new_edge]=trie_[v].child.try_emplace(c,trie_.size());\n                v=it->second;if(new_edge)trie_.emplace_back();}\n\
    \            trie_[v].stop=true;}\n    }\n    std::string shorten(std::string_view\
    \ w)const{\n        std::size_t v=0;for(std::size_t i=0;i<w.size();++i){auto t=trie_[v].child.find(static_cast<unsigned\
    \ char>(w[i]));\n            if(t==trie_[v].child.end())break;\n            v=t->second;if(trie_[v].stop)return\
    \ std::string(w.substr(0,i+1));}return std::string(w);\n    }\n};\n\ninline std::optional<std::string>\
    \ longest_prefix_buildable_word(const std::vector<std::string>& words) {\n   \
    \ std::vector<std::string> order(words);\n    std::sort(order.begin(),order.end(),[](const\
    \ auto&a,const auto&b){return a.size()!=b.size()?a.size()<b.size():a<b;});\n \
    \   std::set<std::string> good{\"\"};std::optional<std::string> ans;\n    for(const\
    \ auto& w:order)if(!w.empty()&&good.contains(w.substr(0,w.size()-1))){\n     \
    \   good.insert(w);if(!ans||w.size()>ans->size())ans=w;}\n    return ans;\n}\n\
    \ninline std::string lexicographic_run_limited_supply(std::string_view s,std::size_t\
    \ limit) {\n    if(!limit)return {};\n    std::array<std::size_t,256> count{};for(unsigned\
    \ char c:s)++count[c];\n    std::string out;int hi=255,sep=254;\n    while(hi>=0){\n\
    \        if(!count[hi]){--hi;continue;}\n        auto take=std::min(limit,count[hi]);out.append(take,char(static_cast<unsigned\
    \ char>(hi)));count[hi]-=take;\n        if(count[hi]){sep=std::min(hi-1,sep);while(sep>=0&&!count[sep])--sep;\n\
    \            if(sep<0)break;\n            out+=char(static_cast<unsigned char>(sep));--count[sep];}\n\
    \    }\n    return out;\n}\n\n// Change as few positions as possible so adjacent\
    \ lowercase ranks differ by >=2.\nstruct SpacedLetterReplacement {std::size_t\
    \ edits;std::string word;};\ninline SpacedLetterReplacement separate_almost_equal_neighbors(std::string_view\
    \ s) {\n    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\
    \ word required\");\n    auto close=[](int a,int b){return -1<=a-b&&a-b<=1;};\n\
    \    SpacedLetterReplacement out{0,std::string(s)};\n    for(std::size_t i=1;i<s.size();++i)if(close(out.word[i-1],out.word[i])){\n\
    \        for(char c='a';c<='z';++c)if(!close(out.word[i-1],c)&&(i+1==s.size()||!close(s[i+1],c))){out.word[i]=c;break;}\n\
    \        ++out.edits;\n    }\n    return out;\n}\n\nstruct FlexibleMatch { std::uint64_t\
    \ intervals;std::string chosen; };\n// For each chosen SOURCE byte, all its positions\
    \ can match arbitrary target bytes.\ninline FlexibleMatch maximize_flexible_match_intervals(std::string_view\
    \ a,std::string_view b,\n                                                    \
    \    std::size_t k,unsigned symbol_cap=20) {\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"unequal lengths\");\n    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"interval count cap\");\n    std::array<int,256> id;id.fill(-1);std::string\
    \ letters;\n    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i]){auto c=static_cast<unsigned\
    \ char>(a[i]);if(id[c]<0){id[c]=int(letters.size());letters+=a[i];}}\n    std::uint64_t\
    \ n=a.size();if(k>=letters.size())return {n*(n+1)/2,letters};\n    if(letters.size()>symbol_cap||letters.size()>=32)throw\
    \ std::length_error(\"symbol-set budget exceeded\");\n    std::uint32_t best_mask=0;FlexibleMatch\
    \ best{0,{}};\n    for(std::uint32_t m=0;m<(std::uint32_t(1)<<letters.size());++m)if(std::size_t(std::popcount(m))==k){\n\
    \        std::uint64_t len=0,score=0;for(std::size_t i=0;i<a.size();++i){\n  \
    \          if(a[i]==b[i]||(m>>(id[static_cast<unsigned char>(a[i])])&1u)){++len;score+=len;}else\
    \ len=0;}\n        if(score>best.intervals){best.intervals=score;best_mask=m;}\n\
    \    }\n    for(std::size_t i=0;i<letters.size();++i)if(best_mask>>i&1u)best.chosen+=letters[i];\n\
    \    return best;\n}\n\n// Each component exactly once, one or more underscores\
    \ between consecutive words.\ninline std::optional<std::string> unlisted_joined_username(std::vector<std::string>\
    \ parts,\n        const std::set<std::string>& forbidden,std::size_t lower=3,std::size_t\
    \ upper=16) {\n    if(lower>upper)throw std::invalid_argument(\"invalid length\
    \ range\");\n    if(parts.size()>9||upper>32)throw std::length_error(\"username\
    \ search cap\");\n    if(parts.empty())return {};\n    std::size_t total=parts.size()-1;\n\
    \    for(auto& w:parts){if(w.empty()||!std::all_of(w.begin(),w.end(),[](char c){return\
    \ 'a'<=c&&c<='z';}))throw std::invalid_argument(\"nonempty lowercase components\
    \ required\");\n        if(w.size()>upper||total>upper-w.size())return {};\n \
    \       total+=w.size();}\n    std::sort(parts.begin(),parts.end());\n    do{\n\
    \        std::string current=parts[0];std::optional<std::string> ans;\n      \
    \  auto go=[&](auto&& self,std::size_t i,std::size_t spare)->bool{\n         \
    \   if(i==parts.size()){if(current.size()>=lower&&!forbidden.contains(current)){ans=current;return\
    \ true;}return false;}\n            auto old=current.size();\n            for(std::size_t\
    \ extra=0;extra<=spare;++extra){\n                current.append(1+extra,'_');current+=parts[i];if(self(self,i+1,spare-extra))return\
    \ true;current.resize(old);}\n            return false;};\n        if(go(go,1,upper-total))return\
    \ ans;\n    }while(std::next_permutation(parts.begin(),parts.end()));\n    return\
    \ {};\n}\n\ninline std::uint64_t max_product_two_odd_palindromes(std::string_view\
    \ s) {\n    if(s.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    product cap\");\n    if(s.size()<2)return 0;\n    Manacher m(s);std::vector<std::uint64_t>\
    \ pre(s.size(),1),suf=pre;\n    for(std::size_t i=0;i<s.size();++i){auto h=m.odd()[i]-1;auto\
    \ len=2*std::uint64_t(h)+1;\n        pre[i+h]=std::max(pre[i+h],len);suf[i-h]=std::max(suf[i-h],len);}\n\
    \    for(auto i=s.size()-1;i>0;--i)if(pre[i]>2)pre[i-1]=std::max(pre[i-1],pre[i]-2);\n\
    \    for(std::size_t i=0;i+1<s.size();++i)if(suf[i]>2)suf[i+1]=std::max(suf[i+1],suf[i]-2);\n\
    \    for(std::size_t i=1;i<s.size();++i)pre[i]=std::max(pre[i-1],pre[i]);\n  \
    \  for(auto i=s.size()-1;i>0;--i)suf[i-1]=std::max(suf[i-1],suf[i]);\n    std::uint64_t\
    \ best=0;for(std::size_t i=1;i<s.size();++i)best=std::max(best,pre[i-1]*suf[i]);return\
    \ best;\n}\n\nclass TimedBlockedWordComparison {\n    using Tick=std::uint64_t;using\
    \ Event=std::pair<Tick,std::size_t>;\n    std::array<std::string,2> w_;std::vector<Tick>\
    \ until_;\n    std::priority_queue<Event,std::vector<Event>,std::greater<Event>>\
    \ ends_;\n    Tick now_=0;std::size_t bad_=0;\n    std::size_t diff(std::size_t\
    \ p)const{return until_[p]==0&&w_[0][p]!=w_[1][p];}\n    void advance(Tick t){\n\
    \        if(t<now_)throw std::invalid_argument(\"time moved backwards\");\n  \
    \      now_=t;while(!ends_.empty()&&ends_.top().first<=t){auto [end,p]=ends_.top();ends_.pop();\n\
    \            if(until_[p]==end){until_[p]=0;bad_+=diff(p);}}\n    }\npublic:\n\
    \    TimedBlockedWordComparison(std::string a,std::string b):w_{std::move(a),std::move(b)},until_(w_[0].size()){\n\
    \        if(w_[0].size()!=w_[1].size())throw std::invalid_argument(\"unequal lengths\"\
    );\n        for(std::size_t i=0;i<until_.size();++i)bad_+=diff(i);\n    }\n  \
    \  void block(Tick t,std::size_t p,Tick duration) {\n        if(p>=until_.size())throw\
    \ std::out_of_range(\"position\");\n        if(duration>std::numeric_limits<Tick>::max()-t)throw\
    \ std::overflow_error(\"block deadline\");\n        advance(t);if(!duration)return;\n\
    \        auto end=t+duration;if(until_[p]>=end)return;\n        ends_.emplace(end,p);bad_-=diff(p);until_[p]=end;\n\
    \    }\n    void exchange(Tick t,unsigned row1,std::size_t p,unsigned row2,std::size_t\
    \ q){\n        if(row1>1||row2>1||p>=until_.size()||q>=until_.size())throw std::out_of_range(\"\
    cell\");\n        advance(t);bad_-=diff(p);if(p!=q)bad_-=diff(q);std::swap(w_[row1][p],w_[row2][q]);\n\
    \        bad_+=diff(p);if(p!=q)bad_+=diff(q);\n    }\n    bool equal(Tick t){advance(t);return\
    \ bad_==0;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: daily/string/WordSupplyAndMatching.hpp
  requiredBy:
  - tests/sequence_text2_06.cpp
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordSupplyAndMatching.hpp
layout: document
title: "\u6587\u5B57\u983B\u5EA6\u30FB\u8F9E\u66F8\u63A5\u982D\u8F9E\u30FB\u6587\u5B57\
  \u5217\u7167\u5408"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-terminator-suffix-reference"></a>

## 接尾辞共有による区切り文字付き辞書文字列の最小格納長

文字列群と終端文字が与えられる。連結列の指定位置から次の終端文字まで読むと各入力文字列を復元できるようにする。最短連結列と各開始位置を求める。

- **API:** `minimum_suffix_word_tape(words,delim='#')`。終端文字を語に含めない。重複・空語可。
- **根拠:** 他の語の接尾辞でない各極大語は別々の終端を必要とし、各極大語と終端を1回ずつ書けば全語を収容できる。逆向き辞書順で走査すれば、接尾辞となる語には直前の語の開始点からのずれを割り当てられる。
- **計算量:** 語数 $M$・最大長 $L$・総長 $T$ で $O(T+M(L+1)\log(M+2))$ 時間、出力以外 $O(M)$ 空間。

<a id="text-ordered-palindrome-word-pairs"></a>

## 文字列を順に連結すると回文となる相異なる添字対の列挙

語列に対し、指定順に連結すると回文になる相異なる添字の順序対を全て求める。

- **API:** `palindromic_ordered_join_pairs(words)`。同じ内容の別添字、空語を許す。
- **根拠:** 長い方の余る部分が回文で、残りが短い語の逆順なら十分かつ必要。各語の全切れ目を回文半径と逆順辞書照合で検査する。等長対は一方の走査方向だけで受理。
- **計算量:** 総長 $T$・語数 $M$・最大長 $L$・出力数 $R$ で $O((T+M)(L+1)\log(M+2)+R)$ 時間、$O(T+M+R)$ 空間。

<a id="text-shortest-dictionary-root"></a>

## 単語を最短の辞書語根に置き換える

語根辞書と単語に対し、接頭辞になっている最短の語根があれば単語をその語根に置換する。

- **API:** `DictionaryRootShortener(roots).shorten(word)`。語根は非空、照会語は空でもよい。
- **根拠:** トライを先頭から順に降り、最初に終端へ達した時点が最短の語根である。終端前に辺が途切れたら置換しない。
- **計算量:** バイト文字集合で構築 $O(T)$・照会 $O(N)$ 時間、索引 $O(T)$ 空間。

<a id="text-all-prefixes-in-dictionary"></a>

## すべての非空接頭辞が辞書にある最長文字列

辞書に対し、空語から1文字ずつ末尾に付け、各段階で辞書に含まれる語だけを経由して作れる最長の非空語を求める。

- **API:** `longest_prefix_buildable_word(words)`。空語を開始点とし、空の辞書項目は答えにしない。
- **根拠:** 長さ昇順に処理する。末字を除いた唯一の親が構築可能なときに限りその語も構築可能。等長語を辞書順で見ると最初の語が同率最小。
- **計算量:** 語数 $M$・最大長 $L$ で $O(M(L+1)\log(M+2))$ 時間、総長 $T$ として $O(T+M)$ 空間。

<a id="text-run-limited-greatest-subbag"></a>

## 各文字の個数上限と同字連続長上限付き辞書順最大文字列

各文字の使用可能個数と同じ文字の連続長上限が与えられる。上限を満たす文字列の辞書順最大値を求める（余る文字は使わなくてよい）。

- **API:** `lexicographic_run_limited_supply(s,k)`。$k=0$ は空語。在庫を使い切る必要はない。
- **根拠:** 現時点で使える最大文字を上限まで置く。まだ同じ文字が残れば、一つ下の使用可能な最大文字を1つだけ挟めば最大文字を再開できる。区切りがなければ終了してよい。
- **計算量:** $O(N+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-rank-separated-neighbor-substitutions"></a>

## 隣り合う英字の順位差を2以上にする最少置換

英小文字列に対し、隣り合う文字のアルファベット順位差がどこでも2以上になるようにする最少1文字置換と結果を求める。

- **API:** `separate_almost_equal_neighbors(s)`。英小文字のみ。バイト位置は保存する。
- **根拠:** 左から最初の違反辺の右端を修正し、左右どちらとも順位が近くない文字にする。避けるのは高々6文字。処理した違反辺は元の列で端点を共有せず、それぞれ少なくとも1回の置換が必要なので最少。
- **計算量:** $O(N)$ 時間、結果以外 $O(1)$ 空間。

<a id="text-flexible-source-match-intervals"></a>

## 高々 K 文字種の自由置換による一致連続区間数の最大化

等長二文字列と整数 K に対し、元列の高々 K 種類の文字を選び、それらの各出現を独立に置換できる。置換後に対応するすべての位置が一致する連続区間数を最大化する。

- **API:** `maximize_flexible_match_intervals(a,b,k,symbol_cap=20)`。不一致位置の文字種数 $V$ が予算内なら全て採用。超えるときは $V\le\min(31,\mathrm{symbol\_cap})$ が必要。長さは32ビット以内。
- **根拠:** 選んだ文字種では全て目標文字に合わせるのが最適で、元々一致するか選択された位置の連続長を足し込めば一致区間数になる。不一致に使われる文字種だけを部分集合列挙する。
- **計算量:** 全部選べる場合 $O(N)$、通常 $O(2^V+N\binom{V}{K})$ 時間、出力以外 $O(256)$ 空間。

<a id="text-unlisted-underscore-join"></a>

## 禁止一覧にない下線連結の名前を構成

非空成分語の列、禁止名集合、長さ範囲に対し、全成分を一度ずつ好きな順に並べ間に1個以上の下線を入れた未登録名を1つ求める。

- **API:** `unlisted_joined_username(parts,forbidden,lower=3,upper=16)`。英小文字成分1〜9個。上限長は32以下。空の成分列は nullopt。
- **根拠:** 相異なる成分順列を順に試す。必要な下線を1個ずつ確保し、残りの長さを各隙間へ全通り配分する。各完成候補で下限長と禁止集合だけを検査すればよい。
- **計算量:** 上限長 $U$、成分数 $M$、禁止数 $F$ で保守的に $O(M!\,M(U+1)^M\log(F+2))$ 時間、出力と入力以外 $O(MU)$ 空間。

<a id="text-odd-mirror-span-product"></a>

## 重ならない二つの奇数長回文の長さの積を最大化

文字列に対し、重ならない非空の奇数長回文区間を二つ選ぶとき、その長さの積の最大値を求める。

- **API:** `max_product_two_odd_palindromes(s)`。奇数長だけを対象。長さは32ビット以内。
- **根拠:** Manacherの各最大半径から左右端に最大奇数回文長を置く。端を1つ内へ移すと長さ2減の回文があり、全中心を覆える。接頭・接尾の最長値を累積し、二つを分離する切れ目ごとに積を試す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-expiring-position-equality"></a>

## 期限付き比較位置除外・文字交換・二文字列一致クエリ

等長の二文字列を保持する。指定位置を期限付きで両列の比較から除く操作、任意の二セルを交換する操作、除外位置を無視した二列一致照会を時刻順に処理する。

- **API:** `TimedBlockedWordComparison(a,b); block(t,p,duration); exchange(t,row1,p,row2,q); equal(t)`。行番号は0/1、時刻非減少、非表示は半開区間。重複指定では期限の長い方を残す。
- **根拠:** 表示中の不一致数を持つ。交換は関係する高々2位置の寄与だけを更新する。最小ヒープから期限切れを復帰させ、古い期限のイベントは現期限との照合で無視する。
- **計算量:** 構築 $O(N)$、$Q$ 操作で合計 $O(Q\log(Q+2))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSupplyAndMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto tape=minimum_suffix_word_tape({"time","me","bell"}); assert(tape.tape.size()==10);
    assert(palindromic_ordered_join_pairs({"ab","ba","z"}).size()==2);
    assert(DictionaryRootShortener({"cat","cattle"}).shorten("cattle")=="cat");
    assert(longest_prefix_buildable_word({"w","wo","wor","word","work"})=="word");
    assert(lexicographic_run_limited_supply("cczazcc",3)=="zzcccac");
    assert(separate_almost_equal_neighbors("aaaaa").edits==2);
    assert(maximize_flexible_match_intervals("aac","bbc",1).intervals==6);
    assert(unlisted_joined_username({"ab","cd"},{},5,5)=="ab_cd");
    assert(max_product_two_odd_palindromes("ababbb")==9);
    TimedBlockedWordComparison q("ab","ac"); q.block(0,1,2);
    assert(q.equal(1) && !q.equal(2));
}
~~~
