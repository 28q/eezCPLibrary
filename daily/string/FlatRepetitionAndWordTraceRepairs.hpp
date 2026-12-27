#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FlatRepetitionAndWordTraceRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/FlatRepetitionAndWordTraceRepairs.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
namespace eez::daily {
namespace flat_trace_detail {
inline bool digit(char c){return c>='0'&&c<='9';}
inline int len(std::string_view s){if(s.size()>=std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error("word too long");return int(s.size());}
inline void add_digit(std::uint64_t& v,char d){auto x=std::uint64_t(d-'0');if(v>(std::numeric_limits<std::uint64_t>::max()-x)/10)throw std::overflow_error("bill price");v=v*10+x;}
}
struct FlatRepeatCode{int cost;struct Piece{int start,period,copies;};std::vector<Piece> pieces;};
inline FlatRepeatCode shortest_flat_counted_block_encoding(std::string_view s){
    int n=flat_trace_detail::len(s);std::vector<int> dp(n+1,2*n+1),digits(n+1),pi(n);std::vector<FlatRepeatCode::Piece> prev(n+1);dp[0]=0;
    for(int i=1;i<=n;++i)digits[i]=digits[i/10]+1;
    for(int l=0;l<n;++l){for(int h=1;l+h<=n;++h){int j=h>1?pi[h-2]:0;if(h>1){while(j&&s[l+j]!=s[l+h-1])j=pi[j-1];if(s[l+j]==s[l+h-1])++j;}pi[h-1]=j;
        int p=h-j;if(h%p)p=h;int copies=h/p;int cost=dp[l]+p+digits[copies];if(cost<dp[l+h]){dp[l+h]=cost;prev[l+h]={l,p,copies};}
    }}
    FlatRepeatCode out{dp.back(),{}};for(int t=n;t;t=prev[t].start)out.pieces.push_back(prev[t]);std::reverse(out.pieces.begin(),out.pieces.end());return out;
}
struct CanonicalDecimalSignificand{
    std::string digits;std::int64_t exponent;
    std::string scientific()const{auto w=digits;if(w.size()>1)w.insert(1,1,'.');if(exponent)w+="E"+std::to_string(exponent);return w;}
    std::string plain(std::size_t output_cap=1000000)const{
        if(digits.empty()||digits=="0")return "0";
        if(exponent<0){std::uint64_t zero=std::uint64_t(-(exponent+1));if(zero>output_cap||digits.size()>output_cap-zero||output_cap-zero-digits.size()<2)throw std::length_error("decimal expansion exceeds cap");return "0."+std::string(std::size_t(zero),'0')+digits;}
        auto left=std::uint64_t(exponent)+1;if(left>=digits.size()){if(left>output_cap)throw std::length_error("decimal expansion exceeds cap");return digits+std::string(std::size_t(left)-digits.size(),'0');}
        if(digits.size()>=output_cap)throw std::length_error("decimal expansion exceeds cap");
        auto w=digits;w.insert(std::size_t(left),1,'.');return w;
    }
};
inline CanonicalDecimalSignificand normalize_nonnegative_decimal_notation(std::string_view s){
    flat_trace_detail::len(s);auto ep=s.find_first_of("eE");auto m=s.substr(0,ep);std::int64_t shift=0;
    if(ep!=s.npos){auto p=s.substr(ep+1);if(!p.empty()&&p[0]=='+')p.remove_prefix(1);if(p.empty())throw std::invalid_argument("missing exponent");auto r=std::from_chars(p.data(),p.data()+p.size(),shift);if(r.ec!=std::errc{}||r.ptr!=p.data()+p.size())throw std::invalid_argument("bad exponent");}
    auto dot=m.find('.');std::string digits;for(std::size_t i=0;i<m.size();++i){if(flat_trace_detail::digit(m[i]))digits+=m[i];else if(i!=dot)throw std::invalid_argument("bad decimal");}
    if(digits.empty())throw std::invalid_argument("missing significand");
    auto first=digits.find_first_not_of('0');if(first==digits.npos)return {"0",0};
    std::int64_t base=std::int64_t(dot==m.npos?m.size():dot)-std::int64_t(first)-1;
    if((base>0&&shift>std::numeric_limits<std::int64_t>::max()-base)||(base<0&&shift<std::numeric_limits<std::int64_t>::min()-base))throw std::overflow_error("decimal exponent");
    return {digits.substr(first,digits.find_last_not_of('0')+1-first),shift+base};
}
struct GroupedBillTotal{std::uint64_t cents;std::string formatted;};
inline GroupedBillTotal sum_dotted_receipt_prices(std::string_view s){
    using U=std::uint64_t;U total=0;std::size_t p=0;while(p<s.size()){auto name=p;while(p<s.size()&&s[p]>='a'&&s[p]<='z')++p;if(p==name||p==s.size())throw std::invalid_argument("expected item");
        auto begin=p;while(p<s.size()&&(flat_trace_detail::digit(s[p])||s[p]=='.'))++p;if(begin==p)throw std::invalid_argument("expected price");auto w=s.substr(begin,p-begin);auto last=w.rfind('.');int fraction=0;
        if(last!=w.npos&&w.size()-last==3){if(!flat_trace_detail::digit(w[last+1])||!flat_trace_detail::digit(w[last+2]))throw std::invalid_argument("bad cents");fraction=(w[last+1]-'0')*10+w[last+2]-'0';w=w.substr(0,last);}
        if(w.empty()||(w.size()>1&&w[0]=='0'))throw std::invalid_argument("bad dollars");
        U dollars=0;int group=0;bool sep=false;for(char c:w){if(c=='.'){if(!group||group>3||(sep&&group!=3))throw std::invalid_argument("bad grouping");sep=true;group=0;}else{flat_trace_detail::add_digit(dollars,c);++group;}}
        if(!group||group>3||(sep&&group!=3))throw std::invalid_argument("bad final group");
        if(dollars>(std::numeric_limits<U>::max()-U(fraction))/100)throw std::overflow_error("bill price");
        U add=dollars*100+U(fraction);if(add>std::numeric_limits<U>::max()-total)throw std::overflow_error("bill total");total+=add;
    }
    auto w=std::to_string(total/100);for(int i=int(w.size())-3;i>0;i-=3)w.insert(std::size_t(i),1,'.');auto c=total%100;if(c){w+='.';w+=char('0'+c/10);w+=char('0'+c%10);}return {total,w};
}
inline std::vector<std::size_t> order_words_alternating_byte_collation(std::span<const std::string> words){
    using Z=std::size_t;std::vector<Z> ord(words.size()),tmp(ord.size());std::iota(ord.begin(),ord.end(),Z{});auto w=words.empty()?0:words[0].size();for(auto& s:words)if(s.size()!=w)throw std::invalid_argument("unequal widths");
    for(Z j=w;j--;){std::array<Z,256> bins{};auto key=[&](Z i){auto x=static_cast<unsigned char>(words[i][j]);return j%2?255-x:int(x);};for(auto i:ord)++bins[key(i)];Z count=0;for(auto& x:bins){auto n=x;x=count;count+=n;}for(auto i:ord)tmp[bins[key(i)]++]=i;ord.swap(tmp);}
    return ord;
}
inline std::optional<std::string> alphabetical_deque_build_sides(std::string_view word){
    if(word.size()>26)return {};
    std::size_t l=0,r=word.size();std::string sides(r,'L');for(auto n=r;n--;){auto c=char('a'+n);if(word[l]==c)++l;else if(word[r-1]==c){--r;sides[n]='R';}else return {};}return sides;
}
inline std::vector<std::size_t> longest_equal_pair_concatenation_extraction(std::string_view s){
    std::array<std::size_t,256> last;last.fill(s.npos);std::size_t start=0;std::vector<std::size_t> idx;for(std::size_t i=0;i<s.size();++i){auto& prev=last[static_cast<unsigned char>(s[i])];if(prev!=s.npos&&prev>=start){idx.push_back(prev);idx.push_back(i);start=i+1;}prev=i;}return idx;
}
inline std::optional<std::vector<std::size_t>> keep_target_after_adjacent_pair_deletions(std::string_view source,std::string_view target){
    if(source.size()<target.size()||(source.size()-target.size())%2)return {};
    std::vector<std::size_t> out;for(std::size_t i=0;i<source.size()&&out.size()<target.size();++i){auto j=out.size();if(i%2==j%2&&source[i]==target[j])out.push_back(i);}
    if(out.size()!=target.size())return {};
    return out;
}
inline std::optional<std::string> least_word_with_prior_letter_counts(std::span<const int> trace,std::string alphabet="abcdefghijklmnopqrstuvwxyz"){
    std::sort(alphabet.begin(),alphabet.end(),[](unsigned char a,unsigned char b){return a<b;});if(std::adjacent_find(alphabet.begin(),alphabet.end())!=alphabet.end())throw std::invalid_argument("duplicate letters");
    std::vector<std::size_t> freq(alphabet.size());std::string w;for(int x:trace){if(x<0)return {};auto j=std::find(freq.begin(),freq.end(),std::size_t(x));if(j==freq.end())return {};w+=alphabet[std::size_t(j-freq.begin())];++*j;}return w;
}
inline std::uint32_t minimum_word_ending_alphabet_for_bounded_pieces(std::string_view s,int letters,std::size_t k){
    if(letters<0||letters>20||!k)throw std::invalid_argument("invalid alphabet or width");
    if(s.empty())return 0;
    for(char c:s)if(c<'A'||c>='A'+letters)throw std::invalid_argument("letter outside alphabet");
    unsigned all=(1u<<letters)-1,mask=0;std::vector<unsigned char> bad(all+1);std::array<std::size_t,20> freq{};
    for(std::size_t i=0;i<s.size();++i){unsigned v=s[i]-'A';++freq[v];mask|=1u<<v;if(i>=k){v=s[i-k]-'A';if(!--freq[v])mask^=1u<<v;}if(i+1>=k)bad[all^mask]=1;}
    for(int j=0;j<letters;++j)for(unsigned m=0;m<=all;++m)if(!(m>>j&1))bad[m]|=bad[m|(1u<<j)];
    unsigned last=1u<<(s.back()-'A'),best=all;for(unsigned m=last;m<=all;++m)if((m&last)&&!bad[m]&&std::popcount(m)<std::popcount(best))best=m;return best;
}
inline std::vector<int> minimum_bit_flips_by_exact_literal_count(std::string_view s,std::string_view pat){
    int n=flat_trace_detail::len(s),m=flat_trace_detail::len(pat);if(!m)throw std::invalid_argument("empty literal");for(auto w:{s,pat})for(char c:w)if(c!='0'&&c!='1')throw std::invalid_argument("expected bits");if(m>n)return {0};
    std::vector<int> f(m);for(int i=1,j=0;i<m;++i){while(j&&pat[i]!=pat[j])j=f[j-1];if(pat[i]==pat[j])++j;f[i]=j;}std::vector<std::array<int,2>> tr(m);for(int j=0;j<m;++j)for(int c=0;c<2;++c)tr[j][c]=pat[j]==char('0'+c)?j+1:(j?tr[f[j-1]][c]:0);
    int high=n-m+1,inf=n+1;auto idx=[m](int hits,int j){return std::size_t(hits)*m+j;};std::vector<int> a(idx(high,m),inf),b(a.size());a[0]=0;
    for(int i=0;i<n;++i){std::fill(b.begin(),b.end(),inf);for(int h=0;h<=std::max(0,i-m+1);++h)for(int j=0;j<m;++j){if(a[idx(h,j)]==inf)continue;for(int c=0;c<2;++c){int v=tr[j][c];int u=v==m?f[m-1]:v;auto& dest=b[idx(h+(v==m),u)];dest=std::min(dest,a[idx(h,j)]+(s[i]!=char('0'+c)));}}
        a.swap(b);
    }std::vector<int> ans(high+1,-1);for(int h=0;h<=high;++h){auto v=*std::min_element(a.begin()+idx(h,0),a.begin()+idx(h,m));if(v!=inf)ans[h]=v;}return ans;
}
} // namespace eez::daily
