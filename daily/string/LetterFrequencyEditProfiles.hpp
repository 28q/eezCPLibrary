#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LetterFrequencyEditProfiles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LetterFrequencyEditProfiles.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct PairFrequencyVariance {std::size_t gap,l,r;char frequent,rare;};
inline std::optional<PairFrequencyVariance> maximum_two_present_letter_gap(std::string_view s){
    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()/2))throw std::length_error("word");
    std::array<std::size_t,26> cnt{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase word");++cnt[c-'a'];}
    std::optional<PairFrequencyVariance> best;std::vector<std::int64_t> p(s.size()+1);
    for(int a=0;a<26;++a)for(int b=0;b<26;++b)if(a!=b&&cnt[a]&&cnt[b]){
        std::size_t lasta=0,lastb=0,pos=0,left=0;std::int64_t low=std::numeric_limits<std::int64_t>::max();
        for(std::size_t i=0;i<s.size();++i){int c=s[i]-'a';p[i+1]=p[i]+(c==a)-(c==b);if(c==a)lasta=i+1;if(c==b)lastb=i+1;
            while(pos<std::min(lasta,lastb)){if(p[pos]<low){low=p[pos];left=pos;}++pos;}
            if(pos&&p[i+1]>=low){auto gap=std::size_t(p[i+1]-low);if(!best||gap>best->gap)best=PairFrequencyVariance{gap,left,i+1,char('a'+a),char('a'+b)};}}}
    return best;
}
struct DoubleLetterBlockPlan {std::size_t aa,bb,ab;std::string word;};
inline DoubleLetterBlockPlan longest_triple_free_block_word(std::size_t x,std::size_t y,std::size_t z){
    auto m=std::min(x,y);DoubleLetterBlockPlan plan{m+(x>y),m+(y>x),z,{}};
    if(y>x)plan.word+="BB";
    if(x>=y){for(std::size_t i=0;i<z;++i)plan.word+="AB";}
    for(std::size_t i=0;i<m;++i)plan.word+="AABB";
    if(x>y)plan.word+="AA";
    if(y>x){for(std::size_t i=0;i<z;++i)plan.word+="AB";}
    return plan;
}
class RevertByBlockChopIndex {
    std::vector<std::size_t> ans_;
public:
    explicit RevertByBlockChopIndex(std::string_view s):ans_(s.size()+1){auto n=s.size();if(!n)return;auto pi=prefix_function(s);std::vector<bool> ok(n);
        for(auto b=pi.back();b;b=pi[b-1])ok[n-b]=true;
        for(std::size_t k=1;k<=n;++k){auto steps=n/k+(n%k!=0);
            for(std::size_t d=k;d<n;){if(ok[d]){steps=d/k;break;}if(n-d<=k)break;d+=k;}ans_[k]=steps;}}
    std::size_t minimum(std::size_t k)const{if(!k||k>=ans_.size())throw std::out_of_range("positive block <= word length");return ans_[k];}
};
struct FirstOfEachErasureRounds {std::vector<std::size_t> deleted_in;std::size_t rounds;std::string final_nonempty;};
inline FirstOfEachErasureRounds first_each_letter_erasure_rounds(std::string_view s){
    std::array<std::size_t,256> seen{};FirstOfEachErasureRounds plan{{},0,{}};plan.deleted_in.reserve(s.size());for(unsigned char c:s){auto n=++seen[c];plan.deleted_in.push_back(n);plan.rounds=std::max(plan.rounds,n);}
    for(std::size_t i=0;i<s.size();++i)if(plan.deleted_in[i]==plan.rounds)plan.final_nonempty+=s[i];
    return plan;
}
inline std::string least_filling_with_minimum_equal_pairs(std::string s){
    std::array<std::size_t,26> cnt{},add{};std::size_t holes=0;for(char c:s){if(c=='?')++holes;else if(c>='a'&&c<='z')++cnt[c-'a'];else throw std::invalid_argument("lowercase or wildcard");}
    for(std::size_t i=0;i<holes;++i){auto x=std::min_element(cnt.begin(),cnt.end())-cnt.begin();++cnt[x];++add[x];}
    int x=0;for(char& c:s)if(c=='?'){while(!add[x])++x;c=char('a'+x);--add[x];}return s;
}
struct PeriodicWholeBlockCopies {std::size_t source;std::vector<std::size_t> overwrite;};
inline PeriodicWholeBlockCopies minimum_aligned_copies_to_periodic(std::string_view s,std::size_t k){
    if(!k||s.size()%k)throw std::invalid_argument("positive block divides length");
    PeriodicWholeBlockCopies plan{0,{}};if(s.empty())return plan;
    std::map<std::string_view,std::pair<std::size_t,std::size_t>> freq;for(std::size_t i=0;i<s.size();i+=k){auto [it,newly]=freq.try_emplace(s.substr(i,k),std::pair<std::size_t,std::size_t>{0,i/k});(void)newly;++it->second.first;}
    auto best=freq.begin();for(auto it=freq.begin();it!=freq.end();++it)if(it->second.first>best->second.first)best=it;
    plan.source=best->second.second;for(std::size_t i=0;i<s.size();i+=k)if(s.substr(i,k)!=best->first)plan.overwrite.push_back(i/k);return plan;
}
inline std::vector<std::pair<std::size_t,std::size_t>> minimum_uniform_frequency_parts(std::string_view s){
    auto n=s.size();std::vector<std::size_t> dp(n+1,n+1),prev(n+1);dp[0]=0;for(std::size_t r=1;r<=n;++r){std::array<std::size_t,256> f{};std::size_t distinct=0,high=0;
        for(std::size_t l=r;l-- >0;){auto& v=f[static_cast<unsigned char>(s[l])];if(!v)++distinct;high=std::max(high,++v);
            if((r-l)%high==0&&(r-l)/high==distinct&&dp[l]+1<dp[r]){dp[r]=dp[l]+1;prev[r]=l;}}}
    std::vector<std::pair<std::size_t,std::size_t>> out;for(auto r=n;r;r=prev[r])out.emplace_back(prev[r],r);std::reverse(out.begin(),out.end());return out;
}
inline std::optional<std::size_t> maximum_removable_designated_letters(std::string_view s,std::string_view t,const std::vector<std::size_t>& allowed){
    std::vector<bool> paid(s.size());for(auto i:allowed){if(i>=s.size()||paid[i])throw std::invalid_argument("distinct allowed positions");paid[i]=true;}
    auto inf=s.size()+1;std::vector<std::size_t> dp(t.size()+1,inf);dp[0]=0;
    for(std::size_t i=0;i<s.size();++i)for(std::size_t j=std::min(i+1,t.size());j;--j)if(s[i]==t[j-1]&&dp[j-1]<inf)dp[j]=std::min(dp[j],dp[j-1]+paid[i]);
    if(dp.back()==inf)return {};
    return allowed.size()-dp.back();
}
inline std::uint32_t count_long_press_sources_with_length_floor(std::string_view s,std::size_t floor,std::uint32_t mod=1000000007){
    if(!mod)throw std::invalid_argument("positive modulus");
    if(floor>s.size())return 0;
    std::uint64_t total=1%mod;std::vector<std::size_t> sizes;for(std::size_t i=0;i<s.size();){auto j=i+1;while(j<s.size()&&s[j]==s[i])++j;sizes.push_back(j-i);total=total*((j-i)%mod)%mod;i=j;}
    if(floor<=sizes.size())return std::uint32_t(total);
    auto limit=floor-sizes.size();std::vector<std::uint32_t> dp(limit);dp[0]=1%mod;
    for(auto extent:sizes){if(extent==1)continue;std::vector<std::uint32_t> row(limit);std::uint64_t window=0;for(std::size_t i=0;i<limit;++i){
            window=(window+dp[i]+mod-(i>=extent?dp[i-extent]:0))%mod;row[i]=std::uint32_t(window);}dp.swap(row);}
    for(auto x:dp)total=(total+mod-x)%mod;
    return std::uint32_t(total);
}
struct NearestMirrorPairScore {std::uint64_t score;std::vector<std::pair<std::size_t,std::size_t>> pairs;};
inline NearestMirrorPairScore pair_with_latest_unmarked_mirror(std::string_view s){
    std::array<std::vector<std::size_t>,26> pending;NearestMirrorPairScore out{0,{}};for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument("lowercase word");
        auto& q=pending['z'-c];if(q.empty())pending[c-'a'].push_back(i);else{auto j=q.back();q.pop_back();auto d=i-j;if(d>std::numeric_limits<std::uint64_t>::max()-out.score)throw std::overflow_error("mirror score");
            out.score+=d;out.pairs.emplace_back(j,i);}}return out;
}
}
