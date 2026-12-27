#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryRepairsAndIndexedRewrites.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BinaryRepairsAndIndexedRewrites.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
namespace binary_rewrite_detail {
class Counts{std::vector<std::size_t> a_;
public:explicit Counts(std::size_t n):a_(n+1){}
    void adjust(std::size_t p,bool up){for(++p;p<a_.size();p+=p&-p){if(up)++a_[p];else --a_[p];}}
    std::size_t prefix(std::size_t r)const{std::size_t v=0;for(;r;r-=r&-r)v+=a_[r];return v;}
};
inline void binary(std::string_view s){if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary word");}
}
class AlternatingRunDeletionIndex{
    std::string s_;binary_rewrite_detail::Counts eq_;
public:
    explicit AlternatingRunDeletionIndex(std::string_view s):s_(s),eq_(s.size()){for(std::size_t i=1;i<s.size();++i)if(s[i-1]==s[i])eq_.adjust(i,true);}
    void assign(std::size_t i,char c){if(i>=s_.size())throw std::out_of_range("letter");
        auto set=[&](std::size_t j,char adjacent){bool old=adjacent==s_[i],fresh=adjacent==c;if(old!=fresh)eq_.adjust(j,fresh);};
        if(i)set(i,s_[i-1]);
        if(i+1<s_.size())set(i+1,s_[i+1]);
        s_[i]=c;}
    std::size_t min_erases(std::size_t l,std::size_t r)const{if(l>r||r>s_.size())throw std::out_of_range("range");return l==r?0:eq_.prefix(r)-eq_.prefix(l+1);}
};
struct AdjacentPairResetPlan{struct Step{std::size_t index;bool erase_pair;};std::vector<Step> steps;};
inline std::optional<AdjacentPairResetPlan> binary_raise_or_reset_adjacent_ones(std::string s,std::string_view t){
    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return {};
    auto n=s.size();std::vector<bool> take(n);for(std::size_t i=0;i<n;){if(s[i]!='1'||t[i]!='0'){++i;continue;}if(n==1)return {};
        if(i+1<n&&s[i+1]=='1'&&t[i+1]=='0'){take[i]=true;i+=2;}else{take[i+1<n?i:i-1]=true;++i;}}
    AdjacentPairResetPlan a;auto raise=[&](std::size_t i){if(s[i]=='0'){a.steps.push_back({i,false});s[i]='1';}};
    for(std::size_t i=0;i<n;++i)if(take[i]){raise(i);raise(i+1);a.steps.push_back({i,true});s[i]=s[i+1]='0';}
    for(std::size_t i=0;i<n;++i)if(t[i]=='1')raise(i);
    return a;
}
inline std::pair<std::size_t,std::string> repair_no_011_or_110_subsequence(std::string_view s){
    binary_rewrite_detail::binary(s);auto n=s.size();auto ones=std::size_t(std::count(s.begin(),s.end(),'1'));auto best=ones?ones-1:0;std::string w(n,'0');if(ones)w[s.find('1')]='1';
    if(n-ones<best){best=n-ones;w.assign(n,'1');}if(n>=2){auto d=(s[0]=='0')+(s[n-1]=='0')+(ones-(s[0]=='1')-(s[n-1]=='1'));if(d<best){best=d;w.assign(n,'0');w.front()=w.back()='1';}}return {best,w};
}
inline std::optional<std::uint64_t> minimum_binary_row_column_repair_cost(std::string_view s,std::string_view t,
        std::uint32_t flip,std::uint32_t swap,std::uint32_t cross){
    binary_rewrite_detail::binary(s);binary_rewrite_detail::binary(t);if(s.size()!=t.size())return {};
    using U=std::uint64_t;U a=0,b=0;for(std::size_t i=0;i<s.size();++i)if(s[i]!=t[i]){if(s[i]=='1')++a;else ++b;}
    U opposite=std::min(a,b),same=std::max(a,b)-opposite,c1=std::min(U(flip)*2,U(swap)),c2=std::min(U(flip)*2,U(swap)+cross),result=0;
    auto add=[&](U k,U v){if(k&&v>(std::numeric_limits<U>::max()-result)/k)throw std::overflow_error("repair cost");result+=k*v;};
    add(opposite,c1);add(same/2,c2);add(same%2,flip);return result;
}
inline std::uint32_t count_two_source_partial_embeddings(std::string_view a,std::string_view b,std::string_view t,std::uint32_t mod=1000000007){
    if(!mod)throw std::invalid_argument("positive modulus");
    auto n=a.size(),m=b.size();using U=std::uint64_t;using Row=std::vector<std::uint32_t>;std::vector<Row> d(n+1,Row(m+1));d[0][0]=1%mod;
    for(char c:t){std::vector<Row> fresh(n+1,Row(m+1));Row col(m+1);for(std::size_t i=0;i<=n;++i){std::uint32_t row=0;
            for(std::size_t j=0;j<=m;++j){fresh[i][j]=std::uint32_t(((i&&a[i-1]==c?U(col[j]):0)+(j&&b[j-1]==c?U(row):0))%mod);
                col[j]=std::uint32_t((U(col[j])+d[i][j])%mod);row=std::uint32_t((U(row)+d[i][j])%mod);}}d.swap(fresh);}
    U res=0;for(std::size_t i=1;i<=n;++i)for(std::size_t j=1;j<=m;++j)res=(res+d[i][j])%mod;return std::uint32_t(res);
}
inline std::string least_subsequence_preserving_all_present_letters(std::string_view s){
    std::array<std::vector<std::size_t>,26> positions;std::array<std::size_t,26> ptr{};std::set<std::size_t> must;
    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw std::invalid_argument("lowercase");positions[s[i]-'a'].push_back(i);}
    for(auto& v:positions)if(!v.empty())must.insert(v.back());
    std::string ans;std::size_t left=0;while(!must.empty()){auto bound=*must.begin();for(int c=0;c<26;++c){auto& v=positions[c];auto& j=ptr[c];while(j<v.size()&&v[j]<left)++j;
            if(j<v.size()&&v[j]<=bound){left=v[j]+1;must.erase(v.back());ans+=char('a'+c);break;}}}return ans;
}
inline std::pair<std::size_t,std::size_t> longest_one_erasure_palindromic_factor(std::string_view s){
    using B=std::vector<unsigned char>;auto n=s.size();B pal0(n+1,1),pal1(n+1,1),ok0(n+1),ok1(n+1,1);std::pair<std::size_t,std::size_t> best{0,std::min(n,std::size_t(1))};
    for(std::size_t len=2;len<=n;++len){B pal(n+1),ok(n+1);for(std::size_t i=0;i<=n-len;++i){bool same=s[i]==s[i+len-1];
            pal[i]=same&&pal0[i+1];ok[i]=pal1[i]||pal1[i+1]||(same&&ok0[i+1]);if(ok[i]&&len>best.second-best.first)best={i,i+len};}
        pal0.swap(pal1);pal1.swap(pal);ok0.swap(ok1);ok1.swap(ok);}return best;
}
inline std::uint32_t count_words_glued_at_unlike_odd_runs(std::uint64_t n,std::uint32_t mod=1000000007){
    using U=std::uint64_t;using M=std::array<std::array<std::uint32_t,2>,2>;if(!mod)throw std::invalid_argument("positive modulus");
    auto mul=[&](M a,M b){M c{};for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)c[i][j]=std::uint32_t((c[i][j]+U(a[i][k])*b[k][j])%mod);return c;};
    M p{},z{};p[0][0]=p[0][1]=p[1][0]=z[0][0]=z[1][1]=1%mod;while(n){if(n%2)z=mul(z,p);n/=2;if(n)p=mul(p,p);}return std::uint32_t(2*U(z[0][1])%mod);
}
struct CloseLetterMergeResult{std::string word;std::vector<std::pair<std::size_t,std::size_t>> merged;};
inline CloseLetterMergeResult merge_leftmost_close_equal_letters(std::string_view s,std::size_t k){
    std::array<std::set<std::size_t>,26> pos;binary_rewrite_detail::Counts live(s.size());std::set<std::size_t> candidates;
    for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw std::invalid_argument("lowercase letters");pos[s[i]-'a'].insert(i);live.adjust(i,true);}
    auto refresh=[&](auto& group,auto p){auto id=*p;auto next=std::next(p);if(next!=group.end()&&live.prefix(*next)-live.prefix(id)<=k)candidates.insert(id);else candidates.erase(id);};
    for(auto& g:pos)for(auto it=g.begin();it!=g.end();++it)refresh(g,it);
    CloseLetterMergeResult res;std::vector<bool> gone(s.size());while(!candidates.empty()){auto x=*candidates.begin();auto& g=pos[s[x]-'a'];auto jt=std::next(g.find(x));auto y=*jt;res.merged.emplace_back(x,y);
        gone[y]=true;candidates.erase(y);g.erase(jt);live.adjust(y,false);for(auto& other:pos){auto after=other.lower_bound(y);if(after!=other.begin())refresh(other,std::prev(after));}}
    for(std::size_t i=0;i<s.size();++i)if(!gone[i])res.word+=s[i];
    return res;
}
struct DisjointWildcardRewrite{std::string pattern,replacement;std::uint32_t base_cost;};
struct DisjointRewriteCover{std::uint64_t cost;std::vector<std::pair<std::size_t,std::size_t>> uses;};
inline std::optional<DisjointRewriteCover> cheapest_disjoint_wildcard_word_rewrites(std::string_view s,std::string_view t,const std::vector<DisjointWildcardRewrite>& rules){
    if(s.size()!=t.size())return {};
    using U=std::uint64_t;auto n=s.size();std::vector<U> price;for(auto& rule:rules){if(rule.pattern.empty()||rule.pattern.size()!=rule.replacement.size())throw std::invalid_argument("nonempty length-preserving rule");
        auto wild=U(std::count(rule.pattern.begin(),rule.pattern.end(),'*'));if(wild>std::numeric_limits<U>::max()-rule.base_cost)throw std::overflow_error("rule price");price.push_back(wild+rule.base_cost);}
    std::vector<std::optional<U>> dp(n+1);dp[0]=0;std::vector<std::size_t> from(n+1),which(n+1,rules.size());
    auto offer=[&](std::size_t l,std::size_t r,std::size_t id,U val){if(!dp[r]||val<*dp[r]){dp[r]=val;from[r]=l;which[r]=id;}};
    for(std::size_t i=0;i<n;++i){if(!dp[i])continue;if(s[i]==t[i])offer(i,i+1,rules.size(),*dp[i]);
        for(std::size_t j=0;j<rules.size();++j){auto& rule=rules[j];auto m=rule.pattern.size();if(m>n-i||t.substr(i,m)!=rule.replacement)continue;
            bool yes=true;for(std::size_t h=0;h<m;++h)if(rule.pattern[h]!='*'&&rule.pattern[h]!=s[i+h]){yes=false;break;}if(!yes)continue;
            if(price[j]>std::numeric_limits<U>::max()-*dp[i])throw std::overflow_error("cover cost");
            offer(i,i+m,j,*dp[i]+price[j]);}}
    if(!dp[n])return {};
    DisjointRewriteCover out{*dp[n],{}};for(auto i=n;i;i=from[i])if(which[i]!=rules.size())out.uses.emplace_back(from[i],which[i]);std::reverse(out.uses.begin(),out.uses.end());return out;
}
} // namespace eez::daily
