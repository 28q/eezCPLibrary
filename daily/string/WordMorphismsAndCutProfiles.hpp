#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordMorphismsAndCutProfiles.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordMorphismsAndCutProfiles.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <iterator>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
inline std::optional<std::string> largest_divisible_decimal_palindrome(int n,int k){
    if(n<1||n>1000000||k<1||k>100000)throw std::invalid_argument("palindrome digit count or modulus");
    int h=(n+1)/2;
    if(std::int64_t(h+1)*k>16000000)throw std::length_error("palindrome remainder table limit");
    std::vector<int> p(n,1%k),weight(h);for(int i=1;i<n;++i)p[i]=(10*p[i-1])%k;
    for(int i=0;i<h;++i)weight[i]=(p[n-1-i]+(i==n-1-i?0:p[i]))%k;
    std::vector<unsigned char> ok(std::size_t(h+1)*k);
    auto index=[&](int i,int rem){return std::size_t(i)*k+rem;};
    ok[index(h,0)]=1;
    for(int i=h-1;i>=0;--i){
        for(int r=0;r<k;++r)if(ok[index(i+1,r)]){
            for(int digit=int(i==0);digit<=9;++digit)ok[index(i,(r+digit*weight[i])%k)]=1;
        }
    }
    if(!ok[0])return std::nullopt;
    std::string result(n,'0');int need=0;
    for(int i=0;i<h;++i){
        for(int digit=9;digit>=int(i==0);--digit){
            int rem=(need+k-digit*weight[i]%k)%k;
            if(ok[index(i+1,rem)]){result[i]=result[n-1-i]=char('0'+digit);need=rem;break;}
        }
    }
    return result;
}

inline std::array<std::uint32_t,26> cyclic_successor_expansion_histogram(std::string_view s,std::uint64_t rounds,const std::array<unsigned,26>& widths,std::uint32_t mod=1000000007){
    using V=std::array<std::uint32_t,26>;using M=std::array<V,26>;using U=std::uint64_t;if(!mod)throw std::invalid_argument("positive modulus");
    M power{};for(unsigned i=0;i<26;++i){if(widths[i]>26)throw std::invalid_argument("cyclic width <= 26");for(unsigned j=1;j<=widths[i];++j)power[i][(i+j)%26]=1%mod;}
    V count{};for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument("lowercase text");auto& n=count[c-'a'];n=n+U{1}==mod?0:n+1;}
    auto apply=[&](const V& v,const M& m){V x{};for(int i=0;i<26;++i)if(v[i])for(int j=0;j<26;++j)x[j]=std::uint32_t((U(v[i])*m[i][j]+x[j])%mod);return x;};
    for(;rounds;rounds/=2){if(rounds%2)count=apply(count,power);if(rounds>1){M next{};for(int i=0;i<26;++i)next[i]=apply(power[i],power);power=next;}}return count;
}
inline std::vector<std::pair<std::size_t,std::size_t>> pack_same_ends_with_length_floor(std::string_view s,std::size_t k=4){
    if(!k)throw std::invalid_argument("positive length");
    std::array<std::size_t,256> last;last.fill(s.npos);std::vector<std::pair<std::size_t,std::size_t>> out;std::size_t from=0;
    for(std::size_t r=1;r<=s.size();++r){if(r-from<k)continue;auto l=r-k;last[static_cast<unsigned char>(s[l])]=l;auto p=last[static_cast<unsigned char>(s[r-1])];
        if(p!=s.npos&&p>=from){out.emplace_back(p,r);from=r;}}return out;
}
struct SegmentReplaceSwapReversePlan {std::size_t cost;struct Part{std::size_t first,last;bool reverse;};std::vector<Part> parts;};
inline std::optional<SegmentReplaceSwapReversePlan> minimize_segment_replace_swap_reverse(std::string_view s,std::string_view t){
    if(s.size()!=t.size())return {};
    for(auto w:{s,t})if(w.find_first_not_of("abcdefghijklmnopqrstuvwxyz")!=w.npos)throw std::invalid_argument("lowercase words");
    auto n=s.size();std::vector<std::size_t> dp(n+1,n+1),prev(n+1);std::vector<bool> rev(n+1);dp[0]=0;
    for(std::size_t l=0;l<n;++l){std::array<std::array<std::size_t,26>,26> f{};std::size_t cost=0;
        auto push=[](auto& table,std::size_t& value,int x,int y){if(x!=y){if(table[y][x])--table[y][x];else{++table[x][y];++value;}}};
        for(std::size_t r=l+1;r<=n;++r){push(f,cost,s[r-1]-'a',t[r-1]-'a');std::size_t inv=1;
            std::array<std::array<std::size_t,26>,26> g{};for(std::size_t j=l;j<r;++j)push(g,inv,s[r-1-(j-l)]-'a',t[j]-'a');
            auto best=std::min(cost,inv);if(dp[l]+best<dp[r]){dp[r]=dp[l]+best;prev[r]=l;rev[r]=inv<cost;}}}
    SegmentReplaceSwapReversePlan out{dp[n],{}};for(auto r=n;r;r=prev[r])out.parts.push_back({prev[r],r,rev[r]});std::reverse(out.parts.begin(),out.parts.end());return out;
}
struct NovelPhraseParse {struct Token{std::size_t parent;char letter;};std::vector<Token> tokens;std::size_t residual;};
inline NovelPhraseParse parse_shortest_novel_phrases(std::string_view s){
    NovelPhraseParse p{{},0};std::map<std::pair<std::size_t,unsigned char>,std::size_t> edges;std::size_t cur=0;
    for(char c:s){auto key=std::pair{cur,static_cast<unsigned char>(c)};auto [it,newly]=edges.try_emplace(key,p.tokens.size()+1);if(newly){p.tokens.push_back({cur,c});cur=0;}else cur=it->second;}p.residual=cur;return p;
}
inline std::string expand_novel_phrase_parse(const NovelPhraseParse& p){std::string s;auto add=[&](std::size_t id){auto start=s.size();while(id){auto v=p.tokens[id-1];s+=v.letter;id=v.parent;}std::reverse(s.begin()+start,s.end());};
    for(std::size_t i=0;i<p.tokens.size();++i){if(p.tokens[i].parent>i)throw std::invalid_argument("parent must precede token");add(i+1);}
    if(p.residual>p.tokens.size())throw std::invalid_argument("invalid residual id");
    add(p.residual);return s;}
