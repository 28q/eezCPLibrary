---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_35.cpp
    title: tests/sequence_text2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_35_samples.cpp
    title: tests/sequence_text2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/RankedWordFamiliesAndRhymePlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/RankedWordFamiliesAndRhymePlans.hpp
  bundledCode: "#line 2 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/RankedWordFamiliesAndRhymePlans.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\
    \n#include <array>\n#line 9 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\
    \n#include <map>\n#line 11 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\
    \n#include <optional>\n#line 14 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\
    \n#include <string>\n#line 18 \"daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\
    \nnamespace eez::daily {\nnamespace ranked_word_detail {\ninline int size(std::size_t\
    \ n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error(\"\
    word index\");return int(n);}\nconstexpr int mod=998244353;\n}\nclass SelfDescribingRunWords{\n\
    public:\n    static int distinct_subsequences(std::span<const int> a){\n     \
    \   int n=ranked_word_detail::size(a.size());std::vector<std::vector<int>> pos(n+1);std::vector<int>\
    \ pref(n+1);\n        for(int i=1;i<=n;++i){int v=a[i-1];if(v<=0)throw std::invalid_argument(\"\
    positive run values\");int fresh=0;\n            if(v<=n){auto& p=pos[v];p.push_back(i);int\
    \ m=int(p.size());if(m>=v){int l=m==v?0:p[m-v-1],r=p[m-v];\n                 \
    \   fresh=pref[r-1]-pref[l]+(l==0);if(fresh<0)fresh+=ranked_word_detail::mod;}}\n\
    \            pref[i]=(pref[i-1]+fresh)%ranked_word_detail::mod;\n        }return\
    \ pref[n];\n    }\n    static std::uint64_t distinct_factors(std::span<const int>\
    \ a){\n        ranked_word_detail::size(a.size());std::vector<int> key,len;\n\
    \        for(int x:a){if(x<=0)throw std::invalid_argument(\"positive run values\"\
    );if(key.empty()||key.back()!=x){key.push_back(x);len.push_back(1);}else ++len.back();}\n\
    \        const int m=int(key.size());std::vector<int> cap(m),p;int tail=0;\n \
    \       for(int i=m;i-->0;){if(len[i]>=key[i]){cap[i]=1+tail;p.push_back(i);}tail=(len[i]<key[i]?0:len[i]==key[i]?1+tail:1);}\n\
    \        SuffixIndex ix{std::span<const int>(key)};std::sort(p.begin(),p.end(),[&](int\
    \ i,int j){return ix.compare(i,i+cap[i],j,j+cap[j])<0;});\n        std::uint64_t\
    \ ans=0;int prev=-1;for(int i:p){int common=prev<0?0:std::min({cap[i],cap[prev],ix.lce(i,prev)});ans+=cap[i]-common;prev=i;}return\
    \ ans;\n    }\n};\ninline std::optional<std::string> kth_bounded_width_binary_word(std::size_t\
    \ width,std::string_view rank){\n    if(rank.empty()||rank.front()!='1'||rank.find_first_not_of(\"\
    01\")!=rank.npos)throw std::invalid_argument(\"canonical positive binary rank\"\
    );\n    if(rank.size()>width)return {};\n    auto bits=std::vector<unsigned char>(width);std::size_t\
    \ ones=0;for(std::size_t i=0;i<rank.size();++i){bits[i]=static_cast<unsigned char>(rank[rank.size()-1-i]-'0');ones+=bits[i];}\n\
    \    std::string out=\"1\";for(auto h=width-1;!(ones==1&&bits[0]);--h){if(bits[h]&&ones>1){bits[h]=0;--ones;out+='1';}\n\
    \        else{std::size_t j=0;while(!bits[j]){bits[j++]=1;++ones;}bits[j]=0;--ones;out+='0';}}\n\
    \    return out;\n}\ninline int longest_palindromic_subsequence_after_replacements(std::string_view\
    \ s,std::size_t edits){\n    int n=ranked_word_detail::size(s.size());if(!n)return\
    \ 0;int k=int(std::min(edits,std::size_t(n/2)));\n    std::vector<std::vector<int>>\
    \ prev(n,std::vector<int>(k+1)),cur=prev;\n    for(int i=n;i-->0;){std::fill(cur[i].begin(),cur[i].end(),1);\n\
    \        for(int j=i+1;j<n;++j){int cost=s[i]!=s[j];for(int b=0;b<=k;++b){int\
    \ v=std::max(prev[j][b],cur[j-1][b]);if(b>=cost)v=std::max(v,prev[j-1][b-cost]+2);cur[j][b]=v;}}cur.swap(prev);}\n\
    \    return prev.back()[k];\n}\ninline int count_rhyme_class_poems(std::span<const\
    \ std::pair<int,int>> words,int syllables,std::string_view scheme){\n    constexpr\
    \ int p=1000000007;if(syllables<=0)throw std::invalid_argument(\"positive line\
    \ length\");\n    std::vector<int> d(std::size_t(syllables)+1);d[0]=1;\n    for(auto\
    \ [n,c]:words){(void)c;if(n<=0)throw std::invalid_argument(\"word syllables\"\
    );}\n    for(int i=1;i<=syllables;++i)for(auto [n,c]:words){(void)c;if(i>=n){d[i]+=d[i-n];if(d[i]>=p)d[i]-=p;}}\n\
    \    std::map<int,int> ends;for(auto [n,c]:words)if(n<=syllables){auto& v=ends[c];v=(v+d[syllables-n])%p;}\n\
    \    std::map<char,std::size_t> reps;for(char c:scheme)++reps[c];std::int64_t\
    \ ans=1;\n    for(auto [tag,m]:reps){(void)tag;std::int64_t sum=0;for(auto [cl,v]:ends){(void)cl;std::int64_t\
    \ pow=1,base=v;for(auto k=m;k;k/=2){if(k%2)pow=pow*base%p;base=base*base%p;}sum=(sum+pow)%p;}ans=ans*sum%p;}return\
    \ int(ans);\n}\nclass ThreeLetterFissionIndex{\n    std::vector<int> prefix_{0};std::string\
    \ abc_;\n    int value(char c)const{auto i=abc_.find(c);if(i==abc_.npos)throw\
    \ std::invalid_argument(\"symbol outside alphabet\");return int(i)+1;}\npublic:\n\
    \    explicit ThreeLetterFissionIndex(std::string_view s,std::string alphabet=\"\
    COW\"):abc_(std::move(alphabet)){\n        if(abc_.size()!=3||abc_[0]==abc_[1]||abc_[1]==abc_[2]||abc_[0]==abc_[2])throw\
    \ std::invalid_argument(\"three distinct symbols\");\n        for(char c:s){int\
    \ v=prefix_.back()^value(c);prefix_.push_back(v);}\n    }\n    std::optional<char>\
    \ single(std::size_t l,std::size_t r)const{if(l>r||r>=prefix_.size())throw std::out_of_range(\"\
    range\");\n        int x=prefix_[l]^prefix_[r];if(!x)return {};return abc_[x-1];}\n\
    };\nstruct EndTrimSubstitutionPlan{std::size_t begin,end,cost;bool change_left,change_right;};\n\
    inline std::optional<EndTrimSubstitutionPlan> cheapest_end_trims_and_replacements(std::string_view\
    \ s,std::string_view t){\n    if(t.size()>s.size())return {};\n    if(t.empty())return\
    \ EndTrimSubstitutionPlan{0,0,s.size(),false,false};\n    std::vector<std::size_t>\
    \ hits;\n    if(t.size()<=2){for(std::size_t l=0;l<=s.size()-t.size();++l)hits.push_back(l);}\n\
    \    else{auto p=t.substr(1,t.size()-2);std::vector<std::size_t> fail(p.size());\n\
    \        for(std::size_t i=1,k=0;i<p.size();++i){while(k&&p[k]!=p[i])k=fail[k-1];if(p[k]==p[i])++k;fail[i]=k;}\n\
    \        for(std::size_t i=0,k=0;i<s.size();++i){while(k&&p[k]!=s[i])k=fail[k-1];if(p[k]==s[i])++k;if(k==p.size()){if(i>=k&&i+1<s.size())hits.push_back(i-k);k=fail[k-1];}}}\n\
    \    std::optional<EndTrimSubstitutionPlan> best;for(auto l:hits){auto r=l+t.size();bool\
    \ a=s[l]!=t.front(),b=t.size()>1&&s[r-1]!=t.back();auto cost=s.size()-t.size()+a+b;if(!best||best->cost>cost)best=EndTrimSubstitutionPlan{l,r,cost,a,b};}return\
    \ best;\n}\ninline std::optional<std::pair<int,int>> shortest_separating_aligned_block(const\
    \ std::vector<std::string>& a,const std::vector<std::string>& b){\n    if(a.empty()||b.empty())throw\
    \ std::invalid_argument(\"two nonempty classes\");\n    int w=ranked_word_detail::size(a[0].size());std::string\
    \ all;std::vector<std::pair<int,int>> rows;\n    for(int group:{0,1})for(auto&\
    \ s:group?b:a){if(s.size()!=std::size_t(w))throw std::invalid_argument(\"equal\
    \ width\");\n        if(s.size()>std::size_t(std::numeric_limits<int>::max()/2-1)-all.size())throw\
    \ std::length_error(\"suffix index\");\n        rows.emplace_back(int(all.size()),group);all+=s;}\n\
    \    SuffixIndex ix(all);std::optional<std::pair<int,int>> best;\n    for(int\
    \ l=0;l<w;++l){std::sort(rows.begin(),rows.end(),[&](auto x,auto y){return ix.rank(x.first+l)<ix.rank(y.first+l);});int\
    \ longest=0;\n        for(std::size_t i=1;i<rows.size();++i)if(rows[i].second!=rows[i-1].second)longest=std::max(longest,std::min(w-l,ix.lce(rows[i].first+l,rows[i-1].first+l)));\n\
    \        if(longest<w-l&&(!best||longest+1<best->second-best->first))best={l,l+longest+1};}\n\
    \    return best;\n}\ninline std::vector<std::size_t> possible_first_words_by_alphabet(const\
    \ std::vector<std::string>& words){\n    struct Node{std::array<int,26> child{};bool\
    \ word=false;};std::vector<Node> trie(1);\n    for(auto& w:words){int i=0;for(char\
    \ c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");int h=c-'a';if(!trie[i].child[h]){trie[i].child[h]=ranked_word_detail::size(trie.size());trie.emplace_back();}i=trie[i].child[h];}trie[i].word=true;}\n\
    \    std::vector<std::size_t> ans;for(std::size_t j=0;j<words.size();++j){std::array<unsigned,26>\
    \ edges{};int i=0;bool ok=true;\n        for(char c:words[j]){if(trie[i].word){ok=false;break;}int\
    \ d=c-'a';for(int b=0;b<26;++b)if(b!=d&&trie[i].child[b])edges[d]|=1u<<b;i=trie[i].child[d];}\n\
    \        if(!ok)continue;\n        unsigned remain=(1u<<26)-1;for(int k=0;k<26;++k){bool\
    \ found=false;for(int v=0;v<26;++v)if((remain>>v&1)&&!(edges[v]&remain)){remain^=1u<<v;found=true;break;}if(!found)break;}\n\
    \        if(!remain)ans.push_back(j);\n    }return ans;\n}\nstruct AlphabetPassPlan{int\
    \ passes;std::string alphabet;};\ninline AlphabetPassPlan minimum_passes_over_a_chosen_alphabet(std::string_view\
    \ s){\n    int n=ranked_word_detail::size(s.size());if(!n)return {0,\"\"};std::array<int,256>\
    \ id;id.fill(-1);std::string symbols;\n    for(unsigned char c:s)if(id[c]<0){id[c]=int(symbols.size());symbols+=char(c);}\n\
    \    int k=int(symbols.size());if(k>20)throw std::length_error(\"at most 20 distinct\
    \ symbols\");\n    std::vector<std::vector<int>> trans(k,std::vector<int>(k));for(int\
    \ i=1;i<n;++i)++trans[id[static_cast<unsigned char>(s[i-1])]][id[static_cast<unsigned\
    \ char>(s[i])]];\n    int split=k/2,lo=1<<split,hi=1<<(k-split);std::vector<std::vector<int>>\
    \ lower(k,std::vector<int>(lo)),upper(k,std::vector<int>(hi));\n    for(int c=0;c<k;++c){for(unsigned\
    \ m=1;m<unsigned(lo);++m)lower[c][m]=lower[c][m&(m-1)]+trans[c][std::countr_zero(m)];\n\
    \        for(unsigned m=1;m<unsigned(hi);++m)upper[c][m]=upper[c][m&(m-1)]+trans[c][split+std::countr_zero(m)];}\n\
    \    int full=(1<<k)-1;std::vector<int>d(full+1,n+1),take(full+1);d[0]=1;\n  \
    \  for(int m=1;m<=full;++m)for(unsigned b=m;b;b&=b-1){int c=std::countr_zero(b);int\
    \ v=d[m^(1<<c)]+lower[c][m&(lo-1)]+upper[c][m>>split];if(v<d[m]){d[m]=v;take[m]=c;}}\n\
    \    std::string order;for(int m=full;m;){int c=take[m];order+=symbols[c];m^=1<<c;}std::reverse(order.begin(),order.end());return\
    \ {d[full],order};\n}\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ possible_unique_anagram_list_ranks(const std::vector<std::string>& words){\n\
    \    std::map<std::string,std::vector<std::size_t>> bags;for(std::size_t i=0;i<words.size();++i){auto\
    \ key=words[i];std::sort(key.begin(),key.end());bags[std::move(key)].push_back(i);}\n\
    \    std::vector<std::string> mins,maxs;for(auto& [key,idx]:bags){auto l=key,h=key;std::reverse(h.begin(),h.end());for(std::size_t\
    \ j=0;j<idx.size();++j){if(j&&!std::next_permutation(l.begin(),l.end()))return\
    \ {};if(j)std::prev_permutation(h.begin(),h.end());mins.push_back(l);maxs.push_back(h);}}\n\
    \    std::sort(mins.begin(),mins.end());std::sort(maxs.begin(),maxs.end());std::vector<std::pair<std::size_t,std::size_t>>\
    \ ans(words.size());\n    for(auto& [key,idx]:bags){auto h=key;std::reverse(h.begin(),h.end());std::size_t\
    \ lo=1+(std::lower_bound(maxs.begin(),maxs.end(),key)-maxs.begin()),hi=std::upper_bound(mins.begin(),mins.end(),h)-mins.begin();for(auto\
    \ j:idx)ans[j]={lo,hi};}return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RankedWordFamiliesAndRhymePlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/RankedWordFamiliesAndRhymePlans.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <bit>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\nnamespace eez::daily\
    \ {\nnamespace ranked_word_detail {\ninline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw\
    \ std::length_error(\"word index\");return int(n);}\nconstexpr int mod=998244353;\n\
    }\nclass SelfDescribingRunWords{\npublic:\n    static int distinct_subsequences(std::span<const\
    \ int> a){\n        int n=ranked_word_detail::size(a.size());std::vector<std::vector<int>>\
    \ pos(n+1);std::vector<int> pref(n+1);\n        for(int i=1;i<=n;++i){int v=a[i-1];if(v<=0)throw\
    \ std::invalid_argument(\"positive run values\");int fresh=0;\n            if(v<=n){auto&\
    \ p=pos[v];p.push_back(i);int m=int(p.size());if(m>=v){int l=m==v?0:p[m-v-1],r=p[m-v];\n\
    \                    fresh=pref[r-1]-pref[l]+(l==0);if(fresh<0)fresh+=ranked_word_detail::mod;}}\n\
    \            pref[i]=(pref[i-1]+fresh)%ranked_word_detail::mod;\n        }return\
    \ pref[n];\n    }\n    static std::uint64_t distinct_factors(std::span<const int>\
    \ a){\n        ranked_word_detail::size(a.size());std::vector<int> key,len;\n\
    \        for(int x:a){if(x<=0)throw std::invalid_argument(\"positive run values\"\
    );if(key.empty()||key.back()!=x){key.push_back(x);len.push_back(1);}else ++len.back();}\n\
    \        const int m=int(key.size());std::vector<int> cap(m),p;int tail=0;\n \
    \       for(int i=m;i-->0;){if(len[i]>=key[i]){cap[i]=1+tail;p.push_back(i);}tail=(len[i]<key[i]?0:len[i]==key[i]?1+tail:1);}\n\
    \        SuffixIndex ix{std::span<const int>(key)};std::sort(p.begin(),p.end(),[&](int\
    \ i,int j){return ix.compare(i,i+cap[i],j,j+cap[j])<0;});\n        std::uint64_t\
    \ ans=0;int prev=-1;for(int i:p){int common=prev<0?0:std::min({cap[i],cap[prev],ix.lce(i,prev)});ans+=cap[i]-common;prev=i;}return\
    \ ans;\n    }\n};\ninline std::optional<std::string> kth_bounded_width_binary_word(std::size_t\
    \ width,std::string_view rank){\n    if(rank.empty()||rank.front()!='1'||rank.find_first_not_of(\"\
    01\")!=rank.npos)throw std::invalid_argument(\"canonical positive binary rank\"\
    );\n    if(rank.size()>width)return {};\n    auto bits=std::vector<unsigned char>(width);std::size_t\
    \ ones=0;for(std::size_t i=0;i<rank.size();++i){bits[i]=static_cast<unsigned char>(rank[rank.size()-1-i]-'0');ones+=bits[i];}\n\
    \    std::string out=\"1\";for(auto h=width-1;!(ones==1&&bits[0]);--h){if(bits[h]&&ones>1){bits[h]=0;--ones;out+='1';}\n\
    \        else{std::size_t j=0;while(!bits[j]){bits[j++]=1;++ones;}bits[j]=0;--ones;out+='0';}}\n\
    \    return out;\n}\ninline int longest_palindromic_subsequence_after_replacements(std::string_view\
    \ s,std::size_t edits){\n    int n=ranked_word_detail::size(s.size());if(!n)return\
    \ 0;int k=int(std::min(edits,std::size_t(n/2)));\n    std::vector<std::vector<int>>\
    \ prev(n,std::vector<int>(k+1)),cur=prev;\n    for(int i=n;i-->0;){std::fill(cur[i].begin(),cur[i].end(),1);\n\
    \        for(int j=i+1;j<n;++j){int cost=s[i]!=s[j];for(int b=0;b<=k;++b){int\
    \ v=std::max(prev[j][b],cur[j-1][b]);if(b>=cost)v=std::max(v,prev[j-1][b-cost]+2);cur[j][b]=v;}}cur.swap(prev);}\n\
    \    return prev.back()[k];\n}\ninline int count_rhyme_class_poems(std::span<const\
    \ std::pair<int,int>> words,int syllables,std::string_view scheme){\n    constexpr\
    \ int p=1000000007;if(syllables<=0)throw std::invalid_argument(\"positive line\
    \ length\");\n    std::vector<int> d(std::size_t(syllables)+1);d[0]=1;\n    for(auto\
    \ [n,c]:words){(void)c;if(n<=0)throw std::invalid_argument(\"word syllables\"\
    );}\n    for(int i=1;i<=syllables;++i)for(auto [n,c]:words){(void)c;if(i>=n){d[i]+=d[i-n];if(d[i]>=p)d[i]-=p;}}\n\
    \    std::map<int,int> ends;for(auto [n,c]:words)if(n<=syllables){auto& v=ends[c];v=(v+d[syllables-n])%p;}\n\
    \    std::map<char,std::size_t> reps;for(char c:scheme)++reps[c];std::int64_t\
    \ ans=1;\n    for(auto [tag,m]:reps){(void)tag;std::int64_t sum=0;for(auto [cl,v]:ends){(void)cl;std::int64_t\
    \ pow=1,base=v;for(auto k=m;k;k/=2){if(k%2)pow=pow*base%p;base=base*base%p;}sum=(sum+pow)%p;}ans=ans*sum%p;}return\
    \ int(ans);\n}\nclass ThreeLetterFissionIndex{\n    std::vector<int> prefix_{0};std::string\
    \ abc_;\n    int value(char c)const{auto i=abc_.find(c);if(i==abc_.npos)throw\
    \ std::invalid_argument(\"symbol outside alphabet\");return int(i)+1;}\npublic:\n\
    \    explicit ThreeLetterFissionIndex(std::string_view s,std::string alphabet=\"\
    COW\"):abc_(std::move(alphabet)){\n        if(abc_.size()!=3||abc_[0]==abc_[1]||abc_[1]==abc_[2]||abc_[0]==abc_[2])throw\
    \ std::invalid_argument(\"three distinct symbols\");\n        for(char c:s){int\
    \ v=prefix_.back()^value(c);prefix_.push_back(v);}\n    }\n    std::optional<char>\
    \ single(std::size_t l,std::size_t r)const{if(l>r||r>=prefix_.size())throw std::out_of_range(\"\
    range\");\n        int x=prefix_[l]^prefix_[r];if(!x)return {};return abc_[x-1];}\n\
    };\nstruct EndTrimSubstitutionPlan{std::size_t begin,end,cost;bool change_left,change_right;};\n\
    inline std::optional<EndTrimSubstitutionPlan> cheapest_end_trims_and_replacements(std::string_view\
    \ s,std::string_view t){\n    if(t.size()>s.size())return {};\n    if(t.empty())return\
    \ EndTrimSubstitutionPlan{0,0,s.size(),false,false};\n    std::vector<std::size_t>\
    \ hits;\n    if(t.size()<=2){for(std::size_t l=0;l<=s.size()-t.size();++l)hits.push_back(l);}\n\
    \    else{auto p=t.substr(1,t.size()-2);std::vector<std::size_t> fail(p.size());\n\
    \        for(std::size_t i=1,k=0;i<p.size();++i){while(k&&p[k]!=p[i])k=fail[k-1];if(p[k]==p[i])++k;fail[i]=k;}\n\
    \        for(std::size_t i=0,k=0;i<s.size();++i){while(k&&p[k]!=s[i])k=fail[k-1];if(p[k]==s[i])++k;if(k==p.size()){if(i>=k&&i+1<s.size())hits.push_back(i-k);k=fail[k-1];}}}\n\
    \    std::optional<EndTrimSubstitutionPlan> best;for(auto l:hits){auto r=l+t.size();bool\
    \ a=s[l]!=t.front(),b=t.size()>1&&s[r-1]!=t.back();auto cost=s.size()-t.size()+a+b;if(!best||best->cost>cost)best=EndTrimSubstitutionPlan{l,r,cost,a,b};}return\
    \ best;\n}\ninline std::optional<std::pair<int,int>> shortest_separating_aligned_block(const\
    \ std::vector<std::string>& a,const std::vector<std::string>& b){\n    if(a.empty()||b.empty())throw\
    \ std::invalid_argument(\"two nonempty classes\");\n    int w=ranked_word_detail::size(a[0].size());std::string\
    \ all;std::vector<std::pair<int,int>> rows;\n    for(int group:{0,1})for(auto&\
    \ s:group?b:a){if(s.size()!=std::size_t(w))throw std::invalid_argument(\"equal\
    \ width\");\n        if(s.size()>std::size_t(std::numeric_limits<int>::max()/2-1)-all.size())throw\
    \ std::length_error(\"suffix index\");\n        rows.emplace_back(int(all.size()),group);all+=s;}\n\
    \    SuffixIndex ix(all);std::optional<std::pair<int,int>> best;\n    for(int\
    \ l=0;l<w;++l){std::sort(rows.begin(),rows.end(),[&](auto x,auto y){return ix.rank(x.first+l)<ix.rank(y.first+l);});int\
    \ longest=0;\n        for(std::size_t i=1;i<rows.size();++i)if(rows[i].second!=rows[i-1].second)longest=std::max(longest,std::min(w-l,ix.lce(rows[i].first+l,rows[i-1].first+l)));\n\
    \        if(longest<w-l&&(!best||longest+1<best->second-best->first))best={l,l+longest+1};}\n\
    \    return best;\n}\ninline std::vector<std::size_t> possible_first_words_by_alphabet(const\
    \ std::vector<std::string>& words){\n    struct Node{std::array<int,26> child{};bool\
    \ word=false;};std::vector<Node> trie(1);\n    for(auto& w:words){int i=0;for(char\
    \ c:w){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase\");int h=c-'a';if(!trie[i].child[h]){trie[i].child[h]=ranked_word_detail::size(trie.size());trie.emplace_back();}i=trie[i].child[h];}trie[i].word=true;}\n\
    \    std::vector<std::size_t> ans;for(std::size_t j=0;j<words.size();++j){std::array<unsigned,26>\
    \ edges{};int i=0;bool ok=true;\n        for(char c:words[j]){if(trie[i].word){ok=false;break;}int\
    \ d=c-'a';for(int b=0;b<26;++b)if(b!=d&&trie[i].child[b])edges[d]|=1u<<b;i=trie[i].child[d];}\n\
    \        if(!ok)continue;\n        unsigned remain=(1u<<26)-1;for(int k=0;k<26;++k){bool\
    \ found=false;for(int v=0;v<26;++v)if((remain>>v&1)&&!(edges[v]&remain)){remain^=1u<<v;found=true;break;}if(!found)break;}\n\
    \        if(!remain)ans.push_back(j);\n    }return ans;\n}\nstruct AlphabetPassPlan{int\
    \ passes;std::string alphabet;};\ninline AlphabetPassPlan minimum_passes_over_a_chosen_alphabet(std::string_view\
    \ s){\n    int n=ranked_word_detail::size(s.size());if(!n)return {0,\"\"};std::array<int,256>\
    \ id;id.fill(-1);std::string symbols;\n    for(unsigned char c:s)if(id[c]<0){id[c]=int(symbols.size());symbols+=char(c);}\n\
    \    int k=int(symbols.size());if(k>20)throw std::length_error(\"at most 20 distinct\
    \ symbols\");\n    std::vector<std::vector<int>> trans(k,std::vector<int>(k));for(int\
    \ i=1;i<n;++i)++trans[id[static_cast<unsigned char>(s[i-1])]][id[static_cast<unsigned\
    \ char>(s[i])]];\n    int split=k/2,lo=1<<split,hi=1<<(k-split);std::vector<std::vector<int>>\
    \ lower(k,std::vector<int>(lo)),upper(k,std::vector<int>(hi));\n    for(int c=0;c<k;++c){for(unsigned\
    \ m=1;m<unsigned(lo);++m)lower[c][m]=lower[c][m&(m-1)]+trans[c][std::countr_zero(m)];\n\
    \        for(unsigned m=1;m<unsigned(hi);++m)upper[c][m]=upper[c][m&(m-1)]+trans[c][split+std::countr_zero(m)];}\n\
    \    int full=(1<<k)-1;std::vector<int>d(full+1,n+1),take(full+1);d[0]=1;\n  \
    \  for(int m=1;m<=full;++m)for(unsigned b=m;b;b&=b-1){int c=std::countr_zero(b);int\
    \ v=d[m^(1<<c)]+lower[c][m&(lo-1)]+upper[c][m>>split];if(v<d[m]){d[m]=v;take[m]=c;}}\n\
    \    std::string order;for(int m=full;m;){int c=take[m];order+=symbols[c];m^=1<<c;}std::reverse(order.begin(),order.end());return\
    \ {d[full],order};\n}\ninline std::optional<std::vector<std::pair<std::size_t,std::size_t>>>\
    \ possible_unique_anagram_list_ranks(const std::vector<std::string>& words){\n\
    \    std::map<std::string,std::vector<std::size_t>> bags;for(std::size_t i=0;i<words.size();++i){auto\
    \ key=words[i];std::sort(key.begin(),key.end());bags[std::move(key)].push_back(i);}\n\
    \    std::vector<std::string> mins,maxs;for(auto& [key,idx]:bags){auto l=key,h=key;std::reverse(h.begin(),h.end());for(std::size_t\
    \ j=0;j<idx.size();++j){if(j&&!std::next_permutation(l.begin(),l.end()))return\
    \ {};if(j)std::prev_permutation(h.begin(),h.end());mins.push_back(l);maxs.push_back(h);}}\n\
    \    std::sort(mins.begin(),mins.end());std::sort(maxs.begin(),maxs.end());std::vector<std::pair<std::size_t,std::size_t>>\
    \ ans(words.size());\n    for(auto& [key,idx]:bags){auto h=key;std::reverse(h.begin(),h.end());std::size_t\
    \ lo=1+(std::lower_bound(maxs.begin(),maxs.end(),key)-maxs.begin()),hi=std::upper_bound(mins.begin(),mins.end(),h)-mins.begin();for(auto\
    \ j:idx)ans[j]={lo,hi};}return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: daily/string/RankedWordFamiliesAndRhymePlans.hpp
  requiredBy:
  - tests/sequence_text2_35.cpp
  - tests/sequence_text2_35_samples.cpp
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/RankedWordFamiliesAndRhymePlans.hpp
layout: document
title: "\u540C\u5B57\u533A\u9593\u306E\u62BD\u51FA\u30FB\u8F9E\u66F8\u9806\u4F4D\u30FB\
  \u7D42\u7AEF\u30AF\u30E9\u30B9\u4ED8\u304D\u5217\u6570"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-count-distinct-extractions-with-self-describing-runs"></a>

## 各極大同値区間の長さが値と等しい相異なる部分列・部分区間数

正整数列から、各極大同値連続区間の長さがその値である非空列を抽出する。部分列または連続区間として現れる相異なる値列の個数を求める。

- **API:** `SelfDescribingRunWords::distinct_subsequences(a); distinct_factors(a)`。値は任意の正整数。出現位置だけが違う同じ結果は一度だけ数える。
- **根拠:** 非連続版は各語の最左埋め込みの末尾でのみ数える。新たな v のランを完了するとき、直近v回の最初の位置とその一つ前の出現の間で終わる既存語を足す（前の出現がなければ空語も可）。区間版は開始と終了のランだけ切ってよいので、各開始ランの最大トークン長を逆算する。この長さで切った接尾辞を整列し、直前とのLCPを差し引く。
- **計算量:** 非連続版 $O(N)$ 時間・空間。ラン数を $R$ として区間版 $O(N+R\log R)$ 時間、別途 SuffixIndex の構築領域。

<a id="text-unrank-bounded-width-positive-binary-words"></a>

## 長さ上限付き二進表記の辞書順から語を選ぶ

先頭ゼロを持たない幅 $N$ 以下の全ての正の二進表記を辞書順に並べる。二進表記で指定した第 $X$ 語を求める。

- **API:** `kth_bounded_width_binary_word(width,rank)`。順位は1始まり、先頭1の非空二進語。百万桁も機械整数に変換しない。
- **根拠:** 接頭辞木の先行順で節点を選ぶ。下にh桁残るとき、右部分木は順位 $2^h+1$ から始まる。右選択は上位1ビット除去、左は順位を1減らす。借りで0が1に変わる総回数は、当初の0と以後1を0にした回数に抑えられる。
- **計算量:** $O(N)$ 時間・空間（範囲外入力の検査は順位文字数に比例）。

<a id="text-longest-palindrome-subsequence-after-budgeted-reletters"></a>

## 文字の置換予算で作れる最長回文部分列を求める

文字列の高々 $K$ 箇所を任意の一字に変えられる。編集後に取り出せる最長の回文部分列長を求める。

- **API:** `longest_palindromic_subsequence_after_replacements(s,edits)`。同字対の費用0、異字対は1。元列全体を回文にする必要はない。
- **根拠:** 両端の一方を捨てるか、二端を対にして不一致費用を払う。内部の必要予算と部分列長だけを持つ区間DPを、左端ごとに二行で更新する。
- **計算量:** $K'=\min(K,\lfloor N/2\rfloor)$ として $O(N^2(K'+1))$ 時間、$O(N(K'+1))$ 空間。

<a id="text-count-fixed-meter-lines-with-rhyme-classes"></a>

## 長さと終端クラス制約を満たす複数の文字列連結の個数

各辞書要素の正整数長とクラス番号、各行の合計長の指定値、行ごとの同値条件ラベルが与えられる。各行を要素列で埋めて合計長を指定値と等しくし、同じラベルの行の末尾クラスを一致させる割当数を求める。

- **API:** `count_rhyme_class_poems(words,syllables,scheme)`。同じ属性の異なる語は別候補。各語と行の音節数は正。異なる記号同士は同じ韻でも可。
- **根拠:** 音節長ごとの語列数に最終語を足して韻クラス別の行数を得る。m行を持つ韻記号の選択数は各クラスの行数のm乗の和。異なる記号は独立なので積を取る。
- **計算量:** 語数 $W$、行長 $K$、行数 $M$、異なる韻記号 $D$、クラス $C$ として $O(WK+W\log W+M\log(D+1)+DC\log(M+1))$ 時間、$O(K+C+D)$ 空間。

<a id="text-reduce-three-symbol-fission-factors"></a>

## 隣接等字の削除と他の二文字への置換による長さ1への縮約

三種類の文字からなる語に対して、隣接等字を消すか、一文字を残り二文字（任意順）に分裂できる。指定区間を一字にできる場合、その文字を求める。

- **API:** `ThreeLetterFissionIndex(s,alphabet); single(l,r)`。アルファベットは異なる3字。既定COW。空区間は一字にできない。
- **根拠:** 文字を1,2,3に対応させたXORは両操作で不変。隣り合う異字xyはxをzyに分裂してyyを消せば残りの字zにできる。等字対も消せるので0または1字まで必ず縮められ、不変値が唯一の答えを決める。
- **計算量:** 構築 $O(N)$ 時間・空間、各区間 $O(1)$ 時間。

<a id="text-trim-and-reletter-exposed-endpoints"></a>

## 両端削除と両端の一点置換による最小文字列変換回数

元語の先頭か末尾を一字削除するか、その位置を任意の一字に書き換える。目標と一致する最少手数と保存した区間を求める。

- **API:** `cheapest_end_trims_and_replacements(s,t)`。空目標を許す。長さ1なら左右で同じ一字を二重に数えない。
- **根拠:** 最後に残す文字は必ず長さが目標と同じ一つの区間。その内側は操作時にも端にならず変更不能。目標の内部が一致する全位置をKMPで列挙し、固定削除数と両端の異字数を最小化する。
- **計算量:** $O(N+M)$ 時間・空間（Mは目標長）。

<a id="text-shortest-aligned-block-separating-labeled-words"></a>

## 二群の文字列の部分区間集合が交わらない最短共通添字区間

等幅の語を二群に分けて与える。同じ列区間を全語から切り出したとき、二群の部分語集合が交わらない最短区間を求める。

- **API:** `shortest_separating_aligned_block(a,b)`。両群は非空。表の全行は等長。乱択ハッシュは使わない。
- **根拠:** 各開始列で全行の接尾辞を順位順に整列する。異群間の最大LCPは、隣接して群が切り替わる位置のいずれかで達成される。行末で打ち切った最大LCPより一字長ければ十分かつ必要。
- **計算量:** 行数R、幅W、総文字数Lで $O(L\log L+WR\log R)$ 時間、別途 SuffixIndex の構築領域。

<a id="text-possible-dictionary-first-under-an-alphabet-order"></a>

## 文字順を選んで辞書の先頭にできる全ての語を求める

語のリストに対して、アルファベットの順序を自由に選んだとき辞書順最小になりうる語の元添字を列挙する。

- **API:** `possible_first_words_by_alphabet(words)`。英小文字。重複入力は最小で同順位になれる元添字を全て返す。
- **根拠:** 候補の経路をトライ木でたどる。他語が真の接頭辞なら失格。同じ接頭辞の別の次字より候補の次字が小さいという制約を集める。これらが無閉路ならトポロジカル順で全比較を同時に実現できる。
- **計算量:** 総文字数L、語数W、文字種類上限 $A=26$ として $O(AL+A^2W)$ 時間、$O(AL+W)$ 空間。

<a id="text-choose-cyclic-alphabet-for-fewest-passes"></a>

## アルファベット順を選んだ周期列に入力を含む最小周期数

文字の巡回順を一度自由に選び、その並びを繰り返した語から入力を部分列として読む。必要な最少周回数と一つの最適順を求める。

- **API:** `minimum_passes_over_a_chosen_alphabet(s)`。異なるバイトは20種類以下。空語なら0周。
- **根拠:** 隣接する入力文字が選んだ順で非増加なら新しい周回が必要。順位末尾に文字cを追加すると、cから既配置文字（c自身含む）への遷移数だけ費用が増す。左右半分の部分集合和を使い遷移費を定数時間で評価する。
- **計算量:** 種類数Kで $O(N+K2^K)$ 時間、$O(2^K+K2^{\lceil K/2\rceil})$ 空間。

<a id="text-possible-rank-intervals-of-distinct-anagrams"></a>

## 各文字列の相異なる並べ替え結果の順位の最小・最大

複数の語の各内部を並べ替え、結果が相異なるようにする。ソートしたリスト上で各項目が取りうる最小順位と最大順位を求める。

- **API:** `possible_unique_anagram_list_ranks(words)`。他の語と同じ文字袋を持つ場合も処理する。出力は上下界であり同時達成の保証はない。
- **根拠:** 同じ文字袋のg項目は異なるg順列が必要。ある語の最小順位は自身を昇順に、他の各袋には最大側の相異なるg順列を割り当てたときが最良。自身の袋の残りは全て自身より大きくできる。最大側も左右対称で、二つの整列済み多重集合に対する境界探索で全順位を出す。
- **計算量:** 語数N・最大長Lとして $O(N(L+1)(\log N+\log(L+1)))$ 時間、$O(N(L+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/RankedWordFamiliesAndRhymePlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(kth_bounded_width_binary_word(3,"101")=="11");
    assert(cheapest_end_trims_and_replacements("MOMMOM","MOO")->cost==4);
    assert(ThreeLetterFissionIndex("COW").single(1,3)=='C');
    auto p=minimum_passes_over_a_chosen_alphabet("mildredree");
    assert(p.passes==3);
    std::vector<int> a{2,1,2,1,1,2,7,2};
    assert(SelfDescribingRunWords::distinct_subsequences(a)==5);
}
~~~
