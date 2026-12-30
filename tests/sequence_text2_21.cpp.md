---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  - icon: ':warning:'
    path: daily/string/PrefixErasureAndScreenPlans.hpp
    title: "\u5148\u982D\u524A\u9664\u30FB\u5168\u6587\u30B3\u30D4\u30FC\u30FB\u672B\
      \u5C3E\u8FFD\u52A0\u306B\u3088\u308B\u6587\u5B57\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixErasureAndScreenPlans.hpp.html\n\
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
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\
    \n#include <array>\n#line 7 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#line 15 \"daily/string/PrefixErasureAndScreenPlans.hpp\"\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> count_first_or_second_erasure_words_by_length(std::string_view\
    \ s){\n    auto n=s.size();std::vector<std::size_t> ans(n+1);ans[0]=1;std::array<bool,256>\
    \ seen{};std::size_t count=0;\n    for(std::size_t i=0;i<n;++i){auto c=static_cast<unsigned\
    \ char>(s[i]);if(!seen[c]){seen[c]=true;++count;}ans[n-i]=count;}return ans;\n\
    }\nstruct DisagreeingPrefixBag {std::size_t deletions;std::string word;};\ninline\
    \ DisagreeingPrefixBag minimum_deletions_to_disagree_with_prefix(std::string_view\
    \ s){\n    std::array<std::size_t,256> supply{},demand{};for(unsigned char c:s)++supply[c];auto\
    \ n=s.size();std::size_t k=0;\n    for(;k<n;++k){auto c=static_cast<unsigned char>(s[k]);if(demand[c]==n-supply[c])break;++demand[c];}\n\
    \    std::string t;t.reserve(k);auto rem=n;\n    for(std::size_t i=0;i<k;++i){auto\
    \ bad=static_cast<unsigned char>(s[i]);std::size_t forced=256,any=256;\n     \
    \   for(std::size_t c=0;c<256;++c)if(c!=bad&&supply[c]){if(any==256)any=c;if(demand[c]==rem-supply[c])forced=c;}\n\
    \        auto c=forced==256?any:forced;if(c==256)throw std::logic_error(\"assignment\
    \ feasibility\");\n        t+=static_cast<char>(c);--demand[bad];--supply[c];--rem;}\n\
    \    return {n-k,std::move(t)};\n}\nstruct LargestSubsequenceRotationSort {std::size_t\
    \ moves;std::vector<std::size_t> first_indices;};\ninline std::optional<LargestSubsequenceRotationSort>\
    \ sort_by_largest_subsequence_rotations(std::string s){\n    auto n=s.size();std::vector<std::size_t>\
    \ p;int high=-1;for(std::size_t i=n;i-- >0;){int c=static_cast<unsigned char>(s[i]);if(c>=high){p.push_back(i);high=c;}}\n\
    \    std::reverse(p.begin(),p.end());std::size_t m=0;for(auto j:p)m+=static_cast<unsigned\
    \ char>(s[j])==high;\n    for(std::size_t j=0;j<p.size()/2;++j)std::swap(s[p[j]],s[p[p.size()-1-j]]);\n\
    \    if(!std::is_sorted(s.begin(),s.end(),[](char a,char b){return static_cast<unsigned\
    \ char>(a)<static_cast<unsigned char>(b);}))return {};\n    return LargestSubsequenceRotationSort{p.size()-m,std::move(p)};\n\
    }\ninline std::uint64_t total_lengths_after_boundary_pair_collapses(const std::vector<std::string>&\
    \ words){\n    using U=std::uint64_t;struct Node{std::array<std::size_t,26> child{};U\
    \ count=0;};\n    std::vector<Node> trie(1);U total=0;for(auto& w:words){std::size_t\
    \ v=0;if(w.size()>std::numeric_limits<U>::max()-total)throw std::overflow_error(\"\
    word length sum\");total+=w.size();\n        for(char c:w){if(c<'a'||c>'z')throw\
    \ std::invalid_argument(\"lowercase words required\");int d=c-'a';auto q=trie[v].child[d];\n\
    \            if(!q){q=trie.size();trie.emplace_back();trie[v].child[d]=q;}v=q;++trie[v].count;}}\n\
    \    U ans=0;for(auto& w:words){U removed=0;std::size_t v=0;for(auto it=w.rbegin();it!=w.rend();++it){v=trie[v].child[*it-'a'];if(!v)break;removed+=trie[v].count;}\n\
    \        // For fixed a, sum_b LCP(reverse(a),b) <= sum_b |b|.\n        U right=total-removed;\n\
    \        // |a|*M-removed can exceed uint64 before subtraction even if the total\
    \ would fit;\n        // compute as a sum over depth of M - matching_count instead.\n\
    \        U left=0;v=0;bool active=true;for(auto it=w.rbegin();it!=w.rend();++it){\n\
    \            if(active){v=trie[v].child[*it-'a'];active=v!=0;}U amount=words.size()-(active?trie[v].count:0);\n\
    \            if(amount>std::numeric_limits<U>::max()-left)throw std::overflow_error(\"\
    collapse length\");\n            left+=amount;}\n        if(left>std::numeric_limits<U>::max()-ans||right>std::numeric_limits<U>::max()-ans-left)throw\
    \ std::overflow_error(\"collapse length\");\n        ans+=left+right;}\n    return\
    \ ans;\n}\ninline std::string edit_by_case_sensitive_backspaces(std::string_view\
    \ keys){\n    std::array<std::size_t,2> skip{};std::string rev;for(auto it=keys.rbegin();it!=keys.rend();++it){char\
    \ c=*it;\n        if(c=='b'||c=='B'){++skip[c=='B'];continue;}bool upper=c>='A'&&c<='Z';if(!upper&&(c<'a'||c>'z'))throw\
    \ std::invalid_argument(\"ASCII letter keys required\");\n        if(skip[upper])--skip[upper];else\
    \ rev+=c;}\n    return {rev.rbegin(),rev.rend()};\n}\nclass NonpalindromicLengthSumIndex\
    \ {\n    Manacher pal_;std::vector<std::size_t> dist1_,dist2_;\npublic:\n    explicit\
    \ NonpalindromicLengthSumIndex(std::string_view s):pal_(s),dist1_(s.size()+1),dist2_(s.size()+1){\n\
    \        for(std::size_t i=0;i<s.size();++i){dist1_[i+1]=dist1_[i]+(i&&s[i]!=s[i-1]);dist2_[i+1]=dist2_[i]+(i>=2&&s[i]!=s[i-2]);}}\n\
    \    std::uint64_t sum(std::size_t l,std::size_t r)const{if(l>r||r>=dist1_.size())throw\
    \ std::out_of_range(\"word interval\");\n        auto n=r-l;if(n<2||dist1_[r]==dist1_[l+1])return\
    \ 0;\n        using U=std::uint64_t;U half=n/2;auto times=[](U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw\
    \ std::overflow_error(\"length sum\");return a*b;};\n        if(n<=2||dist2_[r]==dist2_[l+2])return\
    \ times(half,half+1);\n        U even=n%2?(n-1)/2:n/2,odd=n%2?n:n-1;U base=times(even,odd)-1;\n\
    \        if(!pal_.is_palindrome(l,r)){if(n>std::numeric_limits<U>::max()-base)throw\
    \ std::overflow_error(\"length sum\");base+=n;}\n        return base;\n    }\n\
    };\nstruct SortedBinaryCutPlan {std::vector<std::pair<std::size_t,std::size_t>>\
    \ pieces;std::vector<std::size_t> order;};\ninline SortedBinaryCutPlan minimum_pieces_for_sorted_binary_rearrangement(std::string_view\
    \ s){\n    if(s.find_first_not_of(\"01\")!=s.npos)throw std::invalid_argument(\"\
    binary word required\");\n    SortedBinaryCutPlan plan;std::array<std::vector<std::size_t>,3>\
    \ groups;bool used=false;\n    for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;std::size_t\
    \ kind=s[l]=='0'?0:2;\n        if(!used&&!kind&&r<s.size()){used=true;kind=1;while(r<s.size()&&s[r]=='1')++r;}\n\
    \        groups[kind].push_back(plan.pieces.size());plan.pieces.emplace_back(l,r);l=r;}\n\
    \    for(auto& group:groups)plan.order.insert(plan.order.end(),group.begin(),group.end());\n\
    \    return plan;\n}\nstruct FactorAndSubsequenceSuperword {std::string word;std::size_t\
    \ factor_start;};\ninline FactorAndSubsequenceSuperword shortest_containing_factor_and_subsequence(std::string_view\
    \ factor,std::string_view embedded){\n    std::size_t best=0,l=0;for(std::size_t\
    \ i=0;i<embedded.size()&&embedded.size()-i>best;++i){auto j=i;for(char c:factor){if(c==embedded[j]){++j;if(j==embedded.size())break;}}\n\
    \        if(j-i>best){l=i;best=j-i;}}\n    auto pre=std::string(embedded.substr(0,l));pre+=factor;pre+=embedded.substr(l+best);return\
    \ {std::move(pre),l};\n}\nstruct TwoDisplayTyping {std::size_t seconds,shared_prefix;};\n\
    inline TwoDisplayTyping minimum_two_display_typing(std::string_view a,std::string_view\
    \ b){\n    std::size_t l=0;while(l<a.size()&&l<b.size()&&a[l]==b[l])++l;auto copy=l>1?l:0;\n\
    \    auto right=b.size()-copy;if(copy)++right;\n    if(a.size()>std::numeric_limits<std::size_t>::max()-right)throw\
    \ std::overflow_error(\"typing count\");\n    return {a.size()+right,copy};\n\
    }\nstruct DecrementLeftSwapPlan {std::string word;std::vector<std::pair<std::size_t,std::size_t>>\
    \ moves;};\ninline DecrementLeftSwapPlan greatest_decimal_by_paid_left_steps(std::string\
    \ s){\n    if(s.find_first_not_of(\"0123456789\")!=s.npos)throw std::invalid_argument(\"\
    decimal digits required\");\n    DecrementLeftSwapPlan out{};for(std::size_t i=0;i<s.size();++i){auto\
    \ best=i;int value=s[i]-'0';\n        for(std::size_t d=1;d<=9&&d<s.size()-i;++d){int\
    \ cand=(s[i+d]-'0')-int(d);if(cand>value){best=i+d;value=cand;}}\n        if(best!=i){std::rotate(s.begin()+i,s.begin()+best,s.begin()+best+1);s[i]=char('0'+value);out.moves.emplace_back(best,i);}}\n\
    \    out.word=std::move(s);return out;\n}\n}\n#line 3 \"tests/sequence_text2_21.cpp\"\
    \n#include <iostream>\n#include <map>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic void erasures(){\n\
    \    words(\"abc\",6,[](auto s){std::set<S> all{s};W q{s};for(std::size_t j=0;j<q.size();++j)for(std::size_t\
    \ i=0;i<2&&i<q[j].size();++i){auto w=q[j];w.erase(i,1);if(all.insert(w).second)q.push_back(w);}\n\
    \        std::vector<std::size_t> count(s.size()+1);for(auto& w:all)++count[w.size()];assert(count_first_or_second_erasure_words_by_length(s)==count);++tests;\n\
    \        std::size_t longest=0;auto t=s;std::sort(t.begin(),t.end());do{std::size_t\
    \ h=0;while(h<t.size()&&t[h]!=s[h])++h;longest=std::max(longest,h);}while(std::next_permutation(t.begin(),t.end()));\n\
    \        auto plan=minimum_deletions_to_disagree_with_prefix(s);assert(plan.word.size()==longest&&plan.deletions==s.size()-longest);\n\
    \        auto bag=s;for(std::size_t i=0;i<plan.word.size();++i){assert(plan.word[i]!=s[i]);auto\
    \ j=bag.find(plan.word[i]);assert(j!=bag.npos);bag.erase(j,1);}++tests;\n    \
    \    auto rot=[](S w){S best;std::vector<std::size_t> ids;for(unsigned m=1;m<(1u<<w.size());++m){S\
    \ sub;std::vector<std::size_t> p;\n            for(std::size_t i=0;i<w.size();++i)if(m>>i&1){sub+=w[i];p.push_back(i);}\n\
    \            if(sub>best){best=sub;ids=std::move(p);}}\n            S y=w;for(std::size_t\
    \ i=0;i<ids.size();++i)y[ids[(i+1)%ids.size()]]=w[ids[i]];return y;};\n      \
    \  auto cur=s;std::size_t t0=0;std::set<S> used;while(!std::is_sorted(cur.begin(),cur.end())&&used.insert(cur).second){cur=rot(cur);++t0;}\n\
    \        auto out=sort_by_largest_subsequence_rotations(s);assert(bool(out)==std::is_sorted(cur.begin(),cur.end()));if(out){assert(out->moves==t0);auto\
    \ u=s;\n            for(std::size_t j=0;j<out->moves;++j){auto old=u;auto& p=out->first_indices;for(std::size_t\
    \ i=j;i<p.size();++i)u[p[(i+1==p.size()?j:i+1)]]=old[p[i]];assert(rot(old)==u);}assert(std::is_sorted(u.begin(),u.end()));}++tests;});\n\
    \    words(\"xabBXY\",6,[](auto s){S w;for(char c:s){if(c!='b'&&c!='B'){w+=c;continue;}for(std::size_t\
    \ i=w.size();i-- >0;)if((c=='B')==(w[i]>='A'&&w[i]<='Z')){w.erase(i,1);break;}}\n\
    \        assert(edit_by_case_sensitive_backspaces(s)==w);++tests;});\n    std::mt19937\
    \ rng(139);W bank;words(\"abc\",3,[&](auto s){bank.push_back(s);});for(int z=0;z<2200;++z){W\
    \ w;for(unsigned n=rng()%8;n--;)w.push_back(bank[rng()%bank.size()]);\n      \
    \  U sum=0;for(auto& a:w)for(auto& b:w){auto v=a,u=b;while(!v.empty()&&!u.empty()&&v.back()==u.front()){v.pop_back();u.erase(0,1);}sum+=v.size()+u.size();}\n\
    \        assert(total_lengths_after_boundary_pair_collapses(w)==sum);++tests;}\n\
    }\nstatic void optimized(){\n    words(\"abc\",7,[](auto s){NonpalindromicLengthSumIndex\
    \ idx(s);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U\
    \ total=0;\n        for(std::size_t k=1;k<=r-l;++k)for(std::size_t p=l;p+k<=r;++p){auto\
    \ t=s.substr(p,k);if(!std::equal(t.begin(),t.end(),t.rbegin())){total+=k;break;}}\n\
    \        assert(idx.sum(l,r)==total);++tests;}});\n    words(\"01\",7,[](auto\
    \ s){std::size_t best=s.size();for(unsigned m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){W\
    \ p;std::size_t st=0;for(std::size_t j=0;j<s.size();++j)if(m>>j&1||j+1==s.size()){p.push_back(s.substr(st,j+1-st));st=j+1;}\n\
    \        if(p.size()>=best)continue;\n        std::sort(p.begin(),p.end());do{S\
    \ w;for(auto& x:p)w+=x;if(std::is_sorted(w.begin(),w.end())){best=p.size();break;}}while(std::next_permutation(p.begin(),p.end()));}\n\
    \        auto q=minimum_pieces_for_sorted_binary_rearrangement(s);assert(q.pieces.size()==best&&q.order.size()==best);S\
    \ x;for(auto p:q.order){auto [l,r]=q.pieces.at(p);x+=s.substr(l,r-l);}assert(x.size()==s.size()&&std::is_sorted(x.begin(),x.end()));++tests;});\n\
    \    W bank;words(\"ab\",3,[&](auto s){bank.push_back(s);});for(auto& a:bank)for(auto&\
    \ b:bank){\n        std::size_t best=a.size()+b.size();words(\"ab\",int(best),[&](auto\
    \ s){if(s.size()>=best||s.find(a)==s.npos)return;std::size_t h=0;for(char c:s)if(h<b.size()&&b[h]==c)++h;if(h==b.size())best=s.size();});\n\
    \        auto q=shortest_containing_factor_and_subsequence(a,b);assert(q.word.size()==best&&q.word.substr(q.factor_start,a.size())==a);std::size_t\
    \ h=0;for(char c:q.word)if(h<b.size()&&c==b[h])++h;assert(h==b.size());++tests;\n\
    \        using P=std::pair<S,S>;std::set<P> vis;std::vector<P> front{P{}};vis.insert(P{});std::size_t\
    \ d=0;while(std::find(front.begin(),front.end(),P{a,b})==front.end()){std::vector<P>\
    \ next;\n            for(auto [x,y]:front){std::vector<P> cand{{x,x},{y,y}};for(char\
    \ c:{'a','b'}){cand.emplace_back(x+c,y);cand.emplace_back(x,y+c);}for(auto& u:cand){\n\
    \                    if(u.first.size()>std::max(a.size(),b.size())||u.second.size()>std::max(a.size(),b.size()))continue;\n\
    \                    if(vis.insert(u).second)next.push_back(u);}}front=std::move(next);++d;assert(!front.empty());}\n\
    \        assert(minimum_two_display_typing(a,b).seconds==d);++tests;}\n    words(\"\
    01234\",5,[](auto s){std::set<S> seen{s};W q{s};for(std::size_t h=0;h<q.size();++h)for(std::size_t\
    \ i=1;i<s.size();++i)if(q[h][i]!='0'){\n        auto t=q[h];--t[i];std::swap(t[i],t[i-1]);if(seen.insert(t).second)q.push_back(t);}\n\
    \        auto plan=greatest_decimal_by_paid_left_steps(s);assert(plan.word==*seen.rbegin());auto\
    \ w=s;for(auto [j,i]:plan.moves)while(j>i){assert(w[j]>'0');--w[j];std::swap(w[j],w[j-1]);--j;}assert(w==plan.word);++tests;});\n\
    }\nint main(){erasures();optimized();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  code: "#include \"../daily/string/PrefixErasureAndScreenPlans.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <map>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic void erasures(){\n\
    \    words(\"abc\",6,[](auto s){std::set<S> all{s};W q{s};for(std::size_t j=0;j<q.size();++j)for(std::size_t\
    \ i=0;i<2&&i<q[j].size();++i){auto w=q[j];w.erase(i,1);if(all.insert(w).second)q.push_back(w);}\n\
    \        std::vector<std::size_t> count(s.size()+1);for(auto& w:all)++count[w.size()];assert(count_first_or_second_erasure_words_by_length(s)==count);++tests;\n\
    \        std::size_t longest=0;auto t=s;std::sort(t.begin(),t.end());do{std::size_t\
    \ h=0;while(h<t.size()&&t[h]!=s[h])++h;longest=std::max(longest,h);}while(std::next_permutation(t.begin(),t.end()));\n\
    \        auto plan=minimum_deletions_to_disagree_with_prefix(s);assert(plan.word.size()==longest&&plan.deletions==s.size()-longest);\n\
    \        auto bag=s;for(std::size_t i=0;i<plan.word.size();++i){assert(plan.word[i]!=s[i]);auto\
    \ j=bag.find(plan.word[i]);assert(j!=bag.npos);bag.erase(j,1);}++tests;\n    \
    \    auto rot=[](S w){S best;std::vector<std::size_t> ids;for(unsigned m=1;m<(1u<<w.size());++m){S\
    \ sub;std::vector<std::size_t> p;\n            for(std::size_t i=0;i<w.size();++i)if(m>>i&1){sub+=w[i];p.push_back(i);}\n\
    \            if(sub>best){best=sub;ids=std::move(p);}}\n            S y=w;for(std::size_t\
    \ i=0;i<ids.size();++i)y[ids[(i+1)%ids.size()]]=w[ids[i]];return y;};\n      \
    \  auto cur=s;std::size_t t0=0;std::set<S> used;while(!std::is_sorted(cur.begin(),cur.end())&&used.insert(cur).second){cur=rot(cur);++t0;}\n\
    \        auto out=sort_by_largest_subsequence_rotations(s);assert(bool(out)==std::is_sorted(cur.begin(),cur.end()));if(out){assert(out->moves==t0);auto\
    \ u=s;\n            for(std::size_t j=0;j<out->moves;++j){auto old=u;auto& p=out->first_indices;for(std::size_t\
    \ i=j;i<p.size();++i)u[p[(i+1==p.size()?j:i+1)]]=old[p[i]];assert(rot(old)==u);}assert(std::is_sorted(u.begin(),u.end()));}++tests;});\n\
    \    words(\"xabBXY\",6,[](auto s){S w;for(char c:s){if(c!='b'&&c!='B'){w+=c;continue;}for(std::size_t\
    \ i=w.size();i-- >0;)if((c=='B')==(w[i]>='A'&&w[i]<='Z')){w.erase(i,1);break;}}\n\
    \        assert(edit_by_case_sensitive_backspaces(s)==w);++tests;});\n    std::mt19937\
    \ rng(139);W bank;words(\"abc\",3,[&](auto s){bank.push_back(s);});for(int z=0;z<2200;++z){W\
    \ w;for(unsigned n=rng()%8;n--;)w.push_back(bank[rng()%bank.size()]);\n      \
    \  U sum=0;for(auto& a:w)for(auto& b:w){auto v=a,u=b;while(!v.empty()&&!u.empty()&&v.back()==u.front()){v.pop_back();u.erase(0,1);}sum+=v.size()+u.size();}\n\
    \        assert(total_lengths_after_boundary_pair_collapses(w)==sum);++tests;}\n\
    }\nstatic void optimized(){\n    words(\"abc\",7,[](auto s){NonpalindromicLengthSumIndex\
    \ idx(s);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U\
    \ total=0;\n        for(std::size_t k=1;k<=r-l;++k)for(std::size_t p=l;p+k<=r;++p){auto\
    \ t=s.substr(p,k);if(!std::equal(t.begin(),t.end(),t.rbegin())){total+=k;break;}}\n\
    \        assert(idx.sum(l,r)==total);++tests;}});\n    words(\"01\",7,[](auto\
    \ s){std::size_t best=s.size();for(unsigned m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){W\
    \ p;std::size_t st=0;for(std::size_t j=0;j<s.size();++j)if(m>>j&1||j+1==s.size()){p.push_back(s.substr(st,j+1-st));st=j+1;}\n\
    \        if(p.size()>=best)continue;\n        std::sort(p.begin(),p.end());do{S\
    \ w;for(auto& x:p)w+=x;if(std::is_sorted(w.begin(),w.end())){best=p.size();break;}}while(std::next_permutation(p.begin(),p.end()));}\n\
    \        auto q=minimum_pieces_for_sorted_binary_rearrangement(s);assert(q.pieces.size()==best&&q.order.size()==best);S\
    \ x;for(auto p:q.order){auto [l,r]=q.pieces.at(p);x+=s.substr(l,r-l);}assert(x.size()==s.size()&&std::is_sorted(x.begin(),x.end()));++tests;});\n\
    \    W bank;words(\"ab\",3,[&](auto s){bank.push_back(s);});for(auto& a:bank)for(auto&\
    \ b:bank){\n        std::size_t best=a.size()+b.size();words(\"ab\",int(best),[&](auto\
    \ s){if(s.size()>=best||s.find(a)==s.npos)return;std::size_t h=0;for(char c:s)if(h<b.size()&&b[h]==c)++h;if(h==b.size())best=s.size();});\n\
    \        auto q=shortest_containing_factor_and_subsequence(a,b);assert(q.word.size()==best&&q.word.substr(q.factor_start,a.size())==a);std::size_t\
    \ h=0;for(char c:q.word)if(h<b.size()&&c==b[h])++h;assert(h==b.size());++tests;\n\
    \        using P=std::pair<S,S>;std::set<P> vis;std::vector<P> front{P{}};vis.insert(P{});std::size_t\
    \ d=0;while(std::find(front.begin(),front.end(),P{a,b})==front.end()){std::vector<P>\
    \ next;\n            for(auto [x,y]:front){std::vector<P> cand{{x,x},{y,y}};for(char\
    \ c:{'a','b'}){cand.emplace_back(x+c,y);cand.emplace_back(x,y+c);}for(auto& u:cand){\n\
    \                    if(u.first.size()>std::max(a.size(),b.size())||u.second.size()>std::max(a.size(),b.size()))continue;\n\
    \                    if(vis.insert(u).second)next.push_back(u);}}front=std::move(next);++d;assert(!front.empty());}\n\
    \        assert(minimum_two_display_typing(a,b).seconds==d);++tests;}\n    words(\"\
    01234\",5,[](auto s){std::set<S> seen{s};W q{s};for(std::size_t h=0;h<q.size();++h)for(std::size_t\
    \ i=1;i<s.size();++i)if(q[h][i]!='0'){\n        auto t=q[h];--t[i];std::swap(t[i],t[i-1]);if(seen.insert(t).second)q.push_back(t);}\n\
    \        auto plan=greatest_decimal_by_paid_left_steps(s);assert(plan.word==*seen.rbegin());auto\
    \ w=s;for(auto [j,i]:plan.moves)while(j>i){assert(w[j]>'0');--w[j];std::swap(w[j],w[j-1]);--j;}assert(w==plan.word);++tests;});\n\
    }\nint main(){erasures();optimized();std::cout<<tests<<\" independent comparisons\\\
    n\";}\n"
  dependsOn:
  - daily/string/PrefixErasureAndScreenPlans.hpp
  - daily/string/Manacher.hpp
  isVerificationFile: false
  path: tests/sequence_text2_21.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:30:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_21.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_21.cpp
- /library/tests/sequence_text2_21.cpp.html
title: tests/sequence_text2_21.cpp
---
