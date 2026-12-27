#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSplicesAndWindowCovers.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordSplicesAndWindowCovers.hpp.html
#include "ZAlgorithm.hpp"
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
inline std::array<std::uint64_t,26> run_profile_after_gap_insertions(const std::vector<std::string>& layers){
    using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();
    std::array<U,26> old{};std::array<bool,26> huge{};
    for(auto& s:layers){if(s.empty())continue;std::array<U,26> cur{};std::array<bool,26> big{};U run=0;char last=' ';
        for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase layer");run=c==last?run+1:1;last=c;cur[c-'a']=std::max(cur[c-'a'],run);}
        std::size_t head=0;while(head<s.size()&&s[head]==s.front())++head;
        for(int c=0;c<26;++c)if(old[c]){if(head==s.size()&&c==s.front()-'a'){
                U a=old[c],m=s.size();big[c]=huge[c]||a>(lim-m)/(m+1);cur[c]=big[c]?lim:a*(m+1)+m;
            }else{U x=(c==s.front()-'a'?head:0),y=(c==s.back()-'a'?run:0);
                if(x==lim||y>lim-1-x){big[c]=true;cur[c]=lim;}else cur[c]=std::max(cur[c],x+1+y);}}
        old=cur;huge=big;}
    if(std::find(huge.begin(),huge.end(),true)!=huge.end())throw std::overflow_error("final longest run");
    return old;
}
inline std::optional<std::size_t> split_for_two_extracted_subsequences(std::string_view s,std::string_view t){
    if(t.size()>s.size())return {};
    for(std::size_t h=0;h<=t.size();++h){auto none=t.npos;std::vector<std::size_t> dp(h+1,none);dp[0]=h;
        for(char c:s){auto next=dp;for(std::size_t i=0;i<=h;++i)if(dp[i]!=none){auto update=[&](std::size_t x,std::size_t y){if(next[x]==none||next[x]<y)next[x]=y;};
                if(i<h&&t[i]==c)update(i+1,dp[i]);
                if(dp[i]<t.size()&&t[dp[i]]==c)update(i,dp[i]+1);}
            dp=std::move(next);}
        if(dp[h]==t.size())return h;}return {};
}
class IrreducibleAnagramIndex {
    std::string s_;std::vector<std::size_t> change_,third_;
public:
    explicit IrreducibleAnagramIndex(std::string_view s):s_(s),change_(s.size()+1,s.size()),third_(s.size()){
        auto n=s.size();for(auto i=n;i-- >0;)change_[i]=(i+1<n&&s[i]!=s[i+1]?i+1:change_[i+1]);
        std::array<std::size_t,256> cnt{};std::size_t distinct=0,r=0;
        for(std::size_t l=0;l<n;++l){while(r<n){auto c=static_cast<unsigned char>(s[r]);if(!cnt[c]&&distinct==2)break;
                if(!cnt[c]++)++distinct;
                ++r;}third_[l]=r;auto c=static_cast<unsigned char>(s[l]);if(!--cnt[c])--distinct;}}
    using Swaps=std::vector<std::pair<std::size_t,std::size_t>>;
    std::optional<Swaps> swaps(std::size_t l,std::size_t r)const{
        if(l>r||r>s_.size())throw std::out_of_range("word interval");
        if(r-l<=1)return Swaps{};
        if(s_[l]!=s_[r-1])return Swaps{{l,r-1}};
        if(third_[l]>=r)return {};
        return Swaps{{l,third_[l]},{change_[l],r-1}};}
};
inline std::optional<std::string> anagram_without_equal_proper_prefix_bags(std::string s){
    auto plan=IrreducibleAnagramIndex(s).swaps(0,s.size());if(!plan)return {};
    for(auto [i,j]:*plan)std::swap(s[i],s[j]);
    return s;
}
struct EndpointDigitAgreement {std::size_t cost;std::string word;};
inline EndpointDigitAgreement minimize_endpoint_digit_agreement(std::string_view l,std::string_view r){
    if(l.size()!=r.size()||l>r||l.find_first_not_of("0123456789")!=l.npos||r.find_first_not_of("0123456789")!=r.npos)throw std::invalid_argument("invalid equal-width decimal interval");
    std::vector<std::array<char,4>> pick(l.size());std::array<std::size_t,4> dp{};
    for(auto i=l.size();i-- >0;){auto tail=dp;for(unsigned f=0;f<4;++f){dp[f]=std::numeric_limits<std::size_t>::max();int a=f&1?l[i]-'0':0,b=f&2?r[i]-'0':9;
            for(int d=a;d<=b;++d){char c=char('0'+d);auto next=f&((c==l[i]?1u:0u)|(c==r[i]?2u:0u));
                if(tail[next]==std::numeric_limits<std::size_t>::max())continue;
                auto cost=tail[next]+(c==l[i])+(c==r[i]);if(cost<dp[f]){dp[f]=cost;pick[i][f]=c;}}}}
    std::string w;unsigned f=3;for(std::size_t i=0;i<l.size();++i){char c=pick[i][f];w+=c;f&=(c==l[i]?1u:0u)|(c==r[i]?2u:0u);}return {dp[3],std::move(w)};
}
inline std::optional<std::size_t> longest_equal_decimal_merge_result(std::string_view a,std::string_view b){
    auto prefixes=[](std::string_view s){std::vector<unsigned> p;unsigned sum=0;for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument("decimal digits");
            sum=(sum+unsigned(c-'0'))%10;p.push_back(sum);}return p;};
    auto x=prefixes(a),y=prefixes(b);if(x.empty()||y.empty())return x.size()==y.size()?std::optional<std::size_t>{0}:std::nullopt;
    if(x.back()!=y.back())return {};
    x.pop_back();y.pop_back();if(x.size()<y.size())x.swap(y);auto z=y.size()/64+(y.size()%64!=0);
    using U=std::uint64_t;std::array<std::vector<U>,10> mask;for(auto& v:mask)v.resize(z);
    for(std::size_t i=0;i<y.size();++i)mask[y[i]][i/64]|=U{1}<<(i%64);
    std::vector<U> row(z);for(auto c:x){U shift=1,borrow=0;for(std::size_t w=0;w<z;++w){U old=row[w],bits=old|mask[c][w],v=(old<<1)|shift;
            shift=old>>63;U delta=bits-v-borrow;borrow=(bits<v)||(bits==v&&borrow);row[w]=bits&~delta;}}
    std::size_t ans=1;for(auto w:row)ans+=std::popcount(w);return ans;
}
struct LexMinimaxBagDistribution {std::vector<std::string> words;std::string maximum;};
inline std::optional<LexMinimaxBagDistribution> minimize_largest_distributed_word(std::string s,std::size_t k){
    if(!k)return s.empty()?std::optional<LexMinimaxBagDistribution>{LexMinimaxBagDistribution{}}:std::nullopt;
    if(k>s.size())return {};
    auto less=[](char x,char y){return static_cast<unsigned char>(x)<static_cast<unsigned char>(y);};std::sort(s.begin(),s.end(),less);
    std::vector<std::string> w(k);for(std::size_t i=0;i<k;++i)w[i]+=s[i];
    if(k<s.size()){if(s.front()!=s[k-1]||s[k]!=s.back())w.front().append(s,k,s.npos);
        else for(std::size_t i=k;i<s.size();++i)w[(i-k)%k]+=s[i];}
    auto maximum=*std::max_element(w.begin(),w.end());return LexMinimaxBagDistribution{std::move(w),std::move(maximum)};
}
inline std::uint32_t decimal_bounded_piece_partitions(std::string_view s,std::string_view low,std::string_view high,std::uint32_t mod=998244353){
    if(!mod||low.empty()||high.empty()||(low.size()>1&&low[0]=='0')||(high.size()>1&&high[0]=='0')||low.size()>high.size()||(low.size()==high.size()&&low>high))throw std::invalid_argument("invalid bounds");
    for(auto v:{s,low,high})if(v.find_first_not_of("0123456789")!=v.npos)throw std::invalid_argument("decimal digits");
    auto z=[&](std::string_view t){auto w=std::string(t)+"#"+std::string(s);return z_algorithm(w);};auto zl=z(low),zh=z(high);auto n=s.size();
    auto cmp=[&](std::size_t i,std::string_view t,const std::vector<std::size_t>& a){auto h=a[t.size()+1+i];return h==t.size()?0:int(s[i+h])-int(t[h]);};
    std::vector<std::uint32_t> suf(n+2);suf[n]=1%mod;
    for(auto i=n;i-- >0;){std::uint32_t value=0;
        if(s[i]=='0'){if(low=="0")value=std::uint32_t((std::uint64_t(suf[i+1])+mod-suf[i+2])%mod);}
        else if(n-i>=low.size()){auto lo=low.size()+(cmp(i,low,zl)<0),hi=std::min(n-i,high.size());
            if(hi==high.size()&&cmp(i,high,zh)>0)--hi;
            if(lo<=hi)value=std::uint32_t((std::uint64_t(suf[i+lo])+mod-suf[i+hi+1])%mod);}
        suf[i]=std::uint32_t((std::uint64_t(suf[i+1])+value)%mod);}
    return std::uint32_t((std::uint64_t(suf[0])+mod-suf[1])%mod);
}
struct LexWindowHittingBag {std::string sorted_word;std::vector<std::size_t> selected;};
inline LexWindowHittingBag least_sorted_window_hitting_bag(std::string_view s,std::size_t m){
    if(!m)throw std::invalid_argument("positive window width");
    if(m>s.size())return {};
    auto passes=[&](int c){std::size_t gap=0;for(unsigned char v:s){if(v<=c)gap=0;else if(++gap==m)return false;}return true;};
    int lo=0,hi=255;while(lo<hi){int c=(lo+hi)/2;if(passes(c))hi=c;else lo=c+1;}
    std::vector<bool> take(s.size());std::size_t last=0,eq=0;
    for(std::size_t i=0;i<s.size();++i){int x=static_cast<unsigned char>(s[i]);if(x<lo){last=i+1;take[i]=true;}if(x==lo)eq=i+1;
        if(i+1-last==m){take[eq-1]=true;last=eq;}}
    std::array<std::size_t,256> counts{};LexWindowHittingBag out;for(std::size_t i=0;i<s.size();++i)if(take[i]){++counts[static_cast<unsigned char>(s[i])];out.selected.push_back(i);}
    for(std::size_t c=0;c<256;++c)out.sorted_word.append(counts[c],static_cast<char>(c));
    return out;
}
struct AlternatingOccurrenceFill {std::size_t writes;std::vector<std::size_t> starts;};
inline AlternatingOccurrenceFill maximum_alternating_word_packing(std::string_view s,std::size_t m){
    if(!m)throw std::invalid_argument("positive literal width");
    auto n=s.size();std::vector<std::size_t> holes(n+1);
    std::array<std::size_t,2> last_bad{};using P=std::pair<std::size_t,std::size_t>;std::vector<P> dp(n+1);std::vector<bool> chosen(n+1);
    for(std::size_t r=1;r<=n;++r){char c=s[r-1];if(c!='a'&&c!='b'&&c!='?')throw std::invalid_argument("expected ab?");
        holes[r]=holes[r-1]+(c=='?');for(unsigned parity=0;parity<2;++parity)if(c!='?'&&c!=char('a'+(((r-1)%2)^parity)))last_bad[parity]=r;
        dp[r]=dp[r-1];if(r>=m){auto l=r-m;if(last_bad[l%2]<=l){auto [cnt,cost]=dp[l];auto w=cost+(holes[r]-holes[l]);
                if(cnt+1>dp[r].first||(cnt+1==dp[r].first&&w<dp[r].second)){dp[r]={cnt+1,w};chosen[r]=true;}}}}
    AlternatingOccurrenceFill out{dp[n].second,{}};for(auto r=n;r;){if(chosen[r]){r-=m;out.starts.push_back(r);}else --r;}
    std::reverse(out.starts.begin(),out.starts.end());return out;
}
struct TernaryBalancingInsertions {std::vector<std::pair<std::size_t,char>> writes;};
inline std::optional<TernaryBalancingInsertions> equalize_by_insert_missing_third(std::string_view s,std::string_view alphabet="LIT"){
    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw std::invalid_argument("three distinct letters");
    std::array<std::size_t,3> cnt{};for(char c:s){auto i=alphabet.find(c);if(i==alphabet.npos)throw std::invalid_argument("letter outside alphabet");++cnt[i];}
    TernaryBalancingInsertions plan;if(cnt[0]==cnt[1]&&cnt[1]==cnt[2])return plan;
    auto z=std::size_t(std::min_element(cnt.begin(),cnt.end())-cnt.begin());std::size_t i=0,x=0,y=0;
    auto choose=[&](bool exclude){for(i=0;i+1<s.size();++i){x=alphabet.find(s[i]);y=alphabet.find(s[i+1]);
        if(x!=y&&(!exclude||(x!=z&&y!=z)))return true;}return false;};
    if(!choose(true)){if(!choose(false))return {};auto other=3-x-y;plan.writes.emplace_back(i+1,alphabet[other]);++cnt[other];
        if(x==z){++i;x=other;}else y=other;}
    auto addx=cnt[y]-cnt[z],addy=cnt[x]-cnt[z];
    for(std::size_t j=0;j<addx;++j){plan.writes.emplace_back(i+1,alphabet[z]);plan.writes.emplace_back(i+2,alphabet[x]);i+=2;}
    for(std::size_t j=0;j<addy;++j){plan.writes.emplace_back(i+1,alphabet[z]);plan.writes.emplace_back(i+1,alphabet[y]);}
    return plan;
}
}
