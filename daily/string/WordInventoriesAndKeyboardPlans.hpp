#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordInventoriesAndKeyboardPlans.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordInventoriesAndKeyboardPlans.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace eez::daily {
struct MinimalSymbolNumeral { unsigned base; std::vector<unsigned> digits; std::optional<std::uint64_t> value; };
inline MinimalSymbolNumeral minimal_injective_symbol_numeral(std::string_view s) {
    if(s.empty())throw std::invalid_argument("empty numeral");
    std::array<int,256> table;table.fill(-1);unsigned seen=0;MinimalSymbolNumeral r{2,{},{0}};
    for(unsigned char c:s){if(table[c]<0){table[c]=seen==0?1:(seen==1?0:int(seen));++seen;}r.digits.push_back(unsigned(table[c]));}
    r.base=std::max(2u,seen);for(auto x:r.digits){if(*r.value>(std::numeric_limits<std::uint64_t>::max()-x)/r.base){r.value.reset();break;}*r.value=*r.value*r.base+x;}return r;
}
class PositionClassDictionary {
    std::size_t n_,d_; std::vector<std::array<std::vector<std::uint64_t>,26>> bits_;
public:
    PositionClassDictionary(std::size_t n,const std::vector<std::string>& words):n_(n),d_(words.size()),bits_(n){
        for(auto& a:bits_)for(auto&v:a)v.resize((d_+63)/64);
        for(std::size_t i=0;i<d_;++i){if(words[i].size()!=n_)throw std::invalid_argument("word width");for(std::size_t j=0;j<n_;++j){char c=words[i][j];if(c<'a'||c>'z')throw std::invalid_argument("alphabet");bits_[j][c-'a'][i/64]|=std::uint64_t(1)<<(i%64);}}
    }
    std::size_t count(std::string_view p)const{
        std::vector<std::uint64_t> live((d_+63)/64,~std::uint64_t(0));
        if(d_%64)live.back()=(std::uint64_t(1)<<(d_%64))-1;
        std::size_t i=0,j=0;
        while(i<p.size()){if(j==n_)throw std::invalid_argument("pattern width");std::uint32_t mask=0;
            auto one=[&]{char c=p[i++];if(c<'a'||c>'z')throw std::invalid_argument("pattern letter");mask|=1u<<(c-'a');};
            if(p[i]=='('){++i;while(i<p.size()&&p[i]!=')')one();if(!mask||i==p.size())throw std::invalid_argument("unclosed or empty class");++i;}else one();
            for(std::size_t b=0;b<live.size();++b){std::uint64_t u=0;for(int c=0;c<26;++c)if(mask>>c&1)u|=bits_[j][c][b];live[b]&=u;}++j;
        }
        if(j!=n_)throw std::invalid_argument("pattern width");
        std::size_t ans=0;for(auto b:live)while(b){b&=b-1;++ans;}return ans;
    }
};
struct CommonRunEditPlan { std::string target; std::uint64_t moves; };
inline std::optional<CommonRunEditPlan> equalize_words_by_neighbor_replication(const std::vector<std::string>& w){
    if(w.empty())return CommonRunEditPlan{"",0};
    std::string skeleton;std::vector<std::vector<std::size_t>> lengths;
    for(std::size_t t=0;t<w.size();++t){std::size_t j=0;for(std::size_t i=0;i<w[t].size();){auto k=i+1;while(k<w[t].size()&&w[t][k]==w[t][i])++k;
        if(!t){skeleton+=w[t][i];lengths.emplace_back();}if(j>=skeleton.size()||skeleton[j]!=w[t][i])return std::nullopt;lengths[j++].push_back(k-i);i=k;}if(j!=skeleton.size())return std::nullopt;}
    CommonRunEditPlan r{"",0};for(std::size_t j=0;j<lengths.size();++j){auto&v=lengths[j];std::sort(v.begin(),v.end());auto m=v[v.size()/2];r.target.append(m,skeleton[j]);for(auto a:v)r.moves+=a>m?a-m:m-a;}return r;
}
struct RandomKeyboardOccurrences { std::size_t maximum;long double expected; };
inline RandomKeyboardOccurrences random_keyboard_word_occurrences(std::string_view keys,std::string_view word,std::size_t strokes){
    if(keys.empty()||word.empty())throw std::invalid_argument("empty keyboard or target");
    if(strokes<word.size())return {0,0};
    std::array<std::size_t,256> f{};for(unsigned char c:keys)++f[c];
    long double pr=1;for(unsigned char c:word){if(!f[c])return {0,0};pr*=static_cast<long double>(f[c])/keys.size();}
    std::vector<std::size_t> pi(word.size());for(std::size_t i=1;i<word.size();++i){auto k=pi[i-1];while(k&&word[k]!=word[i])k=pi[k-1];if(word[k]==word[i])++k;pi[i]=k;}
    return {1+(strokes-word.size())/(word.size()-pi.back()),(strokes-word.size()+1)*pr};
}
inline std::optional<std::string> beat_all_periodic_rps_words(const std::vector<std::string>& words){
    std::vector<std::size_t> live;for(std::size_t j=0;j<words.size();++j){if(words[j].empty()||words[j].find_first_not_of("RPS")!=std::string::npos)throw std::invalid_argument("RPS word");live.push_back(j);}
    std::string out;auto win=[](char a,char b){return (a=='R'&&b=='S')||(a=='S'&&b=='P')||(a=='P'&&b=='R');};
    while(!live.empty()){bool ok=false;std::vector<std::size_t> rest;for(char a:std::string_view("RPS")){
        bool legal=true;rest.clear();for(auto j:live){char b=words[j][out.size()%words[j].size()];if(win(b,a)){legal=false;break;}if(a==b)rest.push_back(j);}
        if(legal&&rest.size()<live.size()){out+=a;live.swap(rest);ok=true;break;}}
        if(!ok)return std::nullopt;
    }return out;
}
inline std::string wrap_digits_at_prescribed_depths(std::string_view s){
    std::string r;int h=0;for(char c:s){if(c<'0'||c>'9')throw std::invalid_argument("nondecimal");int k=c-'0';if(h<k)r.append(k-h,'(');else r.append(h-k,')');r+=c;h=k;}r.append(h,')');return r;
}
inline std::string next_consecutive_decimal_concatenation(std::uint64_t y){
    auto ys=std::to_string(y);std::string best(42,'9');auto less=[](const std::string&a,const std::string&b){return a.size()!=b.size()?a.size()<b.size():a<b;};
    auto make=[](std::uint64_t n,unsigned k){std::string s;for(unsigned i=0;i<k;++i)s+=std::to_string(n+i);return s;};
    for(unsigned k=2;k<=21;++k){std::uint64_t lo=1,hi=10000000000ULL;while(lo<hi){auto mid=lo+(hi-lo)/2;if(less(ys,make(mid,k)))hi=mid;else lo=mid+1;}auto cand=make(lo,k);if(less(ys,cand)&&less(cand,best))best=std::move(cand);}
    return best;
}
inline std::uint64_t count_neighbor_copy_words(std::string_view s,std::uint32_t mod=1000000007){
    if(!mod)throw std::invalid_argument("zero modulus");
    std::uint64_t r=1%mod;for(std::size_t i=0;i<s.size();++i){unsigned n=1;if(i&&s[i-1]!=s[i])++n;if(i+1<s.size()&&s[i+1]!=s[i]&&(!i||s[i+1]!=s[i-1]))++n;r=r*n%mod;}return r;
}
inline std::uint64_t maximum_grouped_prefix_score(const std::vector<std::string>& words,std::size_t group_size){
    if(!group_size)throw std::invalid_argument("group size");
    struct Node { std::map<unsigned char,std::size_t> next;std::size_t freq=0; };
    std::vector<Node> tr(1);std::uint64_t ans=0;for(auto&s:words){std::size_t u=0;for(unsigned char c:s){auto [it,ok]=tr[u].next.emplace(c,tr.size());auto v=it->second;if(ok)tr.emplace_back();u=v;++tr[u].freq;}}
    for(std::size_t i=1;i<tr.size();++i)ans+=tr[i].freq/group_size;
    return ans;
}
inline std::optional<std::uint64_t> minimum_duplicate_touchbar_distance(const std::vector<int>& keys,const std::vector<int>& target){
    if(target.empty())return 0;
    if(keys.size()>std::size_t(std::numeric_limits<int>::max())||target.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("touchbar index");
    std::map<int,std::vector<int>> pos;for(std::size_t i=0;i<keys.size();++i)pos[keys[i]].push_back(int(i));
    auto it=pos.find(target[0]);if(it==pos.end())return std::nullopt;auto prev=&it->second;std::vector<std::int64_t>d(prev->size(),0);constexpr auto inf=std::numeric_limits<std::int64_t>::max()/2;
    for(std::size_t i=1;i<target.size();++i){if(target[i]==target[i-1])continue;auto jt=pos.find(target[i]);if(jt==pos.end())return std::nullopt;auto&cur=jt->second;std::vector<std::int64_t> nd(cur.size(),inf);std::size_t p=0;auto v=inf;
        for(std::size_t j=0;j<cur.size();++j){while(p<prev->size()&&(*prev)[p]<=cur[j]){v=std::min(v,d[p]-(*prev)[p]);++p;}if(v<inf)nd[j]=v+cur[j];}
        p=prev->size();v=inf;for(std::size_t j=cur.size();j-->0;){while(p&&(*prev)[p-1]>=cur[j]){--p;v=std::min(v,d[p]+(*prev)[p]);}if(v<inf)nd[j]=std::min(nd[j],v-cur[j]);}prev=&cur;d.swap(nd);
    }return static_cast<std::uint64_t>(*std::min_element(d.begin(),d.end()));
}
}
