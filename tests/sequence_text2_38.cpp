#include "../daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static void basic(){
    words("047",7,[](S s){auto w=s;for(int k=0;k<=22;++k){assert(w==advance_leftmost_lucky_digit_rewrite(s,k));auto l=w.find("47");if(l!=w.npos)w.replace(l,2,l%2?"77":"44");++checks;}});
    words("aYB",7,[](S s){Z best=0,count=0;for(Z l=0;l<s.size();++l){int vowels=0,other=0;for(auto r=l;r<s.size();++r){if(s[r]=='a')++vowels;else ++other;if(vowels<=other*2){Z length=r+1-l;if(length>best){best=length;count=0;}if(length==best)++count;}}}
        assert(longest_vowel_limited_factor_count(s)==std::make_pair(best,count));++checks;});
    std::mt19937 g(398);for(int z=0;z<1200;++z){std::vector<S> rules(g()%5);S text;auto make=[&](int n){S w;while(n--)w+="aAbBcC"[g()%6];return w;};text=make(g()%10);for(auto& w:rules)w=make(1+g()%4);auto lower=[](S w){for(char& c:w)if(c<'a')c=char(c+'a'-'A');return w;};
        char preferred=char('a'+g()%3);auto flat=lower(text);std::vector<bool>paint(text.size());for(auto p:rules){p=lower(p);for(Z i=0;i<text.size();++i)if(flat.substr(i,p.size())==p)for(Z j=i;j<i+p.size();++j)paint[j]=true;}
        auto expected=text;for(Z i=0;i<text.size();++i)if(paint[i]){std::pair<int,char>best{1,'z'};for(char c='a';c<='z';++c)if(c!=flat[i])best=std::min(best,{c!=preferred,c});expected[i]=(text[i]<'a'?char(best.second+'A'-'a'):best.second);}
        assert(recolor_original_forbidden_letter_coverage(text,rules,preferred)==expected);Z best=0;for(Z l=0;l<=text.size();++l)for(auto r=l;r<=text.size();++r){auto w=text.substr(l,r-l);bool ok=true;for(auto& p:rules)if(w.find(p)!=w.npos)ok=false;if(ok)best=std::max(best,r-l);}
        auto [l,r]=longest_factor_avoiding_all_dictionary_literals(text,rules);assert(r-l==best);for(auto& p:rules)assert(text.substr(l,r-l).find(p)==text.npos);checks+=2;}
    words("ab",7,[](S s){std::set<S> fit;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)for(auto x=r;x<s.size();++x)for(auto y=x+1;y<=s.size();++y)fit.insert(s.substr(l,r-l)+s.substr(x,y-x));
        words("ab",5,[&](S w){auto p=spell_word_by_two_ordered_disjoint_factors(s,w);assert(bool(p)==fit.contains(w));if(p)assert(p->l1<p->r1&&p->r1<=p->l2&&p->l2<p->r2&&p->r2<=s.size()&&s.substr(p->l1,p->r1-p->l1)+s.substr(p->l2,p->r2-p->l2)==w);
            std::vector<Z> test;for(Z i=0;i<s.size();++i)if(s.substr(0,i)+s.substr(i+1)==w)test.push_back(i);auto pos=all_single_erase_positions_for_target(s,w);assert(bool(pos)==!test.empty());if(pos)assert(pos->second-pos->first==test.size()&&pos->first==test.front());checks+=2;});});
}
static void second(){
    for(int a=0;a<=7;++a)for(int b=0;a+b<=7;++b)for(int c=0;a+b+c<=7;++c){S s=S(a,'a')+S(b,'b')+S(c,'c');for(int k=1;k<=4;++k){std::vector<std::array<int,3>> bags(k);int best=0;auto rec=[&](auto&& self,Z i)->void{
            if(i==s.size()){int h=100;for(auto f:bags){int n=f[0]+f[1]+f[2],odd=f[0]%2+f[1]%2+f[2]%2;h=std::min(h,n-std::max(0,odd-1));}best=std::max(h,best);return;}
            for(int b0=0;b0<k;++b0){++bags[b0][s[i]-'a'];self(self,i+1);--bags[b0][s[i]-'a'];}};rec(rec,0);auto p=maximin_equal_length_palindrome_collection(s,k);
            assert(bool(p)==(best>0));if(p){auto rest=s;assert(int(p->size())==k);for(auto& w:*p){assert(int(w.size())==best&&std::equal(w.begin(),w.end(),w.rbegin()));for(char x:w){auto at=rest.find(x);assert(at!=rest.npos);rest.erase(at,1);}}}++checks;}}
    words("0136",6,[](S s){if(s.empty()||s.front()=='0'||(s.back()-'0')%2==0)return;std::optional<S>best;for(Z i=0;i<s.size();++i)for(Z j=0;j<i;++j){auto t=s;std::swap(t[i],t[j]);if(t[0]!='0'&&(t.back()-'0')%2==0&&(!best||t>*best))best=t;}assert(greatest_even_decimal_by_one_swap(s)==best);++checks;});
    words("abc",7,[](S s){std::vector<std::uint64_t> out(1+std::set<char>(s.begin(),s.end()).size());for(Z i=0;i<s.size();++i){std::set<char>k;for(auto j=i;j<s.size();++j){k.insert(s[j]);++out[k.size()];}}
        assert(factor_diversity_histogram(s)==out);++checks;});
    std::mt19937 g(202);for(int it=0;it<3000;++it){int n=g()%40,k=g()%20;S s;for(int j=0;j<n;++j)s+=char('a'+g()%26);auto w=s;std::vector<Z> a(k);for(auto& l:a){l=g()%(n/2+1);std::reverse(w.begin()+l,w.end()-l);}assert(apply_concentric_interval_reversals(s,a)==w);++checks;}
}
static void entity_oracle(){
    const std::map<S,S> names={ {S("quot"),S(1,char(34))},{S("apos"),S(1,char(39))},{"amp","&"},{"gt",">"},{"lt","<"},{"frasl","/"} };
    std::vector<S> atoms={"&",";","&Amp;","&amp","&amp;lt;","&#34;","a",S(1,char(0)),S(1,char(255))};
    for(auto& [name,out]:names){(void)out;atoms.push_back("&"+name+";");}
    for(auto& a:atoms){for(auto& b:atoms){for(auto& c:atoms){
        S s=a+b+c,expected;
        for(std::size_t i=0;i<s.size();){
            if(s[i]=='&'){auto end=s.find(';',i+1);if(end!=S::npos){auto it=names.find(s.substr(i+1,end-i-1));if(it!=names.end()){expected+=it->second;i=end+1;continue;}}}
            expected+=s[i++];
        }
        assert(decode_six_named_byte_references(s)==expected);++checks;
    }}}
}
int main(){entity_oracle();basic();second();std::cout<<checks<<" independent checks\n";}
