#include "../daily/string/WordCompositionAndRailRepairs.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static Z radius(const S& w,int k){std::array<Z,26> best{};for(Z i=0,j;i<w.size();i=j){for(j=i+1;j<w.size()&&w[j]==w[i];++j){}best[w[i]-'a']=std::max(best[w[i]-'a'],j-i);}return *std::min_element(best.begin(),best.begin()+k);}
static bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void a(){words("ab?",5,[](S s){Z best=0;auto f=[&](auto&& self,S w)->void{auto p=w.find('?');if(p==w.npos){best=std::max(best,radius(w,2));return;}for(char c:{'a','b'}){w[p]=c;self(self,w);}};f(f,s);
        auto p=maximize_smallest_monochromatic_letter_run(s,2);assert(best==p.width&&radius(p.word,2)==best);for(Z i=0;i<s.size();++i)assert(s[i]=='?'||p.word[i]==s[i]);++checks;});
    for(int n=0;n<=4;++n){std::vector<S> all;words("ab",2*n,[&](S s){if(int(s.size())==2*n)all.push_back(s);});std::set<S> visited;
        for(auto& init:all)if(!visited.count(init)){std::vector<S> q{init};visited.insert(init);std::set<S> targets;for(Z at=0;at<q.size();++at){auto v=q[at];if(v.substr(0,n)==v.substr(n))targets.insert(v.substr(n));
            for(int k=1;k<=n;++k){auto w=v;for(int i=0;i<k;++i)std::swap(w[i],w[2*n-k+i]);if(visited.insert(w).second)q.push_back(w);}}
            for(auto& s:q){auto u=equal_rows_by_prefix_suffix_exchange(s.substr(0,n),s.substr(n));assert(bool(u)==!targets.empty()&&(!u||targets.count(*u)));++checks;}}}
    std::vector<std::pair<S,Z>> expr{{"()",0}};for(int d=0;d<3;++d){auto old=expr;expr.clear();for(auto& [x,i]:old){expr.emplace_back("("+x+")",i);for(auto& [y,j]:old)expr.emplace_back("("+x+")->("+y+")",std::max(i+1,j));}}
    for(auto& [x,v]:expr){assert(order_of_unit_arrow_type(x)==v);++checks;}
    for(S bad:{"","(",")","()()","(->)","()->","()-->","(()","(()->)", "())->()"})assert(!order_of_unit_arrow_type(bad));
    for(int n=0;n<=4;++n){std::vector<S> v;words("abc",n,[&](S w){if(int(w.size())==n)v.push_back(w);});for(auto& s:v)for(int k=1;k<=3;++k){std::set<S> seen{s};std::vector<S> q{s};
        for(Z i=0;i<q.size();++i){auto x=q[i];auto add=[&](S w){if(seen.insert(w).second)q.push_back(w);};for(int j=0;j+1<n;++j){auto w=x;std::swap(w[j],w[j+1]);add(w);}for(int l=0;l+k<=n;++l){
            if(x[l]=='c')continue;
            S w=x;bool same=true;for(int j=0;j<k;++j){same&=x[l+j]==x[l];++w[l+j];}if(same)add(w);}}
        for(auto& t:v){assert(bool(adjacent_reordering_with_equal_batch_promotions(s,t,k))==bool(seen.count(t)));++checks;}}}
}
static void b(){std::mt19937 g(3131);for(int z=0;z<1500;++z){std::vector<S> a(g()%9);for(auto& w:a){int n=g()%4;while(n--)w+=char('a'+g()%3);}std::optional<S> best;for(unsigned m=0;m<(1u<<a.size());++m){S w;for(Z i=0;i<a.size();++i)w=(m&(1u<<i))?a[i]+w:w+a[i];if(!best||w<*best)best=w;}
        auto p=least_word_by_ordered_whole_piece_end_inserts(a);S out;for(Z j=0;j<a.size();++j)out=p.prepend[j]?a[j]+out:out+a[j];assert(p.word==*best&&out==*best);++checks;}
    words("su",7,[](S s){auto valid=[](const S& w){if(std::count(w.begin(),w.end(),'s')<2)return false;for(Z i=0;i<w.size();++i)if(w[i]=='u'){std::vector<Z> d;for(Z j=0;j<w.size();++j)if(w[j]=='s')d.push_back(i>j?i-j:j-i);std::sort(d.begin(),d.end());if(d[0]!=d[1])return false;}return true;};
        std::optional<Z> best;for(unsigned m=0;m<(1u<<s.size());++m){S w=s;Z d=0;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){d+=w[j]!='s';w[j]='s';}if(valid(w)&&(!best||d<*best))best=d;}
        auto p=force_equal_nearest_marker_distances(s);assert(bool(best)==bool(p));if(p)assert(p->first==*best&&valid(p->second));++checks;});
    for(int z=0;z<2000;++z){S a,b,c;int n=g()%4;for(int i=0;i<n;++i){a+=char('a'+g()%3);b+=char('a'+g()%3);c+=char('a'+g()%3);}auto match=[](const S& s,const S& p){for(Z i=0;i<s.size();++i)if(p[i]>'Z'?s[i]!=p[i]:s[i]==char('a'+p[i]-'A'))return false;return true;};
        bool found=false;words("abcABCD",n,[&](S pat){if(int(pat.size())==n)found|=match(a,pat)&&match(b,pat)&&!match(c,pat);});auto p=letter_template_accepting_two_rejecting_third(a,b,c);
        assert(found==bool(p));if(p)assert(match(a,*p)&&match(b,*p)&&!match(c,*p));++checks;}
    for(Z n=0;n<6;++n)for(S r:{"a","b","bc","ab","caa"}){std::set<S> seen{S(n,'a')},cur=seen;for(int step=0;step<7;++step){std::set<S> next;for(auto& w:cur)for(Z j=0;j<w.size();++j)if(w[j]=='a'){
            auto v=w.substr(0,j)+r+w.substr(j+1);if(seen.insert(v).second)next.insert(v);}
        cur=std::move(next);if(seen.size()>20000)break;}
        auto p=count_a_replacements_from_uniform_source(n,r);if(p.infinite)assert(!cur.empty()&&n&&r.size()>1&&r.find('a')!=r.npos);else assert(seen.size()==(Z(1)<<p.power_of_two));++checks;}
    for(int n=1;n<=8;++n){words("abc",n,[&](S s){if(int(s.size())!=n||!std::is_sorted(s.begin(),s.end()))return;auto a=fewest_equal_length_palindromes_from_character_bag(s);S bag;for(auto& x:a){assert(x.size()*a.size()==s.size()&&pal(x));bag+=x;}std::sort(bag.begin(),bag.end());assert(bag==s);
        Z best=n;do{for(int k=1;k<=n;++k)if(n%k==0){bool yes=true;for(int i=0;i<n;i+=n/k)yes&=pal(s.substr(i,n/k));if(yes)best=std::min(best,Z(k));}}while(std::next_permutation(s.begin(),s.end()));assert(a.size()==best);++checks;});}
    words("01",7,[](S s){auto p=rotate_one_subsequence_to_create_binary_twins(s);bool yes=false;if(s.size()%2==0){for(unsigned m=0;m<(1u<<s.size())&&!yes;++m){S w=s;std::vector<Z> ind;for(Z i=0;i<w.size();++i)if(m&(1u<<i))ind.push_back(i);
            for(Z i=0;i<ind.size();++i)w[ind[(i+1)%ind.size()]]=s[ind[i]];
            for(unsigned part=0;part<(1u<<w.size());++part){S x,y;for(Z i=0;i<w.size();++i)((part&(1u<<i))?x:y)+=w[i];if(x==y){yes=true;break;}}}}
        assert(bool(p)==yes);if(p){S w=s;auto& r=p->rotate_right;for(Z i=0;i<r.size();++i)w.at(r[(i+1)%r.size()])=s.at(r[i]);S a,b;for(Z i:p->first)a+=w.at(i);for(Z i:p->second)b+=w.at(i);assert(a==b);}++checks;});
}
int main(){a();b();std::cout<<checks<<" independent checks\n";}
