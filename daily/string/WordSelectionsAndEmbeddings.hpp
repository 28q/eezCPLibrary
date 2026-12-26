#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionsAndEmbeddings.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionsAndEmbeddings.hpp.html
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
struct MajorityWordSubset {std::optional<unsigned char> majority;std::vector<std::size_t> indices;};
inline MajorityWordSubset largest_strict_majority_word_subset(const std::vector<std::string>& a){
    using I=std::int64_t;
    std::array<bool,256> used{};std::size_t total=0;
    for(auto& s:a){if(s.size()>std::uint64_t(std::numeric_limits<I>::max())-total)throw std::length_error("input too long");total+=s.size();for(unsigned char c:s)used[c]=true;}
    MajorityWordSubset best;
    for(std::size_t c=0;c<256;++c)if(used[c]){
        std::vector<std::pair<I,std::size_t>> b;for(std::size_t i=0;i<a.size();++i){
            I good=std::count(a[i].begin(),a[i].end(),static_cast<char>(static_cast<unsigned char>(c)));
            b.emplace_back(good-(I(a[i].size())-good),i);}
        std::sort(b.begin(),b.end(),[](const auto& l,const auto& r){return l.first!=r.first?l.first>r.first:l.second<r.second;});
        I sum=0;std::size_t i=0;for(;i<b.size();++i){sum+=b[i].first;if(sum<=0)break;}
        if(i>best.indices.size()){best.majority=static_cast<unsigned char>(c);best.indices.clear();for(std::size_t j=0;j<i;++j)best.indices.push_back(b[j].second);}
    }
    return best;
}
inline std::uint64_t alternating_completable_substring_count(std::string_view s){
    using U=std::uint64_t;std::array<std::size_t,2> last{};U ans=0;
    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='?'&&c!='0'&&c!='1')throw std::invalid_argument("binary wildcard word required");
        if(c!='?')last[(c-'0')^(i%2)]=i+1;
        U add=i+1-std::min(last[0],last[1]);
        if(ans>std::numeric_limits<U>::max()-add)throw std::overflow_error("substring count");
        ans+=add;
    }return ans;
}
inline std::uint32_t sum_embeddings_over_wildcard_fillings(std::string_view s,std::string_view target,std::string_view alphabet,
                                                            char hole='?',std::uint32_t mod=1'000'000'007){
    if(!mod||alphabet.empty())throw std::invalid_argument("positive modulus and nonempty alphabet required");
    std::array<bool,256> used{};for(unsigned char c:alphabet){if(used[c]||c==static_cast<unsigned char>(hole))throw std::invalid_argument("ambiguous alphabet");used[c]=true;}
    std::vector<std::uint32_t> dp(target.size()+1);dp[0]=1%mod;
    for(char c:s){if(c!=hole&&!used[static_cast<unsigned char>(c)])throw std::invalid_argument("literal outside alphabet");
        std::uint64_t copies=c==hole?alphabet.size():1;
        for(std::size_t j=target.size();j>0;--j){
            bool match=c==hole?used[static_cast<unsigned char>(target[j-1])]:c==target[j-1];
            dp[j]=static_cast<std::uint32_t>((copies*dp[j]+(match?dp[j-1]:0))%mod);
        }
        dp[0]=static_cast<std::uint32_t>(copies*dp[0]%mod);
    }return dp.back();
}
inline std::uint64_t most_pair_embeddings_after_changes(std::string_view s,char a,char b,std::size_t k,
                                                         std::size_t cell_cap=2'000'000){
    using I=std::int64_t;
    auto n=s.size();k=std::min(k,n);
    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))throw std::length_error("word length");
    if(a==b){auto z=std::min(n,std::size_t(std::count(s.begin(),s.end(),a))+k);return z?std::uint64_t(z)*(z-1)/2:0;}
    if((n+1)>cell_cap/(k+1))throw std::length_error("pair DP budget");
    std::vector<I> dp((n+1)*(k+1),-1),next(dp);auto idx=[&](std::size_t i,std::size_t j){return i*(n+1)+j;};dp[0]=0;
    for(std::size_t i=0;i<n;++i){std::fill(next.begin(),next.end(),-1);
        for(std::size_t cost=0;cost<=k;++cost)for(std::size_t cnt=0;cnt<=i;++cnt)if(auto value=dp[idx(cost,cnt)];value>=0){
            for(char c:{s[i],a,b})if(cost+std::size_t(c!=s[i])<=k){
                I& v=next[idx(cost+(c!=s[i]),cnt+(c==a))];v=std::max(v,value+(c==b?I(cnt):0));}}
        dp.swap(next);
    }return static_cast<std::uint64_t>(*std::max_element(dp.begin(),dp.end()));
}
struct WindowReversalSweep {std::size_t width;std::string result;};
inline WindowReversalSweep least_word_after_window_reversal_sweep(std::string_view s){
    if(s.empty())return {0,{}};
    std::size_t n=s.size(),best=1;auto at=[&](std::size_t k,std::size_t i){auto shift=k-1,front=n-shift;
        if(i<front)return static_cast<unsigned char>(s[i+shift]);
        return static_cast<unsigned char>(s[front%2?k-2-(i-front):i-front]);};
    for(std::size_t k=2;k<=n;++k)for(std::size_t i=0;i<n;++i){auto x=at(k,i),y=at(best,i);if(x!=y){if(x<y)best=k;break;}}
    std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=static_cast<char>(at(best,i));return {best,std::move(w)};
}
struct InventoryInsertion {std::vector<std::size_t> original_at;std::vector<std::size_t> supplied_at;};
inline std::optional<InventoryInsertion> expand_with_letter_inventory(std::string_view s,std::string_view goal,std::string_view supply){
    std::array<std::size_t,256> bag{};for(unsigned char c:supply)++bag[c];
    std::size_t p=0;InventoryInsertion plan;for(std::size_t j=0;j<goal.size();++j){
        auto c=static_cast<unsigned char>(goal[j]);if(p<s.size()&&s[p]==goal[j]){plan.original_at.push_back(j);++p;}
        else if(bag[c]){--bag[c];plan.supplied_at.push_back(j);}else return {};
    }
    if(p==s.size())return plan;
    return {};
}
struct VowelStanza {std::size_t left1,right1,left2,right2;};
inline std::vector<VowelStanza> maximum_vowel_pair_quartets(const std::vector<std::string>& words,std::string_view vowels="aeiou"){
    std::array<bool,256> v{};for(unsigned char c:vowels)v[c]=true;
    using Id=std::size_t;using P=std::pair<Id,Id>;
    std::map<std::pair<Id,int>,std::vector<Id>> groups;
    for(Id i=0;i<words.size();++i){Id count=0;int last=-1;for(unsigned char c:words[i])if(v[c]){++count;last=c;}
        if(!count)throw std::invalid_argument("each word must contain a vowel");
        groups[{count,last}].push_back(i);}
    std::vector<P> strong,weak;std::map<Id,Id> unmatched;
    for(auto& [key,ids]:groups){while(ids.size()>=2){auto b=ids.back();ids.pop_back();auto a=ids.back();ids.pop_back();strong.emplace_back(a,b);}
        if(!ids.empty()){auto [it,added]=unmatched.emplace(key.first,ids.back());if(!added){weak.emplace_back(it->second,ids.back());unmatched.erase(it);}}}
    std::vector<VowelStanza> out;while(!strong.empty()){
        auto [r1,r2]=strong.back();strong.pop_back();P l;
        if(!weak.empty()){l=weak.back();weak.pop_back();}else if(!strong.empty()){l=strong.back();strong.pop_back();}else break;
        out.push_back({l.first,r1,l.second,r2});
    }
    return out;
}
inline std::uint64_t count_adjacent_pair_separator_pair(std::string_view s,char doubled='v',char separator='o'){
    if(doubled==separator)throw std::invalid_argument("distinct symbols required");
    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();
    U pairs=0;for(std::size_t i=1;i<s.size();++i)pairs+=s[i-1]==doubled&&s[i]==doubled;
    U left=0,ans=0;for(std::size_t i=0;i<s.size();++i){if(i&&s[i-1]==doubled&&s[i]==doubled)++left;
        if(s[i]==separator){if(left&&pairs-left>(max-ans)/left)throw std::overflow_error("pattern count");ans+=left*(pairs-left);}}
    return ans;
}
inline std::optional<std::string> rearrange_without_consecutive_letters(std::string_view s){
    std::array<std::string,2> b;for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase only");b[(c-'a')%2]+=c;}
    if(b[0].empty()||b[1].empty())return std::string(s);
    std::array<std::array<std::size_t,26>,2> at;for(auto& t:at)t.fill(s.npos);
    for(std::size_t i=0;i<2;++i)for(std::size_t j=0;j<b[i].size();++j)at[i][b[i][j]-'a']=j;
    for(int x=0;x<26;x+=2)for(int y=1;y<26;y+=2)if(x+1!=y&&y+1!=x&&at[0][x]!=s.npos&&at[1][y]!=s.npos){
        std::swap(b[0][at[0][x]],b[0].back());std::swap(b[1][at[1][y]],b[1].front());return b[0]+b[1];}
    return {};
}
inline std::string midpoint_alphabet_words(std::string_view x,std::string_view y){
    if(x.size()!=y.size())throw std::invalid_argument("length mismatch");
    std::string out(x.size(),'a');int carry=0;for(std::size_t i=x.size();i-- >0;){
        if(x[i]<'a'||x[i]>'z'||y[i]<'a'||y[i]>'z')throw std::invalid_argument("lowercase only");
        int z=(x[i]-'a')+(y[i]-'a')+carry;out[i]=char('a'+z%26);carry=z/26;}
    for(char& c:out){int v=carry*26+(c-'a');c=char('a'+v/2);carry=v%2;}
    return out;
}
}
