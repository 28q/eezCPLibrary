#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/NamedWordPrefixesAndBoundaryPlans.hpp.html
#include "SuffixTree.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::vector<std::size_t> minimum_total_distinct_name_prefix_lengths(std::span<const std::string> words){
    using Z=std::size_t;const auto none=words.size();struct Node{std::map<unsigned char,Z> child;Z depth,id;};
    std::vector<Node> tr{{{},0,none}};for(Z i=0;i<words.size();++i){Z p=0;if(words[i].empty())throw std::invalid_argument("empty name");
        for(unsigned char c:words[i]){auto at=tr[p].child.find(c);if(at==tr[p].child.end()){auto next=tr.size();auto depth=tr[p].depth+1;tr[p].child[c]=next;tr.push_back({{},depth,none});p=next;}else p=at->second;}
        if(tr[p].id!=none)throw std::invalid_argument("duplicate name");
        tr[p].id=i;
    }
    std::vector<std::set<std::pair<Z,Z>>> bag(tr.size());
    for(auto p=tr.size();p--;){for(auto [c,v]:tr[p].child){(void)c;if(bag[p].size()<bag[v].size())bag[p].swap(bag[v]);bag[p].merge(bag[v]);}
        if(tr[p].id!=none)bag[p].emplace(tr[p].depth,tr[p].id);else if(p&&!bag[p].empty()){auto it=std::prev(bag[p].end());auto id=it->second;bag[p].erase(it);bag[p].emplace(tr[p].depth,id);}
    }
    std::vector<Z> lens(none);for(auto [depth,id]:bag[0])lens[id]=depth;return lens;
}
inline int count_dyck_words_containing_literal(int pairs,std::string_view w){
    constexpr int mod=1000000007;if(pairs<0||pairs>std::numeric_limits<int>::max()/2)throw std::invalid_argument("invalid pair count");
    for(char c:w)if(c!='('&&c!=')')throw std::invalid_argument("not a bracket");
    if(w.size()>std::size_t(2*pairs))return 0;
    int m=int(w.size());std::vector<int> pf(m);for(int i=1,j=0;i<m;++i){while(j&&w[i]!=w[j])j=pf[j-1];if(w[i]==w[j])++j;pf[i]=j;}
    std::vector<std::array<int,2>> tr(m+1);for(int j=0;j<m;++j)for(int k=0;k<2;++k){char c=k?')':'(';tr[j][k]=c==w[j]?j+1:(j?tr[pf[j-1]][k]:0);}tr[m]={m,m};
    auto idx=[&](int b,int j){return std::size_t(b)*(m+std::size_t(1))+j;};
    std::vector<int> a(idx(pairs,m)+1),b(a.size());a[0]=1;for(int t=0;t<2*pairs;++t){std::fill(b.begin(),b.end(),0);for(int h=0;h<=pairs;++h)for(int j=0;j<=m;++j){int val=a[idx(h,j)];if(!val)continue;
        auto add=[&](int d,int k){auto& dest=b[idx(d,tr[j][k])];dest+=val;if(dest>=mod)dest-=mod;};if(h<pairs)add(h+1,0);if(h>0)add(h-1,1);
    }
    a.swap(b);}
    return a[idx(0,m)];
}
class DisjointClassStarPattern{
    std::array<bool,256> good_{};std::string p_;std::size_t star_;
public:
    DisjointClassStarPattern(std::string pattern,std::string_view good):p_(std::move(pattern)),star_(p_.find('*')){
        if(star_!=p_.npos&&p_.find('*',star_+1)!=p_.npos)throw std::invalid_argument("multiple stars");
        for(unsigned char c:good)good_[c]=true;
    }
    bool matches(std::string_view s)const{auto fits=[&](std::size_t i,std::size_t j){return p_[i]=='?'?good_[static_cast<unsigned char>(s[j])]:p_[i]==s[j];};
        auto have=star_!=p_.npos;auto len=p_.size()-have;if(s.size()<len||(!have&&s.size()!=len))return false;auto prefix=have?star_:p_.size();for(std::size_t i=0;i<prefix;++i)if(!fits(i,i))return false;
        if(!have)return true;
        auto middle=s.size()-len;for(std::size_t j=star_;j<star_+middle;++j)if(good_[static_cast<unsigned char>(s[j])])return false;
        for(auto i=star_+1;i<p_.size();++i)if(!fits(i,i-1+middle))return false;
        return true;
    }
};
inline std::optional<std::vector<std::size_t>> order_dictionary_patterns_for_first_matches(std::span<const std::string> patterns,std::span<const std::pair<std::string,std::size_t>> requests){
    using Z=std::size_t;Z n=patterns.size(),w=n?patterns[0].size():0;if(w>12)throw std::length_error("pattern width exceeds 12");std::map<std::string,Z> ids;
    for(Z i=0;i<n;++i){if(patterns[i].size()!=w||!ids.emplace(patterns[i],i).second)throw std::invalid_argument("invalid dictionary");}
    std::vector<std::vector<Z>> g(n);std::vector<Z> in(n);
    for(auto& [word,first]:requests){if(first>=n||word.size()!=w||word.find('_')!=word.npos)throw std::invalid_argument("bad first-match request");bool own=false;
        for(unsigned m=0;m<(1u<<w);++m){auto key=word;for(Z j=0;j<w;++j)if(m>>j&1)key[j]='_';auto it=ids.find(key);if(it==ids.end())continue;auto v=it->second;if(v==first)own=true;else{g[first].push_back(v);++in[v];}}if(!own)return {};
    }
    std::vector<Z> order;for(Z i=0;i<n;++i)if(!in[i])order.push_back(i);for(Z j=0;j<order.size();++j)for(auto v:g[order[j]])if(--in[v]==0)order.push_back(v);if(order.size()!=n)return {};return order;
}
struct AllowedEndFactorScore{std::uint64_t score;int l,r,count;};
inline AllowedEndFactorScore longest_times_allowed_end_frequency(std::string_view s,std::string_view forbidden){
    if(forbidden.size()!=s.size())throw std::invalid_argument("mask length");
    for(char c:forbidden)if(c!='0'&&c!='1')throw std::invalid_argument("invalid mask");
    SuffixTree tree{std::string(s.rbegin(),s.rend())};int n=int(s.size());auto sa=tree.suffix_array();std::vector<int> prefix(sa.size()+1),next(sa.size()+1,int(sa.size()));
    for(auto i=sa.size();i--;){bool yes=sa[i]!=n&&forbidden[n-1-sa[i]]=='0';next[i]=yes?int(i):next[i+1];}
    for(std::size_t i=0;i<sa.size();++i)prefix[i+1]=prefix[i]+(next[i]==int(i));
    AllowedEndFactorScore best{0,0,0,0};for(auto& node:tree.nodes()){
        int cnt=prefix[node.rank_end]-prefix[node.rank_begin];auto score=std::uint64_t(node.depth)*cnt;if(score>best.score){int end=n-sa[next[node.rank_begin]];best={score,end-node.depth,end,cnt};}
    }return best;
}
inline std::optional<std::string> shortest_ambiguous_prefix_suffix_abbreviation(std::string_view a,std::string_view b){
    if(a.size()<2||b.size()<2)return {};
    std::array<std::size_t,256> last;last.fill(b.npos);for(std::size_t j=0;j+1<b.size();++j)last[static_cast<unsigned char>(b[j])]=j;
    std::optional<std::pair<std::size_t,std::size_t>> best;for(std::size_t i=1;i<a.size();++i){auto j=last[static_cast<unsigned char>(a[i])];if(j==b.npos)continue;
        if(!best||i+(b.size()-j)<best->first+(b.size()-best->second))best=std::pair{i,j};
    }if(!best)return {};return std::string(a.substr(0,best->first))+std::string(b.substr(best->second));
}
inline std::vector<std::vector<std::string>> preorder_arity_labels_by_depth(std::string_view text){
    std::vector<std::vector<std::string>> levels;std::vector<std::size_t> pending;
    if(text.empty())return levels;
    std::size_t p=0;while(p<text.size()){auto comma=text.find(',',p);if(comma==text.npos||comma==p)throw std::invalid_argument("expected label and arity");auto name=text.substr(p,comma-p);for(char c:name)if(!(c>='a'&&c<='z')&&!(c>='A'&&c<='Z'))throw std::invalid_argument("nonletter");
        p=comma+1;comma=text.find(',',p);auto end=comma==text.npos?text.size():comma;std::size_t children;auto parsed=std::from_chars(text.data()+p,text.data()+end,children);
        if(p==end||parsed.ec!=std::errc{}||parsed.ptr!=text.data()+end)throw std::invalid_argument("invalid arity");
        while(!pending.empty()&&!pending.back())pending.pop_back();
        auto d=pending.size();if(d==levels.size())levels.emplace_back();
        levels[d].emplace_back(name);if(!pending.empty())--pending.back();if(children)pending.push_back(children);if(comma==text.npos)break;p=end+1;if(p==text.size())throw std::invalid_argument("trailing separator");
    }
    for(auto x:pending)if(x)throw std::invalid_argument("missing children");
    return levels;
}
struct ShortPalindromeLetterRepairs{std::string word;std::vector<std::size_t> edited;};
inline ShortPalindromeLetterRepairs minimum_replacements_avoiding_short_palindromes(std::string_view s){
    std::array<std::size_t,26> prev;prev.fill(s.npos);ShortPalindromeLetterRepairs p{std::string(s),{}};
    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument("expected lowercase");auto& v=prev[c-'a'];if(v!=s.npos&&i-v<=2)p.edited.push_back(i);else v=i;}
    for(auto i:p.edited){for(char c='a';c<='z';++c){if(c==s[i]||(i&&p.word[i-1]==c)||(i>=2&&p.word[i-2]==c)||(s.size()-i>1&&p.word[i+1]==c)||(s.size()-i>2&&p.word[i+2]==c))continue;p.word[i]=c;break;}}
    return p;
}
inline std::optional<std::pair<std::size_t,std::size_t>> factor_disproving_full_alphabet_balance(std::string_view s){
    std::array<bool,256> used{};std::size_t kinds=0;for(unsigned char c:s)if(!used[c]){used[c]=true;++kinds;}if(!kinds)return {};
    std::array<std::size_t,256> freq{};std::size_t have=0;for(std::size_t i=0;i<s.size();++i){have+=freq[static_cast<unsigned char>(s[i])]++==0;if(i>=kinds)have-=--freq[static_cast<unsigned char>(s[i-kinds])]==0;if(i+1>=kinds&&have!=kinds)return std::pair{i+1-kinds,i+1};}return {};
}
inline std::optional<std::vector<int>> assign_team_codes_with_reserved_primaries(std::span<const std::pair<std::string,std::string>> codes){
    std::map<std::string,std::vector<std::size_t>> by;for(std::size_t i=0;i<codes.size();++i)by[codes[i].first].push_back(i);std::vector<int> mode(codes.size());std::vector<std::size_t> q;
    auto force=[&](std::size_t i){if(!mode[i]){mode[i]=1;q.push_back(i);}};for(auto& [k,ids]:by){(void)k;if(ids.size()>1)for(auto i:ids)force(i);}
    std::set<std::string> taken;for(std::size_t j=0;j<q.size();++j){auto& second=codes[q[j]].second;if(!taken.insert(second).second)return {};auto it=by.find(second);if(it!=by.end())for(auto v:it->second)force(v);}
    return mode;
}
} // namespace eez::daily
