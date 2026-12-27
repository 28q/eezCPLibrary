#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/IntervalAndInventoryWordRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/IntervalAndInventoryWordRepairs.hpp.html
#include "PrefixFunction.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
namespace interval_word_detail{
inline int size(std::size_t n){if(n>std::size_t(std::numeric_limits<int>::max()/2-1))throw std::length_error("word index");return int(n);}
}
inline std::optional<std::pair<std::size_t,std::size_t>> nonempty_binary_flip_to_palindrome(std::string_view s){
    if(s.find_first_not_of("01")!=s.npos)throw std::invalid_argument("binary");
    if(s.empty())return {};
    auto n=s.size(),l=n,r=n;for(std::size_t i=0;i<n/2;++i)if(s[i]!=s[n-1-i]){if(l==n)l=i;else if(r!=i)return {};r=i+1;}
    if(l==n)return std::pair<std::size_t,std::size_t>{0,n};
    return std::pair{l,r};
}
inline std::pair<int,int> shortest_erase_to_balance_two_letters(std::string_view s,char plus='a',char minus='b'){
    int n=interval_word_detail::size(s.size());if(plus==minus)throw std::invalid_argument("distinct");
    int total=0;for(char c:s){if(c==plus)++total;else if(c==minus)--total;else throw std::invalid_argument("unexpected symbol");}
    if(!total)return {0,0};
    std::map<int,int> last{{0,0}};std::pair<int,int> best{0,n};int v=0;for(int r=1;r<=n;++r){v+=s[r-1]==plus?1:-1;
        auto p=last.find(v-total);if(p!=last.end()&&r-p->second<best.second-best.first)best={p->second,r};last[v]=r;
    }return best;
}
inline int count_anagrams_with_single_parity_per_letter(std::span<const int> counts){
    constexpr int mod=998244353;int n=0;for(int c:counts){if(c<0)throw std::invalid_argument("negative count");if(c>=mod-n)throw std::length_error("factorials");n+=c;}
    int half=n/2;std::vector<int> ways(half+1);ways[0]=1;
    for(int c:counts)if(c)for(int i=half;i>=c;--i){ways[i]+=ways[i-c];if(ways[i]>=mod)ways[i]-=mod;}
    std::vector<int> fac(n+1,1);for(int i=2;i<=n;++i)fac[i]=int(std::int64_t(fac[i-1])*i%mod);
    std::int64_t den=1;for(int c:counts)den=den*fac[c]%mod;std::int64_t ans=std::int64_t(ways[half])*fac[half]%mod*fac[n-half]%mod;
    for(int e=mod-2;e;e/=2){if(e%2)ans=ans*den%mod;den=den*den%mod;}return int(ans);
}
class DynamicOrderedIntervalWordMaximum{
    std::string s_;std::vector<int> rank_,bit_;int ones_=0,covered_=0;
    void add(int p,int x){for(++p;p<int(bit_.size());p+=p&-p)bit_[p]+=x;}
public:
    DynamicOrderedIntervalWordMaximum(std::string s,std::span<const std::pair<int,int>> intervals):s_(std::move(s)),rank_(s_.size(),-1){
        int n=interval_word_detail::size(s_.size());if(s_.find_first_not_of("01")!=s_.npos)throw std::invalid_argument("binary");
        std::set<int> unseen;for(int i=0;i<n;++i)unseen.insert(i);
        for(auto [l,r]:intervals){if(l<0||l>r||r>n)throw std::out_of_range("interval");for(auto it=unseen.lower_bound(l);it!=unseen.end()&&*it<r;){rank_[*it]=covered_++;it=unseen.erase(it);}}
        bit_.resize(covered_+1);for(int i=0;i<n;++i)if(s_[i]=='1'){++ones_;if(rank_[i]>=0)add(rank_[i],1);}
    }
    int swaps()const{int m=std::min(covered_,ones_),missing=m;while(m){missing-=bit_[m];m-=m&-m;}return missing;}
    int flip(std::size_t i){auto& c=s_.at(i);int delta=c=='0'?1:-1;c=c=='0'?'1':'0';ones_+=delta;if(rank_[i]>=0)add(rank_[i],delta);return swaps();}
};
inline std::uint64_t count_pairs_with_palindromic_concatenation_anagrams(const std::vector<std::string>& ws){
    interval_word_detail::size(ws.size());std::map<unsigned,int> seen;std::uint64_t ans=0;
    for(auto& w:ws){unsigned mask=0;for(char c:w){if(c<'a'||c>'z')throw std::invalid_argument("lowercase");mask^=1u<<(c-'a');}
        auto add=[&](unsigned k){auto it=seen.find(k);if(it!=seen.end())ans+=it->second;};add(mask);for(int j=0;j<26;++j)add(mask^(1u<<j));++seen[mask];}return ans;
}
inline std::vector<std::string> common_single_insertion_completions(std::string_view a,std::string_view b){
    if(a.size()!=b.size()||a==b)throw std::invalid_argument("distinct words of equal length");
    std::size_t l=0;while(a[l]==b[l])++l;std::vector<std::string> out;
    for(int rev:{0,1}){auto x=rev?b:a,y=rev?a:b;std::string v(x.substr(0,l));v+=y[l];v+=x.substr(l);
        std::size_t k=0;for(char c:v)if(k<y.size()&&y[k]==c)++k;if(k==y.size())out.push_back(std::move(v));}
    return out;
}
inline int count_disjoint_factor_families_containing_literal(std::string_view text,std::string_view pattern){
    if(pattern.empty())throw std::invalid_argument("nonempty literal");
    constexpr int mod=1000000007;auto n=text.size();auto hits=kmp_occurrences(text,pattern);std::size_t j=0;std::vector<int> prefix(n+1);int total=1;prefix[0]=1;
    for(std::size_t r=1;r<=n;++r){while(j<hits.size()&&hits[j]+pattern.size()<=r)++j;if(j)total=(total+prefix[hits[j-1]])%mod;prefix[r]=(prefix[r-1]+total)%mod;}
    return (total+mod-1)%mod;
}
inline std::vector<int> maximum_nonoverlapping_occurrences_by_exact_deletions(std::string_view s,std::string_view p){
    int n=interval_word_detail::size(s.size());if(p.empty())throw std::invalid_argument("nonempty pattern");
    if(p.size()>s.size())return std::vector<int>(n+1);
    int m=int(p.size());std::vector<int> stop(n,-1);for(int i=0;i<n;++i)if(s[i]==p[0]){int h=1,j=i+1;while(j<n&&h<m){if(s[j]==p[h])++h;++j;}if(h==m)stop[i]=j;}
    std::vector<std::vector<int>> d(n+1,std::vector<int>(n+1,-1));d[0][0]=0;
    for(int i=0;i<n;++i)for(int x=0;x<=i;++x)if(d[i][x]>=0){int v=d[i][x];d[i+1][x]=std::max(d[i+1][x],v);d[i+1][x+1]=std::max(d[i+1][x+1],v);
        if(stop[i]>=0){int& z=d[stop[i]][x+stop[i]-i-m];z=std::max(z,v+1);}}
    return d[n];
}
struct DigitConcentrationRepair{std::string word;std::uint64_t cost;};
inline std::optional<DigitConcentrationRepair> least_cost_to_repeat_a_digit(std::string_view s,std::size_t k){
    if(s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("decimal");
    if(k>s.size())return {};
    std::optional<DigitConcentrationRepair> best;for(int d=0;d<=9;++d){std::string w(s);auto count=std::size_t(std::count(w.begin(),w.end(),char('0'+d)));std::uint64_t cost=0;
        for(int diff=1;diff<=9&&count<k;++diff){for(std::size_t i=0;i<w.size()&&count<k;++i)if(w[i]-'0'==d+diff){w[i]=char('0'+d);cost+=diff;++count;}
            for(auto i=w.size();i>0&&count<k;--i)if(w[i-1]-'0'==d-diff){w[i-1]=char('0'+d);cost+=diff;++count;}}
        if(!best||cost<best->cost||(cost==best->cost&&w<best->word))best=DigitConcentrationRepair{std::move(w),cost};
    }return best;
}
inline std::optional<std::pair<std::size_t,std::size_t>> factor_with_even_distinct_substring_count(std::string_view s){
    for(std::size_t i=1;i<s.size();++i){if(s[i]==s[i-1])return std::pair{i-1,i+1};if(i>=2&&s[i]!=s[i-2]&&s[i-2]!=s[i-1])return std::pair{i-2,i+1};}return {};
}
} // namespace eez::daily
