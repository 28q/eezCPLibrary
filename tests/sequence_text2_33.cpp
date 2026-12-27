#include "../daily/string/OrderedWordChoiceAndRotationProfiles.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;using U=std::uint64_t;static Z checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S& w){return std::equal(w.begin(),w.end(),w.rbegin());}
static void first(){std::mt19937 g(733);for(int z=0;z<550;++z){Z n=g()%7;std::vector<S>w(n);for(auto& s:w){Z m=g()%4;while(m--)s+=char('a'+g()%3);}std::vector<std::optional<S>> best(n+2);
        auto enumerate=[&](auto&& self,unsigned m,S s,Z k)->void{if(!best[k]||s<*best[k])best[k]=s;for(Z i=0;i<n;++i)if(!(m&(1u<<i)))self(self,m|(1u<<i),s+w[i],k+1);};enumerate(enumerate,0,"",0);
        for(Z i=0;i<=n+1;++i){assert(least_concatenation_of_exactly_k_word_cards(w,i)==best[i]);++checks;}}
    for(int n=0;n<=5;++n){words("ab",n,[&](S a){if(a.size()!=Z(n))return;words("ab",n,[&](S b){if(a.size()!=b.size())return;U v=0;for(Z i=0;i<a.size();++i)for(Z j=0;j<b.size();++j)v+=(a.substr(i)+a.substr(0,i))<=(b.substr(j)+b.substr(0,j));assert(count_ordered_rotation_pairs_not_greater(a,b)==v);++checks;});});}
    words("a,\"",7,[](S s){auto p=rewrite_delimiters_outside_paired_quotes(s);auto quotes=std::count(s.begin(),s.end(),'"');assert(bool(p)==(quotes%2==0));if(p){auto w=s;std::vector<Z> idx;for(Z i=0;i<w.size();++i)if(s[i]==','&&std::count(s.begin(),s.begin()+i,'"')%2==0){w[i]='.';idx.push_back(i);}assert(w==p->word&&idx==p->changed);}++checks;});
    words("abc",7,[](S s){std::vector<Z> w;for(Z d=1;d<s.size();++d){Z v=0;for(Z len=1;len<=s.size()-d;++len)if(std::mismatch(s.begin(),s.begin()+len,s.begin()+d,[](char a,char b){return a!=b;}).first==s.begin()+len)v=len;w.push_back(v);}assert(all_shifts_initial_derangement_lengths(s)==w);++checks;});
    for(int it=0;it<750;++it){S s;Z n=1+g()%11;for(Z j=0;j<n;++j)s+=char('a'+g()%4);DynamicSortedWordFactorIndex ix(s);for(int q=0;q<5;++q){Z at=g()%n;char c=char('a'+g()%4);s[at]=c;ix.assign(at,c);auto v=s;std::sort(v.begin(),v.end());for(Z l=0;l<=n;++l)for(Z r=l;r<=n;++r){assert(ix.is_sorted_global_factor(l,r)==(v.find(s.substr(l,r-l))!=v.npos));++checks;}}}
    for(Z n=1;n<=6;++n){std::vector<S> all;words("ab",int(n),[&](S s){if(s.size()==n)all.push_back(s);});for(auto [a,b]:std::vector<std::pair<unsigned,unsigned>>{{1,3},{0,5},{5,0},{2,1}}){std::map<S,U>d;
            for(auto& s:all)d[s]=pal(s)?0:1000;
            for(Z t=0;t<=all.size();++t){bool change=false;for(auto& s:all){auto best=std::min(d[s],a+d[s.substr(1)+s[0]]);for(Z i=0;i<n;++i){auto v=s;v[i]=v[i]=='a'?'b':'a';best=std::min(best,b+d[v]);}if(best<d[s]){d[s]=best;change=true;}}if(!change)break;}
            for(auto& s:all){auto p=minimize_left_rotation_and_palindrome_replacements(s,a,b);auto w=s.substr(p.shifts)+s.substr(0,p.shifts);U paid=p.shifts*a;for(Z i=0;i<n;++i)if(w[i]!=p.word[i])paid+=b;assert(p.cost==d[s]&&pal(p.word)&&paid==d[s]);++checks;}}}
}
static void second(){std::mt19937 g(3133);for(int it=0;it<2000;++it){Z n=g()%6;std::vector<std::vector<S>> bags(n);for(auto& b:bags){Z m=g()%4;for(Z i=0;i<m;++i){S s;Z len=g()%4;while(len--)s+=char('a'+g()%2);b.push_back(s);}}S target;Z len=g()%8;while(len--)target+=char('a'+g()%2);std::optional<Z> best;
        auto go=[&](auto&& self,Z i,S current,Z cost)->void{if(i==n){if(current==target&&(!best||cost<*best))best=cost;return;}self(self,i+1,current,cost);for(auto& s:bags[i])self(self,i+1,current+s,cost+1);};go(go,0,"",0);
        auto plan=minimum_ordered_bag_word_assembly(target,bags);assert(bool(plan)==bool(best));if(plan){S w;std::optional<Z> last;for(auto [a,b]:plan->choices){assert(!last||*last<a);last=a;w+=bags.at(a).at(b);}assert(w==target&&plan->choices.size()==*best);}++checks;}
    EarlierWordEndEditIndex ix;std::vector<S> prior;for(int it=0;it<900;++it){S s;Z n=g()%12;for(Z i=0;i<n;++i)s+=char('a'+g()%4);auto distance=[](const S& a,const S& b){Z k=0;while(k<a.size()&&k<b.size()&&a[k]==b[k])++k;return a.size()+b.size()-2*k;};Z best=s.size();for(auto& v:prior)best=std::min(best,distance(s,v));
        auto p=ix.nearest_then_insert(s);assert(p.cost==best&&distance(s,p.prior?prior.at(*p.prior):S{})==best);prior.push_back(s);++checks;}
    words("abc",7,[](S s){std::set<S> roots;for(unsigned m=1;m<(1u<<s.size());++m){S v;for(Z i=0;i<s.size();++i)if(m&(1u<<i))v+=s[i];if(v.size()%2==0&&v.substr(0,v.size()/2)==v.substr(v.size()/2))roots.insert(v.substr(v.size()/2));}assert(count_distinct_nonempty_square_subsequence_roots(s,11)==roots.size()%11);++checks;});
    words("ab()",7,[](S s){std::vector<Z> active,opens;std::optional<ScopeLetterError> want;for(Z i=0;i<s.size()&&!want;++i){
            if(s[i]=='(')opens.push_back(i);else if(s[i]==')'){if(opens.empty()){want=ScopeLetterError{i,{}};break;}while(!active.empty()&&active.back()>opens.back())active.pop_back();opens.pop_back();}
            else{for(auto j:active)if(s[j]==s[i]){want=ScopeLetterError{i,j};break;}active.push_back(i);}}if(!want&&!opens.empty())want=ScopeLetterError{opens.front(),{}};
        auto p=first_scoped_letter_conflict(s);assert(bool(p)==bool(want));if(p)assert(p->position==want->position&&p->previous==want->previous);++checks;});}
int main(){first();second();std::cout<<checks<<" independent checks\n";}
