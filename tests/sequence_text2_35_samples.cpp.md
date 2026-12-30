---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/RankedWordFamiliesAndRhymePlans.hpp
    title: "\u540C\u5B57\u533A\u9593\u306E\u62BD\u51FA\u30FB\u8F9E\u66F8\u9806\u4F4D\
      \u30FB\u7D42\u7AEF\u30AF\u30E9\u30B9\u4ED8\u304D\u5217\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ j:idx)ans[j]={lo,hi};}return ans;\n}\n} // namespace eez::daily\n#line 2 \"\
    tests/sequence_text2_35_samples.cpp\"\n#include <iostream>\nusing namespace eez::daily;\n\
    int main(int argc,char** argv){if(argc!=2)return 2;std::string op=argv[1],s,t;int\
    \ n,m,k;\nif(op==\"abc446_g\"||op==\"abc452_g\"){std::cin>>n;std::vector<int>a(n);for(int&\
    \ v:a)std::cin>>v;if(op==\"abc446_g\")std::cout<<SelfDescribingRunWords::distinct_subsequences(a);else\
    \ std::cout<<SelfDescribingRunWords::distinct_factors(a);}\nelse if(op==\"agc021_d\"\
    ){std::cin>>s>>k;std::cout<<longest_palindromic_subsequence_after_replacements(s,k);}\n\
    else if(op==\"arc127_c\"){std::cin>>n>>s;std::cout<<*kth_bounded_width_binary_word(n,s);}\n\
    else if(op==\"usaco897\"){std::cin>>n>>m>>k;std::vector<std::pair<int,int>> w(n);for(auto&\
    \ p:w)std::cin>>p.first>>p.second;while(m--){char c;std::cin>>c;s+=c;}std::cout<<count_rhyme_class_poems(w,k,s);}\n\
    else if(op==\"usaco1232\"){std::cin>>s>>n;ThreeLetterFissionIndex ix(s);while(n--){std::cin>>m>>k;std::cout<<(ix.single(m-1,k)=='C'?'Y':'N');}}\n\
    else if(op==\"usaco1277\"){std::cin>>n;while(n--){std::cin>>s;auto p=cheapest_end_trims_and_replacements(s,\"\
    MOO\");std::cout<<(p?int(p->cost):-1)<<' ';}}\nelse if(op==\"usaco741\"){std::cin>>n>>m;std::vector<std::string>a(n),b(n);for(auto&\
    \ w:a)std::cin>>w;for(auto& w:b)std::cin>>w;auto p=shortest_separating_aligned_block(a,b);std::cout<<(p?p->second-p->first:-1);}\n\
    else if(op==\"usaco212\"||op==\"usaco206\"){std::cin>>n;std::vector<std::string>\
    \ ws(n);for(auto& w:ws)std::cin>>w;\n    if(op==\"usaco212\"){auto a=possible_first_words_by_alphabet(ws);std::cout<<a.size()<<'\
    \ ';for(auto i:a)std::cout<<ws[i]<<' ';}\n    else{auto a=possible_unique_anagram_list_ranks(ws);for(auto\
    \ [l,r]:*a)std::cout<<l<<' '<<r<<' ';}}\nelse if(op==\"usaco1089\"){std::cin>>s;std::cout<<minimum_passes_over_a_chosen_alphabet(s).passes;}\n\
    else return 3;}\n"
  code: "#include \"../daily/string/RankedWordFamiliesAndRhymePlans.hpp\"\n#include\
    \ <iostream>\nusing namespace eez::daily;\nint main(int argc,char** argv){if(argc!=2)return\
    \ 2;std::string op=argv[1],s,t;int n,m,k;\nif(op==\"abc446_g\"||op==\"abc452_g\"\
    ){std::cin>>n;std::vector<int>a(n);for(int& v:a)std::cin>>v;if(op==\"abc446_g\"\
    )std::cout<<SelfDescribingRunWords::distinct_subsequences(a);else std::cout<<SelfDescribingRunWords::distinct_factors(a);}\n\
    else if(op==\"agc021_d\"){std::cin>>s>>k;std::cout<<longest_palindromic_subsequence_after_replacements(s,k);}\n\
    else if(op==\"arc127_c\"){std::cin>>n>>s;std::cout<<*kth_bounded_width_binary_word(n,s);}\n\
    else if(op==\"usaco897\"){std::cin>>n>>m>>k;std::vector<std::pair<int,int>> w(n);for(auto&\
    \ p:w)std::cin>>p.first>>p.second;while(m--){char c;std::cin>>c;s+=c;}std::cout<<count_rhyme_class_poems(w,k,s);}\n\
    else if(op==\"usaco1232\"){std::cin>>s>>n;ThreeLetterFissionIndex ix(s);while(n--){std::cin>>m>>k;std::cout<<(ix.single(m-1,k)=='C'?'Y':'N');}}\n\
    else if(op==\"usaco1277\"){std::cin>>n;while(n--){std::cin>>s;auto p=cheapest_end_trims_and_replacements(s,\"\
    MOO\");std::cout<<(p?int(p->cost):-1)<<' ';}}\nelse if(op==\"usaco741\"){std::cin>>n>>m;std::vector<std::string>a(n),b(n);for(auto&\
    \ w:a)std::cin>>w;for(auto& w:b)std::cin>>w;auto p=shortest_separating_aligned_block(a,b);std::cout<<(p?p->second-p->first:-1);}\n\
    else if(op==\"usaco212\"||op==\"usaco206\"){std::cin>>n;std::vector<std::string>\
    \ ws(n);for(auto& w:ws)std::cin>>w;\n    if(op==\"usaco212\"){auto a=possible_first_words_by_alphabet(ws);std::cout<<a.size()<<'\
    \ ';for(auto i:a)std::cout<<ws[i]<<' ';}\n    else{auto a=possible_unique_anagram_list_ranks(ws);for(auto\
    \ [l,r]:*a)std::cout<<l<<' '<<r<<' ';}}\nelse if(op==\"usaco1089\"){std::cin>>s;std::cout<<minimum_passes_over_a_chosen_alphabet(s).passes;}\n\
    else return 3;}\n"
  dependsOn:
  - daily/string/RankedWordFamiliesAndRhymePlans.hpp
  - daily/string/SuffixIndex.hpp
  isVerificationFile: false
  path: tests/sequence_text2_35_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:58:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_35_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_35_samples.cpp
- /library/tests/sequence_text2_35_samples.cpp.html
title: tests/sequence_text2_35_samples.cpp
---
