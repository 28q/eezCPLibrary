---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_39.cpp
    title: tests/sequence_text2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_39_samples.cpp
    title: tests/sequence_text2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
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
    \ eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/StructuredWordRepairsAndRepetitionQueries.hpp.html\n\
    #include \"SuffixIndex.hpp\"\n#include \"PrefixFunction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\ninline std::vector<std::size_t> matches_after_single_step_letter_substitutions(std::string_view\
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
    \ eez::daily\n"
  dependsOn:
  - daily/string/SuffixIndex.hpp
  - daily/string/PrefixFunction.hpp
  isVerificationFile: false
  path: daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
  requiredBy:
  - tests/sequence_text2_39_samples.cpp
  - tests/sequence_text2_39.cpp
  timestamp: '2026-12-27 18:13:23+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
layout: document
title: "\u534A\u56DE\u6587\u5206\u5272\u30FB\u5468\u671F\u8A9E\u306E\u7167\u5408\u30FB\
  \u898F\u5247\u3092\u6E80\u305F\u3059\u8A9E\u7247\u306E\u8A08\u6570"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-match-pattern-with-once-per-position-letter-map"></a>

## 各字を一度だけ指定の別字に変えられるパターンの全一致位置を求める

パターンの各位置で、許された有向の一文字置換を高々一回だけ行える。本文の部分文字列に一致する全開始位置を求める。

- **API:** `matches_after_single_step_letter_substitutions(text,pattern,rules)`。パターンは非空。置換の推移閉包は取らない。
- **根拠:** 入力字ごとに、その字へ直接変えられるパターン位置をビット化する。本文の各字で一致中の接頭辞を一位置シフトし、その字のマスクとの積を取る。最終ビットの立つ位置が全一致。
- **計算量:** 語長M、本文長N、規則数Rで $O(R+256M+N\lceil M/64\rceil)$ 時間、マスク $O(256\lceil M/64\rceil)$。

<a id="text-fewest-binary-power-five-word-pieces"></a>

## 二進表記の5の冪だけに分ける最少語片数を求める

二進語を、先頭ゼロのない5の非負整数冪の二進表記だけに分割する。最少片数を達成する切れ目を求める。

- **API:** `fewest_binary_power_of_five_pieces(s)`。1は $5^0$。空入力は0片。固定64bit以内という仮定はない。
- **根拠:** 二進各桁に5を掛け繰上げを処理し、長さN以下の全冪をトライ木に登録する。各開始点から一致する冪の終点にだけ遷移する最短路DPで切れ目も記録する。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-grade-fixed-digit-expression-under-reparenthesization"></a>

## 加算乗算式の正答と括弧の付け違いに対応する答えを分類する

一桁非負整数と +, * の式を与える。掛け算優先の正答と、順番を保って括弧だけを変更して達成できる解答を区別する。

- **API:** `grade_add_multiply_parenthesizations(expression,limit); points(answer)`。解答範囲は0からlimit。公開フィールドcorrect_score_valueは正答をlimit+1で打ち切った値。構文は交互の一桁と二演算に限定。
- **根拠:** 区間の最後の演算子で二分し、左右の到達値を全結合する。上限超過は一つの番兵として残す。加算乗算は非負なので0倍を正しく処理すれば再び上限以下になる場合も失わない。
- **計算量:** 項数D・上限Vで $O(D^3(V+2)^2)$ 時間、$O(D^2(V+2))$ 空間。各解答 $O(1)$。

<a id="text-minimum-edits-for-semi-palindromic-partition"></a>

## 各剰余部分列が回文になる語片へ分割する最少変更数を求める

語をちょうどK片に分ける。各片の長さの真の正約数dを一つ選び、各添字をdで割った余りごとの文字列が回文になるようにする。最少置換数を求める。

- **API:** `minimum_semipalindrome_partition_changes(s,k)`。片長は2以上。約数は片ごとに独立。
- **根拠:** d固定で最初と最後のd字ブロックの同じ列の不一致数を、内側の最適変更数へ足す。各距離の不一致接頭和でブロック対を定数時間にし、全dの最小を区間費用とする。最終段は通常のK分割DP。
- **計算量:** $O(N^2\log N+KN^2)$ 時間、$O(N^2)$ 空間。

<a id="text-partition-word-into-pieces-with-exact-marker-count"></a>

## 全ての区間が同数の印を持つ切り分け方を数える

文字列を非空な連続区間に分け、各区間の指定文字数を正のKに揃える。全ての分割位置の選び方を求める。

