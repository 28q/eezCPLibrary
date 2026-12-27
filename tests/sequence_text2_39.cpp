#include "../daily/string/StructuredWordRepairsAndRepetitionQueries.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(S abc,int n,F f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static void a(){
    std::mt19937 g(872);for(int it=0;it<1500;++it){std::vector<std::pair<char,char>> rules;for(char l:S("abc"))for(char r:S("abc"))if(g()%2)rules.emplace_back(l,r);S s,t;int n=g()%200,m=1+int(g()%140);for(int i=0;i<n;++i)s+=char('a'+g()%3);for(int i=0;i<m;++i)t+=char('a'+g()%3);std::vector<Z> want;
        for(Z i=0;i+t.size()<=s.size();++i){bool ok=true;for(Z j=0;j<t.size();++j)if(t[j]!=s[i+j]&&std::find(rules.begin(),rules.end(),std::pair{t[j],s[i+j]})==rules.end())ok=false;if(ok)want.push_back(i);}
        assert(matches_after_single_step_letter_substitutions(s,t,rules)==want);++checks;}
    words("01",9,[](S s){std::set<unsigned> powers;for(unsigned v=1;v<1024;v*=5)powers.insert(v);
        auto valid=[&](S w){if(w.empty()||w[0]=='0')return false;unsigned v=0;for(char c:w)v=v*2+(c-'0');return powers.contains(v);};std::optional<int>best;if(s.empty())best=0;else for(unsigned cut=0;cut<(1u<<(s.size()-1));++cut){bool ok=true;int cost=0;Z l=0;for(Z r=1;r<=s.size();++r)if(r==s.size()||(cut>>(r-1)&1)){ok&=valid(s.substr(l,r-l));++cost;l=r;}if(ok&&(!best||cost<*best))best=cost;}
        auto plan=fewest_binary_power_of_five_pieces(s);assert(bool(plan)==bool(best));if(plan){Z l=0;for(auto r:*plan){assert(valid(s.substr(l,r-l)));l=r;}assert(l==s.size()&&int(plan->size())==*best);}++checks;});
    for(int it=0;it<700;++it){int n=1+int(g()%5),max=5+int(g()%40);std::vector<int>d(n);S ops,s;for(int i=0;i<n;++i){d[i]=g()%9;s+=char('0'+d[i]);if(i+1<n){ops+=g()%2?'*':'+';s+=ops.back();}}
        std::set<int>ach;auto collapse=[&](auto&& self,std::vector<int> a,S o)->void{if(o.empty()){ach.insert(a.front());return;}for(Z j=0;j<o.size();++j){auto b=a;b[j]=o[j]=='+'?a[j]+a[j+1]:a[j]*a[j+1];b.erase(b.begin()+j+1);auto t=o;t.erase(j,1);self(self,b,t);}};collapse(collapse,d,ops);
        int correct=0,last=d[0];for(int i=1;i<n;++i)if(ops[i-1]=='*')last*=d[i];else{correct+=last;last=d[i];}correct+=last;auto b=grade_add_multiply_parenthesizations(s,max);for(int ans=0;ans<=max;++ans){assert(b.points(ans)==(ans==correct?5:ach.contains(ans)?2:0));++checks;}}
    words("ab",8,[](S s){auto cost=[](S w){if(w.size()<2)return 100;int out=100;for(Z d=1;d<w.size();++d)if(w.size()%d==0){int v=0;for(Z a=0;a<d;++a){S t;for(auto i=a;i<w.size();i+=d)t+=w[i];for(Z i=0;i<t.size()/2;++i)v+=t[i]!=t[t.size()-1-i];}out=std::min(out,v);}return out;};
        auto go=[&](auto&& self,Z l,int k)->int{if(!k)return l==s.size()?0:100;int v=100;for(auto r=l+2;r<=s.size();++r)v=std::min(v,cost(s.substr(l,r-l))+self(self,r,k-1));return v;};for(int k=0;k<=5;++k){int v=go(go,0,k);auto got=minimum_semipalindrome_partition_changes(s,k);assert(got==(v==100?std::optional<int>{}:std::optional{v}));++checks;}});
    words("SP",8,[](S s){for(int k=1;k<=4;++k){int ways=0;if(!s.empty())for(unsigned cut=0;cut<(1u<<(s.size()-1));++cut){int f=0;bool ok=true;for(unsigned i=0;i<s.size();++i){f+=s[i]=='S';if(i+1==s.size()||(cut>>i&1)){ok&=f==k;f=0;}}ways+=ok;}assert(count_partitions_with_exactly_k_markers(s,k)==ways);++checks;}});
}
static void b(){
    std::vector<S>all;words("ab",4,[&](S s){all.push_back(s);});for(auto& a:all)for(auto& b:all)for(int x=0;x<=6;++x)for(int y=0;y<=6;++y){S s,t;for(int j=0;j<x;++j)s+=a;for(int j=0;j<y;++j)t+=b;auto pos=s.find(t);auto v=first_power_substring_in_power(a,b,x,y);assert(bool(v)==(pos!=s.npos)&&(!v||*v==pos));++checks;}
    for(auto& a:all)for(auto& b:all)if(!a.empty()&&a.size()==b.size())for(Z k=1;k<=a.size();++k)if(a.size()%k==0){Z w=a.size()/k;std::vector<Z> ids(k);std::iota(ids.begin(),ids.end(),0);bool ok=false;
        do{S t;for(auto i:ids)t+=a.substr(i*w,w);ok|=t==b;}while(!ok&&std::next_permutation(ids.begin(),ids.end()));auto p=reorder_equal_width_word_blocks(a,b,k);assert(bool(p)==ok);if(p){S t;for(auto i:*p)t+=a.substr(i*w,w);assert(t==b&&std::set<Z>(p->begin(),p->end()).size()==k);}++checks;}
    words("abc",7,[](S s){std::set<S>sq;for(Z i=0;i<s.size();++i)for(Z h=1;i+2*h<=s.size();++h)if(s.substr(i,h)==s.substr(i+h,h))sq.insert(s.substr(i,2*h));assert(count_distinct_contiguous_square_words(s)==sq.size());++checks;});
    words("a()",7,[](S s){std::set<S>out;Z best=0;for(unsigned mask=0;mask<1u<<s.size();++mask){S t;int bal=0;bool ok=true;for(unsigned j=0;j<s.size();++j){if(!(mask>>j&1)){if(s[j]=='a')ok=false;continue;}t+=s[j];bal+=(s[j]=='(')-(s[j]==')');if(bal<0)ok=false;}
            if(ok&&!bal&&t.size()>=best){if(t.size()>best){best=t.size();out.clear();}out.insert(t);}}auto v=all_minimum_parenthesis_deletion_results(s);assert(v==std::vector<S>(out.begin(),out.end()));++checks;});
    words("ab- ",6,[](S s){std::map<S,int> want;S cur;for(Z i=0;i<=s.size();++i){bool letter=i<s.size()&&s[i]>='a';bool hy=i>0&&i+1<s.size()&&s[i]=='-'&&s[i-1]>='a'&&s[i+1]>='a';if(letter||hy)cur+=s[i];else if(!cur.empty()){++want[cur];cur.clear();}}
        for(Z split=0;split<=s.size();++split){ChunkedHyphenatedWordCounter c;c.append(s.substr(0,split));c.append(s.substr(split));c.finish();for(auto& [w,n]:want)assert(c.count(w)==Z(n));assert(c.count("-x")==0);++checks;}});
}
int main(){a();b();std::cout<<checks<<" independent checks\n";}
