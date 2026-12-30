---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/WordSupplyAndMatching.hpp
    title: "\u6587\u5B57\u983B\u5EA6\u30FB\u8F9E\u66F8\u63A5\u982D\u8F9E\u30FB\u6587\
      \u5B57\u5217\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ bad_==0;}\n};\n} // namespace eez::daily\n#line 3 \"tests/sequence_text2_06.cpp\"\
    \n#include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;static std::size_t checks;\ntemplate<class F>static void words(const\
    \ S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool\
    \ pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void\
    \ dictionaries(){\n    W all{\"\",\"a\",\"b\",\"ab\",\"ba\",\"aa\",\"baa\",\"\
    abb\"};\n    for(auto& x:all)for(auto& y:all)for(auto& z:all){W dict{x,y,z};\n\
    \        const auto t=minimum_suffix_word_tape(dict);std::size_t best=1000;\n\
    \        for(unsigned mask=0;mask<8;++mask){W tape;std::size_t sum=0;for(unsigned\
    \ j=0;j<3;++j)if(mask>>j&1){tape.push_back(dict[j]);sum+=dict[j].size()+1;}\n\
    \            if(std::all_of(dict.begin(),dict.end(),[&](const S& s){return std::any_of(tape.begin(),tape.end(),[&](const\
    \ S&w){return w.ends_with(s);});}))best=std::min(best,sum);}\n        assert(t.tape.size()==best);for(std::size_t\
    \ i=0;i<dict.size();++i){auto p=t.offsets[i],end=t.tape.find('#',p);assert(end!=t.tape.npos&&t.tape.substr(p,end-p)==dict[i]);}++checks;\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> pairs;for(std::size_t\
    \ i=0;i<dict.size();++i)for(std::size_t j=0;j<dict.size();++j)if(i!=j&&pal(dict[i]+dict[j]))pairs.emplace_back(i,j);\n\
    \        auto got=palindromic_ordered_join_pairs(dict);std::sort(got.begin(),got.end());assert(got==pairs);++checks;\n\
    \        std::optional<S> target;for(auto&w:dict)if(!w.empty()){\n           \
    \ bool ok=true;for(std::size_t i=1;i<w.size();++i)ok&=std::find(dict.begin(),dict.end(),w.substr(0,i))!=dict.end();\n\
    \            if(ok&&(!target||w.size()>target->size()||(w.size()==target->size()&&w<*target)))target=w;}\n\
    \        assert(longest_prefix_buildable_word(dict)==target);++checks;\n     \
    \   dict.erase(std::remove(dict.begin(),dict.end(),\"\"),dict.end());DictionaryRootShortener\
    \ idx(dict);\n        words(\"ab\",5,[&](const S&s){S v=s;for(auto&w:dict)if(s.starts_with(w)&&v.size()>w.size())v=w;assert(v==idx.shorten(s));++checks;});\n\
    \    }\n}\nstatic void rearrange(){\n    words(\"abc\",6,[](S s){\n        std::array<S,5>\
    \ best;std::sort(s.begin(),s.end());\n        do{for(std::size_t i=0;i<=s.size();++i){auto\
    \ t=s.substr(0,i);unsigned m=0,run=0;char prev=0;\n            for(char c:t){run=c==prev?run+1:1;m=std::max(m,run);prev=c;}\n\
    \            for(unsigned j=m;j<best.size();++j)best[j]=std::max(best[j],t);}}while(std::next_permutation(s.begin(),s.end()));\n\
    \        for(std::size_t k=0;k<best.size();++k){assert(lexicographic_run_limited_supply(s,k)==best[k]);++checks;}\n\
    \    });\n    words(\"acd\",8,[](const S&s){\n        std::array<unsigned,26>\
    \ dp{};char last=0;\n        for(char c:s){std::array<unsigned,26> next;next.fill(100);\n\
    \            for(char y='a';y<='z';++y){for(char x='a';x<='z';++x)if(!last||x+1<y||y+1<x)\n\
    \                next[y-'a']=std::min(next[y-'a'],dp[x-'a']+(c!=y));}\n      \
    \      dp=next;last=c;}\n        auto got=separate_almost_equal_neighbors(s);assert(got.word.size()==s.size()&&got.edits==*std::min_element(dp.begin(),dp.end()));unsigned\
    \ dif=0;\n        for(std::size_t i=0;i<s.size();++i){auto c=got.word[i];assert(c>='a'&&c<='z');if(i)assert(std::abs(c-got.word[i-1])>=2);dif+=c!=s[i];}assert(dif==got.edits);++checks;\n\
    \        std::uint64_t best=0;for(std::size_t cut=1;cut<s.size();++cut){\n   \
    \         std::uint64_t l=0,r=0;\n            for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<=s.size();j+=2)if(pal(s.substr(i,j-i))){\n                if(j<=cut)l=std::max(l,std::uint64_t(j-i));\n\
    \                if(i>=cut)r=std::max(r,std::uint64_t(j-i));}\n            best=std::max(best,l*r);}\n\
    \        assert(best==max_product_two_odd_palindromes(s));++checks;\n    });\n\
    }\nstatic void names(){\n    std::vector<W> bags{W{},W{\"a\"},W{\"a\",\"a\"},W{\"\
    a\",\"b\",\"x\"},W{\"abc\",\"c\",\"bb\"},W{\"a\",\"a\",\"a\",\"b\"}};\n    for(auto\
    \ parts:bags)for(unsigned hi=1;hi<=9;++hi)for(unsigned lo=0;lo<=hi;++lo){\n  \
    \      std::set<S> possible;std::sort(parts.begin(),parts.end());\n        do{if(parts.empty())continue;\n\
    \            for(unsigned m=0;m<(1u<<hi);++m){S x;std::size_t j=0;for(unsigned\
    \ bit=0;bit<hi&&j<parts.size();++bit){\n                if((m>>bit)&1)x+='_';else\
    \ x+=parts[j++];}\n                bool valid=!x.empty()&&x.front()!='_'&&x.back()!='_'&&lo<=x.size()&&x.size()<=hi&&j==parts.size();\n\
    \                if(valid){W chunks;for(std::size_t l=0;l<x.size();){auto r=x.find('_',l);if(r==S::npos)r=x.size();chunks.push_back(x.substr(l,r-l));l=x.find_first_not_of('_',r);if(l==S::npos)break;}\n\
    \                    if(chunks==parts)possible.insert(x);}}\n        }while(std::next_permutation(parts.begin(),parts.end()));\n\
    \        for(int mode=0;mode<3;++mode){std::set<S> blocked;for(const auto&w:possible)if(mode==2||(mode==1&&w.size()%2))blocked.insert(w);\n\
    \            auto got=unlisted_joined_username(parts,blocked,lo,hi);assert(bool(got)==(blocked.size()!=possible.size()));if(got)assert(possible.contains(*got)&&!blocked.contains(*got));++checks;}\n\
    \    }\n}\nstatic void match(){\n    std::mt19937 rng(86273);for(int rep=0;rep<16000;++rep){std::size_t\
    \ n=rng()%9;S a(n,'a'),b=a;for(auto& c:a)c+=rng()%4;for(auto& c:b)c+=rng()%4;\n\
    \        std::size_t k=rng()%5;\n        auto score=[&](const S& chosen){\n  \
    \          std::uint64_t value=0;\n            for(std::size_t l=0;l<n;++l){\n\
    \                for(std::size_t r=l;r<n;++r){\n                    bool ok=true;\n\
    \                    for(std::size_t i=l;i<=r;++i){\n                        if(a[i]!=b[i]&&chosen.find(a[i])==S::npos)ok=false;\n\
    \                    }\n                    value+=ok;\n                }\n  \
    \          }\n            return value;\n        };\n        std::uint64_t best=0;for(unsigned\
    \ m=0;m<16;++m)if(std::size_t(std::popcount(m))<=k){\n            S chars;for(unsigned\
    \ j=0;j<4;++j)if(m>>j&1)chars+=char('a'+j);best=std::max(best,score(chars));}\n\
    \        auto got=maximize_flexible_match_intervals(a,b,k);assert(got.intervals==best&&got.chosen.size()<=k&&score(got.chosen)==best);++checks;\n\
    \        if(!n)continue;\n        std::array<S,2>w{a,b};std::uint64_t t=0;std::vector<std::uint64_t>\
    \ till(n);TimedBlockedWordComparison st(a,b);\n        for(unsigned step=0;step<30;++step){t+=rng()%3;auto\
    \ i=rng()%n,j=rng()%n;int r=rng()%2,z=rng()%2;\n            if(rng()%2){unsigned\
    \ d=rng()%8;st.block(t,i,d);till[i]=std::max(till[i],t+d);}\n            else{st.exchange(t,r,i,z,j);std::swap(w[r][i],w[z][j]);}\n\
    \            bool ok=true;for(std::size_t p=0;p<n;++p)if(till[p]<=t&&w[0][p]!=w[1][p])ok=false;assert(st.equal(t)==ok);++checks;}\n\
    \    }\n}\nint main(){dictionaries();rearrange();names();match();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  code: "#include \"../daily/string/WordSupplyAndMatching.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;static std::size_t checks;\ntemplate<class F>static void words(const\
    \ S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool\
    \ pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\nstatic void\
    \ dictionaries(){\n    W all{\"\",\"a\",\"b\",\"ab\",\"ba\",\"aa\",\"baa\",\"\
    abb\"};\n    for(auto& x:all)for(auto& y:all)for(auto& z:all){W dict{x,y,z};\n\
    \        const auto t=minimum_suffix_word_tape(dict);std::size_t best=1000;\n\
    \        for(unsigned mask=0;mask<8;++mask){W tape;std::size_t sum=0;for(unsigned\
    \ j=0;j<3;++j)if(mask>>j&1){tape.push_back(dict[j]);sum+=dict[j].size()+1;}\n\
    \            if(std::all_of(dict.begin(),dict.end(),[&](const S& s){return std::any_of(tape.begin(),tape.end(),[&](const\
    \ S&w){return w.ends_with(s);});}))best=std::min(best,sum);}\n        assert(t.tape.size()==best);for(std::size_t\
    \ i=0;i<dict.size();++i){auto p=t.offsets[i],end=t.tape.find('#',p);assert(end!=t.tape.npos&&t.tape.substr(p,end-p)==dict[i]);}++checks;\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> pairs;for(std::size_t\
    \ i=0;i<dict.size();++i)for(std::size_t j=0;j<dict.size();++j)if(i!=j&&pal(dict[i]+dict[j]))pairs.emplace_back(i,j);\n\
    \        auto got=palindromic_ordered_join_pairs(dict);std::sort(got.begin(),got.end());assert(got==pairs);++checks;\n\
    \        std::optional<S> target;for(auto&w:dict)if(!w.empty()){\n           \
    \ bool ok=true;for(std::size_t i=1;i<w.size();++i)ok&=std::find(dict.begin(),dict.end(),w.substr(0,i))!=dict.end();\n\
    \            if(ok&&(!target||w.size()>target->size()||(w.size()==target->size()&&w<*target)))target=w;}\n\
    \        assert(longest_prefix_buildable_word(dict)==target);++checks;\n     \
    \   dict.erase(std::remove(dict.begin(),dict.end(),\"\"),dict.end());DictionaryRootShortener\
    \ idx(dict);\n        words(\"ab\",5,[&](const S&s){S v=s;for(auto&w:dict)if(s.starts_with(w)&&v.size()>w.size())v=w;assert(v==idx.shorten(s));++checks;});\n\
    \    }\n}\nstatic void rearrange(){\n    words(\"abc\",6,[](S s){\n        std::array<S,5>\
    \ best;std::sort(s.begin(),s.end());\n        do{for(std::size_t i=0;i<=s.size();++i){auto\
    \ t=s.substr(0,i);unsigned m=0,run=0;char prev=0;\n            for(char c:t){run=c==prev?run+1:1;m=std::max(m,run);prev=c;}\n\
    \            for(unsigned j=m;j<best.size();++j)best[j]=std::max(best[j],t);}}while(std::next_permutation(s.begin(),s.end()));\n\
    \        for(std::size_t k=0;k<best.size();++k){assert(lexicographic_run_limited_supply(s,k)==best[k]);++checks;}\n\
    \    });\n    words(\"acd\",8,[](const S&s){\n        std::array<unsigned,26>\
    \ dp{};char last=0;\n        for(char c:s){std::array<unsigned,26> next;next.fill(100);\n\
    \            for(char y='a';y<='z';++y){for(char x='a';x<='z';++x)if(!last||x+1<y||y+1<x)\n\
    \                next[y-'a']=std::min(next[y-'a'],dp[x-'a']+(c!=y));}\n      \
    \      dp=next;last=c;}\n        auto got=separate_almost_equal_neighbors(s);assert(got.word.size()==s.size()&&got.edits==*std::min_element(dp.begin(),dp.end()));unsigned\
    \ dif=0;\n        for(std::size_t i=0;i<s.size();++i){auto c=got.word[i];assert(c>='a'&&c<='z');if(i)assert(std::abs(c-got.word[i-1])>=2);dif+=c!=s[i];}assert(dif==got.edits);++checks;\n\
    \        std::uint64_t best=0;for(std::size_t cut=1;cut<s.size();++cut){\n   \
    \         std::uint64_t l=0,r=0;\n            for(std::size_t i=0;i<s.size();++i)for(std::size_t\
    \ j=i+1;j<=s.size();j+=2)if(pal(s.substr(i,j-i))){\n                if(j<=cut)l=std::max(l,std::uint64_t(j-i));\n\
    \                if(i>=cut)r=std::max(r,std::uint64_t(j-i));}\n            best=std::max(best,l*r);}\n\
    \        assert(best==max_product_two_odd_palindromes(s));++checks;\n    });\n\
    }\nstatic void names(){\n    std::vector<W> bags{W{},W{\"a\"},W{\"a\",\"a\"},W{\"\
    a\",\"b\",\"x\"},W{\"abc\",\"c\",\"bb\"},W{\"a\",\"a\",\"a\",\"b\"}};\n    for(auto\
    \ parts:bags)for(unsigned hi=1;hi<=9;++hi)for(unsigned lo=0;lo<=hi;++lo){\n  \
    \      std::set<S> possible;std::sort(parts.begin(),parts.end());\n        do{if(parts.empty())continue;\n\
    \            for(unsigned m=0;m<(1u<<hi);++m){S x;std::size_t j=0;for(unsigned\
    \ bit=0;bit<hi&&j<parts.size();++bit){\n                if((m>>bit)&1)x+='_';else\
    \ x+=parts[j++];}\n                bool valid=!x.empty()&&x.front()!='_'&&x.back()!='_'&&lo<=x.size()&&x.size()<=hi&&j==parts.size();\n\
    \                if(valid){W chunks;for(std::size_t l=0;l<x.size();){auto r=x.find('_',l);if(r==S::npos)r=x.size();chunks.push_back(x.substr(l,r-l));l=x.find_first_not_of('_',r);if(l==S::npos)break;}\n\
    \                    if(chunks==parts)possible.insert(x);}}\n        }while(std::next_permutation(parts.begin(),parts.end()));\n\
    \        for(int mode=0;mode<3;++mode){std::set<S> blocked;for(const auto&w:possible)if(mode==2||(mode==1&&w.size()%2))blocked.insert(w);\n\
    \            auto got=unlisted_joined_username(parts,blocked,lo,hi);assert(bool(got)==(blocked.size()!=possible.size()));if(got)assert(possible.contains(*got)&&!blocked.contains(*got));++checks;}\n\
    \    }\n}\nstatic void match(){\n    std::mt19937 rng(86273);for(int rep=0;rep<16000;++rep){std::size_t\
    \ n=rng()%9;S a(n,'a'),b=a;for(auto& c:a)c+=rng()%4;for(auto& c:b)c+=rng()%4;\n\
    \        std::size_t k=rng()%5;\n        auto score=[&](const S& chosen){\n  \
    \          std::uint64_t value=0;\n            for(std::size_t l=0;l<n;++l){\n\
    \                for(std::size_t r=l;r<n;++r){\n                    bool ok=true;\n\
    \                    for(std::size_t i=l;i<=r;++i){\n                        if(a[i]!=b[i]&&chosen.find(a[i])==S::npos)ok=false;\n\
    \                    }\n                    value+=ok;\n                }\n  \
    \          }\n            return value;\n        };\n        std::uint64_t best=0;for(unsigned\
    \ m=0;m<16;++m)if(std::size_t(std::popcount(m))<=k){\n            S chars;for(unsigned\
    \ j=0;j<4;++j)if(m>>j&1)chars+=char('a'+j);best=std::max(best,score(chars));}\n\
    \        auto got=maximize_flexible_match_intervals(a,b,k);assert(got.intervals==best&&got.chosen.size()<=k&&score(got.chosen)==best);++checks;\n\
    \        if(!n)continue;\n        std::array<S,2>w{a,b};std::uint64_t t=0;std::vector<std::uint64_t>\
    \ till(n);TimedBlockedWordComparison st(a,b);\n        for(unsigned step=0;step<30;++step){t+=rng()%3;auto\
    \ i=rng()%n,j=rng()%n;int r=rng()%2,z=rng()%2;\n            if(rng()%2){unsigned\
    \ d=rng()%8;st.block(t,i,d);till[i]=std::max(till[i],t+d);}\n            else{st.exchange(t,r,i,z,j);std::swap(w[r][i],w[z][j]);}\n\
    \            bool ok=true;for(std::size_t p=0;p<n;++p)if(till[p]<=t&&w[0][p]!=w[1][p])ok=false;assert(st.equal(t)==ok);++checks;}\n\
    \    }\n}\nint main(){dictionaries();rearrange();names();match();std::cout<<checks<<\"\
    \ independent checks\\n\";}\n"
  dependsOn:
  - daily/string/WordSupplyAndMatching.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/sequence_text2_06.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:34:40+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_06.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_06.cpp
- /library/tests/sequence_text2_06.cpp.html
title: tests/sequence_text2_06.cpp
---
