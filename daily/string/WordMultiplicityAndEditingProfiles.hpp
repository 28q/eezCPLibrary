#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMultiplicityAndEditingProfiles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordMultiplicityAndEditingProfiles.hpp.html
#include "LyndonFactorization.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace multiplicity_detail {
using U=std::uint64_t;
constexpr U mod=1000000007;
inline int length(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("word too long");return int(s.size());}
inline int vowel(char c){switch(c){case 'a':return 0;case 'e':return 1;case 'i':return 2;case 'o':return 3;case 'u':return 4;default:return -1;}}
}
struct MaximumFrequencyBeauty {std::size_t score;std::uint64_t ways;};
inline std::optional<MaximumFrequencyBeauty> count_best_distinct_letter_extractions(std::string_view s,std::size_t k){
    using namespace multiplicity_detail;std::array<std::size_t,256> freq{};for(unsigned char c:s)++freq[c];
    if(!k)return MaximumFrequencyBeauty{0,1};
    std::sort(freq.begin(),freq.end(),std::greater<>());if(k>256||!freq[k-1])return {};
    auto t=freq[k-1];std::size_t fixed=0,ties=0,score=0;U ways=1;
    for(auto v:freq){if(v>t){ways=ways*(v%mod)%mod;score+=v;++fixed;}if(v==t)++ties;}
    auto need=k-fixed;std::vector<U> choose(need+1);choose[0]=1;for(std::size_t i=0;i<ties;++i)for(auto j=std::min(need,i+1);j;j--)choose[j]=(choose[j]+choose[j-1])%mod;
    for(std::size_t i=0;i<need;++i)ways=ways*(t%mod)%mod;
    return MaximumFrequencyBeauty{score+need*t,ways*choose[need]%mod};
}
// Required multiplicities for labeled, distinct alphabet members; others unrestricted.
inline std::uint64_t count_words_covering_letter_inventory(int n,int alphabet,std::span<const int> required){
    using namespace multiplicity_detail;
    if(n<0||alphabet<0||alphabet>256||required.size()>std::size_t(alphabet))throw std::invalid_argument("invalid alphabet");
    std::vector<std::size_t> stride;std::size_t states=1;std::int64_t sum=0;
    for(auto x:required){if(x<=0)throw std::invalid_argument("nonpositive requirement");sum+=x;}
    if(sum>n)return 0;
    for(auto x:required){stride.push_back(states);if(states>1000000/(std::size_t(x)+1))throw std::length_error("inventory DP exceeds one million cells");states*=std::size_t(x)+1;}
    std::vector<U> a(states),b(states);a[0]=1;
    for(int i=0;i<n;++i){std::fill(b.begin(),b.end(),0);for(std::size_t st=0;st<states;++st){if(a[st]){
        b[st]=(b[st]+a[st]*(alphabet-required.size()))%mod;
        for(std::size_t j=0;j<required.size();++j){auto dest=(st/stride[j])%(std::size_t(required[j])+1)==std::size_t(required[j])?st:st+stride[j];b[dest]=(b[dest]+a[st])%mod;}
    }}
        a.swap(b);
    }return a.back();
}
struct RepeatedUniformFactor{unsigned char letter;int length;};
inline std::optional<RepeatedUniformFactor> longest_uniform_factor_with_k_starts(std::string_view s,int k){
    const int n=multiplicity_detail::length(s);if(k<1)throw std::invalid_argument("nonpositive occurrence count");
    std::array<std::vector<int>,256> runs;for(int l=0;l<n;){int r=l+1;while(r<n&&s[l]==s[r])++r;runs[static_cast<unsigned char>(s[l])].push_back(r-l);l=r;}
    auto feasible=[&](int len)->int{for(int c=0;c<256;++c){int cnt=0;for(int h:runs[c])if(h>=len)cnt+=h-len+1;if(cnt>=k)return c;}return -1;};
    int a=0,b=n+1;while(b-a>1){int mid=a+(b-a)/2;if(feasible(mid)>=0)a=mid;else b=mid;}
    if(!a)return {};
    return RepeatedUniformFactor{static_cast<unsigned char>(feasible(a)),a};
}
inline std::uint64_t count_factors_dominating_squared_zeros(std::string_view s){
    int n=multiplicity_detail::length(s);std::vector<int> zeros;for(int i=0;i<n;++i){if(s[i]=='0')zeros.push_back(i);else if(s[i]!='1')throw std::invalid_argument("expected bits");}zeros.push_back(n);
    std::uint64_t ans=0;std::size_t first=0;for(int l=0;l<n;++l){while(zeros[first]<l)++first;ans+=zeros[first]-l;
        for(std::size_t j=first;j+1<zeros.size();++j){auto z=std::int64_t(j-first+1);auto len=z*z+z;if(len>n-l)break;auto earliest=std::max<std::int64_t>(zeros[j]+1,l+len);
            if(earliest<=zeros[j+1])ans+=std::uint64_t(zeros[j+1]-earliest+1);
        }
    }return ans;
}
inline std::uint64_t count_balanced_vowel_factors_with_product_multiple(std::string_view s,int k){
    using namespace multiplicity_detail;if(k<1||k>1000)throw std::invalid_argument("expected 1..1000");int n=length(s),step=1;while(step*step%k)++step;
    std::map<std::pair<int,int>,U> freq;freq[{0,0}]=1;int balance=0;U ans=0;for(int i=0;i<n;++i){balance+=vowel(s[i])<0?-1:1;auto& f=freq[{balance,(i+1)%(2*step)}];ans+=f;++f;}return ans;
}
inline std::uint64_t count_factors_with_all_vowels_and_k_other(std::string_view s,int k){
    int n=multiplicity_detail::length(s);if(k<0)throw std::invalid_argument("negative consonant count");
    auto atmost=[&](int bound){std::uint64_t ret=0;if(bound<0)return ret;std::array<int,5> pos;pos.fill(-1);int l=0,non=0;
        for(int i=0;i<n;++i){int c=multiplicity_detail::vowel(s[i]);if(c<0)++non;else pos[c]=i;while(non>bound)non-=multiplicity_detail::vowel(s[l++])<0;auto last=*std::min_element(pos.begin(),pos.end());if(last>=l)ret+=last-l+1;}return ret;};
    return atmost(k)-atmost(k-1);
}
inline std::uint64_t count_factors_with_a_kfold_letter(std::string_view s,int k){
    int n=multiplicity_detail::length(s);if(k<1)throw std::invalid_argument("nonpositive frequency");std::array<int,256> freq{};int l=0;std::uint64_t ans=0;
    for(int r=0;r<n;++r){auto c=static_cast<unsigned char>(s[r]);++freq[c];while(freq[c]>=k)--freq[static_cast<unsigned char>(s[l++])];ans+=l;}return ans;
}
inline std::vector<std::size_t> group_independent_parity_rotations(std::span<const std::string> words){
    std::map<std::pair<std::string,std::string>,std::size_t> ids;std::vector<std::size_t> which;which.reserve(words.size());
    for(auto& w:words){std::pair<std::string,std::string> k;for(std::size_t i=0;i<w.size();++i)(i%2?k.second:k.first)+=w[i];
        auto norm=[](std::string& s){if(!s.empty())std::rotate(s.begin(),s.begin()+minimal_cyclic_rotation(s).start,s.end());};norm(k.first);norm(k.second);
        auto [at,ok]=ids.emplace(std::move(k),ids.size());(void)ok;which.push_back(at->second);
    }return which;
}
inline std::vector<std::pair<std::size_t,std::size_t>> mismatch_patch_intervals(std::string_view source,std::string_view target){
    if(source.size()!=target.size())throw std::invalid_argument("unequal lengths");
    std::vector<std::pair<std::size_t,std::size_t>> parts;for(std::size_t i=0;i<source.size();){if(source[i]==target[i]){++i;continue;}
        auto j=i;while(j<source.size()&&source[j]!=target[j])++j;parts.emplace_back(i,j);i=j;
    }return parts;
}
// [l,r) with one deletion making a palindrome. A longest interval is returned.

