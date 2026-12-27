#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAnagramsAndWordFactorQueries.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {
namespace word_factor_detail {
inline unsigned lower(char c){if(c<'a'||c>'z')throw std::invalid_argument("expected lowercase");return unsigned(c-'a');}
inline int digit(char c){if(c<'0'||c>'9')throw std::invalid_argument("expected digit");return c-'0';}
inline void small(std::size_t n){if(n>=static_cast<std::size_t>(std::numeric_limits<int>::max()))throw std::length_error("word too long");}
}

inline std::optional<std::string> anagram_equal_on_prime_multiples(std::string_view s) {
    const auto n=s.size();std::array<std::size_t,256> count{};
    for(unsigned char c:s)++count[c];
    std::vector<bool> prime(n+1,true),tied(n);
    for(std::size_t p=2;p<=n/p;++p)if(prime[p]){
        for(auto i=p*p;i<=n;i+=p)prime[i]=false;
    }
    std::size_t need=0;
    for(std::size_t i=2;i<=n;++i)if(!prime[i]||i<=n/2){tied[i-1]=true;++need;}
    auto key=std::size_t(std::max_element(count.begin(),count.end())-count.begin());
    if(count[key]<need)return {};
    count[key]-=need;std::string out(n,char(key));std::size_t next=0;
    for(std::size_t i=0;i<n;++i)if(!tied[i]){
        while(count[next]==0)++next;
        --count[next];out[i]=char(next);
    }
    return out;
}
inline std::string least_lowercase_anagram_avoiding_abc_permutation(std::string_view s,std::string_view pattern) {
    std::string t(pattern);std::sort(t.begin(),t.end());if(t!="abc")throw std::invalid_argument("expected permutation of abc");
    std::array<std::size_t,26> freq{};for(char c:s)++freq[word_factor_detail::lower(c)];
    std::string alphabet="abcdefghijklmnopqrstuvwxyz";
    if(pattern=="abc"&&freq[0]&&freq[1]&&freq[2])std::swap(alphabet[1],alphabet[2]);
    std::string out;out.reserve(s.size());for(char c:alphabet)out.append(freq[c-'a'],c);
    return out;
}
inline bool can_sort_factors_and_erase_to_word(std::string_view s,std::string_view t) {
    std::array<std::vector<std::size_t>,26> pos;std::array<std::size_t,26> head{};
    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::lower(s[i])].push_back(i);
    for(char a:t)(void)word_factor_detail::lower(a);
    for(char a:t){
        auto c=unsigned(a-'a');if(head[c]==pos[c].size())return false;auto index=pos[c][head[c]++];
        for(unsigned d=0;d<c;++d)while(head[d]<pos[d].size()&&pos[d][head[d]]<index)++head[d];
    }
    return true;
}
inline std::optional<std::string> absent_subsequence_with_digit_ranges(std::string_view s,std::string_view lo,std::string_view hi) {
    if(lo.size()!=hi.size())throw std::invalid_argument("unequal digit ranges");
    for(std::size_t i=0;i<lo.size();++i)if(word_factor_detail::digit(lo[i])>word_factor_detail::digit(hi[i]))throw std::invalid_argument("empty digit range");
    std::array<std::vector<std::size_t>,10> pos;
    for(std::size_t i=0;i<s.size();++i)pos[word_factor_detail::digit(s[i])].push_back(i);
    std::array<std::size_t,10> ptr{};std::size_t start=0;std::string w(lo);
    for(std::size_t i=0;i<w.size();++i){
        std::size_t far=0;for(int c=lo[i]-'0';c<=hi[i]-'0';++c){
            while(ptr[c]<pos[c].size()&&pos[c][ptr[c]]<start)++ptr[c];
            if(ptr[c]==pos[c].size()){w[i]=char(c+'0');return w;}
            if(pos[c][ptr[c]]>=far){far=pos[c][ptr[c]];w[i]=char(c+'0');}
        }
        start=far+1;
    }
    return {};
}
struct AlternatingTowerSplit {std::size_t moves,left_size;};
inline std::optional<AlternatingTowerSplit> nearest_alternating_tower_split(std::string_view a,std::string_view b) {
    std::string w(a);w.append(b.rbegin(),b.rend());std::optional<std::size_t> forced;
    for(std::size_t i=1;i<w.size();++i)if(w[i]==w[i-1]){
        if(forced)return {};
        forced=i;
    }
    auto k=forced.value_or(a.size());return AlternatingTowerSplit{k>a.size()?k-a.size():a.size()-k,k};
}
inline std::string lexicographically_mark_mirror_pairs(std::size_t width,std::span<const std::size_t> marks) {
    std::string result(width,'B');for(auto i:marks){
        if(i>=width)throw std::out_of_range("mirror slot");
        auto j=width-1-i;if(j<i)std::swap(i,j);result[result[i]=='B'?i:j]='A';
    }
    return result;
}
struct FrequentArithmeticStepWord {std::uint64_t count;std::string word;};
inline FrequentArithmeticStepWord most_frequent_arithmetic_step_word(std::string_view s) {
    word_factor_detail::small(s.size());std::array<std::uint64_t,26> freq{};std::array<std::array<std::uint64_t,26>,26> pairs{};
    for(char c:s){auto b=word_factor_detail::lower(c);for(unsigned a=0;a<26;++a)pairs[a][b]+=freq[a];++freq[b];}
    FrequentArithmeticStepWord best{0,{}};for(unsigned a=0;a<26;++a){
        if(freq[a]>best.count)best={freq[a],std::string(1,char('a'+a))};
        for(unsigned b=0;b<26;++b)if(pairs[a][b]>best.count)best={pairs[a][b],std::string{char('a'+a),char('a'+b)}};
    }
    return best;
}
class GappedFactorEmbeddingIndex {
    std::string s_;std::array<std::set<std::size_t>,256> loc_;
public:
    explicit GappedFactorEmbeddingIndex(std::string s):s_(std::move(s)){
        for(std::size_t i=0;i<s_.size();++i)loc_[static_cast<unsigned char>(s_[i])].insert(i);
    }
    void set(std::size_t i,char c){
        if(i>=s_.size())throw std::out_of_range("character");
        loc_[static_cast<unsigned char>(s_[i])].erase(i);s_[i]=c;loc_[static_cast<unsigned char>(c)].insert(i);
    }
    // Optional replacement of one endpoint: (position in original factor, position to use).
    std::optional<std::pair<std::size_t,std::size_t>> move_endpoint(std::size_t l,std::size_t r) const{
        if(l>r||r>s_.size())throw std::out_of_range("factor range");
        if(r-l<2)return {};
        auto first=*loc_[static_cast<unsigned char>(s_[l])].begin();if(first<l)return std::pair{l,first};
        auto last=*loc_[static_cast<unsigned char>(s_[r-1])].rbegin();if(last>=r)return std::pair{r-1,last};return {};
    }
};
inline std::optional<std::vector<std::size_t>> split_cv_cvc_syllables(std::string_view s,std::string_view vowels="ae",std::string_view consonants="bcd") {
    std::array<int,256> type{};for(unsigned char c:vowels)type[c]=1;
    for(unsigned char c:consonants){if(type[c]==1)throw std::invalid_argument("letter classes intersect");type[c]=2;}
    auto get=[&](std::size_t i){return type[static_cast<unsigned char>(s[i])];};
    std::size_t i=s.size();std::vector<std::size_t> ends;
    while(i){auto len=get(i-1)==1?2u:3u;if(i<len||get(i-len)!=2||get(i-len+1)!=1||(len==3&&get(i-1)!=2))return {};
        ends.push_back(i);i-=len;
    }
    std::reverse(ends.begin(),ends.end());return ends;
}
inline std::uint64_t count_repeatable_word_with_neutral_fill(std::string_view s,char neutral='a') {
    word_factor_detail::small(s.size());int n=int(s.size());std::vector<int> loc;
    for(int i=0;i<n;++i)if(s[i]!=neutral)loc.push_back(i);
    auto q=int(loc.size());if(!q)return n?std::uint64_t(n-1):0;
    auto tri=[](std::int64_t t)->std::int64_t{return t<0?0:(t+1)*(t+2)/2;};
    std::uint64_t ans=0;int left=loc.front(),right=n-1-loc.back();
    for(int k=1;k<=q;++k)if(q%k==0){
        auto a=loc.front(),len=loc[k-1]-a+1;auto core=s.substr(a,len);bool ok=true;int gap=left+right;
        for(int off=k;off<q;off+=k){int x=loc[off];if(loc[off+k-1]-x+1!=len||s.substr(x,len)!=core){ok=false;break;}
            gap=std::min(gap,x-loc[off-1]-1);
        }
        if(ok){std::int64_t g=gap;ans+=std::uint64_t(tri(g)-tri(g-left-1)-tri(g-right-1)+tri(g-left-right-2));}
    }
    return ans;
}
} // namespace eez::daily
