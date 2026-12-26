#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCatalogAndIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordCatalogAndIntervals.hpp.html
#include "../graph/DAGMaximumWeightAntichain.hpp"
#include "PrefixFunction.hpp"
#include "ZAlgorithm.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> cheapest_palindrome_block_concatenation(const std::vector<std::string>& blocks,
                                              const std::vector<std::uint64_t>& price,std::size_t total_cap=5000) {
    if(blocks.size()!=price.size())throw std::invalid_argument("cost length");
    std::size_t total=0;std::vector<std::string> rev;for(auto& w:blocks){
        if(w.empty())throw std::invalid_argument("empty dictionary entry");
        if(w.size()>total_cap-total)throw std::length_error("dictionary budget");
        total+=w.size();rev.emplace_back(w.rbegin(),w.rend());}
    using U=std::uint64_t;auto max=std::numeric_limits<U>::max();
    if(total>(max-2)/2)throw std::length_error("state count");
    for(auto c:price)if(c>max/(2*U(total)+2))throw std::length_error("bounded path cost would overflow");
    using State=std::pair<bool,std::string>;using Item=std::pair<U,State>;
    std::map<State,U> best;std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pq;
    auto relax=[&](bool right,std::string s,U d){State k{right,std::move(s)};auto it=best.find(k);
        if(it==best.end()||d<it->second){best[k]=d;pq.emplace(d,std::move(k));}};
    for(std::size_t i=0;i<blocks.size();++i)relax(false,blocks[i],price[i]);
    while(!pq.empty()){auto [d,k]=pq.top();pq.pop();if(best[k]!=d)continue;auto& [right,s]=k;
        if(std::equal(s.begin(),s.end(),s.rbegin()))return d;
        for(std::size_t i=0;i<blocks.size();++i){const auto& t=right?blocks[i]:rev[i];
            if(s.starts_with(t))relax(right,s.substr(t.size()),d+price[i]);
            else if(t.starts_with(s))relax(!right,t.substr(s.size()),d+price[i]);}}
    return {};
}

struct IncomparableWordSelection {std::int64_t weight;std::vector<std::size_t> selected;};
inline IncomparableWordSelection max_weight_substring_incomparable_set(const std::vector<std::string>& words,const std::vector<std::int64_t>& weight){
    if(words.size()!=weight.size())throw std::invalid_argument("weight length");
    std::map<std::string,std::size_t> ids;for(std::size_t i=0;i<words.size();++i){auto [it,ins]=ids.try_emplace(words[i],i);if(!ins&&weight[i]>weight[it->second])it->second=i;}
    if(ids.size()>std::size_t((std::numeric_limits<int>::max()-2)/2))throw std::length_error("word graph cap");
    std::vector<std::size_t> original;std::vector<std::int64_t> w;
    for(auto& [_,i]:ids){original.push_back(i);w.push_back(weight[i]);}
    std::vector<std::pair<int,int>> edges;for(int i=0;i<int(original.size());++i){auto& p=words[original[i]];auto pi=prefix_function(p);
        for(int j=0;j<int(original.size());++j){auto& t=words[original[j]];if(p.size()>=t.size())continue;bool good=p.empty();
            if(!good){std::size_t q=0;for(char c:t){while(q&&p[q]!=c)q=pi[q-1];if(p[q]==c&&++q==p.size()){good=true;break;}}}
            if(good)edges.emplace_back(i,j);}}
    auto sol=maximum_weight_dag_antichain(w,edges);IncomparableWordSelection ans{sol.weight,{}};
    for(auto i:sol.vertices)ans.selected.push_back(original[i]);
    return ans;
}