inline std::vector<std::size_t> longest_common_columns_sorting_each_word(std::span<const std::string> rows) {
    if(rows.empty())return {};
    const auto n=rows.front().size();
    for(const auto& row:rows) if(row.size()!=n)throw std::invalid_argument("column deletion needs equal-width rows");
    if(!n)return {};
    std::vector<std::size_t> dp(n,1),back(n,n);
    std::size_t best=0;
    for(std::size_t i=0;i<n;++i){
        for(std::size_t j=0;j<i;++j){
            if(dp[j]+1<=dp[i])continue;
            bool ok=true;
            for(const auto& row:rows)if(static_cast<unsigned char>(row[j])>static_cast<unsigned char>(row[i])){ok=false;break;}
            if(ok){dp[i]=dp[j]+1;back[i]=j;}
        }
        if(dp[i]>dp[best])best=i;
    }
    std::vector<std::size_t> out;
    for(auto i=best;i<n;i=back[i])out.push_back(i);
    std::reverse(out.begin(),out.end());return out;
}
inline std::pair<int,int> longest_factor_palindromic_after_one_erasure(std::string_view s){
    int n=multiplicity_detail::length(s);std::vector<unsigned char> pal(n+1,1),near(n+1,1),p2(n+1,1),a2(n+1,1);
    std::pair<int,int> best{0,n?1:0};for(int len=2;len<=n;++len){
        for(int l=0;l<=n-len;++l){int r=l+len-1;bool eq=s[l]==s[r];auto x=eq&&p2[l+1],y=(eq&&a2[l+1])||pal[l]||pal[l+1];p2[l]=x;a2[l]=y;if(y&&len>best.second-best.first)best={l,r+1};}
        pal.swap(p2);near.swap(a2);
    }return best;
}
} // namespace eez::daily