- **API:** `count_partitions_with_exactly_k_markers(s,k,marker)`。印以外は全て中立文字。全印数が0のときは0。
- **根拠:** 印の順序は保たれるのでK個ずつの組分けは一意。ある組の最後の印と次の組の最初の印の間だけで境界を選べ、候補数は両位置の差。各境界の選択は独立。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-locate-a-repeated-word-in-another-finite-repetition"></a>

## 有限回反復した語の中で別の反復語の最左位置を求める

語AをX回連結した有限語の中で、語BをY回つなげたものが部分文字列となる最左位置を求める。

- **API:** `first_power_substring_in_power(a,b,x,y)`。空の探す語は位置0。展開長がuint64を超えたら例外。回数分の展開はしない。
- **根拠:** 開始位相はAの一周分で十分。比較長を両語長の和から最大公約数を引いた値以下に抑え、KMPで探す。そこまで一致すればFine–Wilfの周期性より両無限周期語は同位相から一致する。有限長で収まる位相だけを調べる。
- **計算量:** $O(\lvert A\rvert+\lvert B\rvert)$ 時間・空間。

<a id="text-reorder-all-fixed-width-blocks-to-match-word"></a>

## 等幅ブロックの並べ替えで目標語を作る順序を求める

二語をそれぞれK個の等幅ブロックに切る。元の全ブロックを各一度使い目標語と完全一致する順序を一つ求める。

- **API:** `reorder_equal_width_word_blocks(source,target,blocks)`。等長の非空語と、その長さを割り切る正のK。重複ブロックは元添字を区別。
- **根拠:** 等しいブロックを同じ袋に入れ、目標の順に一致する袋から一枚取る。各値の在庫が同じことが必要十分で、同じ袋内の選択は他の袋に影響しない。
- **計算量:** $O(N\log(K+1))$ 時間、$O(K)$ 補助空間。比較には元語のビューを使用。

<a id="text-count-distinct-square-substrings-without-hashing"></a>

## 同じ語を二回連結した相異なる連続部分語を数える

本文に連続して現れる $XX$（Xは非空）を、位置が異なっても同じ語なら一つと数える。

- **API:** `count_distinct_contiguous_square_words(s)`。バイト順。乱択ハッシュは使わない。
- **根拠:** 半長hを固定すると、開始位置とh個後ろのLCPがh以上の位置だけが候補。候補の半語を接尾辞順位順に見て、直前の候補とh字違うものだけを数える。異なる半長間は重複しない。
- **計算量:** 接尾辞索引構築後 $O(N^2)$ 時間、索引以外 $O(1)$ 空間。

<a id="text-enumerate-distinct-minimal-parenthesis-erasure-results"></a>

## 最少個の括弧を消して得る正しい文字列を全列挙する

一般文字と丸括弧を含む語から括弧だけを最小回数削除し、残る括弧を正しく対応させる。相異なる全ての結果語を求める。

- **API:** `all_minimum_parenthesis_deletion_results(s)`。明示全列挙用に28バイト以下。空語も解として返す。
- **根拠:** 左から走査して対応しない左右括弧を数えると、それぞれの最少削除数が決まる。その個数だけ消すDFSで、深さが負になる枝や残り字数で閉じきれない枝を除き、同じ完成語を集合で統合する。
- **計算量:** 探索 $O(2^N)$ 節点。異なる完成語数Dとして比較・格納を含め最悪 $O(2^N N\log(D+1))$ 時間、$O(N(D+1))$ 空間。

<a id="text-count-hyphenated-words-across-text-chunk-boundaries"></a>

## 分割入力にまたがるハイフン語の完全一致回数を数える

順に届く断片をつなぎ、英小文字と左右の小文字に挟まれたハイフンのみでできる極大語を数える。断片境界にまたがる語や連結ハイフンも扱う。

- **API:** `ChunkedHyphenatedWordCounter; append(chunk); finish(); count(word)`。一連の入力後にfinishする。countは確定済みの語だけを返す。
- **根拠:** 語末かもしれないハイフンを保留し、次が小文字なら連結し、それ以外なら区切りとして語を確定する。断片境界では保留を解消しないので連結してから数えた場合と一致する。
- **計算量:** 総入力長N、語種類D、最長語長Wで、辞書の文字比較込み構築 $O(N+(N+1)W\log(D+1))$、語照会 $O(W\log(D+1))$、保持 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/StructuredWordRepairsAndRepetitionQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(count_distinct_contiguous_square_words("abcabcabc")==3);
    assert(minimum_semipalindrome_partition_changes("abcac",2)==1);
    assert(first_power_substring_in_power("abc","bca",3,2)==1);
    auto g=grade_add_multiply_parenthesizations("3+5*2");
    assert(g.points(13)==5 && g.points(16)==2);
}
~~~