struct LocalFactorBeauty {bool unbounded;std::int64_t value;};
// Maximize sum of listed length-1..3 occurrence scores over all nonempty words.
inline LocalFactorBeauty maximum_trigram_word_beauty(const std::vector<std::pair<std::string,std::int64_t>>& rules,
                                                   std::string_view alphabet="abcdefghijklmnopqrstuvwxyz"){
    using I=std::int64_t;if(alphabet.empty()||alphabet.size()>26)throw std::invalid_argument("alphabet size must be 1..26");
    std::array<int,256> rank;rank.fill(-1);int a=int(alphabet.size());for(int i=0;i<a;++i){auto c=static_cast<unsigned char>(alphabet[i]);
        if(rank[c]>=0)throw std::invalid_argument("repeated alphabet symbol");
        rank[c]=i;}
    const int states=a+a*a;I bound=std::numeric_limits<I>::max()/(states+2),magnitude=0;std::map<std::string,I> cost;
    for(auto& [p,v]:rules){if(p.empty()||p.size()>3)throw std::invalid_argument("rule length must be 1..3");
        for(unsigned char c:p)if(rank[c]<0)throw std::invalid_argument("unknown rule symbol");
        if(v>bound-magnitude||v<-(bound-magnitude))throw std::length_error("score budget");
        magnitude+=v<0?-v:v;cost[p]+=v;}
    std::vector<std::vector<std::pair<int,I>>> edges(states);auto node=[&](int x,int y){return a+x*a+y;};
    auto gain=[&](const std::string& p){auto it=cost.find(p);return it==cost.end()?I(0):it->second;};
    const I neg=std::numeric_limits<I>::min();std::vector<I>d(states,neg),nx;
    for(int state=0;state<states;++state){bool single=state<a;int last=single?state:(state-a)%a;if(single)d[state]=gain(std::string(1,alphabet[last]));
        for(int c=0;c<a;++c){auto y=alphabet[c];std::string pair{alphabet[last],y};
            I add=gain(std::string(1,y))+gain(pair);if(!single)add+=gain(alphabet[(state-a)/a]+pair);
            edges[state].emplace_back(node(last,c),add);}}
    for(int step=0;step<states;++step){nx=d;bool changed=false;
        for(int i=0;i<states;++i)if(d[i]!=neg)for(auto [j,w]:edges[i])if(d[i]+w>nx[j]){nx[j]=d[i]+w;changed=true;}
        if(!changed)return {false,*std::max_element(d.begin(),d.end())};
        d.swap(nx);}
    return {true,0};
}

inline std::vector<std::size_t> increasing_two_factor_cuts(std::string_view s){
    auto z=z_algorithm(s);std::vector<std::size_t> cuts;
    for(std::size_t l=1;l<s.size();++l){auto common=std::min({l,s.size()-l,z[l]});bool less=common==l?l<s.size()-l:
        common<s.size()-l&&static_cast<unsigned char>(s[common])<static_cast<unsigned char>(s[l+common]);if(less)cuts.push_back(l);}
    return cuts;
}

class ShiftedNoPalindromeIndex {
    std::vector<int> delta_;std::array<std::set<std::size_t>,2> equal_;
    void refresh(std::size_t p){auto n=delta_.size();if(p>=n)return;
        for(unsigned w=0;w<2;++w){if(n-p<=w+1)continue;bool same=w?(delta_[p+1]+delta_[p+2])%26==0:delta_[p+1]==0;
            if(same)equal_[w].insert(p);else equal_[w].erase(p);}}
    void range(std::size_t l,std::size_t r)const{if(l>r||r>delta_.size())throw std::out_of_range("substring");}
public:
    explicit ShiftedNoPalindromeIndex(std::string_view s):delta_(s.size()){
        int prev=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw std::invalid_argument("lowercase required");
            int x=s[i]-'a';delta_[i]=(x-prev+26)%26;prev=x;}for(std::size_t i=0;i<s.size();++i)refresh(i);}
    void shift(std::size_t l,std::size_t r,std::int64_t k){range(l,r);if(l==r)return;int d=int((k%26+26)%26);
        delta_[l]=(delta_[l]+d)%26;if(r<delta_.size())delta_[r]=(delta_[r]+26-d)%26;
        for(auto b:{l,r})for(std::size_t step=1;step<=2;++step)if(b>=step)refresh(b-step);}
    bool no_nontrivial_palindrome(std::size_t l,std::size_t r)const{range(l,r);for(std::size_t w=0;w<2;++w){auto p=equal_[w].lower_bound(l);
            if(p!=equal_[w].end()&&*p<r&&r-*p>w+1)return false;}return true;}
};

inline std::uint64_t divisible_ordered_decimal_joins(const std::vector<std::string>& tokens,std::uint32_t mod){
    if(!mod)throw std::invalid_argument("zero modulus");
    using U=std::uint64_t;std::map<std::size_t,std::map<U,U>> dict;std::vector<U> values;
    std::size_t longest=0;for(auto& t:tokens){if(t.empty())throw std::invalid_argument("empty digit token");U v=0;
        for(char c:t){if(c<'0'||c>'9')throw std::invalid_argument("decimal required");v=(10*v+unsigned(c-'0'))%mod;}
        values.push_back(v);++dict[t.size()][v];longest=std::max(longest,t.size());}
    std::vector<U> power(longest+1,1%mod);for(std::size_t i=1;i<=longest;++i)power[i]=power[i-1]*10%mod;
    U ans=0;for(std::size_t i=0;i<tokens.size();++i)for(auto& [n,counts]:dict){U x=values[i]*power[n]%mod,req=x?mod-x:0;
        if(auto it=counts.find(req);it!=counts.end()){auto t=it->second-(n==tokens[i].size()&&req==values[i]);
            if(t>std::numeric_limits<U>::max()-ans)throw std::overflow_error("pair count");
            ans+=t;}}
    return ans;
}

