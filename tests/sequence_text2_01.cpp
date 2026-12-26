#include "../daily/string/WordEditsAndPagination.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <set>

using namespace eez::daily;
using V = std::vector<std::size_t>;
using S = std::string;
using U = std::uint64_t;
static std::size_t checks;
template<class F> static void words(S a, int n, F f, S s={}) {
    f(s);
    if(n) for(char c:a) words(a,n-1,f,s+c);
}
static U gain(const S& s,U x,U y) {
    U v=0;
    for(std::size_t i=1;i<s.size();++i) {
        auto p=s.substr(i-1,2);
        if(p=="ab"||p=="ba")
            v=std::max(v,gain(s.substr(0,i-1)+s.substr(i+1),x,y)+(p=="ab"?x:y));
    }
    return v;
}
static std::optional<V> indices(const S& s,const S& t,bool mismatch) {
    std::optional<V> best;
    for(unsigned mask=0;mask<(1u<<s.size());++mask) {
        if(static_cast<std::size_t>(std::popcount(mask))!=t.size()) continue;
        V pos;
        unsigned bad=0; bool wraps=true;
        for(std::size_t i=0;i<s.size();++i) if(mask>>i&1u) {
            auto c=t[pos.size()];
            if(c!=s[i]) { ++bad; wraps &= c==(s[i]=='z'?'a':s[i]+1); }
            pos.push_back(i);
        }
        if((mismatch?bad<=1:wraps)&&(!best||pos<*best)) best=pos;
    }
    return best;
}
static void sub() {
    words("abz",6,[](const S& s){ words("abz",4,[&](const S& t){
        assert(one_mismatch_subsequence_indices(s,t)==indices(s,t,true)); ++checks;
        auto p=cyclic_promotion_subsequence(s,t); auto expected=indices(s,t,false);
        assert(bool(p)==bool(expected));
        if(p) {
            assert(p->indices==*expected);
            auto ed=s;
            for(auto i:p->promoted) ed[i]=(ed[i]=='z'?'a':char(ed[i]+1));
            S replay; for(auto i:p->indices) replay+=ed[i]; assert(replay==t);
        }
        ++checks;
    });});
}
static std::optional<std::size_t> parts(std::size_t n,std::size_t w) {
    if(!n)return 0;
    for(std::size_t k=1;k<=n;++k) {
        std::size_t done=0;
        for(std::size_t i=1; i<=k;++i) {
            auto meta=std::to_string(i).size()+std::to_string(k).size()+3;
            if(meta>=w||done>=n)break;
            auto room=w-meta;
            if(i==k && n-done<=room) return k;
            done+=std::min(n-done,room);
        }
    }
    return {};
}
static void pag() {
    for(std::size_t n=0;n<=260;++n) for(std::size_t w=0;w<=18;++w) {
        S s; for(std::size_t j=0;j<n;++j) s+=char(j);
        auto got=split_numbered_message(s,w); auto want=parts(n,w);
        assert(bool(got)==bool(want));
        if(got) {
            assert(got->size()==*want);
            S combined;
            for(std::size_t j=0;j<*want;++j) {
                auto suffix="<"+std::to_string(j+1)+"/"+std::to_string(*want)+">";
                const auto& part=got->at(j);
                assert(part.ends_with(suffix)&&part.size()>suffix.size()&&part.size()<=w);
                assert(j+1==*want||part.size()==w); combined+=part.substr(0,part.size()-suffix.size());
            }
            assert(combined==s);
        }
        ++checks;
    }
}
static void cut() {
    words("abc",7,[](const S& s){
        std::size_t best=0;
        if(!s.empty()) for(unsigned m=0;m<(1u<<(s.size()-1));++m) {
            std::set<S> seen;
            std::size_t from=0;
            for(std::size_t i=1;i<=s.size();++i) if(i==s.size()||(m>>(i-1)&1u)) {
                if(!seen.insert(s.substr(from,i-from)).second) break;
                from=i;
            }
            if(from==s.size()) best=std::max(best,seen.size());
        }
        auto ends=distinct_factor_partition(s); std::set<S> seen;
        std::size_t from=0;
        for(auto i:ends) { assert(from<i && i<=s.size()); seen.insert(s.substr(from,i-from)); from=i; }
        assert(from==s.size()&&ends.size()==seen.size()&&ends.size()==best); ++checks;
    });
    words("013",7,[](const S& s){
        for(U b:{0,3,10,31,3123}) {
            U count=s.empty();
            if(!s.empty()) for(unsigned mask=0;mask<(1u<<(s.size()-1));++mask) {
                std::size_t from=0;
                for(std::size_t j=1;j<=s.size();++j) if(j==s.size()||(mask>>(j-1)&1u)) {
                    if(s[from]=='0'||std::stoull(s.substr(from,j-from))>b) break;
                    from=j;
                }
                count+=from==s.size();
            }
            for(U mod:{U(1),U(3),U(1000000007),~U(0)}) { assert(bounded_decimal_partitions(s,b,mod)==count%mod); ++checks; }
        }
    });
}
static S print(const S& s,std::size_t i,const S& buf) {
    if(i==s.size()) return S(buf.rbegin(),buf.rend());
    S ans=print(s,i+1,buf+s[i]);
    if(!buf.empty()) ans=std::min(ans,buf.back()+print(s,i,buf.substr(0,buf.size()-1)));
    return ans;
}
static void justify() {
    words("123",6,[](const S& lens){
        std::vector<S> input;
        for(char c:lens) input.emplace_back(c-'0',c);
        for(std::size_t w=3;w<=10;++w) {
            auto lines=justify_packed_words(input,w);
            std::size_t j=0;
            for(std::size_t k=0;k<lines.size();++k) {
                const auto& line=lines[k];
                assert(line.size()==w);
                std::size_t i=0,begin=j; V gaps;
                while(i<w) {
                    std::size_t h=i; while(i<w&&line[i]!=' ')++i;
                    assert(i>h&&j<input.size()&&line.substr(h,i-h)==input[j++]);
                    h=i; while(i<w&&line[i]==' ')++i; if(i<w)gaps.push_back(i-h);
                }
                assert(j>begin); std::size_t total=j-begin-1;
                for(auto t=begin;t<j;++t)total+=input[t].size();
                if(j<input.size()) assert(total+1+input[j].size()>w);
                if(k+1<lines.size() && !gaps.empty()) {
                    assert(line.back()!=' ' && std::is_sorted(gaps.rbegin(),gaps.rend()));
                    assert(gaps.front()-gaps.back()<=1);
                } else for(auto gap:gaps)assert(gap==1);
            }
            assert(j==input.size()); ++checks;
        }
    });
}
int main() {
    words("abc",8,[](const S& s){
        for(U x:{0,2,3}) for(U y:{0,1,3}) {assert(opposite_pair_erase_gain(s,'a','b',x,y)==gain(s,x,y)); ++checks;}
    });
    words("abc",7,[](const S& s){ assert(lexicographic_stack_print(s)==print(s,0,"")); ++checks; });
    assert(lexicographic_stack_print(S("\xff\x01\x80",3))==S("\x01\x80\xff",3));
    sub(); pag(); cut(); justify();
    assert(opposite_pair_erase_gain("cdbcbbaaabab",'a','b',4,5)==19);
    assert(opposite_pair_erase_gain("aabbaaxybbaabb",'a','b',5,4)==20);
    assert(one_mismatch_subsequence_indices("vbcca","abc")==V({0,1,2}));
    assert(split_numbered_message("short message",15)->at(0)=="short mess<1/2>");
    assert(distinct_factor_partition("ababccc").size()==5);
    assert(bounded_decimal_partitions("1000",10000)==1 && bounded_decimal_partitions("1000",10)==0);
    assert(bounded_decimal_partitions("1317",2000)==8);
    std::vector<S> example{"This","is","an","example","of","text","justification."};
    assert(justify_packed_words(example,16)==std::vector<S>({"This    is    an","example  of text","justification.  "}));
    assert(lexicographic_stack_print("zza")=="azz"&&lexicographic_stack_print("bac")=="abc"&&lexicographic_stack_print("bdda")=="addb");
    assert(cyclic_promotion_subsequence("abc","ad")&&cyclic_promotion_subsequence("zc","ad")&&!cyclic_promotion_subsequence("ab","d"));
    bool over=false; try{(void)opposite_pair_erase_gain("abab",'a','b',~U(0),0);}catch(const std::overflow_error&){over=true;} assert(over);
    bool invalid=false; try{(void)opposite_pair_erase_gain("aba",'a','a',1,2);}catch(const std::invalid_argument&){invalid=true;} assert(invalid);
    bool capped=false; try{(void)distinct_factor_partition("abc",2);}catch(const std::length_error&){capped=true;} assert(capped);
    assert(split_numbered_message("x",~std::size_t(0))->front()=="x<1/1>");
    assert(bounded_decimal_partitions("18446744073709551615",~U(0),~U(0))==
           1+bounded_decimal_partitions("18446744073709551615",~U(0)-1,~U(0)));
    std::cout<<"Independent checks: "<<checks<<"\n";
}
