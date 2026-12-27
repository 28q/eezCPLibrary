#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedTextParsersAndReplay.hpp
// https://28q.github.io/eezCPLibrary/daily/string/FixedTextParsersAndReplay.hpp.html
#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
namespace eez::daily {
struct GroupGarbageCounts { std::uint64_t groups,depth_score,garbage_bytes; };
inline GroupGarbageCounts scan_groups_with_cancelled_garbage(std::string_view s){
    if(s.empty()||s.front()!='{')throw std::invalid_argument("root group");
    if(s.size()>1000000000u)throw std::length_error("group count");
    GroupGarbageCounts out{};std::vector<unsigned char> stack;bool garbage=false;
    for(std::size_t i=0;i<s.size();++i){char c=s[i];if(garbage){if(c=='!'){if(++i==s.size())throw std::invalid_argument("cancelled end");}else if(c=='>')garbage=false;else ++out.garbage_bytes;continue;}
        if(c=='{'||c=='<'){if(stack.empty()){if(i||c=='<')throw std::invalid_argument("extra root");}else{if(stack.back()==2)throw std::invalid_argument("missing comma");stack.back()=2;}if(c=='{'){stack.push_back(0);++out.groups;out.depth_score+=stack.size();}else garbage=true;}
        else if(c=='}'){if(stack.empty()||stack.back()==1)throw std::invalid_argument("unmatched close");stack.pop_back();}
        else if(c==','){if(stack.empty()||stack.back()!=2)throw std::invalid_argument("empty item");stack.back()=1;}
        else throw std::invalid_argument("unexpected group symbol");
    }if(garbage||!stack.empty())throw std::invalid_argument("unfinished group");return out;
}
inline int compare_nested_integer_packets(std::string_view a,std::string_view b){
    using Z=std::size_t;struct Node {std::string_view digits;std::vector<Z> child;};
    auto parse=[](std::string_view s){std::vector<Node> tree;Z p=0;auto expr=[&](auto self,unsigned depth)->Z{
        if(depth>256||p==s.size()){throw std::invalid_argument("depth limit or missing packet");}Z id=tree.size();tree.emplace_back();
        if(s[p]=='['){++p;if(p<s.size()&&s[p]==']'){++p;return id;}for(;;){auto v=self(self,depth+1);tree[id].child.push_back(v);if(p==s.size())throw std::invalid_argument("unterminated list");char c=s[p++];if(c==']')break;if(c!=',')throw std::invalid_argument("list separator");}}
        else{Z start=p;while(p<s.size()&&s[p]>='0'&&s[p]<='9')++p;if(p==start)throw std::invalid_argument("integer expected");while(start+1<p&&s[start]=='0')++start;tree[id].digits=s.substr(start,p-start);}return id;};
        expr(expr,0);if(p!=s.size())throw std::invalid_argument("trailing packet bytes");return tree;};
    auto x=parse(a),y=parse(b);auto cmp=[&](auto self,Z i,Z j)->int{const auto&A=x[i];const auto&B=y[j];bool ia=!A.digits.empty(),ib=!B.digits.empty();if(ia&&ib){if(A.digits.size()!=B.digits.size())return A.digits.size()<B.digits.size()?-1:1;return A.digits<B.digits?-1:(A.digits>B.digits);}
        Z n=ia?1:A.child.size(),m=ib?1:B.child.size();for(Z k=0;k<std::min(m,n);++k){int c=self(self,ia?i:A.child[k],ib?j:B.child[k]);if(c)return c;}return n<m?-1:n>m;};return cmp(cmp,0,0);
}
struct LiteralByteRepresentations {std::string decoded,requoted_source;};
inline LiteralByteRepresentations measure_and_requote_hex_byte_literal(std::string_view s){
    if(s.size()<2||s.front()!='"'||s.back()!='"')throw std::invalid_argument("quoted literal");
    LiteralByteRepresentations out;auto hex=[](char c)->int{if(c>='0'&&c<='9')return c-'0';if(c>='A'&&c<='F')return c-'A'+10;if(c>='a'&&c<='f')return c-'a'+10;throw std::invalid_argument("hex digit");};
    for(std::size_t i=1;i+1<s.size();++i){char c=s[i];if(c=='"')throw std::invalid_argument("unescaped quote");if(c=='\\'){if(++i+1>=s.size())throw std::invalid_argument("trailing escape");c=s[i];if(c=='x'){if(s.size()-i<4)throw std::invalid_argument("truncated byte");int upper=hex(s[i+1]),lower=hex(s[i+2]);c=static_cast<char>(upper*16+lower);i+=2;}else if(c!='"'&&c!='\\')throw std::invalid_argument("unknown escape");}out.decoded+=c;}
    out.requoted_source+='"';for(char c:s){if(c=='"'||c=='\\')out.requoted_source+='\\';out.requoted_source+=c;}out.requoted_source+='"';return out;
}
inline std::optional<std::uint64_t> expanded_size_of_source_span_markers(std::string_view input,bool recursive){
    using U=std::uint64_t;using Z=std::size_t;struct Bound{U v;bool over;};constexpr U max=std::numeric_limits<U>::max();auto add=[](Bound a,Bound b){return a.over||b.over||b.v>max-a.v?Bound{0,true}:Bound{a.v+b.v,false};};auto mul=[](Bound a,U b){if(!b)return Bound{0,false};return a.over||a.v>max/b?Bound{0,true}:Bound{a.v*b,false};};
    std::string s;for(char c:input)if(c!=' '&&c!='\t'&&c!='\n'&&c!='\r')s+=c;struct Frame{Z end;U times;Bound length;};std::vector<Frame> st{{s.size(),1,{0,false}}};Z i=0;
    while(!st.empty()){if(i==st.back().end){auto f=st.back();st.pop_back();auto length=mul(f.length,f.times);if(st.empty()){if(length.over)return std::nullopt;return length.v;}st.back().length=add(st.back().length,length);continue;}
        if(s[i]!='('){++i;st.back().length=add(st.back().length,{1,false});continue;}
        ++i;auto num=[&](char term){U v=0;const char* end=s.data()+st.back().end;auto [p,e]=std::from_chars(s.data()+i,end,v);if(e!=std::errc()||p==end||*p!=term)throw std::invalid_argument("span marker");i=Z(p-s.data())+1;return v;};
        auto span=num('x'),times=num(')');if(span>st.back().end-i)throw std::invalid_argument("source span exceeds its frame");
        if(recursive)st.push_back({i+Z(span),times,{0,false}});else{st.back().length=add(st.back().length,mul({span,false},times));i+=Z(span);}
    }throw std::logic_error("root marker");
}
struct ListingDirectoryTotal {std::size_t parent;std::string name;std::uint64_t bytes;};
class LiteralDirectoryListing {
    using Z=std::size_t;using U=std::uint64_t;using Key=std::pair<Z,std::string>;
    std::vector<ListingDirectoryTotal> d_{{0,"/",0}};std::map<Key,Z> dirs_;std::map<Key,U> files_;Z here_=0;
    Key key(std::string_view name)const{if(name.empty()||name=="."||name==".."||name.find('/')!=name.npos)throw std::invalid_argument("single path component");return {here_,std::string(name)};}
public:
    void to_root(){here_=0;} void up(){here_=d_[here_].parent;}
    Z directory(std::string_view name){auto k=key(name);if(files_.contains(k))throw std::invalid_argument("file exists");auto[it,ok]=dirs_.emplace(k,d_.size());if(ok)d_.push_back({here_,k.second,0});return it->second;}
    void enter(std::string_view name){here_=directory(name);}
    void file(std::string_view name,U bytes){auto k=key(name);if(dirs_.contains(k))throw std::invalid_argument("directory exists");auto[it,ok]=files_.emplace(k,bytes);if(!ok){if(it->second!=bytes)throw std::invalid_argument("inconsistent repeat listing");return;}if(bytes>std::numeric_limits<U>::max()-d_[here_].bytes){files_.erase(it);throw std::overflow_error("local size");}d_[here_].bytes+=bytes;}
    std::vector<ListingDirectoryTotal> totals()const{auto d=d_;for(Z i=d.size();--i>0;){auto&p=d[d[i].parent].bytes;if(d[i].bytes>std::numeric_limits<U>::max()-p)throw std::overflow_error("subtree size");p+=d[i].bytes;}return d;}
};
using DigitBrailleCell=std::array<std::string,3>;
inline DigitBrailleCell decimal_braille_cell(char c){
    constexpr std::array<std::string_view,10> t={".***","*...","*.*.","**..","**.*","*..*","***.","****","*.**",".**."};if(c<'0'||c>'9')throw std::invalid_argument("digit");auto v=t[c-'0'];return {std::string(v.substr(0,2)),std::string(v.substr(2)),".."};
}
inline std::optional<char> read_decimal_braille_cell(const DigitBrailleCell& cell){for(char c='0';c<='9';++c)if(decimal_braille_cell(c)==cell)return c;return std::nullopt;}
struct MirrorEndpointStep { char side;std::size_t position; };
inline std::string apply_endpoint_mirror_step(const std::string&s,MirrorEndpointStep step){
    auto j=step.position;if(s.size()<3||!j||j>=s.size()-1)throw std::invalid_argument("mirror position");if(step.side=='L'&&j){auto t=s.substr(1,j);std::reverse(t.begin(),t.end());return t+s;}if(step.side=='R'&&j+1<s.size()){auto t=s.substr(j,s.size()-1-j);std::reverse(t.begin(),t.end());return s+t;}throw std::invalid_argument("mirror side or endpoint");
}
inline std::vector<MirrorEndpointStep> make_palindrome_with_inner_endpoint_mirrors(std::string_view s){if(s.size()<3)throw std::invalid_argument("at least three bytes");if(std::equal(s.begin(),s.end(),s.rbegin()))return {};auto n=s.size();return {{'R',n-2},{'L',n-1},{'L',1}};}
enum class DigitMoveEquationStatus{already,repaired,impossible};
struct DigitMoveEquation {DigitMoveEquationStatus status;std::string equality;std::size_t source,insert_at;};
inline DigitMoveEquation repair_sum_equality_by_one_digit_move(std::string_view line){
    if(line.size()>100)throw std::length_error("equation length 100");
    auto eval=[](std::string_view e)->std::optional<std::int64_t>{std::int64_t total=0;int sign=1;std::size_t i=0;for(;;){auto l=i;std::int64_t v=0;while(i<e.size()&&e[i]>='0'&&e[i]<='9'){if(i-l==10)return std::nullopt;v=10*v+(e[i++]-'0');}if(i==l||(i-l>1&&e[l]=='0'))return std::nullopt;total+=v*sign;if(i==e.size())return total;char c=e[i++];if(c!='+'&&c!='-')return std::nullopt;sign=c=='+'?1:-1;}};
    auto equal=[&](std::string_view s)->std::optional<bool>{auto ix=s.find('=');if(ix==s.npos)return std::nullopt;auto a=eval(s.substr(0,ix)),b=eval(s.substr(ix+1));if(!a||!b)return std::nullopt;return *a==*b;};auto original=equal(line);if(!original)throw std::invalid_argument("invalid input equality");if(*original)return {DigitMoveEquationStatus::already,std::string(line),0,0};
    for(std::size_t i=0;i<line.size();++i){char c=line[i];if(c<'0'||c>'9')continue;std::string cut(line);cut.erase(i,1);for(std::size_t j=0;j<=cut.size();++j){if(i==j)continue;auto s=cut;s.insert(j,1,c);if(equal(s).value_or(false))return {DigitMoveEquationStatus::repaired,std::move(s),i,j};}}
    return {DigitMoveEquationStatus::impossible,"",0,0};
}
inline std::uint64_t sum_embedded_short_multiplications(std::string_view s,bool honor_switches=false){
    bool enabled=true;std::uint64_t out=0;for(std::size_t i=0;i<s.size();){auto rest=s.substr(i);if(honor_switches&&rest.starts_with("do()")){enabled=true;i+=4;continue;}if(honor_switches&&rest.starts_with("don't()")){enabled=false;i+=7;continue;}
        if(!rest.starts_with("mul(")){++i;continue;}std::size_t p=4;auto num=[&](char term)->std::optional<unsigned>{auto start=p;unsigned v=0;while(p<rest.size()&&p-start<3&&rest[p]>='0'&&rest[p]<='9'){v=v*10+unsigned(rest[p++]-'0');}if(start==p||p==rest.size()||rest[p++]!=term)return std::nullopt;return v;};auto a=num(',');if(!a){++i;continue;}auto b=num(')');if(!b){++i;continue;}auto val=(*a) * (*b);if(enabled){if(val>std::numeric_limits<std::uint64_t>::max()-out)throw std::overflow_error("sum");out+=val;}i+=p;}return out;
}
struct LabeledStackMove{std::size_t count,from,to;};
inline std::vector<std::string> replay_labeled_batch_stack_moves(std::vector<std::string> stacks,const std::vector<LabeledStackMove>& moves,bool preserve_order){
    for(auto [n,i,j]:moves){if(i>=stacks.size()||j>=stacks.size()||n>stacks[i].size())throw std::invalid_argument("invalid labeled stack move");if(i==j||!n)continue;auto p=stacks[i].size()-n;if(preserve_order)stacks[j].append(stacks[i],p,n);else stacks[j].append(stacks[i].rbegin(),stacks[i].rbegin()+static_cast<std::ptrdiff_t>(n));stacks[i].resize(p);}return stacks;
}
}
