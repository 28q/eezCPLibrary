#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCollectionsAndParenthesisPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordCollectionsAndParenthesisPlans.hpp.html
#include "../math/PrimeCombinatorics.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::optional<std::string> second_word_block_permutation(const std::vector<std::string>& w){
    if(w.size()<2)return {};
    auto cmp=[&](std::size_t i,std::size_t j){auto& a=w[i];auto& b=w[j];
        for(std::size_t k=0;k<a.size()+b.size();++k){auto x=static_cast<unsigned char>(k<a.size()?a[k]:b[k-a.size()]);auto y=static_cast<unsigned char>(k<b.size()?b[k]:a[k-b.size()]);if(x!=y)return x<y?-1:1;}return 0;};
    std::vector<std::size_t> ids;std::size_t len=0;bool tie=false;for(std::size_t i=0;i<w.size();++i){if(w[i].size()>std::string().max_size()-len)throw std::length_error("concatenation size");len+=w[i].size();if(w[i].empty())tie=true;else ids.push_back(i);}
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return cmp(i,j)<0;});for(std::size_t i=1;i<ids.size();++i)if(!cmp(ids[i-1],ids[i]))tie=true;
    auto print=[&](std::size_t split){std::string out;out.reserve(len);for(std::size_t i=0;i<ids.size();++i){auto j=i;if(i==split)++j;else if(i&&i-1==split)--j;out+=w[ids[j]];}return out;};
    if(tie)return print(ids.size());
    auto m=ids.size();auto best=print(m-2);if(m>=3)best=std::min(best,print(m-3));return best;
}
inline std::optional<std::string> ranked_fixed_count_word_concatenation(const std::vector<std::string>& words,std::size_t k,
                                                                       std::uint64_t rank,std::size_t cell_cap=1'000'000){
    using U=std::uint64_t;if(!rank)throw std::invalid_argument("rank is one-based");
    if(!k)return rank==1?std::optional<std::string>{""}:std::nullopt;
    if(words.empty())return {};
    std::string flat;std::vector<std::size_t> first;std::vector<bool> end;
    for(auto& w:words){if(w.empty())throw std::invalid_argument("empty dictionary fragment");
        if(w.size()>cell_cap/k-flat.size())throw std::length_error("word selection table capacity");
        first.push_back(flat.size());flat+=w;end.resize(flat.size());end.back()=true;}
    U top=rank;auto add=[&](U a,U b){return b>=top-a?top:a+b;};auto mul=[&](U a,U b){return a&&b>top/a?top:a*b;};
    std::vector<U> power(k+1,1);for(std::size_t j=1;j<=k;++j)power[j]=mul(power[j-1],words.size());if(power[k]<rank)return {};
    auto span=flat.size();std::vector<U> dp(k*span),nx(dp),done(k+1);done[0]=1;std::string out;
    for(;;){if(done[k]>=rank)return out;rank-=done[k];
        std::array<U,256> counts{};for(std::size_t d=0;d<k;++d){
            if(done[d])for(auto j:first)dp[d*span+j]=add(dp[d*span+j],done[d]);
            for(std::size_t j=0;j<span;++j){auto c=static_cast<unsigned char>(flat[j]);counts[c]=add(counts[c],mul(dp[d*span+j],power[k-1-d]));}}
        std::size_t c=0;while(c<256&&rank>counts[c])rank-=counts[c++];if(c==256)throw std::logic_error("lexical partition");
        out+=static_cast<char>(c);std::fill(done.begin(),done.end(),0);std::fill(nx.begin(),nx.end(),0);
        for(std::size_t d=0;d<k;++d)for(std::size_t j=0;j<span;++j)if(static_cast<unsigned char>(flat[j])==c){auto weight=dp[d*span+j];
            if(end[j])done[d+1]=add(done[d+1],weight);else nx[d*span+j+1]=weight;}
        dp.swap(nx);}
}
struct MaximumBracketDistance {std::uint64_t score;std::string brackets;};
inline MaximumBracketDistance maximize_matched_value_difference(const std::vector<std::int64_t>& values){
    auto n=values.size();if(n%2)throw std::invalid_argument("even number of weights required");
    std::vector<std::size_t> ids(n),st;std::iota(ids.begin(),ids.end(),0);std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]<values[j]:i<j;});
    std::vector<bool> high(n);for(std::size_t j=n/2;j<n;++j)high[ids[j]]=true;
    std::string br(n,'(');std::uint64_t score=0;for(std::size_t i=0;i<n;++i){
        if(!st.empty()&&high[st.back()]!=high[i]){auto j=st.back();st.pop_back();br[i]=')';using U=std::uint64_t;
            U delta=U(std::max(values[i],values[j]))-U(std::min(values[i],values[j]));if(score>std::numeric_limits<U>::max()-delta)throw std::overflow_error("pair score");score+=delta;}
        else st.push_back(i);}
    return {score,std::move(br)};
}
inline std::uint64_t count_palindrome_window_free_permutations(std::string s,std::size_t k,std::size_t max_nodes=20'000'000){
    if(!k)throw std::invalid_argument("positive window length");
    if(k==1)return s.empty()?1:0;
    if(s.size()>63)throw std::length_error("permutation witness depth limit");
    std::sort(s.begin(),s.end());std::vector<bool> used(s.size());std::string w;w.reserve(s.size());std::uint64_t ans=0;
    auto search=[&](auto&& go)->void{if(!max_nodes)throw std::length_error("permutation search work limit");--max_nodes;
        if(w.size()==s.size()){if(ans==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error("permutation count");++ans;return;}
        for(std::size_t j=0;j<s.size();++j)if(!used[j]&&(!j||s[j]!=s[j-1]||used[j-1])){
            w+=s[j];bool bad=w.size()>=k;if(bad)for(std::size_t p=0;p<k/2;++p)if(w[w.size()-k+p]!=w[w.size()-1-p]){bad=false;break;}
            if(!bad){used[j]=true;go(go);used[j]=false;}w.pop_back();}};
    search(search);return ans;
}
struct ConsecutiveDigitHalves {std::uint64_t substrings;std::uint32_t subsequences_mod;};
inline ConsecutiveDigitHalves equal_halves_with_successor_digit(std::string_view s,std::uint32_t prime=998244353){
    if(s.size()>=prime||s.find_first_not_of("0123456789")!=s.npos)throw std::invalid_argument("digits and length below the prime required");
    PrimeCombinatorics cb(prime,static_cast<std::uint32_t>(s.size()));std::array<std::uint32_t,10> pre{},suf{};for(char c:s)++suf[c-'0'];
    std::uint64_t ways=0,intervals=0;for(char c:s){auto d=c-'0';--suf[d];if(d<9){auto a=pre[d],b=suf[d+1];ways=(ways+cb.choose(a+b,a+1))%prime;}++pre[d];}
    std::size_t prev=0;int old=-2;for(std::size_t l=0;l<s.size();){auto r=l+1;while(r<s.size()&&s[r]==s[l])++r;int d=s[l]-'0';
        if(d==old+1)intervals+=std::min(prev,r-l);
        prev=r-l;old=d;l=r;}
    return {intervals,static_cast<std::uint32_t>(ways)};
}
inline std::string greatest_after_mandatory_decimal_writes(std::string s,std::string_view digits){
    if(s.find_first_not_of("0123456789")!=s.npos||digits.find_first_not_of("0123456789")!=digits.npos||(!digits.empty()&&s.empty()))throw std::invalid_argument("invalid digit sequence");
    if(digits.empty())return s;
    std::array<std::size_t,10> supply{};for(char d:digits)++supply[d-'0'];
    int best=9;for(char& c:s){while(best>=0&&!supply[best])--best;if(best>c-'0'){c=char('0'+best);--supply[best];}}
    if(s.find(digits.back())==s.npos)s.back()=digits.back();
    return s;
}
class BinaryPrefixCoverSubsetCounter {
    using U=std::uint64_t;struct Node{std::array<std::size_t,2> next{};U cover=0,all=1,below=1;};
    std::uint32_t mod_;std::vector<Node> nodes_{1};char a_,b_;
public:
    explicit BinaryPrefixCoverSubsetCounter(std::uint32_t mod=998244353,char a='A',char b='B'):mod_(mod),a_(a),b_(b){if(!mod||a==b)throw std::invalid_argument("distinct binary alphabet and positive modulus required");}
    std::uint32_t count()const{return static_cast<std::uint32_t>(nodes_[0].cover);}
    std::uint32_t add(std::string_view s){
        for(char c:s)if(c!=a_&&c!=b_)throw std::invalid_argument("symbol outside binary alphabet");
        std::vector<std::size_t> chain{0};std::size_t v=0;for(char c:s){auto k=c==b_;auto u=nodes_[v].next[k];
            if(!u){u=nodes_.size();nodes_.emplace_back();nodes_[v].next[k]=u;}chain.push_back(v=u);}
        for(auto j=chain.size();j-- >0;){auto& a=nodes_[chain[j]];a.all=a.all*2%mod_;if(j+1<chain.size())a.below=a.below*2%mod_;
            auto x=a.next[0],y=a.next[1];U children=x&&y?nodes_[x].cover*nodes_[y].cover%mod_:0;
            a.cover=(a.all+mod_-a.below+children)%mod_;}
        return count();
    }
};
struct RepairDyckBySwapOrFlip {std::uint64_t cost;std::vector<std::pair<std::size_t,std::size_t>> swaps;std::vector<std::size_t> flips;std::string word;};
inline std::optional<RepairDyckBySwapOrFlip> cheapest_dyck_by_swaps_or_flips(std::string s,std::uint32_t swap_cost,std::uint32_t flip_cost){
    if(s.find_first_not_of("()")!=s.npos)throw std::invalid_argument("bracket text required");
    if(s.size()%2)return {};
    std::vector<std::size_t> clos,opens;for(std::size_t i=0;i<s.size();++i){if(s[i]=='(')opens.push_back(i);else if(!opens.empty())opens.pop_back();else clos.push_back(i);}
    clos.resize((clos.size()+1)/2);std::reverse(opens.begin(),opens.end());opens.resize((opens.size()+1)/2);
    RepairDyckBySwapOrFlip out{};const auto pairs=swap_cost<2*std::uint64_t(flip_cost)?std::min(clos.size(),opens.size()):0;
    auto pay=[&](std::uint64_t x){if(out.cost>std::numeric_limits<std::uint64_t>::max()-x)throw std::overflow_error("repair cost");out.cost+=x;};
    for(std::size_t i=0;i<pairs;++i){out.swaps.emplace_back(clos[i],opens[i]);pay(swap_cost);std::swap(s[clos[i]],s[opens[i]]);}
    for(auto* v:{&clos,&opens})for(std::size_t i=pairs;i<v->size();++i){auto j=(*v)[i];out.flips.push_back(j);pay(flip_cost);s[j]=s[j]=='('?')':'(';}
    out.word=std::move(s);return out;
}
struct BinarySwapMedian {std::uint64_t total;std::string center;};
inline std::optional<BinarySwapMedian> median_for_adjacent_binary_swaps(const std::vector<std::string>& words){
    if(words.empty())return BinarySwapMedian{0,{}};
    std::size_t n=words.front().size();std::vector<std::vector<std::size_t>> pos;for(auto& w:words){
        if(w.find_first_not_of("01")!=w.npos)throw std::invalid_argument("binary word required");
        if(w.size()!=n)return {};
        std::vector<std::size_t> p;for(std::size_t i=0;i<n;++i)if(w[i]=='1')p.push_back(i);
        if(!pos.empty()&&p.size()!=pos.front().size())return {};
        pos.push_back(std::move(p));}
    std::string center(n,'0');std::uint64_t cost=0;std::vector<std::size_t> v(words.size());for(std::size_t j=0;j<pos.front().size();++j){
        for(std::size_t i=0;i<v.size();++i)v[i]=pos[i][j];
        std::sort(v.begin(),v.end());auto m=v[(v.size()-1)/2];center[m]='1';
        for(auto x:v){auto t=std::max(x,m)-std::min(x,m);if(t>std::numeric_limits<std::uint64_t>::max()-cost)throw std::overflow_error("median distance");cost+=t;}}
    return BinarySwapMedian{cost,std::move(center)};
}
class SlashBalancedSubsequenceIndex {
    std::vector<std::size_t> ones_,twos_,slashes_;
public:
    explicit SlashBalancedSubsequenceIndex(std::string_view s):ones_(s.size()+1),twos_(s.size()+1){
        for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='1'&&c!='2'&&c!='/')throw std::invalid_argument("1/2/slash required");
            ones_[i+1]=ones_[i]+(c=='1');twos_[i+1]=twos_[i]+(c=='2');if(c=='/')slashes_.push_back(i);}}
    std::size_t longest(std::size_t l,std::size_t r)const{
        if(l>r||r>=ones_.size())throw std::out_of_range("slash interval");
        auto a=std::lower_bound(slashes_.begin(),slashes_.end(),l),b=std::lower_bound(a,slashes_.end(),r);
        if(a==b)return 0;
        auto lower=[&](auto j){return ones_[j]-ones_[l];};auto upper=[&](auto j){return twos_[r]-twos_[j+1];};
        auto mid=std::partition_point(a,b,[&](auto j){return lower(j)<upper(j);});
        std::size_t best=0;if(mid!=b)best=std::min(lower(*mid),upper(*mid));if(mid!=a){--mid;best=std::max(best,std::min(lower(*mid),upper(*mid)));}
        return 2*best+1;
    }
};
}
