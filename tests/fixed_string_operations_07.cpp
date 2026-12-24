#include "../daily/string/DecimalDigitEdits.hpp"
#include "../daily/string/DecimalWordAssembly.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;
using S=std::string;using Z=std::size_t;using VS=std::vector<S>;
VS words(unsigned hi,S a){VS v{""},cur{""};while(hi--){VS next;for(auto&s:cur)for(char c:a)next.push_back(s+c);v.insert(v.end(),next.begin(),next.end());cur=std::move(next);}return v;}
int main(){
 Z checks=0;std::mt19937 rng(68227);
 for(auto&p:words(6,"012")){
   for(unsigned m=1;m<=11;++m){Z best=99;for(unsigned mask=1;mask<(1u<<p.size());++mask){S t;for(Z i=0;i<p.size();++i)if(mask>>i&1)t+=p[i];
        if(!(t.size()>1&&t.front()=='0')&&std::stoul(t)%m==0)best=std::min(best,p.size()-t.size());}
      auto w=erase_digits_to_multiple(p,m);assert((best==99&&!w)||(w&&*w==best));++checks;}
   if(!p.empty())for(char c:S("0123"))for(bool neg:{false,true}){S a=(neg?"-":"")+p;long best=-10000000;
      for(Z i=Z(neg);i<=a.size();i++){auto b=a;b.insert(i,1,c);best=std::max(best,std::stol(b));}
      assert(std::stol(maximize_signed_digit_insert(a,c))==best);++checks;}
   Z count=0;bool additive=false;
   for(unsigned mask=0;mask<(1u<<p.size());mask++){if(!p.empty()&&!(mask>>(p.size()-1)&1))continue;std::vector<unsigned> terms;Z l=0;bool valid=true,positive=true;
      for(Z i=0;i<p.size();i++)if(mask>>i&1){auto num=p.substr(l,i+1-l);if(num.size()>1&&num.front()=='0')valid=false;auto x=unsigned(std::stoul(num));if(!x)positive=false;terms.push_back(x);l=i+1;}
      if(!valid)continue;
      if(positive&&std::is_sorted(terms.begin(),terms.end()))++count;
      if(terms.size()>=3){bool ok=true;for(Z j=2;j<terms.size();j++)ok=ok&&terms[j-2]+terms[j-1]==terms[j];additive=additive||ok;}
   }
   assert(nondecreasing_decimal_splits(p,UINT64_MAX)==count);assert(nondecreasing_decimal_splits(p,7)==count%7);checks+=2;
   auto w=additive_decimal_split(p);assert(bool(w)==additive);if(w){std::vector<unsigned> xs;Z l=0;for(auto r:*w){assert(r>l);auto t=p.substr(l,r-l);assert(t=="0"||t.front()!='0');xs.push_back(unsigned(std::stoul(t)));l=r;}assert(l==p.size()&&xs.size()>=3);for(Z j=2;j<xs.size();j++)assert(xs[j-2]+xs[j-1]==xs[j]);}++checks;
 }
 for(unsigned rep=0;rep<4000;rep++){S p,m;for(unsigned i=0;i<rng()%12;i++)p+=char('0'+rng()%10);for(int i=0;i<10;i++)m+=char('0'+rng()%10);S best=p;
    for(Z l=0;l<=p.size();++l)for(Z r=l;r<=p.size();++r){auto t=p;for(Z j=l;j<r;j++)t[j]=m[t[j]-'0'];best=std::max(best,t);}
    auto w=maximize_digit_mapping_patch(p,m);auto t=p;for(Z j=w.begin;j<w.end;j++)t[j]=m[t[j]-'0'];assert(t==best&&w.value==best);++checks;
    auto brute=p;bool changed=true;while(changed){changed=false;for(int d=0;d<10;d++){auto pair=S(1,char('0'+d))+char('0'+(d+1)%10);for(;;){auto i=brute.find(pair);if(i==S::npos)break;brute.replace(i,2,1,char('0'+(d+2)%10));changed=true;}}}
    assert(silly_digit_substitutions(p)==brute);++checks;
    DecimalSumTriangle tri(p);brute=p;for(Z n=0;!brute.empty();++n){for(Z i=0;i<brute.size();++i){assert(tri.at(n,i)==unsigned(brute[i]-'0'));++checks;}
        S t;for(Z i=1;i<brute.size();++i)t+=char('0'+(brute[i]+brute[i-1]-2*'0')%10);brute=t;}
 }
 for(unsigned m=1;m<=7;m++)for(auto& p:VS{"0","2","11","123"})for(auto&a:VS{"","0","1","12","321"}){
    VS all;S chars=a;std::sort(chars.begin(),chars.end());all=words(m,chars);
    std::optional<S> expect;for(auto&s:all){unsigned r=0;for(char c:p+s)r=(r*10+unsigned(c-'0'))%m;if(!r){expect=s;break;}}
    assert(append_digits_to_multiple(p,m,a)==expect);++checks;
 }
 VS src=words(3,"19");
 for(auto&a:src)for(auto&b:src){std::vector<std::optional<S>> best(a.size()+b.size()+1);auto go=[&](auto&& self,Z i,Z j,S x)->void{
      if(!best[x.size()]||x>*best[x.size()])best[x.size()]=x;
      for(Z k=i;k<a.size();++k)self(self,k+1,j,x+a[k]);
      for(Z k=j;k<b.size();++k)self(self,i,k+1,x+b[k]);
    };go(go,0,0,"");for(Z k=0;k<best.size();++k){assert(maximum_two_source_number(a,b,k)==best[k]);++checks;}
 }
 for(int rep=0;rep<450;rep++){VS p;for(int i=0;i<6;i++)p.push_back(std::to_string(1+rng()%80));std::vector<std::string_view> v(p.begin(),p.end());auto w=increasing_append_sort(v);
    unsigned long last=0;for(Z i=0;i<p.size();++i){auto val=std::stoul(p[i]),lo=val,hi=val;
      while(hi<=last){lo*=10;hi=10*hi+9;}auto optimal=std::max(lo,last+1);assert(std::stoul(w[i])==optimal&&w[i].starts_with(p[i]));last=optimal;++checks;}
 }
 S all9(30,'9');auto big=additive_decimal_split(all9+"1"+"1"+S(30,'0'));assert(big);
 assert(!maximum_two_source_number("1","2",3));assert(!erase_digits_to_multiple("",1));assert(!DecimalSumTriangle("").at(0,0));
 std::cout<<checks<<" independent comparisons passed\n";
}
