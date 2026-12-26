#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordPrefixesAndCopyEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordPrefixesAndCopyEdits.hpp.html
#include "AhoCorasick.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::optional<char> nested_least_deletions_tape_letter(std::string_view s,std::uint64_t pos){
    auto n=s.size(),w=n;while(w&&pos>=w){pos-=w;--w;}if(!w)return {};
    auto remove=n-w;std::string st;for(char c:s){while(remove&&!st.empty()&&static_cast<unsigned char>(st.back())>static_cast<unsigned char>(c)){st.pop_back();--remove;}st+=c;}
    return st[static_cast<std::size_t>(pos)];
}
inline std::size_t distinct_independently_sorted_binary_intervals(std::string_view s,const std::vector<std::pair<std::size_t,std::size_t>>& q){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word required");
    auto n=s.size();
    std::vector<std::size_t> one(n+1,n),last(n+1,n);for(std::size_t i=n;i-- >0;)one[i]=s[i]=='1'?i:one[i+1];for(std::size_t i=0;i<n;++i)last[i+1]=s[i]=='0'?i:last[i];
    std::set<std::pair<std::size_t,std::size_t>> keys;for(auto [l,r]:q){if(l>r||r>n)throw std::out_of_range("binary interval");
        auto a=one[l],b=last[r];if(a<r&&b<n&&a<b)keys.emplace(a,b);else keys.emplace(n,n);}
    return keys.size();
}
class TemporaryPrefixExtensionIndex {
    std::string base_;std::vector<std::size_t> pi_;std::vector<std::array<std::size_t,26>> jump_;
public:
    explicit TemporaryPrefixExtensionIndex(std::string base):base_(std::move(base)),pi_(prefix_function(base_)),jump_(base_.size()){
        if(base_.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=base_.npos)throw std::invalid_argument("lowercase base required");
        for(std::size_t i=0;i<base_.size();++i)for(int c=0;c<26;++c)jump_[i][c]=base_[i]==char('a'+c)?i+1:i?jump_[pi_[i-1]][c]:0;}
    std::vector<std::size_t> after(std::string_view t)const{
        if(t.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=t.npos)throw std::invalid_argument("lowercase query required");
        if(base_.empty())return prefix_function(t);
        auto n=base_.size();std::vector<std::size_t> added;added.reserve(t.size());auto k=pi_.back();for(char c:t){
            while(k>=n&&t[k-n]!=c)k=k==n?pi_.back():added[k-n-1];
            k=k<n?jump_[k][c-'a']:k+1;added.push_back(k);}return added;}
};
struct MultiplicityWindowRequest {std::string pattern;std::size_t copies;};
inline std::vector<std::optional<std::pair<std::size_t,std::size_t>>> minimum_windows_by_pattern_multiplicity(std::string_view s,const std::vector<MultiplicityWindowRequest>& requests){
    std::vector<std::string> words;for(auto& q:requests){if(q.pattern.empty())throw std::invalid_argument("nonempty query pattern");words.push_back(q.pattern);}
    AhoCorasick ac(words);std::vector<std::deque<std::size_t>> last(words.size());std::vector<std::optional<std::pair<std::size_t,std::size_t>>> best(words.size());
    for(std::size_t i=0;i<requests.size();++i)if(!requests[i].copies)best[i]=std::pair<std::size_t,std::size_t>{0,0};
    ac.for_each_match(s,[&](std::size_t id,std::size_t l,std::size_t r){auto k=requests[id].copies;if(!k)return;auto& q=last[id];q.push_back(l);if(q.size()>k)q.pop_front();
        if(q.size()==k&&(!best[id]||r-q.front()<best[id]->second-best[id]->first))best[id]=std::pair{q.front(),r};});
    return best;
}
struct MinimumQuotaReplacement {std::size_t changes;std::string word;};
inline MinimumQuotaReplacement least_word_with_target_histogram(std::string_view s,std::array<std::size_t,256> want){
    std::size_t left=s.size();for(auto x:want){if(x>left)throw std::invalid_argument("histogram sum differs from source length");left-=x;}if(left)throw std::invalid_argument("histogram sum differs from source length");
    std::array<std::size_t,256> have{};for(unsigned char c:s)++have[c];std::size_t keep=0;for(std::size_t c=0;c<256;++c)keep+=std::min(have[c],want[c]);
    MinimumQuotaReplacement out{s.size()-keep,{}};auto goal=keep;out.word.reserve(s.size());for(unsigned char c:s){
        keep-=have[c]<=want[c];--have[c];for(std::size_t d=0;d<256;++d)if(want[d]){
            auto next_keep=keep-(want[d]<=have[d]);if(next_keep+std::size_t(c==d)!=goal)continue;
            out.word+=static_cast<char>(d);--want[d];keep=goal=next_keep;break;}}
    return out;
}
class TernaryNoPalindromeReplacementIndex {
    std::vector<std::array<std::size_t,6>> pref_;
public:
    explicit TernaryNoPalindromeReplacementIndex(std::string_view s,std::string alphabet="abc"):pref_(s.size()+1){
        std::sort(alphabet.begin(),alphabet.end());if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||s.find_first_not_of(alphabet)!=s.npos)throw std::invalid_argument("three-symbol alphabet required");
        int j=0;do{for(std::size_t i=0;i<s.size();++i)pref_[i+1][j]=pref_[i][j]+(s[i]!=alphabet[i%3]);++j;}while(std::next_permutation(alphabet.begin(),alphabet.end()));}
    std::size_t minimum(std::size_t l,std::size_t r)const{if(l>r||r>=pref_.size())throw std::out_of_range("query range");
        auto best=r-l;for(int j=0;j<6;++j)best=std::min(best,pref_[r][j]-pref_[l][j]);return best;}
};
struct GlobalDemotionPlan {std::string result,operation_letters;};
inline GlobalDemotionPlan minimum_word_with_global_letter_demotions(std::string_view s,std::size_t budget){
    if(s.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=s.npos)throw std::invalid_argument("lowercase word required");
    std::array<bool,26> edge{};for(char c:s){int x=c-'a';while(x>0){if(!edge[x]){if(!budget)break;edge[x]=true;--budget;}--x;}}
    GlobalDemotionPlan out{};for(int i=25;i>=1;--i)if(edge[i])out.operation_letters+=char('a'+i);
    std::array<char,26> map{};map[0]='a';for(int i=1;i<26;++i)map[i]=edge[i]?map[i-1]:char('a'+i);for(char c:s)out.result+=map[c-'a'];return out;
}
inline std::uint32_t chaotic_substring_interleaving_count(std::string_view x,std::string_view y,std::uint32_t mod=998244353){
    if(!mod)throw std::invalid_argument("positive modulus");
    if(x.size()<y.size())std::swap(x,y);
    using U=std::uint64_t;auto m=y.size();std::vector<U> solo_y(m);for(std::size_t j=0;j<m;++j)solo_y[j]=j&&y[j]!=y[j-1]?(solo_y[j-1]+1)%mod:1%mod;
    std::vector<U> a(m),b(m);U solo_x=0,ans=0;for(std::size_t i=0;i<x.size();++i){solo_x=i&&x[i]!=x[i-1]?(solo_x+1)%mod:1%mod;
        U la=0,lb=0;for(std::size_t j=0;j<m;++j){
            U aa=(i&&x[i]!=x[i-1]?a[j]:0)+(x[i]!=y[j]?b[j]+solo_y[j]:0);
            U bb=(j&&y[j]!=y[j-1]?lb:0)+(x[i]!=y[j]?la+solo_x:0);
            a[j]=la=aa%mod;b[j]=lb=bb%mod;ans=(ans+la+lb)%mod;}}
    return static_cast<std::uint32_t>(ans);
}
inline std::optional<std::string> least_longer_rank_in_observed_alphabet(std::string_view s,std::size_t k){
    if(!k||s.empty())return {};
    std::array<bool,256> allowed{};for(unsigned char c:s)allowed[c]=true;
    unsigned lo=0;while(!allowed[lo])++lo;
    if(k>s.size()){std::string out(s);out.append(k-s.size(),static_cast<char>(lo));return out;}
    std::array<unsigned,256> next{};unsigned above=256;for(unsigned c=256;c-- >0;){next[c]=above;if(allowed[c])above=c;}
    for(std::size_t j=k;j-- >0;){auto d=next[static_cast<unsigned char>(s[j])];if(d<256){std::string out(s.substr(0,j));out+=static_cast<char>(d);out.append(k-j-1,static_cast<char>(lo));return out;}}
    return {};
}
struct DeleteAppendDictionaryPlan {std::size_t cost,id;std::vector<std::size_t> kept;std::string append;};
inline std::optional<DeleteAppendDictionaryPlan> nearest_by_deletion_and_right_appends(std::string_view s,const std::vector<std::string>& dict){
    std::array<std::vector<std::size_t>,256> pos;for(std::size_t i=0;i<s.size();++i)pos[static_cast<unsigned char>(s[i])].push_back(i);
    std::optional<DeleteAppendDictionaryPlan> best;for(std::size_t id=0;id<dict.size();++id){auto& target=dict[id];std::vector<std::size_t> keep;std::size_t from=0;
        for(unsigned char c:target){auto& a=pos[c];auto j=std::lower_bound(a.begin(),a.end(),from);if(j==a.end())break;keep.push_back(*j);from=*j+1;}
        auto h=keep.size(),extra=target.size()-h;if(extra>std::numeric_limits<std::size_t>::max()-(s.size()-h))throw std::overflow_error("edit count");
        auto cost=s.size()-h+extra;if(!best||cost<best->cost)best=DeleteAppendDictionaryPlan{cost,id,std::move(keep),target.substr(h)};}
    return best;
}
}
