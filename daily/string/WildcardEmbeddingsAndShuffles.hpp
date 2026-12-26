#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WildcardEmbeddingsAndShuffles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WildcardEmbeddingsAndShuffles.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace eez::daily {
inline std::optional<std::string> least_wildcard_filling_embedding(std::string s,std::string_view t){
    for(char c:t)if(c<'a'||c>'z')throw std::invalid_argument("lowercase target");
    for(char c:s)if(c!='?'&&(c<'a'||c>'z'))throw std::invalid_argument("lowercase or wildcard");
    auto n=s.size(),m=t.size();std::vector<std::size_t> need(n+1,m);
    for(auto i=n;i-- >0;){need[i]=need[i+1];if(need[i]&&(s[i]=='?'||s[i]==t[need[i]-1]))--need[i];}
    if(need[0])return {};
    std::size_t j=0;for(std::size_t i=0;i<n;++i){if(s[i]=='?'){s[i]='a';if(j<need[i+1])s[i]=t[j];}
        if(j<m&&s[i]==t[j])++j;}return s;
}
inline std::int64_t maximum_completed_cycle_block_score(const std::vector<std::string>& blocks,std::string_view pattern="narek"){
    using I=std::int64_t;constexpr auto lim=std::numeric_limits<I>::max();std::array<bool,256> in{};if(pattern.empty())throw std::invalid_argument("empty cycle");
    for(unsigned char c:pattern){if(in[c])throw std::invalid_argument("repeated cycle letter");in[c]=true;}
    I total=0;for(auto& s:blocks){if(s.size()>std::uint64_t(lim/2-total))throw std::length_error("score range");total+=I(s.size());}
    auto m=pattern.size();std::vector<I> dp(m,-lim);dp[0]=0;
    for(auto& s:blocks){auto old=dp;for(std::size_t j=0;j<m;++j)if(old[j]!=-lim){auto p=j;auto gain=old[j];
        for(unsigned char c:s){if(in[c])--gain;if(c==static_cast<unsigned char>(pattern[p])&&++p==m){gain+=2*I(m);p=0;}}
        dp[p]=std::max(dp[p],gain);}}
    return *std::max_element(dp.begin(),dp.end());
}
inline std::vector<std::size_t> overlapping_twin_factor_lengths(std::string_view s){
    auto pi=prefix_function(s);std::vector<std::size_t> ans;
    for(auto k=s.empty()?0:pi.back();k>s.size()/2;k=pi[k-1])ans.push_back(k);
    return ans;
}
struct RepairedInterleaving {std::size_t changes;std::string word,sources;};
inline std::optional<RepairedInterleaving> repair_ordered_two_source_interleaving(std::string_view a,std::string_view b,std::string_view t){
    if(a.size()>t.size()||b.size()!=t.size()-a.size())return {};
    auto n=a.size(),m=b.size();std::vector<std::vector<bool>> second(n+1,std::vector<bool>(m+1));
    std::vector<std::size_t> dp(m+1);for(std::size_t j=1;j<=m;++j){dp[j]=dp[j-1]+(b[j-1]!=t[j-1]);second[0][j]=true;}
    for(std::size_t i=1;i<=n;++i){dp[0]+=(a[i-1]!=t[i-1]);for(std::size_t j=1;j<=m;++j){auto x=dp[j]+(a[i-1]!=t[i+j-1]),y=dp[j-1]+(b[j-1]!=t[i+j-1]);
        second[i][j]=y<x;dp[j]=std::min(x,y);}}
    RepairedInterleaving out{dp[m],std::string(t.size(),' '),std::string(t.size(),' ')};auto i=n,j=m;
    while(i||j){auto h=i+j-1;if(second[i][j]){out.word[h]=b[--j];out.sources[h]='B';}else{out.word[h]=a[--i];out.sources[h]='A';}}return out;
}
inline std::optional<std::string> binary_inventory_at_exact_balance_span(std::size_t zeros,std::size_t ones,std::size_t k){
    if(!zeros&&!ones)return k?std::nullopt:std::optional<std::string>{""};
    bool inv=ones>zeros;auto a=std::max(zeros,ones),b=std::min(zeros,ones);if(!k||k>a||k<a-b)return {};
    char pos=inv?'1':'0',neg=inv?'0':'1';std::string s(k,pos);for(std::size_t j=0;j<a-k;++j){s+=neg;s+=pos;}s.append(b-(a-k),neg);return s;
}
inline std::optional<std::pair<std::size_t,std::size_t>> shortest_interval_shuffle_to_palindrome(std::string_view s){
    using A=std::array<std::size_t,26>;auto n=s.size();std::vector<A> pref(n+1);std::vector<std::size_t> bad(n+1);
    for(std::size_t i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument("lowercase letters");
        pref[i+1]=pref[i];++pref[i+1][c-'a'];bad[i+1]=bad[i]+(s[i]!=s[n-1-i]);}
    auto freq=[&](std::size_t l,std::size_t r,int c){return l<r?pref[r][c]-pref[l][c]:0;};
    auto found=[&](std::size_t k)->std::optional<std::size_t>{for(std::size_t l=0;l<=n-k;++l){auto r=l+k,u=n-r,v=n-l;
        auto a=std::max(l,u),b=std::min(r,v);auto outside=(bad[n]-(bad[r]-bad[l]))-(bad[v]-bad[u]-(a<b?bad[b]-bad[a]:0));if(outside)continue;
        std::size_t odd=0;bool ok=true;for(int c=0;c<26;++c){auto supply=freq(l,r,c),demand=freq(u,v,c)-freq(a,b,c);if(supply<demand){ok=false;break;}odd+=(supply-demand)%2;}
        if(ok&&odd<=std::size_t(n%2&&l<=n/2&&n/2<r))return l;}return {};};
    if(!found(n))return {};
    std::size_t lo=0,hi=n;while(lo<hi){auto m=lo+(hi-lo)/2;if(found(m))hi=m;else lo=m+1;}
    auto l=*found(lo);return std::pair{l,l+lo};
}
class ShortestAbsentAppendIndex {
    std::vector<std::vector<std::size_t>> next_;std::vector<std::size_t> best_;std::vector<char> choice_;int k_;
public:
    ShortestAbsentAppendIndex(std::string_view s,int k):k_(k){
        if(k<1||k>26)throw std::invalid_argument("alphabet size");
        auto n=s.size();next_.assign(n+1,std::vector<std::size_t>(k,n));best_.resize(n+1);choice_.resize(n+1);
        for(std::size_t i=n;;--i){if(i<n){if(s[i]<'a'||s[i]>='a'+k)throw std::invalid_argument("text alphabet");next_[i]=next_[i+1];next_[i][s[i]-'a']=i;}
            auto it=std::max_element(next_[i].begin(),next_[i].end());choice_[i]=char('a'+(it-next_[i].begin()));best_[i]=*it==n?1:1+best_[*it+1];if(i==0)break;}}
    std::size_t after(std::string_view prefix)const{auto n=next_.size()-1;std::size_t i=0;for(char c:prefix){if(c<'a'||c>='a'+k_)throw std::invalid_argument("query alphabet");
        if(i<=n)i=next_[i][c-'a']+1;}return i;}
    std::size_t minimum(std::string_view prefix)const{auto i=after(prefix);return i==next_.size()?0:best_[i];}
    std::string extension(std::string_view prefix)const{std::string res;for(auto i=after(prefix);i<next_.size();){char c=choice_[i];res+=c;i=next_[i][c-'a']+1;}return res;}
};
inline std::uint64_t count_open_close_erasures_breaking_dyck(std::string_view s){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();std::size_t depth=0;U old=0,opens=0,total=0;
    for(char c:s){if(c=='('){++depth;++opens;}else if(c==')'){if(!depth)throw std::invalid_argument("not Dyck");--depth;if(old>lim-total)throw std::overflow_error("pair count");total+=old;
            if(!depth){old+=opens;opens=0;}}else throw std::invalid_argument("brackets required");}
    if(depth)throw std::invalid_argument("not Dyck");
    return total;
}
inline std::optional<std::string> least_bag_order_embedding(std::string_view required,std::string_view bag){
    std::array<std::size_t,256> extra{};for(unsigned char c:bag)++extra[c];for(unsigned char c:required){if(!extra[c])return {};--extra[c];}
    std::string out;out.reserve(bag.size());std::size_t i=0,f=0;
    while(i<required.size()||f<256){while(f<256&&!extra[f])++f;if(i<required.size()&&static_cast<unsigned char>(required[i])<=f)out+=required[i++];
        else if(f<256){out+=static_cast<char>(f);--extra[f];}}
    return out;
}
inline std::optional<std::size_t> minimum_cyclic_shift_union_price(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word");
    if(s.empty())return 0;
    auto first=s.find('1');if(first==s.npos)return {};std::size_t best=0,run=0,i=first;
    for(std::size_t j=0;j<s.size();++j){i=(i+1==s.size()?0:i+1);if(s[i]=='1')run=0;else best=std::max(best,++run);}return best;
}
}