inline std::vector<std::size_t> maximum_adjacent_lcp_after_omitting_each(const std::vector<std::string>& w){
    auto n=w.size();std::vector<std::size_t> pref(n+1),suff(n+1),ans(n);auto lcp=[&](std::size_t i,std::size_t j){std::size_t k=0;while(k<w[i].size()&&k<w[j].size()&&w[i][k]==w[j][k])++k;return k;};
    for(std::size_t i=1;i<n;++i)pref[i+1]=std::max(pref[i],lcp(i-1,i));
    for(auto i=n;i-- >0;)suff[i]=i+1<n?std::max(suff[i+1],lcp(i,i+1)):0;
    for(std::size_t i=0;i<n;++i){ans[i]=std::max(pref[i],suff[i+1]);if(i&&i+1<n)ans[i]=std::max(ans[i],lcp(i-1,i+1));}return ans;
}
class ThreeKeyDisplayIndex{
    std::string keys_;std::vector<std::uint64_t> len_;
public:
    explicit ThreeKeyDisplayIndex(std::string_view keys):keys_(keys),len_(keys.size()+1){using U=std::uint64_t;constexpr U lim=std::numeric_limits<U>::max();
        for(std::size_t i=0;i<keys_.size();++i){auto n=len_[i];char c=keys_[i];if(c=='*')n-=n!=0;else if(c=='#'){if(n>lim/2)throw std::length_error("display exceeds uint64");n*=2;}
            else if(c!='%'){if(c<'a'||c>'z')throw std::invalid_argument("invalid key");if(n==lim)throw std::length_error("display exceeds uint64");++n;}
            len_[i+1]=n;}}
    std::uint64_t size()const{return len_.back();}
    std::optional<char> at(std::uint64_t p)const{if(p>=size())return {};for(auto i=keys_.size();i-- >0;){auto n=len_[i];char c=keys_[i];if(c=='%')p=n-1-p;
            else if(c=='#'){if(p>=n)p-=n;}else if(c!='*'&&p==n)return c;}return {};}
};
struct InsertForThreeLetterSubsequences {std::uint64_t count;std::size_t position;char letter;};
inline InsertForThreeLetterSubsequences maximize_triple_embeddings_one_insert(std::string_view s,std::string_view p="LCT"){
    if(p.size()!=3)throw std::invalid_argument("pattern length three");
    using U=std::uint64_t;constexpr auto lim=std::numeric_limits<U>::max();auto add=[](U a,U b){if(b>std::numeric_limits<U>::max()-a)throw std::overflow_error("embedding count");return a+b;};
    auto n=s.size();std::vector<U> z(n+1),yz(n+1);for(auto i=n;i-- >0;){z[i]=z[i+1]+(s[i]==p[2]);yz[i]=s[i]==p[1]?add(yz[i+1],z[i+1]):yz[i+1];}
    U x=0,xy=0,original=0,best=0;std::size_t at=0;char letter=p[0];for(std::size_t i=0;;++i){if(x&&z[i]>lim/x)throw std::overflow_error("embedding count");U middle=x*z[i];
        for(char c:p){U gain=0;if(c==p[0])gain=yz[i];if(c==p[1])gain=add(gain,middle);if(c==p[2])gain=add(gain,xy);if(gain>best){best=gain;at=i;letter=c;}}
        if(i==n)break;
        if(s[i]==p[2])original=add(original,xy);
        if(s[i]==p[1])xy=add(xy,x);
        x+=s[i]==p[0];}return {add(original,best),at,letter};
}
inline std::optional<std::size_t> first_mark_round_covering_substrings(std::size_t n,const std::vector<std::size_t>& order,std::uint64_t need){
    std::set<std::size_t> marks;std::uint64_t count=0;std::optional<std::size_t> first;if(!need)first=0;
    for(std::size_t i=0;i<order.size();++i){auto p=order[i];if(p>=n)throw std::out_of_range("mark index");auto [it,ins]=marks.insert(p);if(ins&&!first){auto r=std::next(it);
            auto a=it==marks.begin()?p+1:p-*std::prev(it),b=r==marks.end()?n-p:*r-p;
            if(a>=(need-count)/b+((need-count)%b!=0))first=i+1;else count+=std::uint64_t(a)*b;}}
    return first;
}
inline std::pair<std::size_t,std::size_t> longest_balanced_ternary_factor(std::string_view s,std::string_view alphabet="abc"){
    if(alphabet.size()!=3||alphabet[0]==alphabet[1]||alphabet[1]==alphabet[2]||alphabet[0]==alphabet[2])throw std::invalid_argument("three distinct letters");
    using I=std::int64_t;
    if(s.size()>std::size_t(std::numeric_limits<I>::max()))throw std::length_error("text");
    std::vector<int> a;for(char c:s){auto i=alphabet.find(c);if(i==alphabet.npos)throw std::invalid_argument("letter outside alphabet");a.push_back(int(i));}
    std::pair<std::size_t,std::size_t> best{};auto offer=[&](std::size_t l,std::size_t r){if(r-l>best.second-best.first||(r-l==best.second-best.first&&l<best.first))best={l,r};};
    for(std::size_t i=0,j=0;i<a.size();i=j){j=i+1;while(j<a.size()&&a[j]==a[i])++j;offer(i,j);}
    for(int skip=0;skip<3;++skip){std::map<I,std::size_t> seen{{0,0}};I diff=0;for(std::size_t i=0;i<a.size();++i){if(a[i]==skip){seen.clear();diff=0;seen[0]=i+1;continue;}
            diff+=a[i]==(skip+1)%3?1:-1;auto [it,fresh]=seen.emplace(diff,i+1);if(!fresh)offer(it->second,i+1);}}
    using Key=std::pair<I,I>;std::map<Key,std::size_t> seen{{Key{0,0},0}};std::array<I,3> f{};for(std::size_t i=0;i<a.size();++i){++f[a[i]];auto [it,fresh]=seen.emplace(Key{f[0]-f[1],f[0]-f[2]},i+1);if(!fresh)offer(it->second,i+1);}
    return best;
}
inline std::optional<std::string> least_palindromic_bag_above_target(std::string_view bag,std::string_view target){
    if(bag.size()!=target.size())throw std::invalid_argument("equal length");
    std::array<std::size_t,256> left{};for(unsigned char c:bag)++left[c];std::string center;
    for(std::size_t c=0;c<256;++c){if(left[c]%2)center+=static_cast<char>(c);left[c]/=2;}if(center.size()>1)return {};
    auto half=bag.size()/2;auto finish=[&](std::string prefix){auto rev=prefix;std::reverse(rev.begin(),rev.end());return prefix+center+rev;};std::string w;
    while(w.size()<half){auto c=static_cast<unsigned char>(target[w.size()]);if(!left[c])break;--left[c];w+=static_cast<char>(c);}
    if(w.size()==half){auto res=finish(w);if(res>target)return res;}
    for(;;){auto at=w.size();if(at<half){auto c=std::size_t(static_cast<unsigned char>(target[at]))+1;while(c<256&&!left[c])++c;
            if(c<256){w+=static_cast<char>(c);--left[c];for(std::size_t d=0;d<256;++d)w.append(left[d],static_cast<char>(d));return finish(std::move(w));}}
        if(w.empty())return {};
        ++left[static_cast<unsigned char>(w.back())];w.pop_back();}
}
}
