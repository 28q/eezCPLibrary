#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RankedWordFamiliesAndRhymePlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RankedWordFamiliesAndRhymePlans.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
namespace ranked_word_detail {
inline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error("word index");return int(n);}
constexpr int mod=998244353;
}
class SelfDescribingRunWords{
public:
    static int distinct_subsequences(std::span<const int> a){
        int n=ranked_word_detail::size(a.size());std::vector<std::vector<int>> pos(n+1);std::vector<int> pref(n+1);
        for(int i=1;i<=n;++i){int v=a[i-1];if(v<=0)throw std::invalid_argument("positive run values");int fresh=0;
            if(v<=n){auto& p=pos[v];p.push_back(i);int m=int(p.size());if(m>=v){int l=m==v?0:p[m-v-1],r=p[m-v];
                    fresh=pref[r-1]-pref[l]+(l==0);if(fresh<0)fresh+=ranked_word_detail::mod;}}
            pref[i]=(pref[i-1]+fresh)%ranked_word_detail::mod;
        }return pref[n];
    }
    static std::uint64_t distinct_factors(std::span<const int> a){
        ranked_word_detail::size(a.size());std::vector<int> key,len;
        for(int x:a){if(x<=0)throw std::invalid_argument("positive run values");if(key.empty()||key.back()!=x){key.push_back(x);len.push_back(1);}else ++len.back();}
        const int m=int(key.size());std::vector<int> cap(m),p;int tail=0;
        for(int i=m;i-->0;){if(len[i]>=key[i]){cap[i]=1+tail;p.push_back(i);}tail=(len[i]<key[i]?0:len[i]==key[i]?1+tail:1);}
        SuffixIndex ix{std::span<const int>(key)};std::sort(p.begin(),p.end(),[&](int i,int j){return ix.compare(i,i+cap[i],j,j+cap[j])<0;});
        std::uint64_t ans=0;int prev=-1;for(int i:p){int common=prev<0?0:std::min({cap[i],cap[prev],ix.lce(i,prev)});ans+=cap[i]-common;prev=i;}return ans;
    }
};
inline std::optional<std::string> kth_bounded_width_binary_word(std::size_t width,std::string_view rank){
    if(rank.empty()||rank.front()!='1'||rank.find_first_not_of("01")!=rank.npos)throw std::invalid_argument("canonical positive binary rank");
    if(rank.size()>width)return {};
    auto bits=std::vector<unsigned char>(width);std::size_t ones=0;for(std::size_t i=0;i<rank.size();++i){bits[i]=static_cast<unsigned char>(rank[rank.size()-1-i]-'0');ones+=bits[i];}
    std::string out="1";for(auto h=width-1;!(ones==1&&bits[0]);--h){if(bits[h]&&ones>1){bits[h]=0;--ones;out+='1';}
        else{std::size_t j=0;while(!bits[j]){bits[j++]=1;++ones;}bits[j]=0;--ones;out+='0';}}
    return out;
}
inline int longest_palindromic_subsequence_after_replacements(std::string_view s,std::size_t edits){
    int n=ranked_word_detail::size(s.size());if(!n)return 0;int k=int(std::min(edits,std::size_t(n/2)));
    std::vector<std::vector<int>> prev(n,std::vector<int>(k+1)),cur=prev;
    for(int i=n;i-->0;){std::fill(cur[i].begin(),cur[i].end(),1);
        for(int j=i+1;j<n;++j){int cost=s[i]!=s[j];for(int b=0;b<=k;++b){int v=std::max(prev[j][b],cur[j-1][b]);if(b>=cost)v=std::max(v,prev[j-1][b-cost]+2);cur[j][b]=v;}}cur.swap(prev);}
    return prev.back()[k];
}
inline int count_rhyme_class_poems(std::span<const std::pair<int,int>> words,int syllables,std::string_view scheme){
    constexpr int p=1000000007;if(syllables<=0)throw std::invalid_argument("positive line length");
    std::vector<int> d(std::size_t(syllables)+1);d[0]=1;
    for(auto [n,c]:words){(void)c;if(n<=0)throw std::invalid_argument("word syllables");}
    for(int i=1;i<=syllables;++i)for(auto [n,c]:words){(void)c;if(i>=n){d[i]+=d[i-n];if(d[i]>=p)d[i]-=p;}}
    std::map<int,int> ends;for(auto [n,c]:words)if(n<=syllables){auto& v=ends[c];v=(v+d[syllables-n])%p;}
    std::map<char,std::size_t> reps;for(char c:scheme)++reps[c];std::int64_t ans=1;
    for(auto [tag,m]:reps){(void)tag;std::int64_t sum=0;for(auto [cl,v]:ends){(void)cl;std::int64_t pow=1,base=v;for(auto k=m;k;k/=2){if(k%2)pow=pow*base%p;base=base*base%p;}sum=(sum+pow)%p;}ans=ans*sum%p;}return int(ans);
}
class ThreeLetterFissionIndex{
    std::vector<int> prefix_{0};std::string abc_;
    int value(char c)const{auto i=abc_.find(c);if(i==abc_.npos)throw std::invalid_argument("symbol outside alphabet");return int(i)+1;}
public:
    explicit ThreeLetterFissionIndex(std::string_view s,std::string alphabet="COW"):abc_(std::move(alphabet)){
        if(abc_.size()!=3||abc_[0]==abc_[1]||abc_[1]==abc_[2]||abc_[0]==abc_[2])throw std::invalid_argument("three distinct symbols");
        for(char c:s){int v=prefix_.back()^value(c);prefix_.push_back(v);}
    }
    std::optional<char> single(std::size_t l,std::size_t r)const{if(l>r||r>=prefix_.size())throw std::out_of_range("range");
        int x=prefix_[l]^prefix_[r];if(!x)return {};return abc_[x-1];}
};
struct EndTrimSubstitutionPlan{std::size_t begin,end,cost;bool change_left,change_right;};
inline std::optional<EndTrimSubstitutionPlan> cheapest_end_trims_and_replacements(std::string_view s,std::string_view t){
    if(t.size()>s.size())return {};
    if(t.empty())return EndTrimSubstitutionPlan{0,0,s.size(),false,false};
    std::vector<std::size_t> hits;
    if(t.size()<=2){for(std::size_t l=0;l<=s.size()-t.size();++l)hits.push_back(l);}
    else{auto p=t.substr(1,t.size()-2);std::vector<std::size_t> fail(p.size());
        for(std::size_t i=1,k=0;i<p.size();++i){while(k&&p[k]!=p[i])k=fail[k-1];if(p[k]==p[i])++k;fail[i]=k;}
        for(std::size_t i=0,k=0;i<s.size();++i){while(k&&p[k]!=s[i])k=fail[k-1];if(p[k]==s[i])++k;if(k==p.size()){if(i>=k&&i+1<s.size())hits.push_back(i-k);k=fail[k-1];}}}
    std::optional<EndTrimSubstitutionPlan> best;for(auto l:hits){auto r=l+t.size();bool a=s[l]!=t.front(),b=t.size()>1&&s[r-1]!=t.back();auto cost=s.size()-t.size()+a+b;if(!best||best->cost>cost)best=EndTrimSubstitutionPlan{l,r,cost,a,b};}return best;
}
inline std::optional<std::pair<int,int>> shortest_separating_aligned_block(const std::vector<std::string>& a,const std::vector<std::string>& b){
    if(a.empty()||b.empty())throw std::invalid_argument("two nonempty classes");
    int w=ranked_word_detail::size(a[0].size());std::string all;std::vector<std::pair<int,int>> rows;
    for(int group:{0,1})for(auto& s:group?b:a){if(s.size()!=std::size_t(w))throw std::invalid_argument("equal width");
        if(s.size()>std::size_t(std::numeric_limits<int>::max()/2-1)-all.size())throw std::length_error("suffix index");
        rows.emplace_back(int(all.size()),group);all+=s;}
    SuffixIndex ix(all);std::optional<std::pair<int,int>> best;
    for(int l=0;l<w;++l){std::sort(rows.begin(),rows.end(),[&](auto x,auto y){return ix.rank(x.first+l)<ix.rank(y.first+l);});int longest=0;
        for(std::size_t i=1;i<rows.size();++i)if(rows[i].second!=rows[i-1].second)longest=std::max(longest,std::min(w-l,ix.lce(rows[i].first+l,rows[i-1].first+l)));
        if(longest<w-l&&(!best||longest+1<best->second-best->first))best={l,l+longest+1};}
    return best;
}
inline std::vector<std::size_t> possible_first_words_by_alphabet(const std::vector<std::string>& words){
    struct Node{std::array<int,26> child{};bool word=false;};std::vector<Node> trie(1);
    for(auto& w:words){int i=0;for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");int h=c-'a';if(!trie[i].child[h]){trie[i].child[h]=ranked_word_detail::size(trie.size());trie.emplace_back();}i=trie[i].child[h];}trie[i].word=true;}
    std::vector<std::size_t> ans;for(std::size_t j=0;j<words.size();++j){std::array<unsigned,26> edges{};int i=0;bool ok=true;
        for(char c:words[j]){if(trie[i].word){ok=false;break;}int d=c-'a';for(int b=0;b<26;++b)if(b!=d&&trie[i].child[b])edges[d]|=1u<<b;i=trie[i].child[d];}
        if(!ok)continue;
        unsigned remain=(1u<<26)-1;for(int k=0;k<26;++k){bool found=false;for(int v=0;v<26;++v)if((remain>>v&1)&&!(edges[v]&remain)){remain^=1u<<v;found=true;break;}if(!found)break;}
        if(!remain)ans.push_back(j);
    }return ans;
}
struct AlphabetPassPlan{int passes;std::string alphabet;};
inline AlphabetPassPlan minimum_passes_over_a_chosen_alphabet(std::string_view s){
    int n=ranked_word_detail::size(s.size());if(!n)return {0,""};std::array<int,256> id;id.fill(-1);std::string symbols;
    for(unsigned char c:s)if(id[c]<0){id[c]=int(symbols.size());symbols+=char(c);}
    int k=int(symbols.size());if(k>20)throw std::length_error("at most 20 distinct symbols");
    std::vector<std::vector<int>> trans(k,std::vector<int>(k));for(int i=1;i<n;++i)++trans[id[static_cast<unsigned char>(s[i-1])]][id[static_cast<unsigned char>(s[i])]];
    int split=k/2,lo=1<<split,hi=1<<(k-split);std::vector<std::vector<int>> lower(k,std::vector<int>(lo)),upper(k,std::vector<int>(hi));
    for(int c=0;c<k;++c){for(unsigned m=1;m<unsigned(lo);++m)lower[c][m]=lower[c][m&(m-1)]+trans[c][std::countr_zero(m)];
        for(unsigned m=1;m<unsigned(hi);++m)upper[c][m]=upper[c][m&(m-1)]+trans[c][split+std::countr_zero(m)];}
    int full=(1<<k)-1;std::vector<int>d(full+1,n+1),take(full+1);d[0]=1;
    for(int m=1;m<=full;++m)for(unsigned b=m;b;b&=b-1){int c=std::countr_zero(b);int v=d[m^(1<<c)]+lower[c][m&(lo-1)]+upper[c][m>>split];if(v<d[m]){d[m]=v;take[m]=c;}}
    std::string order;for(int m=full;m;){int c=take[m];order+=symbols[c];m^=1<<c;}std::reverse(order.begin(),order.end());return {d[full],order};
}
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> possible_unique_anagram_list_ranks(const std::vector<std::string>& words){
    std::map<std::string,std::vector<std::size_t>> bags;for(std::size_t i=0;i<words.size();++i){auto key=words[i];std::sort(key.begin(),key.end());bags[std::move(key)].push_back(i);}
    std::vector<std::string> mins,maxs;for(auto& [key,idx]:bags){auto l=key,h=key;std::reverse(h.begin(),h.end());for(std::size_t j=0;j<idx.size();++j){if(j&&!std::next_permutation(l.begin(),l.end()))return {};if(j)std::prev_permutation(h.begin(),h.end());mins.push_back(l);maxs.push_back(h);}}
    std::sort(mins.begin(),mins.end());std::sort(maxs.begin(),maxs.end());std::vector<std::pair<std::size_t,std::size_t>> ans(words.size());
    for(auto& [key,idx]:bags){auto h=key;std::reverse(h.begin(),h.end());std::size_t lo=1+(std::lower_bound(maxs.begin(),maxs.end(),key)-maxs.begin()),hi=std::upper_bound(mins.begin(),mins.end(),h)-mins.begin();for(auto j:idx)ans[j]={lo,hi};}return ans;
}
} // namespace eez::daily
