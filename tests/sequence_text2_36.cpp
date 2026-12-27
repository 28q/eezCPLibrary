#include "../daily/string/TandemAndMirrorWordConstructions.hpp"
#include <cassert>
#include <iostream>
#include <map>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static bool sub(S a,S b){Z i=0;for(char c:b)if(i<a.size()&&a[i]==c)++i;return i==a.size();}
static bool dyck(S w){int x=0;for(char c:w){x+=c=='('?1:-1;if(x<0)return false;}return x==0;}
static void each(){
    for(int n:{0,2,4}){std::vector<S> xs;words("01",n,[&](S s){if(int(s.size())==n)xs.push_back(s);});for(auto& a:xs)for(auto& b:xs)for(auto& c:xs){std::array<S,3>w{a,b,c};auto q=bounded_superword_for_two_of_three_binary_words(w);assert(q.first!=q.second&&sub(w[q.first],q.word)&&sub(w[q.second],q.word)&&q.word.size()<=Z(3*n/2));++checks;}}
    words("AB",8,[](S s){using V=std::array<Z,4>;std::set<V> seen;auto go=[&](auto&& self,Z i,V f)->void{if(i==s.size()){seen.insert(f);return;}auto g=f;++g[s[i]=='B'];self(self,i+1,g);if(i+1<s.size()&&s[i]!=s[i+1]){++f[2+(s[i]=='B')];self(self,i+2,f);}};go(go,0,{});
        Z a=std::count(s.begin(),s.end(),'A'),b=s.size()-a;for(Z ab=0;ab<=s.size();++ab)for(Z ba=0;ba<=s.size();++ba){Z sa=a>=ab+ba?a-ab-ba:0,sb=b>=ab+ba?b-ab-ba:0;assert(tile_with_prescribed_oriented_digraphs(s,sa,sb,ab,ba)==seen.contains({sa,sb,ab,ba}));++checks;}});
    words("()",5,[](S s){bool possible=false;words("()",int(2*s.size()),[&](S v){if(v.size()==2*s.size()&&dyck(v)&&v.find(s)==s.npos)possible=true;});auto p=avoid_a_literal_in_double_length_dyck_word(s);assert(bool(p)==possible);if(p)assert(p->size()==2*s.size()&&dyck(*p)&&p->find(s)==s.npos);++checks;});
    for(int a=0;a<=8;++a)for(int b=0;b<=8-a;++b)for(int c=0;c<=8-a-b;++c)for(int d=0;d<=8-a-b-c;++d){S s=S(a,'a')+S(b,'b')+S(c,'c')+S(d,'d'),word=s,win(s.size(),'z');do{win=std::min(win,std::max(word,S(word.rbegin(),word.rend())));}while(std::next_permutation(word.begin(),word.end()));assert(least_bidirectional_anagram_ceiling(s)==win);++checks;}
    for(int n=0;n<100;++n){auto s=word_with_only_odd_substring_multiplicities(n);assert(s.size()==Z(n));std::map<S,int> freq;for(int i=0;i<n;++i)for(int d=1;i+d<=n;++d)++freq[s.substr(i,d)];for(auto& row:freq)assert(row.second%2);++checks;}
}
static void repeats(){
    words("ab?",7,[](S s){Z best=0;auto go=[&](auto&& self,S t)->void{auto p=t.find('?');if(p<t.size()){t[p]='a';self(self,t);t[p]='b';self(self,t);return;}
            for(Z i=0;i<t.size();++i)for(Z d=1;i+2*d<=t.size();++d)if(t.substr(i,d)==t.substr(i+d,d))best=std::max(best,2*d);};go(go,s);
        auto p=longest_wildcard_tandem_factor(s);assert(p.r-p.l==best&&p.half.size()*2==best);auto full=p.half+p.half;for(Z j=0;j<best;++j)assert(s[p.l+j]=='?'||s[p.l+j]==full[j]);++checks;});
    words("abc",7,[](S s){Z best=s.size();for(Z i=0;i<=s.size();++i)for(char c:S("abc")){S t=s;if(i<t.size())t[i]=c;for(Z d=1;d<=t.size();++d)if(t.size()%d==0){bool ok=true;for(Z j=d;j<t.size();++j)if(t[j]!=t[j-d])ok=false;if(ok)best=std::min(best,d);}}
        auto w=shortest_period_after_one_substitution(s);assert(w.size()==best);Z bad=0;for(Z i=0;i<s.size();++i)bad+=s[i]!=w[i%w.size()];assert(bad<=1);++checks;});
    words("ab",9,[](S s){Z n=s.size();std::vector<Z> best(n+1);if(n)for(unsigned cuts=0;cuts<(1u<<(n-1));++cuts){std::vector<S>parts;Z l=0;for(Z j=1;j<=n;++j)if(j==n||(cuts>>(j-1)&1)){parts.push_back(s.substr(l,j-l));l=j;}
            auto p=parts.front();for(auto& t:parts){Z k=0;while(k<p.size()&&k<t.size()&&p[k]==t[k])++k;p.resize(k);}best[parts.size()]=std::max(best[parts.size()],p.size());}
        assert(maximum_common_prefix_for_each_partition_count(s)==best);++checks;});
}
static void mirror(){
    for(int n=0;n<=7;++n){std::map<S,int> d;std::vector<S>q;words("abc",n,[&](S s){if(int(s.size())!=n)return;bool ok=true;for(int i=0;i<n;++i)if(s[i]==s[n-i-1])ok=false;d[s]=ok?0:-1;if(ok)q.push_back(s);});for(Z i=0;i<q.size();++i){auto s=q[i];for(int a=0;a<n;++a)for(int b=a+1;b<n;++b){S v=s;std::swap(v[a],v[b]);if(d[v]<0){d[v]=d[s]+1;q.push_back(v);}}}
        for(auto& [s,v]:d){auto p=minimum_swaps_to_derange_mirror_pairs(s);assert((p?int(*p):-1)==v);++checks;}}
    std::vector<S> all;words("ab",4,[&](S s){all.push_back(s);});std::set<std::pair<S,S>> accepted;
    auto match=[](S p,S s){auto go=[&](auto&& self,Z i,Z j)->bool{if(i==p.size())return j==s.size();if(p[i]=='*')return self(self,i+1,j)||(j<s.size()&&self(self,i,j+1));return j<s.size()&&s[j]==p[i]&&self(self,i+1,j+1);};return go(go,0,0);};
    words("ab*",8,[&](S p){if(2*Z(std::count(p.begin(),p.end(),'*'))>p.size()||p.find("**")!=p.npos)return;std::vector<S>hit;for(auto& s:all)if(match(p,s))hit.push_back(s);for(auto& a:hit)for(auto& b:hit)accepted.emplace(a,b);});
    for(auto& a:all)for(auto& b:all){auto p=common_pattern_with_no_more_stars_than_letters(a,b);assert(bool(p)==accepted.contains({a,b}));if(p)assert(match(*p,a)&&match(*p,b)&&2*Z(std::count(p->begin(),p->end(),'*'))<=p->size());++checks;}
}
int main(){each();repeats();mirror();std::cout<<checks<<" independent checks\n";}