struct AnagramPalindromeFix {std::size_t substitutions;std::string palindrome;};
inline AnagramPalindromeFix minimum_changes_then_smallest_palindrome(std::string_view s){
    std::array<std::size_t,256> count{};for(unsigned char c:s)++count[c];std::vector<unsigned> odd;
    for(unsigned i=0;i<256;++i)if(count[i]%2)odd.push_back(i);
    for(std::size_t i=0;i<odd.size()/2;++i){++count[odd[i]];--count[odd[odd.size()-1-i]];}
    std::string half,mid;for(unsigned i=0;i<256;++i){half.append(count[i]/2,char(i));if(count[i]%2)mid+=char(i);}
    return {odd.size()/2,half+mid+std::string(half.rbegin(),half.rend())};
}

inline std::vector<std::size_t> longest_palindrome_of_fixed_blocks(const std::vector<std::string>& words){
    if(words.empty())return {};
    auto n=words[0].size();if(!n)throw std::invalid_argument("positive block length required");
    std::map<std::string,std::vector<std::size_t>> positions;for(std::size_t i=0;i<words.size();++i){
        if(words[i].size()!=n)throw std::invalid_argument("block length mismatch");
        positions[words[i]].push_back(i);}
    std::vector<std::size_t> left,right;std::optional<std::size_t> mid;
    for(auto&[w,p]:positions){std::string rev(w.rbegin(),w.rend());
        if(w==rev){for(std::size_t i=1;i<p.size();i+=2){left.push_back(p[i-1]);right.push_back(p[i]);}if(p.size()%2&&!mid)mid=p.back();}
        else if(w<rev)if(auto t=positions.find(rev);t!=positions.end())for(std::size_t i=0;i<std::min(p.size(),t->second.size());++i){
            left.push_back(p[i]);right.push_back(t->second[i]);}}
    if(mid)left.push_back(*mid);
    left.insert(left.end(),right.rbegin(),right.rend());return left;
}

struct ReversibleBracketColors {int colors;std::vector<int> assigned;};
inline std::optional<ReversibleBracketColors> fewest_forward_or_reverse_balanced_groups(std::string_view s){
    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()))throw std::length_error("balance cap");
    std::int64_t depth=0;ReversibleBracketColors ans{0,{}};std::array<bool,2> used{};
    for(char c:s){if(c!='('&&c!=')')throw std::invalid_argument("parenthesis required");auto next=depth+(c=='('?1:-1);
        int key=std::min(depth,next)<0;used[key]=true;ans.assigned.push_back(key);depth=next;}
    if(depth)return {};
    ans.colors=used[0]+used[1];if(!used[0])std::fill(ans.assigned.begin(),ans.assigned.end(),0);return ans;
}

// Ordered pairs, including the same ticket twice, whose concatenation has equal half-digit sums.
inline std::uint64_t balanced_half_digit_joins(const std::vector<std::string>& tickets){
    using I=std::int64_t;using U=std::uint64_t;std::map<std::size_t,std::map<I,U>> data;std::vector<std::vector<I>> pref;
    for(auto& t:tickets){if(t.size()>std::size_t(std::numeric_limits<I>::max()/18))throw std::length_error("digit sum cap");
        pref.push_back({0});for(char c:t){if(c<'0'||c>'9')throw std::invalid_argument("decimal ticket required");pref.back().push_back(pref.back().back()+(c-'0'));}
        ++data[t.size()][pref.back().back()];}
    U ans=0;auto add=[&](const auto& cnt,I key){auto it=cnt.find(key);if(it==cnt.end())return;
        if(it->second>std::numeric_limits<U>::max()-ans)throw std::overflow_error("ticket count");
        ans+=it->second;};
    for(auto& p:pref){auto n=p.size()-1;for(auto& [len,cnt]:data){if(len>n)break;
        if((n-len)%2)continue;
        auto half=len+(n-len)/2;add(cnt,2*p[half]-p.back());if(len<n)add(cnt,p.back()-2*p[n-half]);}}
    return ans;
}
} // namespace eez::daily
