#include "../daily/string/ContestWordGameAndGrowth.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using U=std::uint64_t;static std::size_t checks;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
// Independent enumeration of all binary completions; only a/b can be relevant here.
static void fills(){
    words("ab?",6,[](const S&s){words("ab",3,[&](const S&t){
        std::optional<S> best;for(unsigned m=0;m<(1u<<s.size());++m){S w=s;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'b':'a';
            if(w.find(t)!=w.npos&&(!best||w<*best))best=w;}assert(restore_embedded_literal(s,t)==best);++checks;
    });S mask=s;for(auto&c:mask)if(c!='?')c=char(c-'a'+'A');
        for(unsigned k=1;k<=s.size()+2;++k){std::set<S> valid;
            for(unsigned m=0;m<(1u<<s.size());++m){S w=mask;for(std::size_t i=0;i<w.size();++i)if(w[i]=='?')w[i]=(m>>i&1)?'B':'A';
                bool ok=true;for(std::size_t i=0;i+k<=w.size();++i){auto piece=w.substr(i,k);if(std::equal(piece.begin(),piece.end(),piece.rbegin()))ok=false;}if(ok)valid.insert(w);}
            assert(count_fixed_antipalindrome_fills(mask,k)==valid.size());++checks;}
    });
}
static void games(){
    words("017",6,[](const S&s){for(unsigned m=0;m<(1u<<s.size());++m){S t(s.size(),'A');for(std::size_t i=0;i<t.size();++i)if(m>>i&1)t[i]='T';
        auto f=[&](auto&& rec,std::size_t i,unsigned num)->bool{if(i==s.size())return num%7==0;
            bool x=rec(rec,i+1,10*num),y=rec(rec,i+1,10*num+(s[i]-'0'));return t[i]=='T'?x||y:x&&y;};
        assert(seven_digit_turn_game(s,t)==f(f,0,0));++checks;}}
    );
    words("123",7,[](const S&s){std::vector<U>a;for(char c:s)a.push_back(c-'0');for(std::size_t k=1;k<=a.size()+1;++k){
        U best=~U(0);for(unsigned m=0;m<(1u<<a.size());++m){std::size_t rows=a.empty()?0:1;U line=0,mx=0;
            for(std::size_t i=0;i<a.size();++i){if(i&&((m>>i)&1)){++rows;mx=std::max(mx,line);line=0;}line+=a[i]+(line!=0);}
            if(rows<=k)best=std::min(best,std::max(mx,line));}
        auto got=minimum_space_wrap_width(a,k);assert(got.width==best&&got.ends.size()<=k);std::size_t l=0;for(auto r:got.ends){
            assert(l<r&&r<=a.size());U width=r-l-1;for(auto i=l;i<r;++i)width+=a[i];assert(width<=best);l=r;}assert(l==a.size());++checks;}
    });
    assert(minimum_space_wrap_width({~U(0),1},2).width==~U(0));bool threw=false;try{(void)minimum_space_wrap_width({~U(0),1},1);}catch(const std::overflow_error&){threw=true;}assert(threw);
}
static void periodic(){
    words("ab",5,[](const S&s){for(U copies=0;copies<=5;++copies){S tape;for(U i=0;i<copies;++i)tape+=s;
        words("ab",4,[&](const S&t){if(t.empty())return;U best=0;for(U k=1;k<=tape.size()/t.size();++k){S target;for(char c:t)target.append(k,c);
            std::size_t p=0;for(char c:tape)if(p<target.size()&&target[p]==c)++p;if(p==target.size())best=k;}
            assert(max_symbol_stretch_in_tape(s,copies,t)==best);++checks;});
        for(U k=0;k<=tape.size()+1;++k){U l=0,r=0;for(std::size_t i=0;i<tape.size();++i){U b=0;for(std::size_t j=i;j<tape.size();++j){
            b+=tape[j]=='b';if(b<=k&&j+1-i>r-l){l=i;r=j+1;}}}auto res=longest_periodic_repair_window(s,copies,k,'b');assert(res.begin==l&&res.end==r);++checks;}
    }});
    assert(max_symbol_stretch_in_tape("a",~U(0),"a")==~U(0));assert(longest_periodic_repair_window("b",~U(0),~U(0)-1,'b').end==~U(0)-1);
}
static void choice(){
    words("ab",5,[](const S&s){words("ab",int(s.size()),[&](const S&t){if(s.size()!=t.size())return;
        std::vector<std::size_t> changes;for(std::size_t p=0;p<s.size();++p)if(s[p]!=t[p])changes.push_back(p);
        std::optional<std::vector<S>> best;auto trace=[&](auto v){S x=s;std::vector<S> ret;for(auto i:v){x[i]=t[i];ret.push_back(x);}assert(x==t);return ret;};
        do{auto path=trace(changes);if(!best||path<*best)best=path;}while(std::next_permutation(changes.begin(),changes.end()));
        assert(*best==trace(lexical_shortest_replacement_order(s,t)));++checks;
    });});
    words("a*",6,[](const S&s){for(unsigned lim=0;lim<=2;++lim){std::set<S> results;
        auto f=[&](auto&& rec,std::size_t i,const S&w)->void{if(i==s.size()){results.insert(w);return;}if(s[i]=='a')rec(rec,i+1,w+'a');else
            for(unsigned n=0;n<=lim;++n)rec(rec,i+1,w+S(n,'b'));};f(f,0,"");
        U rank=0;for(auto&t:results){auto got=ranked_star_b_word(s,lim,++rank);assert(got);S v;for(auto [c,n]:*got)v.append(n,c);assert(v==t);++checks;}
        assert(!ranked_star_b_word(s,lim,rank+1));++checks;
    }});
    auto big=ranked_star_b_word("**a",~U(0),~U(0));assert(big&&big->front().second==~U(0)-1);
    words("012",6,[](const S&s){std::optional<S> best;words("012",int(s.size()),[&](const S&a){if(a.size()!=s.size())return;
        S b=a;for(std::size_t i=0;i<s.size();++i)b[i]=char('0'+(s[i]-a[i]+3)%3);S z=std::max(a,b);if(!best||z<*best)best=z;});
        auto [a,b]=minimax_ternary_digit_split(s);assert(a.size()==s.size()&&b.size()==s.size());for(std::size_t i=0;i<s.size();++i)
            assert((a[i]-'0'+b[i]-'0')%3==s[i]-'0');
        assert(std::max(a,b)==*best);++checks;
    });
    words("abc",8,[](const S&s){std::size_t best=0;auto valid=[](const S&w){for(std::size_t i=2;i<w.size();++i)if(w[i]==w[i-1]&&w[i]==w[i-2])return false;
        for(std::size_t i=3;i<w.size();++i)if(w[i]==w[i-1]&&w[i-2]==w[i-3])return false;
        return true;};
        for(unsigned m=0;m<(1u<<s.size());++m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];if(valid(w))best=std::max(best,w.size());}
        auto got=erase_three_or_double_double(s);std::size_t p=0;for(char c:s)if(p<got.size()&&c==got[p])++p;
        assert(got.size()==best&&valid(got)&&p==best);++checks;
    });
}
int main(){fills();games();periodic();choice();std::cout<<checks<<" independent checks\n";}
