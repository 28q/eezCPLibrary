---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':warning:'
    path: daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
    title: "\u534A\u56DE\u6587\u5206\u5272\u30FB\u5468\u671F\u8A9E\u306E\u7167\u5408\
      \u30FB\u898F\u5247\u3092\u6E80\u305F\u3059\u8A9E\u7247\u306E\u8A08\u6570"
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
  bundledCode: "#line 2 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/PrefixFunction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 6 \"daily/string/PrefixFunction.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> prefix_function(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> pi(n);\n    for (std::size_t i =\
    \ 1; i < n; ++i) {\n        auto k = pi[i - 1];\n        while (k && !(s[i] ==\
    \ s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n        pi[i] = k;\n\
    \    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\nstd::vector<std::size_t>\
    \ kmp_occurrences(const Text& text, const Pattern& pattern) {\n    const std::size_t\
    \ n = text.size(), m = pattern.size();\n    if (!m) {\n        std::vector<std::size_t>\
    \ out(n + 1);\n        std::iota(out.begin(), out.end(), std::size_t{0});\n  \
    \      return out;\n    }\n    if (m > n) return {};\n    const auto pi = eez::daily::prefix_function(pattern);\n\
    \    std::vector<std::size_t> out;\n    for (std::size_t i = 0, k = 0; i < n;\
    \ ++i) {\n        while (k && !(text[i] == pattern[k])) k = pi[k - 1];\n     \
    \   if (text[i] == pattern[k]) ++k;\n        if (k == m) {\n            out.push_back(i\
    \ + 1 - m);\n            k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\
    \n} // namespace eez::daily\n#line 6 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n#include <array>\n#line 9 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n#include <map>\n#line 11 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n#include <optional>\n#include <set>\n#line 15 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n#include <string>\n#line 19 \"daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> matches_after_single_step_letter_substitutions(std::string_view\
    \ s,std::string_view p,std::span<const std::pair<char,char>> rules){\n    if(p.empty())throw\
    \ std::invalid_argument(\"nonempty pattern\");\n    if(p.size()>s.size())return\
    \ {};\n    std::array<std::array<bool,256>,256> ok{};for(int i=0;i<256;++i)ok[i][i]=true;for(auto\
    \ [a,b]:rules)ok[static_cast<unsigned char>(a)][static_cast<unsigned char>(b)]=true;\n\
    \    std::size_t blocks=(p.size()-1)/64+1;std::array<std::vector<std::uint64_t>,256>\
    \ masks;\n    for(unsigned c=0;c<256;++c){masks[c].resize(blocks);for(std::size_t\
    \ i=0;i<p.size();++i)if(ok[static_cast<unsigned char>(p[i])][c])masks[c][i/64]|=std::uint64_t(1)<<(i%64);}\n\
    \    std::vector<std::uint64_t> d(blocks);std::vector<std::size_t> out;for(std::size_t\
    \ i=0;i<s.size();++i){std::uint64_t carry=1;auto& m=masks[static_cast<unsigned\
    \ char>(s[i])];for(std::size_t j=0;j<blocks;++j){auto x=d[j];d[j]=((x<<1)|carry)&m[j];carry=x>>63;}\n\
    \        if(d.back()&(std::uint64_t(1)<<((p.size()-1)%64)))out.push_back(i+1-p.size());}return\
    \ out;\n}\ninline std::optional<std::vector<std::size_t>> fewest_binary_power_of_five_pieces(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary\");\n    struct Node{std::array<std::size_t,2> child{};bool word=false;};std::vector<Node>\
    \ trie(1);std::string p=\"1\";\n    while(p.size()<=s.size()){std::size_t u=0;for(auto\
    \ it=p.rbegin();it!=p.rend();++it){int h=*it-'0';if(!trie[u].child[h]){trie[u].child[h]=trie.size();trie.emplace_back();}u=trie[u].child[h];}trie[u].word=true;\n\
    \        int carry=0;for(char& c:p){int v=5*(c-'0')+carry;c=char('0'+v%2);carry=v/2;}while(carry){p+=char('0'+carry%2);carry/=2;}}\n\
    \    std::vector<std::size_t> d(s.size()+1,s.size()+1),parent(d.size());d[0]=0;for(std::size_t\
    \ i=0;i<s.size();++i)if(d[i]<=s.size()){std::size_t u=0;for(auto j=i;j<s.size();++j){u=trie[u].child[s[j]-'0'];if(!u)break;if(trie[u].word&&d[j+1]>d[i]+1){d[j+1]=d[i]+1;parent[j+1]=i;}}}\n\
    \    if(d.back()>s.size())return {};\n    std::vector<std::size_t> ends;for(auto\
    \ i=s.size();i;i=parent[i])ends.push_back(i);std::reverse(ends.begin(),ends.end());return\
    \ ends;\n}\nstruct ExpressionGrading{int correct_score_value;std::vector<bool>\
    \ reachable;int points(int answer)const{\n    if(answer<0||std::size_t(answer)>=reachable.size())throw\
    \ std::out_of_range(\"answer exceeds limit\");\n    return answer==correct_score_value?5:reachable[answer]?2:0;}};\n\
    inline ExpressionGrading grade_add_multiply_parenthesizations(std::string_view\
    \ s,int limit=1000){\n    if(limit<0||limit==std::numeric_limits<int>::max()||s.empty()||s.size()%2==0)throw\
    \ std::invalid_argument(\"nonnegative limit and alternating expression\");\n \
    \   for(std::size_t i=0;i<s.size();++i)if(i%2?(s[i]!='+'&&s[i]!='*'):(s[i]<'0'||s[i]>'9'))throw\
    \ std::invalid_argument(\"single digits and + or *\");\n    int cap=limit+1;auto\
    \ eval=[&](int a,int b,char op){std::int64_t z=op=='+'?std::int64_t(a)+b:std::int64_t(a)*b;return\
    \ int(std::min<std::int64_t>(cap,z));};\n    int sum=0,product=std::min(cap,s[0]-'0');for(std::size_t\
    \ i=1;i<s.size();i+=2){int v=std::min(cap,s[i+1]-'0');if(s[i]=='+'){sum=eval(sum,product,'+');product=v;}else\
    \ product=eval(product,v,'*');}\n    int expected=eval(sum,product,'+');auto n=s.size()/2+1;std::vector<std::vector<std::vector<int>>>\
    \ d(n,std::vector<std::vector<int>>(n));\n    for(std::size_t i=0;i<n;++i)d[i][i]={std::min(cap,s[2*i]-'0')};\n\
    \    for(std::size_t len=2;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto\
    \ r=l+len-1;std::vector<bool> seen(std::size_t(cap)+1);for(auto m=l;m<r;++m)for(int\
    \ a:d[l][m])for(int b:d[m+1][r]){\n            int v=eval(a,b,s[2*m+1]);if(!seen[v]){seen[v]=true;d[l][r].push_back(v);}}}\n\
    \    std::vector<bool> possible(cap);for(int v:d[0][n-1])if(v<=limit)possible[v]=true;return\
    \ {expected,std::move(possible)};\n}\ninline std::optional<int> minimum_semipalindrome_partition_changes(std::string_view\
    \ s,int k){\n    if(k<0||s.size()>std::size_t(std::numeric_limits<int>::max()/2-1))throw\
    \ std::invalid_argument(\"dimensions\");\n    int n=int(s.size());if(!k)return\
    \ n?std::nullopt:std::optional{0};if(k>n/2)return {};const int inf=n+1;\n    std::vector<std::vector<int>>\
    \ cost(n,std::vector<int>(n+1,inf)),prefix(n,std::vector<int>(n+1));\n    for(int\
    \ gap=1;gap<n;++gap)for(int i=0;i<n-gap;++i)prefix[gap][i+1]=prefix[gap][i]+(s[i]!=s[i+gap]);\n\
    \    for(int step=1;step<=n/2;++step){std::array<std::vector<int>,2> old{std::vector<int>(n+1),std::vector<int>(n+1)};\n\
    \        for(int len=2*step;len<=n;len+=step){auto& row=old[(len/step)%2];auto&\
    \ pre=prefix[len-step];for(int l=0;l<=n-len;++l){\n                row[l]=row[l+step]+pre[l+step]-pre[l];cost[l][l+len]=std::min(cost[l][l+len],row[l]);}}}\n\
    \    std::vector<int> d(n+1,inf);d[0]=0;\n    for(int z=0;z<k;++z){std::vector<int>\
    \ next(n+1,inf);for(int l=0;l<n;++l)if(d[l]<inf)for(int r=l+2;r<=n;++r)next[r]=std::min(next[r],d[l]+cost[l][r]);d.swap(next);}\n\
    \    return d[n];\n}\ninline int count_partitions_with_exactly_k_markers(std::string_view\
    \ s,std::size_t k,char marker='S'){\n    if(!k)throw std::invalid_argument(\"\
    positive number of markers\");\n    constexpr std::uint64_t mod=1000000007;std::size_t\
    \ used=0,last=0;std::uint64_t ways=1;for(std::size_t i=0;i<s.size();++i){if(s[i]==marker){\n\
    \        if(used&&used%k==0)ways=ways*((i-last)%mod)%mod;\n        ++used;last=i;}}\n\
    \    return used&&used%k==0?int(ways):0;\n}\ninline std::optional<std::uint64_t>\
    \ first_power_substring_in_power(std::string_view a,std::string_view b,std::uint64_t\
    \ x,std::uint64_t y){\n    using U=std::uint64_t;if(!y||b.empty())return 0;if(!x||a.empty())return\
    \ {};\n    const U max=std::numeric_limits<U>::max();if(a.size()>max/x||b.size()>max/y)throw\
    \ std::overflow_error(\"expanded length\");\n    auto n=a.size(),m=b.size();U\
    \ na=U(n)*x,nb=U(m)*y;if(na<nb)return {};\n    U delta=U(m)-std::gcd(n,m),cap=(U(n)>max-delta?max:U(n)+delta);U\
    \ need=std::min(nb,cap);if(need>std::string{}.max_size())throw std::length_error(\"\
    periodic prefix\");\n    std::string p;for(U i=0;i<need;++i)p+=b[i%m];auto pi=prefix_function(p);U\
    \ last=std::min(U(n)-1,na-nb),end=last+need;std::size_t k=0;\n    for(U i=0;i<end;++i){char\
    \ c=a[i%n];while(k&&p[k]!=c)k=pi[k-1];if(p[k]==c)++k;if(k==p.size())return i-(need-1);}\n\
    \    return {};\n}\ninline std::optional<std::vector<std::size_t>> reorder_equal_width_word_blocks(std::string_view\
    \ source,std::string_view target,std::size_t blocks){\n    if(!blocks||source.size()!=target.size()||source.size()%blocks||source.empty())throw\
    \ std::invalid_argument(\"positive number of nonempty equal blocks\");\n    auto\
    \ w=source.size()/blocks;std::map<std::string_view,std::vector<std::size_t>> from;for(std::size_t\
    \ j=blocks;j-->0;)from[source.substr(j*w,w)].push_back(j);\n    std::vector<std::size_t>\
    \ plan;for(std::size_t j=0;j<blocks;++j){auto it=from.find(target.substr(j*w,w));if(it==from.end()||it->second.empty())return\
    \ {};plan.push_back(it->second.back());it->second.pop_back();}return plan;\n}\n\
    inline std::uint64_t count_distinct_contiguous_square_words(std::string_view s){\n\
    \    SuffixIndex ix(s);int n=ix.size();std::uint64_t ans=0;for(int h=1;h<=n/2;++h){int\
    \ prev=-1;for(int i:ix.suffix_array()){\n            if(i>n-2*h||ix.lce(i,i+h)<h)continue;\n\
    \            if(prev<0||ix.lce(prev,i)<h)++ans;\n            prev=i;}}return ans;\n\
    }\ninline std::vector<std::string> all_minimum_parenthesis_deletion_results(std::string_view\
    \ s){\n    if(s.size()>28)throw std::length_error(\"explicit enumeration limited\
    \ to 28 bytes\");\n    std::set<std::string> out;std::string work;std::size_t\
    \ open=0,close=0;for(char c:s){if(c=='(')++open;else if(c==')'){if(open)--open;else\
    \ ++close;}}\n    auto go=[&](auto&& self,std::size_t i,std::size_t bal,std::size_t\
    \ drop_l,std::size_t drop_r)->void{\n        if(drop_l+drop_r>s.size()-i||bal>s.size()-i-drop_l-drop_r)return;\n\
    \        if(i==s.size()){out.insert(work);return;}char c=s[i];\n        if(c=='('&&drop_l)self(self,i+1,bal,drop_l-1,drop_r);\n\
    \        if(c==')'&&drop_r)self(self,i+1,bal,drop_l,drop_r-1);\n        if(c!=')'||bal){work+=c;self(self,i+1,bal+(c=='(')-(c==')'),drop_l,drop_r);work.pop_back();}};\n\
    \    go(go,0,0,open,close);return {out.begin(),out.end()};\n}\nclass ChunkedHyphenatedWordCounter{\n\
    \    std::map<std::string,std::size_t,std::less<>> counts_;std::string current_;bool\
    \ dash_=false;\n    void flush(){if(!current_.empty()){++counts_[current_];current_.clear();}dash_=false;}\n\
    public:\n    void append(std::string_view chunk){for(char c:chunk){if(c>='a'&&c<='z'){if(dash_)current_+='-';current_+=c;dash_=false;}\n\
    \        else if(c=='-'&&!dash_&&!current_.empty())dash_=true;else flush();}}\n\
    \    void finish(){flush();}\n    std::size_t count(std::string_view w)const{auto\
    \ p=counts_.find(w);return p==counts_.end()?0:p->second;}\n};\n} // namespace\
    \ eez::daily\n#line 2 \"tests/sequence_text2_39.cpp\"\n#include <cassert>\n#include\
    \ <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ Z=std::size_t;static Z checks;\ntemplate<class F>static void words(S abc,int\
    \ n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\nstatic void a(){\n\
    \    std::mt19937 g(872);for(int it=0;it<1500;++it){std::vector<std::pair<char,char>>\
    \ rules;for(char l:S(\"abc\"))for(char r:S(\"abc\"))if(g()%2)rules.emplace_back(l,r);S\
    \ s,t;int n=g()%200,m=1+int(g()%140);for(int i=0;i<n;++i)s+=char('a'+g()%3);for(int\
    \ i=0;i<m;++i)t+=char('a'+g()%3);std::vector<Z> want;\n        for(Z i=0;i+t.size()<=s.size();++i){bool\
    \ ok=true;for(Z j=0;j<t.size();++j)if(t[j]!=s[i+j]&&std::find(rules.begin(),rules.end(),std::pair{t[j],s[i+j]})==rules.end())ok=false;if(ok)want.push_back(i);}\n\
    \        assert(matches_after_single_step_letter_substitutions(s,t,rules)==want);++checks;}\n\
    \    words(\"01\",9,[](S s){std::set<unsigned> powers;for(unsigned v=1;v<1024;v*=5)powers.insert(v);\n\
    \        auto valid=[&](S w){if(w.empty()||w[0]=='0')return false;unsigned v=0;for(char\
    \ c:w)v=v*2+(c-'0');return powers.contains(v);};std::optional<int>best;if(s.empty())best=0;else\
    \ for(unsigned cut=0;cut<(1u<<(s.size()-1));++cut){bool ok=true;int cost=0;Z l=0;for(Z\
    \ r=1;r<=s.size();++r)if(r==s.size()||(cut>>(r-1)&1)){ok&=valid(s.substr(l,r-l));++cost;l=r;}if(ok&&(!best||cost<*best))best=cost;}\n\
    \        auto plan=fewest_binary_power_of_five_pieces(s);assert(bool(plan)==bool(best));if(plan){Z\
    \ l=0;for(auto r:*plan){assert(valid(s.substr(l,r-l)));l=r;}assert(l==s.size()&&int(plan->size())==*best);}++checks;});\n\
    \    for(int it=0;it<700;++it){int n=1+int(g()%5),max=5+int(g()%40);std::vector<int>d(n);S\
    \ ops,s;for(int i=0;i<n;++i){d[i]=g()%9;s+=char('0'+d[i]);if(i+1<n){ops+=g()%2?'*':'+';s+=ops.back();}}\n\
    \        std::set<int>ach;auto collapse=[&](auto&& self,std::vector<int> a,S o)->void{if(o.empty()){ach.insert(a.front());return;}for(Z\
    \ j=0;j<o.size();++j){auto b=a;b[j]=o[j]=='+'?a[j]+a[j+1]:a[j]*a[j+1];b.erase(b.begin()+j+1);auto\
    \ t=o;t.erase(j,1);self(self,b,t);}};collapse(collapse,d,ops);\n        int correct=0,last=d[0];for(int\
    \ i=1;i<n;++i)if(ops[i-1]=='*')last*=d[i];else{correct+=last;last=d[i];}correct+=last;auto\
    \ b=grade_add_multiply_parenthesizations(s,max);for(int ans=0;ans<=max;++ans){assert(b.points(ans)==(ans==correct?5:ach.contains(ans)?2:0));++checks;}}\n\
    \    words(\"ab\",8,[](S s){auto cost=[](S w){if(w.size()<2)return 100;int out=100;for(Z\
    \ d=1;d<w.size();++d)if(w.size()%d==0){int v=0;for(Z a=0;a<d;++a){S t;for(auto\
    \ i=a;i<w.size();i+=d)t+=w[i];for(Z i=0;i<t.size()/2;++i)v+=t[i]!=t[t.size()-1-i];}out=std::min(out,v);}return\
    \ out;};\n        auto go=[&](auto&& self,Z l,int k)->int{if(!k)return l==s.size()?0:100;int\
    \ v=100;for(auto r=l+2;r<=s.size();++r)v=std::min(v,cost(s.substr(l,r-l))+self(self,r,k-1));return\
    \ v;};for(int k=0;k<=5;++k){int v=go(go,0,k);auto got=minimum_semipalindrome_partition_changes(s,k);assert(got==(v==100?std::optional<int>{}:std::optional{v}));++checks;}});\n\
    \    words(\"SP\",8,[](S s){for(int k=1;k<=4;++k){int ways=0;if(!s.empty())for(unsigned\
    \ cut=0;cut<(1u<<(s.size()-1));++cut){int f=0;bool ok=true;for(unsigned i=0;i<s.size();++i){f+=s[i]=='S';if(i+1==s.size()||(cut>>i&1)){ok&=f==k;f=0;}}ways+=ok;}assert(count_partitions_with_exactly_k_markers(s,k)==ways);++checks;}});\n\
    }\nstatic void b(){\n    std::vector<S>all;words(\"ab\",4,[&](S s){all.push_back(s);});for(auto&\
    \ a:all)for(auto& b:all)for(int x=0;x<=6;++x)for(int y=0;y<=6;++y){S s,t;for(int\
    \ j=0;j<x;++j)s+=a;for(int j=0;j<y;++j)t+=b;auto pos=s.find(t);auto v=first_power_substring_in_power(a,b,x,y);assert(bool(v)==(pos!=s.npos)&&(!v||*v==pos));++checks;}\n\
    \    for(auto& a:all)for(auto& b:all)if(!a.empty()&&a.size()==b.size())for(Z k=1;k<=a.size();++k)if(a.size()%k==0){Z\
    \ w=a.size()/k;std::vector<Z> ids(k);std::iota(ids.begin(),ids.end(),0);bool ok=false;\n\
    \        do{S t;for(auto i:ids)t+=a.substr(i*w,w);ok|=t==b;}while(!ok&&std::next_permutation(ids.begin(),ids.end()));auto\
    \ p=reorder_equal_width_word_blocks(a,b,k);assert(bool(p)==ok);if(p){S t;for(auto\
    \ i:*p)t+=a.substr(i*w,w);assert(t==b&&std::set<Z>(p->begin(),p->end()).size()==k);}++checks;}\n\
    \    words(\"abc\",7,[](S s){std::set<S>sq;for(Z i=0;i<s.size();++i)for(Z h=1;i+2*h<=s.size();++h)if(s.substr(i,h)==s.substr(i+h,h))sq.insert(s.substr(i,2*h));assert(count_distinct_contiguous_square_words(s)==sq.size());++checks;});\n\
    \    words(\"a()\",7,[](S s){std::set<S>out;Z best=0;for(unsigned mask=0;mask<1u<<s.size();++mask){S\
    \ t;int bal=0;bool ok=true;for(unsigned j=0;j<s.size();++j){if(!(mask>>j&1)){if(s[j]=='a')ok=false;continue;}t+=s[j];bal+=(s[j]=='(')-(s[j]==')');if(bal<0)ok=false;}\n\
    \            if(ok&&!bal&&t.size()>=best){if(t.size()>best){best=t.size();out.clear();}out.insert(t);}}auto\
    \ v=all_minimum_parenthesis_deletion_results(s);assert(v==std::vector<S>(out.begin(),out.end()));++checks;});\n\
    \    words(\"ab- \",6,[](S s){std::map<S,int> want;S cur;for(Z i=0;i<=s.size();++i){bool\
    \ letter=i<s.size()&&s[i]>='a';bool hy=i>0&&i+1<s.size()&&s[i]=='-'&&s[i-1]>='a'&&s[i+1]>='a';if(letter||hy)cur+=s[i];else\
    \ if(!cur.empty()){++want[cur];cur.clear();}}\n        for(Z split=0;split<=s.size();++split){ChunkedHyphenatedWordCounter\
    \ c;c.append(s.substr(0,split));c.append(s.substr(split));c.finish();for(auto&\
    \ [w,n]:want)assert(c.count(w)==Z(n));assert(c.count(\"-x\")==0);++checks;}});\n\
    }\nint main(){a();b();std::cout<<checks<<\" independent checks\\n\";}\n"
  code: "#include \"../daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using Z=std::size_t;static Z checks;\ntemplate<class\
    \ F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}\n\
    static void a(){\n    std::mt19937 g(872);for(int it=0;it<1500;++it){std::vector<std::pair<char,char>>\
    \ rules;for(char l:S(\"abc\"))for(char r:S(\"abc\"))if(g()%2)rules.emplace_back(l,r);S\
    \ s,t;int n=g()%200,m=1+int(g()%140);for(int i=0;i<n;++i)s+=char('a'+g()%3);for(int\
    \ i=0;i<m;++i)t+=char('a'+g()%3);std::vector<Z> want;\n        for(Z i=0;i+t.size()<=s.size();++i){bool\
    \ ok=true;for(Z j=0;j<t.size();++j)if(t[j]!=s[i+j]&&std::find(rules.begin(),rules.end(),std::pair{t[j],s[i+j]})==rules.end())ok=false;if(ok)want.push_back(i);}\n\
    \        assert(matches_after_single_step_letter_substitutions(s,t,rules)==want);++checks;}\n\
    \    words(\"01\",9,[](S s){std::set<unsigned> powers;for(unsigned v=1;v<1024;v*=5)powers.insert(v);\n\
    \        auto valid=[&](S w){if(w.empty()||w[0]=='0')return false;unsigned v=0;for(char\
    \ c:w)v=v*2+(c-'0');return powers.contains(v);};std::optional<int>best;if(s.empty())best=0;else\
    \ for(unsigned cut=0;cut<(1u<<(s.size()-1));++cut){bool ok=true;int cost=0;Z l=0;for(Z\
    \ r=1;r<=s.size();++r)if(r==s.size()||(cut>>(r-1)&1)){ok&=valid(s.substr(l,r-l));++cost;l=r;}if(ok&&(!best||cost<*best))best=cost;}\n\
    \        auto plan=fewest_binary_power_of_five_pieces(s);assert(bool(plan)==bool(best));if(plan){Z\
    \ l=0;for(auto r:*plan){assert(valid(s.substr(l,r-l)));l=r;}assert(l==s.size()&&int(plan->size())==*best);}++checks;});\n\
    \    for(int it=0;it<700;++it){int n=1+int(g()%5),max=5+int(g()%40);std::vector<int>d(n);S\
    \ ops,s;for(int i=0;i<n;++i){d[i]=g()%9;s+=char('0'+d[i]);if(i+1<n){ops+=g()%2?'*':'+';s+=ops.back();}}\n\
    \        std::set<int>ach;auto collapse=[&](auto&& self,std::vector<int> a,S o)->void{if(o.empty()){ach.insert(a.front());return;}for(Z\
    \ j=0;j<o.size();++j){auto b=a;b[j]=o[j]=='+'?a[j]+a[j+1]:a[j]*a[j+1];b.erase(b.begin()+j+1);auto\
    \ t=o;t.erase(j,1);self(self,b,t);}};collapse(collapse,d,ops);\n        int correct=0,last=d[0];for(int\
    \ i=1;i<n;++i)if(ops[i-1]=='*')last*=d[i];else{correct+=last;last=d[i];}correct+=last;auto\
    \ b=grade_add_multiply_parenthesizations(s,max);for(int ans=0;ans<=max;++ans){assert(b.points(ans)==(ans==correct?5:ach.contains(ans)?2:0));++checks;}}\n\
    \    words(\"ab\",8,[](S s){auto cost=[](S w){if(w.size()<2)return 100;int out=100;for(Z\
    \ d=1;d<w.size();++d)if(w.size()%d==0){int v=0;for(Z a=0;a<d;++a){S t;for(auto\
    \ i=a;i<w.size();i+=d)t+=w[i];for(Z i=0;i<t.size()/2;++i)v+=t[i]!=t[t.size()-1-i];}out=std::min(out,v);}return\
    \ out;};\n        auto go=[&](auto&& self,Z l,int k)->int{if(!k)return l==s.size()?0:100;int\
    \ v=100;for(auto r=l+2;r<=s.size();++r)v=std::min(v,cost(s.substr(l,r-l))+self(self,r,k-1));return\
    \ v;};for(int k=0;k<=5;++k){int v=go(go,0,k);auto got=minimum_semipalindrome_partition_changes(s,k);assert(got==(v==100?std::optional<int>{}:std::optional{v}));++checks;}});\n\
    \    words(\"SP\",8,[](S s){for(int k=1;k<=4;++k){int ways=0;if(!s.empty())for(unsigned\
    \ cut=0;cut<(1u<<(s.size()-1));++cut){int f=0;bool ok=true;for(unsigned i=0;i<s.size();++i){f+=s[i]=='S';if(i+1==s.size()||(cut>>i&1)){ok&=f==k;f=0;}}ways+=ok;}assert(count_partitions_with_exactly_k_markers(s,k)==ways);++checks;}});\n\
    }\nstatic void b(){\n    std::vector<S>all;words(\"ab\",4,[&](S s){all.push_back(s);});for(auto&\
    \ a:all)for(auto& b:all)for(int x=0;x<=6;++x)for(int y=0;y<=6;++y){S s,t;for(int\
    \ j=0;j<x;++j)s+=a;for(int j=0;j<y;++j)t+=b;auto pos=s.find(t);auto v=first_power_substring_in_power(a,b,x,y);assert(bool(v)==(pos!=s.npos)&&(!v||*v==pos));++checks;}\n\
    \    for(auto& a:all)for(auto& b:all)if(!a.empty()&&a.size()==b.size())for(Z k=1;k<=a.size();++k)if(a.size()%k==0){Z\
    \ w=a.size()/k;std::vector<Z> ids(k);std::iota(ids.begin(),ids.end(),0);bool ok=false;\n\
    \        do{S t;for(auto i:ids)t+=a.substr(i*w,w);ok|=t==b;}while(!ok&&std::next_permutation(ids.begin(),ids.end()));auto\
    \ p=reorder_equal_width_word_blocks(a,b,k);assert(bool(p)==ok);if(p){S t;for(auto\
    \ i:*p)t+=a.substr(i*w,w);assert(t==b&&std::set<Z>(p->begin(),p->end()).size()==k);}++checks;}\n\
    \    words(\"abc\",7,[](S s){std::set<S>sq;for(Z i=0;i<s.size();++i)for(Z h=1;i+2*h<=s.size();++h)if(s.substr(i,h)==s.substr(i+h,h))sq.insert(s.substr(i,2*h));assert(count_distinct_contiguous_square_words(s)==sq.size());++checks;});\n\
    \    words(\"a()\",7,[](S s){std::set<S>out;Z best=0;for(unsigned mask=0;mask<1u<<s.size();++mask){S\
    \ t;int bal=0;bool ok=true;for(unsigned j=0;j<s.size();++j){if(!(mask>>j&1)){if(s[j]=='a')ok=false;continue;}t+=s[j];bal+=(s[j]=='(')-(s[j]==')');if(bal<0)ok=false;}\n\
    \            if(ok&&!bal&&t.size()>=best){if(t.size()>best){best=t.size();out.clear();}out.insert(t);}}auto\
    \ v=all_minimum_parenthesis_deletion_results(s);assert(v==std::vector<S>(out.begin(),out.end()));++checks;});\n\
    \    words(\"ab- \",6,[](S s){std::map<S,int> want;S cur;for(Z i=0;i<=s.size();++i){bool\
    \ letter=i<s.size()&&s[i]>='a';bool hy=i>0&&i+1<s.size()&&s[i]=='-'&&s[i-1]>='a'&&s[i+1]>='a';if(letter||hy)cur+=s[i];else\
    \ if(!cur.empty()){++want[cur];cur.clear();}}\n        for(Z split=0;split<=s.size();++split){ChunkedHyphenatedWordCounter\
    \ c;c.append(s.substr(0,split));c.append(s.substr(split));c.finish();for(auto&\
    \ [w,n]:want)assert(c.count(w)==Z(n));assert(c.count(\"-x\")==0);++checks;}});\n\
    }\nint main(){a();b();std::cout<<checks<<\" independent checks\\n\";}\n"
  dependsOn:
  - daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: tests/sequence_text2_39.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_39.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_39.cpp
- /library/tests/sequence_text2_39.cpp.html
title: tests/sequence_text2_39.cpp
---
