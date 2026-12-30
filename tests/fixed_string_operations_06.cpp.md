---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/DictionarySpellingOperations.hpp
    title: "\u8F9E\u66F8\u306E\u63A5\u982D\u8F9E\u30FB\u51FA\u73FE\u30FB\u5217\u3092\
      \u7528\u3044\u305F\u7DB4\u308A"
  - icon: ':warning:'
    path: daily/string/WordAssemblyPuzzles.hpp
    title: "\u5BFE\u79F0\u6587\u5B57\u5217\u884C\u5217\u30FB\u9023\u9396\u524A\u9664\
      \u30FB\u6587\u5B57\u5217\u306E\u69CB\u6210"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/DictionarySpellingOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DictionarySpellingOperations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <string>\n#include <string_view>\n#include <utility>\n\
    #include <vector>\n#line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #line 10 \"daily/string/AhoCorasick.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ LowercaseAlphabet {\n    int operator()(char c) const { return c >= 'a' && c\
    \ <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26, class Alphabet\
    \ = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma > 0);\n \
    \   using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 17 \"daily/string/DictionarySpellingOperations.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct WordPiece {std::size_t word,begin,end;};\n\
    // Exact dictionary OCCURRENCES; overlaps permitted; spell every position of q.\n\
    inline std::optional<std::vector<WordPiece>> overlap_word_cover(std::span<const\
    \ std::string_view> words,std::string_view q){\n    for(auto s:words)if(s.empty())throw\
    \ std::invalid_argument(\"empty cover word\");\n    AhoCorasick<> ac(words);std::vector<WordPiece>\
    \ far(q.size());\n    ac.for_each_match(q,[&](std::size_t id,std::size_t l,std::size_t\
    \ r){if(r>far[l].end)far[l]={id,l,r};});\n    std::vector<WordPiece> out;\n  \
    \  for(std::size_t current=0,next=0;current<q.size();){WordPiece best{0,0,current};\n\
    \        while(next<=current){if(far[next].end>best.end)best=far[next];++next;}\n\
    \        if(best.end==current)return std::nullopt;\n        out.push_back(best);current=best.end;\n\
    \    }return out;\n}\n// Pieces may be any nonempty PREFIX of a dictionary word,\
    \ with no overlap.\ninline std::optional<std::vector<WordPiece>> dictionary_prefix_pieces(std::span<const\
    \ std::string_view> words,std::string_view q){\n    AhoCorasick<> ac(words);std::vector<std::size_t>\
    \ owner(ac.states()),depth(ac.states()),last(q.size());\n    for(std::size_t id=0;id<words.size();id++){int\
    \ v=0;for(char c:words[id]){\n        v=ac.advance(v,c);owner[v]=id;depth[v]=depth[ac.parent(v)]+1;}}\n\
    \    int v=0;for(std::size_t i=0;i<q.size();i++){v=ac.advance(v,q[i]);last[i]=std::size_t(v);}\n\
    \    std::vector<WordPiece> out;for(auto r=q.size();r;){auto u=last[r-1],d=depth[u];if(!d)return\
    \ std::nullopt;\n        out.push_back({owner[u],r-d,r});r-=d;}\n    std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Choose strictly increasing column indices; for each chosen column\
    \ select any row.\ninline std::uint64_t column_word_spell_count(std::span<const\
    \ std::string_view> words,std::string_view q,std::uint64_t mod){\n    if(!mod)throw\
    \ std::invalid_argument(\"zero modulus\");\n    const auto n=words.empty()?0:words[0].size(),m=q.size();\n\
    \    for(auto s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\"\
    );\n    if(m>n)return 0;\n    auto add=[&](std::uint64_t a,std::uint64_t b){return\
    \ a>=mod-b?a-(mod-b):a+b;};\n    auto times=[&](std::uint64_t a,std::size_t b){std::uint64_t\
    \ x=0;while(b){if(b&1)x=add(x,a);a=add(a,a);b>>=1;}return x;};\n    std::vector<std::uint64_t>d(m+1);d[0]=1%mod;\n\
    \    for(std::size_t col=0;col<n;++col){std::array<std::size_t,256> cnt{};for(auto\
    \ w:words)++cnt[static_cast<unsigned char>(w[col])];\n        for(auto j=std::min(m,col+1);j;j--){auto\
    \ count=cnt[static_cast<unsigned char>(q[j-1])];d[j]=add(d[j],times(d[j-1],count));}}\n\
    \    return d[m];\n}\n// Delete same column indices from every row so the resulting\
    \ rows, in GIVEN order,\n// form a lexicographically nondecreasing list. Return\
    \ a minimum list of deleted columns.\ninline std::vector<std::size_t> lexicographic_column_erases(std::span<const\
    \ std::string_view> words){\n    if(words.empty())return {};\n    const auto n=words.front().size();for(auto\
    \ s:words)if(s.size()!=n)throw std::invalid_argument(\"ragged dictionary\");\n\
    \    std::vector<bool> strict(words.size()-1);std::vector<std::size_t> out;\n\
    \    for(std::size_t j=0;j<n;++j){bool bad=false;for(std::size_t i=0;i+1<words.size();++i){\n\
    \            if(!strict[i] && static_cast<unsigned char>(words[i][j])>static_cast<unsigned\
    \ char>(words[i+1][j]))bad=true;\n        }\n        if(bad){out.push_back(j);continue;}\n\
    \        for(std::size_t i=0;i+1<words.size();++i)if(words[i][j]!=words[i+1][j])strict[i]=true;\n\
    \    }return out;\n}\n// Start anywhere in the supplied dictionary and insert\
    \ one byte per step.\ninline std::vector<std::size_t> dictionary_insertion_chain(std::span<const\
    \ std::string_view> words){\n    std::vector<std::size_t> ids(words.size());for(std::size_t\
    \ i=0;i<ids.size();++i)ids[i]=i;\n    std::stable_sort(ids.begin(),ids.end(),[&](auto\
    \ a,auto b){return words[a].size()<words[b].size();});\n    struct Link {std::size_t\
    \ length=1;std::optional<std::size_t> parent;};\n    std::map<std::string_view,std::size_t>\
    \ best;std::vector<Link> dp(ids.size());\n    std::optional<std::size_t> last;\n\
    \    for(auto i:ids){const auto s=words[i];std::string cut;\n        for(std::size_t\
    \ j=0;j<s.size();j++){cut.assign(s.substr(0,j));cut.append(s.substr(j+1));auto\
    \ it=best.find(cut);\n            if(it!=best.end()&&dp[it->second].length+1>dp[i].length){dp[i]={dp[it->second].length+1,it->second};}}\n\
    \        if(!best.count(s))best[s]=i;\n        if(!last||dp[i].length>dp[*last].length)last=i;\n\
    \    }\n    std::vector<std::size_t> out;while(last){out.push_back(*last);last=dp[*last].parent;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/string/WordAssemblyPuzzles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordAssemblyPuzzles.hpp.html\n\
    #line 9 \"daily/string/WordAssemblyPuzzles.hpp\"\n#include <queue>\n#include <set>\n\
    #line 15 \"daily/string/WordAssemblyPuzzles.hpp\"\n#include <tuple>\n#line 18\
    \ \"daily/string/WordAssemblyPuzzles.hpp\"\n\nnamespace eez::daily {\n\nenum class\
    \ WordSearchStatus {found,impossible,limit};\nstruct WordSquareResult {WordSearchStatus\
    \ status;std::vector<std::size_t> rows;};\n// Select an n-by-n symmetric word\
    \ square from n-byte dictionary entries. Reuse is allowed.\ninline WordSquareResult\
    \ dictionary_word_square(std::size_t n,std::span<const std::string_view> words,std::size_t\
    \ visits=100000){\n    for(auto s:words)if(s.size()!=n)throw std::invalid_argument(\"\
    wrong word square width\");\n    std::vector<std::size_t> rows;\n    if(!n)return\
    \ {WordSearchStatus::found,{}};\n    if(words.empty())return {WordSearchStatus::impossible,{}};\n\
    \    std::vector<std::size_t> next(n);std::size_t r=0;\n    while(true){\n   \
    \     if(next[r]==words.size()){next[r]=0;if(!r)return {WordSearchStatus::impossible,{}};--r;rows.pop_back();continue;}\n\
    \        if(!visits)return {WordSearchStatus::limit,{}};\n        --visits;auto\
    \ id=next[r]++;bool ok=true;\n        for(std::size_t j=0;j<r;j++)if(words[id][j]!=words[rows[j]][r]){ok=false;break;}\n\
    \        if(!ok)continue;\n        rows.push_back(id);if(++r==n)return {WordSearchStatus::found,std::move(rows)};\n\
    \    }\n}\nstruct ZumaMove {std::size_t before;char byte;};\nstruct ZumaHandResult\
    \ {WordSearchStatus status;std::vector<ZumaMove> moves;};\n// A stable board has\
    \ no run of >=3 equal bytes. Insert ONE available hand byte;\n// delete all newly\
    \ formed runs of length >=3 until the board is stable.\ninline ZumaHandResult\
    \ zuma_hand_clear(std::string_view board,std::string_view hand,std::size_t states=100000){\n\
    \    auto settle=[](std::string s){for(;;){std::string t;for(std::size_t l=0;l<s.size();){auto\
    \ r=l+1;while(r<s.size()&&s[r]==s[l])++r;\n        if(r-l<3){t.append(s,l,r-l);}\
    \ l=r;}if(t.size()==s.size())return s;s=std::move(t);}};\n    if(settle(std::string(board))!=board)throw\
    \ std::invalid_argument(\"initial board is not stable\");\n    if(board.empty())return\
    \ {WordSearchStatus::found,{}};\n    if(!states)return {WordSearchStatus::limit,{}};\n\
    \    struct Node{std::string board,hand;std::size_t pred;ZumaMove move;};\n  \
    \  std::string h(hand);std::sort(h.begin(),h.end());\n    std::vector<Node> nodes{{std::string(board),h,0,{0,0}}};std::set<std::pair<std::string,std::string>>\
    \ seen{{std::string(board),h}};\n    for(std::size_t id=0;id<nodes.size();++id){const\
    \ auto s=nodes[id].board,stock=nodes[id].hand;\n        for(std::size_t j=0;j<stock.size();j++){char\
    \ c=stock[j];if(j&&c==stock[j-1])continue;\n            auto rem=stock;rem.erase(j,1);\n\
    \            for(std::size_t i=0;i<=s.size();++i){if(i&&s[i-1]==c)continue;\n\
    \                auto t=s;t.insert(i,1,c);t=settle(std::move(t));\n          \
    \      if(t.empty()){std::vector<ZumaMove> moves{{i,c}};for(auto u=id;u;u=nodes[u].pred)moves.push_back(nodes[u].move);\n\
    \                    std::reverse(moves.begin(),moves.end());return {WordSearchStatus::found,std::move(moves)};}\n\
    \                if(seen.count({t,rem}))continue;\n                if(nodes.size()>=states)return\
    \ {WordSearchStatus::limit,{}};\n                seen.emplace(t,rem);nodes.push_back({std::move(t),rem,id,{i,c}});\n\
    \            }\n        }\n    }return {WordSearchStatus::impossible,{}};\n}\n\
    // Add each next NONEMPTY word to either end; fuse exactly one equal boundary\
    \ byte.\n// Lowercase ASCII. Return minimum final length.\ninline std::size_t\
    \ boundary_fusion_length(std::span<const std::string_view> words){\n    if(words.empty())return\
    \ 0;\n    auto inf=std::numeric_limits<std::size_t>::max();std::size_t total=0;\n\
    \    for(auto s:words){if(s.empty()||s.find_first_not_of(\"abcdefghijklmnopqrstuvwxyz\"\
    )!=s.npos)throw std::invalid_argument(\"expected lowercase word\");\n        if(s.size()>inf-total){throw\
    \ std::length_error(\"combined length\");} total+=s.size();}\n    std::array<std::size_t,26*26>d;d.fill(inf);auto\
    \ idx=[](char c){return int(c-'a');};\n    d[26*idx(words[0].front())+idx(words[0].back())]=words[0].size();\n\
    \    for(std::size_t i=1;i<words.size();++i){int a=idx(words[i].front()),b=idx(words[i].back());std::array<std::size_t,26*26>\
    \ next;next.fill(inf);\n        for(int l=0;l<26;l++)for(int r=0;r<26;r++)if(d[26*l+r]!=inf){auto\
    \ size=d[26*l+r]+words[i].size();\n            next[26*l+b]=std::min(next[26*l+b],size-(r==a));next[26*a+r]=std::min(next[26*a+r],size-(l==b));}\n\
    \        d=next;\n    }return *std::min_element(d.begin(),d.end());\n}\nenum class\
    \ WordBagStatus {recovered,impossible,undetermined};\nstruct WordBagResult {WordBagStatus\
    \ status;std::vector<std::size_t> count;};\n// Exact recovery with UNIQUE-LITERAL\
    \ elimination only. Unresolved nonempty residue\n// is not classified as impossible.\
    \ Empty dictionary words are not allowed.\ninline WordBagResult recover_pivot_word_bag(std::string_view\
    \ shuffled,std::span<const std::string_view> words){\n    std::array<std::size_t,256>\
    \ left{},owners{};for(unsigned char c:shuffled)++left[c];\n    std::vector<std::array<std::size_t,256>>\
    \ hist(words.size());std::vector<std::vector<unsigned>> letters(words.size());\n\
    \    std::array<std::size_t,256> xor_ids{};std::vector<bool> live(words.size(),true);\n\
    \    for(std::size_t i=0;i<words.size();++i){if(words[i].empty())throw std::invalid_argument(\"\
    empty bag word\");\n        for(unsigned char c:words[i])if(hist[i][c]++==0){++owners[c];xor_ids[c]^=i;letters[i].push_back(c);}}\n\
    \    std::vector<std::size_t> count(words.size());\n    auto remove=[&](std::size_t\
    \ id,std::size_t cnt){for(auto c:letters[id])if(cnt>left[c]/hist[id][c])return\
    \ false;\n        for(auto c:letters[id]){left[c]-=cnt*hist[id][c];--owners[c];xor_ids[c]^=id;}live[id]=false;count[id]=cnt;return\
    \ true;};\n    while(true){bool changed=false;\n        for(unsigned c=0;c<256;c++){if(left[c]&&!owners[c])return\
    \ {WordBagStatus::impossible,{}};\n            if(owners[c]==1){auto id=xor_ids[c];auto\
    \ h=hist[id][c];\n                if(left[c]%h||!remove(id,left[c]/h))return {WordBagStatus::impossible,{}};\n\
    \                changed=true;}}\n        if(changed)continue;\n        // A missing\
    \ letter also forbids EVERY remaining word using it, even shared.\n        for(std::size_t\
    \ i=0;i<words.size();i++)if(live[i]){bool zero=false;for(auto c:letters[i])if(!left[c])zero=true;\n\
    \            if(zero){remove(i,0);changed=true;}}\n        if(!changed)break;\n\
    \    }\n    for(auto n:left)if(n)return {WordBagStatus::undetermined,{}};\n  \
    \  return {WordBagStatus::recovered,std::move(count)};\n}\n// In a subsequence\
    \ of supplied word IDs, adjacent groups differ and adjacent\n// words of equal\
    \ length differ in EXACTLY one byte. Return a longest chain.\ninline std::vector<std::size_t>\
    \ grouped_one_letter_chain(std::span<const std::string_view> w,std::span<const\
    \ int> group) {\n    if(group.size()!=w.size())throw std::invalid_argument(\"\
    group length\");\n    const auto n=w.size();std::vector<std::size_t>d(n,1),prev(n,n);auto\
    \ last=n;\n    for(std::size_t i=0;i<n;++i){for(std::size_t j=0;j<i;++j)if(group[j]!=group[i]&&w[j].size()==w[i].size()&&d[j]+1>d[i]){\n\
    \        unsigned diff=0;for(std::size_t k=0;k<w[i].size()&&diff<=1;++k)diff+=w[j][k]!=w[i][k];\n\
    \        if(diff==1){d[i]=d[j]+1;prev[i]=j;}}\n        if(last==n||d[i]>d[last])last=i;\n\
    \    }std::vector<std::size_t> out;while(last!=n){out.push_back(last);last=prev[last];}std::reverse(out.begin(),out.end());return\
    \ out;\n}\n} // namespace eez::daily\n#line 3 \"tests/fixed_string_operations_06.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <numeric>\n#include <random>\n\
    using namespace eez::daily;\nusing S=std::string;using Z=std::size_t;using VS=std::vector<S>;\n\
    VS words(unsigned hi,S a=\"ab\"){VS v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(char\
    \ c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nstd::vector<std::string_view> views(const VS& v){return {v.begin(),v.end()};}\n\
    bool edge(std::string_view x,std::string_view y){if(x.size()+1!=y.size())return\
    \ false;for(Z i=0;i<y.size();i++)if(S(y.substr(0,i))+S(y.substr(i+1))==x)return\
    \ true;return false;}\nint main(){\n Z checks=0;std::mt19937 rng(77818);VS pool{\"\
    a\",\"b\",\"aa\",\"ab\",\"ba\",\"bb\"};\n for(unsigned m=0;m<64;m++){VS d;for(unsigned\
    \ j=0;j<6;j++)if(m>>j&1)d.push_back(pool[j]);auto v=views(d);\n    for(auto&q:words(5)){\n\
    \        std::set<unsigned> covers;VS pieces;for(auto&s:d){for(Z k=1;k<=s.size();++k)pieces.push_back(s.substr(0,k));for(Z\
    \ i=0;i+s.size()<=q.size();i++)if(q.substr(i,s.size())==s)covers.insert(((1u<<s.size())-1)<<i);}\n\
    \        std::vector<Z> dist(1u<<q.size(),999);dist[0]=0;for(unsigned a=0;a<dist.size();a++)for(auto\
    \ b:covers)dist[a|b]=std::min(dist[a|b],dist[a]+1);auto w=overlap_word_cover(v,q);\n\
    \        assert(bool(w)==(dist.back()!=999));if(w){assert(w->size()==dist.back());unsigned\
    \ bits=0;for(auto z:*w){assert(q.substr(z.begin,z.end-z.begin)==v[z.word]);bits|=((1u<<(z.end-z.begin))-1)<<z.begin;}assert(bits+1==dist.size());}++checks;\n\
    \        std::vector<Z> best(q.size()+1,999);best[0]=0;for(Z i=0;i<q.size();i++)for(S\
    \ s:pieces)if(q.substr(i,s.size())==s)best[i+s.size()]=std::min(best[i+s.size()],best[i]+1);\n\
    \        auto p=dictionary_prefix_pieces(v,q);assert(bool(p)==(best.back()!=999));if(p){assert(p->size()==best.back());S\
    \ t;for(auto z:*p){assert(z.begin==t.size());t+=v[z.word].substr(0,z.end-z.begin);}assert(t==q);}++checks;\n\
    \    }\n }\n for(unsigned rep=0;rep<900;++rep){auto n=rng()%6,c=rng()%6;VS grid(n,S(c,'a'));for(auto&s:grid)for(char&x:s)x=char('a'+rng()%2);auto\
    \ v=views(grid);\n    Z best=n?c:0;for(unsigned mask=0;mask<(1u<<c);mask++){VS\
    \ clipped(n);for(Z i=0;i<n;i++)for(Z j=0;j<c;j++)if(mask>>j&1)clipped[i]+=grid[i][j];if(std::is_sorted(clipped.begin(),clipped.end()))best=std::min(best,Z(c-std::popcount(mask)));}\n\
    \    auto del=lexicographic_column_erases(v);assert(del.size()==best);++checks;\n\
    \    for(auto&q:words(3)){std::uint64_t count=0;auto paths=[&](auto&& self,Z i,Z\
    \ j)->void{if(j==q.size()){++count;return;}for(Z k=i;k<c;k++)for(const auto&s:grid)if(s[k]==q[j])self(self,k+1,j+1);};paths(paths,0,0);\n\
    \        assert(column_word_spell_count(v,q,UINT64_MAX)==count);assert(column_word_spell_count(v,q,7)==count%7);checks+=2;}\n\
    \ }\n {VS vocab=words(3);for(unsigned rep=0;rep<750;rep++){VS d;for(unsigned i=0;i<5;i++)d.push_back(vocab[rng()%vocab.size()]);auto\
    \ v=views(d);\n    std::vector<int> group;for(Z i=0;i<v.size();i++)group.push_back(int(rng()%3));Z\
    \ longest=0;\n    std::vector<Z> perm(d.size());std::iota(perm.begin(),perm.end(),0);\n\
    \    do{Z len=1;for(Z i=1;i<perm.size()&&edge(d[perm[i-1]],d[perm[i]]);i++)++len;longest=std::max(longest,len);}while(std::next_permutation(perm.begin(),perm.end()));\n\
    \    auto w=dictionary_insertion_chain(v);assert(w.size()==longest);for(Z i=1;i<w.size();i++)assert(edge(d[w[i-1]],d[w[i]]));++checks;\n\
    \    auto ok=[&](Z a,Z b){if(group[a]==group[b]||d[a].size()!=d[b].size())return\
    \ false;Z diff=0;for(Z j=0;j<d[a].size();j++)diff+=d[a][j]!=d[b][j];return diff==1;};\n\
    \    Z best=0;for(unsigned mask=0;mask<(1u<<v.size());mask++){std::optional<Z>\
    \ last;bool valid=true;Z cnt=0;for(Z i=0;i<v.size();i++)if(mask>>i&1){if(last&&!ok(*last,i))valid=false;last=i;++cnt;}if(valid)best=std::max(best,cnt);}\n\
    \    auto chain=grouped_one_letter_chain(v,group);assert(chain.size()==best);for(Z\
    \ j=1;j<chain.size();j++)assert(chain[j-1]<chain[j]&&ok(chain[j-1],chain[j]));++checks;\n\
    \ }}\n for(unsigned rep=0;rep<400;rep++){auto n=rng()%5;VS d;for(unsigned j=0;j<3;j++){S\
    \ s(n,'a');for(char&c:s)c=char('a'+rng()%2);d.push_back(s);}auto v=views(d);bool\
    \ ok=false;\n    std::vector<Z> rows;auto go=[&](auto&& self)->void{if(rows.size()==n){for(Z\
    \ i=0;i<n;i++)for(Z j=0;j<n;j++)if(d[rows[i]][j]!=d[rows[j]][i])return;ok=true;return;}for(Z\
    \ i=0;i<d.size();i++){rows.push_back(i);self(self);rows.pop_back();}};go(go);\n\
    \    auto w=dictionary_word_square(n,v);assert((w.status==WordSearchStatus::found)==ok);if(ok)for(Z\
    \ i=0;i<n;i++)for(Z j=0;j<n;j++)assert(v[w.rows[i]][j]==v[w.rows[j]][i]);++checks;\n\
    \ }\n auto drop=[](S s){for(;;){bool changed=false;for(Z l=0;l<s.size();){auto\
    \ r=l+1;while(r<s.size()&&s[r]==s[l])++r;if(r-l>=3){s.erase(l,r-l);changed=true;break;}l=r;}if(!changed)return\
    \ s;}};\n for(auto& b:words(5))if(drop(b)==b)for(auto&h:words(3)){\n    auto go=[&](auto&&\
    \ self,S s,S hand)->Z{if(s.empty())return 0;Z best=999;for(Z i=0;i<=s.size();++i)for(Z\
    \ j=0;j<hand.size();++j){auto t=s,k=hand;t.insert(i,1,k[j]);k.erase(j,1);best=std::min(best,1+self(self,drop(t),k));}return\
    \ best;};\n    auto best=go(go,b,h);auto w=zuma_hand_clear(b,h);assert((w.status==WordSearchStatus::found)==(best<999));if(best<999){assert(w.moves.size()==best);S\
    \ s=b,stock=h;for(auto m:w.moves){auto i=stock.find(m.byte);assert(i!=S::npos);stock.erase(i,1);s.insert(m.before,1,m.byte);s=drop(s);}assert(s.empty());}++checks;\n\
    \ }\n for(unsigned rep=0;rep<1000;rep++){VS d;for(Z i=0;i<rng()%7;++i)d.push_back(pool[rng()%pool.size()]);auto\
    \ v=views(d);\n    std::set<S> states{\"\"};for(auto&s:d){std::set<S> next;for(auto&t:states){next.insert(t+s.substr(!t.empty()&&t.back()==s.front()));\n\
    \        next.insert(s+t.substr(!t.empty()&&t.front()==s.back()));}states=std::move(next);}\n\
    \    Z best=9999;for(auto&s:states)best=std::min(best,s.size());assert(boundary_fusion_length(v)==best);++checks;\n\
    \ }\n for(unsigned rep=0;rep<600;rep++){VS d;for(unsigned j=0;j<3;j++)d.push_back(pool[rng()%pool.size()]);auto\
    \ v=views(d);\n    S s;for(unsigned i=0;i<rng()%8;i++)s+=char('a'+rng()%2);auto\
    \ w=recover_pivot_word_bag(s,v);unsigned sol=0;std::vector<Z> expected;\n    for(Z\
    \ a=0;a<=s.size();a++)for(Z b=0;b<=s.size();b++)for(Z c=0;c<=s.size();c++){\n\
    \       std::vector<Z>cnt{a,b,c};Z aa=0,bb=0;for(Z j=0;j<3;j++){auto x=std::count(d[j].begin(),d[j].end(),'a');aa+=x*cnt[j];bb+=(d[j].size()-x)*cnt[j];}\n\
    \       auto x=Z(std::count(s.begin(),s.end(),'a'));if(aa==x&&bb==s.size()-x){++sol;expected=cnt;}}\n\
    \    if(w.status==WordBagStatus::recovered)assert(sol==1&&w.count==expected);\n\
    \    if(w.status==WordBagStatus::impossible)assert(sol==0);\n    ++checks;\n }\n\
    \ assert(dictionary_word_square(1,std::array<std::string_view,1>{\"a\"},0).status==WordSearchStatus::limit);\n\
    \ assert(zuma_hand_clear(\"a\",\"ab\",0).status==WordSearchStatus::limit);\n std::cout<<checks<<\"\
    \ independently checked cases passed\\n\";\n}\n"
  code: "#include \"../daily/string/DictionarySpellingOperations.hpp\"\n#include \"\
    ../daily/string/WordAssemblyPuzzles.hpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <numeric>\n#include <random>\nusing namespace eez::daily;\nusing S=std::string;using\
    \ Z=std::size_t;using VS=std::vector<S>;\nVS words(unsigned hi,S a=\"ab\"){VS\
    \ v{\"\"},cur{\"\"};while(hi--){VS next;for(auto&s:cur)for(char c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return\
    \ v;}\nstd::vector<std::string_view> views(const VS& v){return {v.begin(),v.end()};}\n\
    bool edge(std::string_view x,std::string_view y){if(x.size()+1!=y.size())return\
    \ false;for(Z i=0;i<y.size();i++)if(S(y.substr(0,i))+S(y.substr(i+1))==x)return\
    \ true;return false;}\nint main(){\n Z checks=0;std::mt19937 rng(77818);VS pool{\"\
    a\",\"b\",\"aa\",\"ab\",\"ba\",\"bb\"};\n for(unsigned m=0;m<64;m++){VS d;for(unsigned\
    \ j=0;j<6;j++)if(m>>j&1)d.push_back(pool[j]);auto v=views(d);\n    for(auto&q:words(5)){\n\
    \        std::set<unsigned> covers;VS pieces;for(auto&s:d){for(Z k=1;k<=s.size();++k)pieces.push_back(s.substr(0,k));for(Z\
    \ i=0;i+s.size()<=q.size();i++)if(q.substr(i,s.size())==s)covers.insert(((1u<<s.size())-1)<<i);}\n\
    \        std::vector<Z> dist(1u<<q.size(),999);dist[0]=0;for(unsigned a=0;a<dist.size();a++)for(auto\
    \ b:covers)dist[a|b]=std::min(dist[a|b],dist[a]+1);auto w=overlap_word_cover(v,q);\n\
    \        assert(bool(w)==(dist.back()!=999));if(w){assert(w->size()==dist.back());unsigned\
    \ bits=0;for(auto z:*w){assert(q.substr(z.begin,z.end-z.begin)==v[z.word]);bits|=((1u<<(z.end-z.begin))-1)<<z.begin;}assert(bits+1==dist.size());}++checks;\n\
    \        std::vector<Z> best(q.size()+1,999);best[0]=0;for(Z i=0;i<q.size();i++)for(S\
    \ s:pieces)if(q.substr(i,s.size())==s)best[i+s.size()]=std::min(best[i+s.size()],best[i]+1);\n\
    \        auto p=dictionary_prefix_pieces(v,q);assert(bool(p)==(best.back()!=999));if(p){assert(p->size()==best.back());S\
    \ t;for(auto z:*p){assert(z.begin==t.size());t+=v[z.word].substr(0,z.end-z.begin);}assert(t==q);}++checks;\n\
    \    }\n }\n for(unsigned rep=0;rep<900;++rep){auto n=rng()%6,c=rng()%6;VS grid(n,S(c,'a'));for(auto&s:grid)for(char&x:s)x=char('a'+rng()%2);auto\
    \ v=views(grid);\n    Z best=n?c:0;for(unsigned mask=0;mask<(1u<<c);mask++){VS\
    \ clipped(n);for(Z i=0;i<n;i++)for(Z j=0;j<c;j++)if(mask>>j&1)clipped[i]+=grid[i][j];if(std::is_sorted(clipped.begin(),clipped.end()))best=std::min(best,Z(c-std::popcount(mask)));}\n\
    \    auto del=lexicographic_column_erases(v);assert(del.size()==best);++checks;\n\
    \    for(auto&q:words(3)){std::uint64_t count=0;auto paths=[&](auto&& self,Z i,Z\
    \ j)->void{if(j==q.size()){++count;return;}for(Z k=i;k<c;k++)for(const auto&s:grid)if(s[k]==q[j])self(self,k+1,j+1);};paths(paths,0,0);\n\
    \        assert(column_word_spell_count(v,q,UINT64_MAX)==count);assert(column_word_spell_count(v,q,7)==count%7);checks+=2;}\n\
    \ }\n {VS vocab=words(3);for(unsigned rep=0;rep<750;rep++){VS d;for(unsigned i=0;i<5;i++)d.push_back(vocab[rng()%vocab.size()]);auto\
    \ v=views(d);\n    std::vector<int> group;for(Z i=0;i<v.size();i++)group.push_back(int(rng()%3));Z\
    \ longest=0;\n    std::vector<Z> perm(d.size());std::iota(perm.begin(),perm.end(),0);\n\
    \    do{Z len=1;for(Z i=1;i<perm.size()&&edge(d[perm[i-1]],d[perm[i]]);i++)++len;longest=std::max(longest,len);}while(std::next_permutation(perm.begin(),perm.end()));\n\
    \    auto w=dictionary_insertion_chain(v);assert(w.size()==longest);for(Z i=1;i<w.size();i++)assert(edge(d[w[i-1]],d[w[i]]));++checks;\n\
    \    auto ok=[&](Z a,Z b){if(group[a]==group[b]||d[a].size()!=d[b].size())return\
    \ false;Z diff=0;for(Z j=0;j<d[a].size();j++)diff+=d[a][j]!=d[b][j];return diff==1;};\n\
    \    Z best=0;for(unsigned mask=0;mask<(1u<<v.size());mask++){std::optional<Z>\
    \ last;bool valid=true;Z cnt=0;for(Z i=0;i<v.size();i++)if(mask>>i&1){if(last&&!ok(*last,i))valid=false;last=i;++cnt;}if(valid)best=std::max(best,cnt);}\n\
    \    auto chain=grouped_one_letter_chain(v,group);assert(chain.size()==best);for(Z\
    \ j=1;j<chain.size();j++)assert(chain[j-1]<chain[j]&&ok(chain[j-1],chain[j]));++checks;\n\
    \ }}\n for(unsigned rep=0;rep<400;rep++){auto n=rng()%5;VS d;for(unsigned j=0;j<3;j++){S\
    \ s(n,'a');for(char&c:s)c=char('a'+rng()%2);d.push_back(s);}auto v=views(d);bool\
    \ ok=false;\n    std::vector<Z> rows;auto go=[&](auto&& self)->void{if(rows.size()==n){for(Z\
    \ i=0;i<n;i++)for(Z j=0;j<n;j++)if(d[rows[i]][j]!=d[rows[j]][i])return;ok=true;return;}for(Z\
    \ i=0;i<d.size();i++){rows.push_back(i);self(self);rows.pop_back();}};go(go);\n\
    \    auto w=dictionary_word_square(n,v);assert((w.status==WordSearchStatus::found)==ok);if(ok)for(Z\
    \ i=0;i<n;i++)for(Z j=0;j<n;j++)assert(v[w.rows[i]][j]==v[w.rows[j]][i]);++checks;\n\
    \ }\n auto drop=[](S s){for(;;){bool changed=false;for(Z l=0;l<s.size();){auto\
    \ r=l+1;while(r<s.size()&&s[r]==s[l])++r;if(r-l>=3){s.erase(l,r-l);changed=true;break;}l=r;}if(!changed)return\
    \ s;}};\n for(auto& b:words(5))if(drop(b)==b)for(auto&h:words(3)){\n    auto go=[&](auto&&\
    \ self,S s,S hand)->Z{if(s.empty())return 0;Z best=999;for(Z i=0;i<=s.size();++i)for(Z\
    \ j=0;j<hand.size();++j){auto t=s,k=hand;t.insert(i,1,k[j]);k.erase(j,1);best=std::min(best,1+self(self,drop(t),k));}return\
    \ best;};\n    auto best=go(go,b,h);auto w=zuma_hand_clear(b,h);assert((w.status==WordSearchStatus::found)==(best<999));if(best<999){assert(w.moves.size()==best);S\
    \ s=b,stock=h;for(auto m:w.moves){auto i=stock.find(m.byte);assert(i!=S::npos);stock.erase(i,1);s.insert(m.before,1,m.byte);s=drop(s);}assert(s.empty());}++checks;\n\
    \ }\n for(unsigned rep=0;rep<1000;rep++){VS d;for(Z i=0;i<rng()%7;++i)d.push_back(pool[rng()%pool.size()]);auto\
    \ v=views(d);\n    std::set<S> states{\"\"};for(auto&s:d){std::set<S> next;for(auto&t:states){next.insert(t+s.substr(!t.empty()&&t.back()==s.front()));\n\
    \        next.insert(s+t.substr(!t.empty()&&t.front()==s.back()));}states=std::move(next);}\n\
    \    Z best=9999;for(auto&s:states)best=std::min(best,s.size());assert(boundary_fusion_length(v)==best);++checks;\n\
    \ }\n for(unsigned rep=0;rep<600;rep++){VS d;for(unsigned j=0;j<3;j++)d.push_back(pool[rng()%pool.size()]);auto\
    \ v=views(d);\n    S s;for(unsigned i=0;i<rng()%8;i++)s+=char('a'+rng()%2);auto\
    \ w=recover_pivot_word_bag(s,v);unsigned sol=0;std::vector<Z> expected;\n    for(Z\
    \ a=0;a<=s.size();a++)for(Z b=0;b<=s.size();b++)for(Z c=0;c<=s.size();c++){\n\
    \       std::vector<Z>cnt{a,b,c};Z aa=0,bb=0;for(Z j=0;j<3;j++){auto x=std::count(d[j].begin(),d[j].end(),'a');aa+=x*cnt[j];bb+=(d[j].size()-x)*cnt[j];}\n\
    \       auto x=Z(std::count(s.begin(),s.end(),'a'));if(aa==x&&bb==s.size()-x){++sol;expected=cnt;}}\n\
    \    if(w.status==WordBagStatus::recovered)assert(sol==1&&w.count==expected);\n\
    \    if(w.status==WordBagStatus::impossible)assert(sol==0);\n    ++checks;\n }\n\
    \ assert(dictionary_word_square(1,std::array<std::string_view,1>{\"a\"},0).status==WordSearchStatus::limit);\n\
    \ assert(zuma_hand_clear(\"a\",\"ab\",0).status==WordSearchStatus::limit);\n std::cout<<checks<<\"\
    \ independently checked cases passed\\n\";\n}\n"
  dependsOn:
  - daily/string/DictionarySpellingOperations.hpp
  - daily/string/AhoCorasick.hpp
  - daily/string/WordAssemblyPuzzles.hpp
  isVerificationFile: false
  path: tests/fixed_string_operations_06.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fixed_string_operations_06.cpp
layout: document
redirect_from:
- /library/tests/fixed_string_operations_06.cpp
- /library/tests/fixed_string_operations_06.cpp.html
title: tests/fixed_string_operations_06.cpp
---
