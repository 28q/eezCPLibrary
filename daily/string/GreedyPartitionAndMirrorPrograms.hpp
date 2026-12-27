#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/GreedyPartitionAndMirrorPrograms.hpp
// https://28q.github.io/eezCPLibrary/daily/string/GreedyPartitionAndMirrorPrograms.hpp.html
#include "Manacher.hpp"
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
struct GreedyPartitionSingleSubstitution {std::size_t pieces;std::optional<std::pair<std::size_t,char>> edit;};
inline GreedyPartitionSingleSubstitution maximize_greedy_alphabet_pieces_after_one_edit(std::string_view s,int k){
    if(k<1||k>26)throw std::invalid_argument("alphabet limit");
    using Mask=std::uint32_t;auto bit=[](int c){return Mask{1}<<c;};auto n=s.size();
    std::vector<Mask> used(n+1);std::vector<std::size_t> closed(n+1),suffix(n+1);for(std::size_t i=0;i<n;++i){char c=s[i];if(c<'a'||c>'z')throw std::invalid_argument("lowercase word");
        auto m=used[i]|bit(c-'a');bool extra=std::popcount(m)>k;closed[i+1]=closed[i]+extra;used[i+1]=extra?bit(c-'a'):m;}
    GreedyPartitionSingleSubstitution out{closed[n]+(n!=0),{}};std::array<std::pair<std::size_t,int>,26> next;for(int c=0;c<26;++c)next[c]={n,c};
    for(auto i=n;i-- >0;){auto boundary=[&](Mask mask){int left=k-std::popcount(mask);for(auto [at,c]:next){if(at==n)break;
                if(!(mask&bit(c))&&left--==0)return at;}return n;};
        for(int c=0;c<26;++c){auto m=used[i]|bit(c);bool close=std::popcount(m)>k;if(close)m=bit(c);auto b=boundary(m);
            auto value=closed[i]+close+1+suffix[b];if(value>out.pieces)out={value,std::pair{i,char('a'+c)}};}
        suffix[i]=1+suffix[boundary(bit(s[i]-'a'))];auto it=std::find_if(next.begin(),next.end(),[&](auto v){return v.second==s[i]-'a';});
        std::rotate(next.begin(),it,it+1);next[0].first=i;}return out;
}
class BinaryMinorityWindowCountIndex {
    std::vector<std::size_t> end_;std::vector<std::uint64_t> sums_;
    static std::uint64_t triangle(std::size_t len){using U=std::uint64_t;U a=len,b=len;if(a%2){b=b/2+1;}else{a/=2;++b;}
        if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error("window count");
        return a*b;}
public:
    BinaryMinorityWindowCountIndex(std::string_view s,std::size_t k):end_(s.size()),sums_(s.size()+1){std::array<std::size_t,2> cnt{};std::size_t l=0;
        for(std::size_t r=0;r<s.size();++r){if(s[r]!='0'&&s[r]!='1')throw std::invalid_argument("binary word");++cnt[s[r]-'0'];while(std::min(cnt[0],cnt[1])>k){end_[l]=r;--cnt[s[l++]-'0'];}
            // The sum is used modulo 2^64 only to obtain differences. The public domain below ensures exact queries.
            sums_[r+1]=sums_[r]+r-l+1;}
        while(l<s.size())end_[l++]=s.size();
        (void)triangle(s.size());}
    std::uint64_t count(std::size_t l,std::size_t r)const{if(l>r||r>end_.size())throw std::out_of_range("window");if(l==r)return 0;
        auto j=std::min(r,end_[l]);return triangle(j-l)+(sums_[r]-sums_[j]);}
};
struct CyclicAlphabetBudgetPlan {std::string word;std::size_t used;};
inline CyclicAlphabetBudgetPlan least_word_with_local_cyclic_budget(std::string s,std::size_t budget){auto initial=budget;
    for(char& c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase word");int x=c-'a';std::size_t to_a=std::min(x,26-x);
        if(to_a<=budget){c='a';budget-=to_a;}else{c=char(c-budget);budget=0;}}
    return {std::move(s),initial-budget};
}
inline std::uint64_t minimum_directional_letter_walk_cost(std::string_view s,std::string_view t,const std::array<std::uint64_t,26>& forward,const std::array<std::uint64_t,26>& back){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();if(s.size()!=t.size())throw std::invalid_argument("equal length");struct V{U cost=0;bool overflow=false;};std::array<std::array<V,26>,26> best{};
    for(int a=0;a<26;++a){for(int dir:{1,-1}){V v;int cur=a;for(int j=1;j<26;++j){auto w=dir==1?forward[cur]:back[cur];if(w>lim-v.cost)v.overflow=true;else v.cost+=w;cur=(cur+dir+26)%26;
                if(dir==1||(!v.overflow&&(best[a][cur].overflow||v.cost<best[a][cur].cost)))best[a][cur]=v;}}}
    U ans=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z'||t[i]<'a'||t[i]>'z')throw std::invalid_argument("lowercase words");auto v=best[s[i]-'a'][t[i]-'a'];
        if(v.overflow||v.cost>lim-ans)throw std::overflow_error("total letter costs");
        ans+=v.cost;}return ans;
}
inline std::uint32_t count_two_uniform_append_words(std::size_t low,std::size_t high,std::size_t zeros,std::size_t ones,std::uint32_t mod=1000000007){
    if(!mod||!zeros||!ones||low>high)throw std::invalid_argument("bounds, block widths or modulus");
    if(high==std::numeric_limits<std::size_t>::max())throw std::length_error("length");
    std::vector<std::uint32_t> dp(high+1);dp[0]=1%mod;std::uint64_t ans=low?0:dp[0];for(std::size_t n=1;n<=high;++n){
        std::uint64_t value=n>=zeros?dp[n-zeros]:0;if(n>=ones)value+=dp[n-ones];dp[n]=std::uint32_t(value%mod);if(n>=low)ans=(ans+dp[n])%mod;}return std::uint32_t(ans);
}
inline std::string reduce_decimal_digit_sum_blocks(std::string s,std::size_t k){
    if(k<2||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("width >=2 and decimal digits");
    while(s.size()>k){std::string t;for(std::size_t i=0;i<s.size();){auto n=std::min(k,s.size()-i);std::uint64_t sum=0;for(std::size_t j=0;j<n;++j){auto d=unsigned(s[i++]-'0');if(d>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error("block sum");sum+=d;}t+=std::to_string(sum);}s=std::move(t);}return s;
}
inline std::string least_word_after_neighbor_letter_pair_removals(std::string_view s){
    for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument("lowercase letters");
    auto near=[](char a,char b){int d=std::max(a,b)-std::min(a,b);return d==1||d==25;};
    auto n=s.size();std::vector<std::vector<bool>> empty(n+1,std::vector<bool>(n+1));std::vector<std::string> best(n+1);empty[n][n]=true;
    for(auto i=n;i-- >0;){empty[i][i]=true;best[i]=s[i]+best[i+1];for(std::size_t j=i+1;j<n;j+=2)if(empty[i+1][j]&&near(s[i],s[j])){
            best[i]=std::min(best[i],best[j+1]);for(std::size_t r=j+1;r<=n;r+=2)if(empty[j+1][r])empty[i][r]=true;}}
    return best[0];
}
inline std::size_t longest_palindrome_by_two_contiguous_factors(std::string_view s,std::string_view t){
    auto starts=[](const std::string_view w){auto n=w.size();Manacher m(w);std::vector<std::size_t> longest(n+1);for(std::size_t i=0;i<n;++i){auto x=m.odd()[i],y=m.even()[i];
            auto& a=longest[i+1-x];a=std::max(a,2*x-1);auto& b=longest[i-y];b=std::max(b,2*y);}
        for(std::size_t i=1;i<n;++i)if(longest[i-1]>=2)longest[i]=std::max(longest[i],longest[i-1]-2);
        return longest;};
    auto rev=std::string(t.rbegin(),t.rend());auto a=starts(s),b=starts(rev);auto m=rev.size();auto best=std::max(*std::max_element(a.begin(),a.end()),*std::max_element(b.begin(),b.end()));
    std::vector<std::size_t> row(m+1),next(m+1);for(auto i=s.size();i-- >0;){for(std::size_t j=0;j<m;++j){row[j]=0;if(s[i]==rev[j]){
                row[j]=2+std::max({a[i+1],b[j+1],next[j+1]});best=std::max(best,row[j]);}}row.swap(next);}return best;
}
inline std::optional<std::string> least_word_for_exact_literal_window_mask(std::string_view mask,std::string_view pattern){
    if(mask.find_first_not_of("TF")!=mask.npos||pattern.empty()||pattern.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=pattern.npos)throw std::invalid_argument("mask or pattern");
    auto m=pattern.size();if(m-1>std::numeric_limits<std::size_t>::max()-mask.size())throw std::length_error("word length");auto n=mask.size()+m-1;
    auto pi=prefix_function(pattern);std::vector<std::array<std::size_t,26>> go(m);for(std::size_t j=0;j<m;++j)for(int c=0;c<26;++c)go[j][c]=pattern[j]=='a'+c?j+1:(j?go[pi[j-1]][c]:0);
    std::vector<std::vector<bool>> can(n+1,std::vector<bool>(m));std::fill(can[n].begin(),can[n].end(),true);
    auto next=[&](std::size_t i,std::size_t q,int c){auto v=go[q][c];bool match=v==m,ok=i+1<m||match==(mask[i+1-m]=='T');return std::pair{ok,match?pi[m-1]:v};};
    for(auto i=n;i-- >0;)for(std::size_t q=0;q<m;++q)for(int c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){can[i][q]=true;break;}}
    if(!can[0][0])return {};
    std::string w;std::size_t q=0;for(std::size_t i=0;i<n;++i)for(int c=0;c<26;++c){auto [ok,v]=next(i,q,c);if(ok&&can[i+1][v]){w+=char('a'+c);q=v;break;}}return w;
}
struct EqualPositiveFrequencyRepair {std::size_t cost;std::array<std::size_t,26> target;};
inline EqualPositiveFrequencyRepair equalize_frequencies_by_deleting_adding_or_promoting(std::string_view s){
    std::array<std::size_t,26> f{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase word");++f[c-'a'];}EqualPositiveFrequencyRepair ans{s.size(),{}};
    auto high=*std::max_element(f.begin(),f.end());for(std::size_t h=1;h<=high;++h){std::array<std::size_t,2> dp{f[0],std::max(h,f[0])-std::min(h,f[0])};
        std::array<std::array<bool,2>,26> prev{};for(int i=1;i<26;++i){auto old=dp;for(int v=0;v<=1;++v){auto want=v?h:0,added=want>f[i]?want-f[i]:0,base=std::max(want,f[i])-std::min(want,f[i]);dp[v]=std::numeric_limits<std::size_t>::max();
                for(int u=0;u<=1;++u){auto last=u?h:0,spare=f[i-1]>last?f[i-1]-last:0;
                    auto extra=base-std::min(added,spare);if(extra>std::numeric_limits<std::size_t>::max()-old[u])continue;auto next=old[u]+extra;if(next<dp[v]){dp[v]=next;prev[i][v]=u;}}}}
        int last=dp[1]<dp[0];if(dp[last]<ans.cost){ans.cost=dp[last];for(int i=26;i-- >0;){ans.target[i]=last?h:0;last=prev[i][last];}}}return ans;
}
}
