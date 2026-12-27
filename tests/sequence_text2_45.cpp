#include "../daily/string/BracketWalksAndLiteralAssembly.hpp"
#include <queue>
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using Z=std::size_t;using S=std::string;static Z checks;
template<class F>static void words(const S&abc,int n,F&& f,S w={}){f(w);if(n)for(char c:abc)words(abc,n-1,f,w+c);}
static bool dyck(const S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return !h;}
static void brackets(){auto bfs_walk=[](const S&s){if(s.empty()||s.front()==')')return false;int n=int(s.size()),cap=5*n+8;std::vector<std::vector<bool>>seen(n,std::vector<bool>(cap+1));std::queue<std::pair<int,int>> q;q.emplace(0,1);seen[0][1]=true;while(!q.empty()){auto [i,h]=q.front();q.pop();if(i==n-1&&!h)return true;for(int k:{i-1,i+1}){if(k<0||k>=n)continue;int nh=h+(s[k]=='('?1:-1);if(nh>=0&&nh<=cap&&!seen[k][nh]){seen[k][nh]=true;q.emplace(k,nh);}}}return false;};
    words("()",9,[&](S s){DynamicDyckWalkOnWord ix(s);assert(ix.possible()==bfs_walk(s));++checks;for(Z i=0;i<s.size();++i){s[i]=s[i]=='('?')':'(';assert(ix.flip(i)==bfs_walk(s));++checks;}});
    std::map<S,int> cost;words("()",6,[&](S s){std::set<S> seen{s};std::vector<S> layer{s};int d=0;for(;;++d){if(std::any_of(layer.begin(),layer.end(),[](const S& w){return dyck(w);}))break;std::vector<S> next;auto visit=[&](S x){if(seen.insert(x).second)next.push_back(x);};
        for(auto& w:layer){for(Z i=0;i<=w.size();++i){for(char c:S("()")){auto x=w;x.insert(i,1,c);visit(x);}for(auto j=i+2;j<=w.size();++j){auto x=w;std::rotate(x.begin()+i,x.begin()+j-1,x.begin()+j);visit(x);}}}layer.swap(next);}
        cost[s]=d;
    });words("()",6,[&](S s){int sum=0;for(Z l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r)sum+=cost[s.substr(l,r-l)];assert(sum_balancing_costs_by_rotations_or_insertions(s)==sum);++checks;});
}
static void assembly(){std::mt19937 g(4545);for(int z=0;z<4100;++z){auto gen=[&](int n,int a){S w;while(n--)w+=char('a'+g()%a);return w;};std::vector<S> ws(g()%6);for(auto& w:ws)w=gen(g()%8,3);auto t=gen(g()%10,3);std::vector<bool> ok(t.size()+1);ok[0]=true;for(Z i=0;i<t.size();++i)if(ok[i])for(auto& w:ws)for(Z l=0;l<w.size();++l)for(Z k=2;l+k<=w.size();++k)if(t.compare(i,k,w,l,k)==0)ok[i+k]=true;
        auto plan=spell_by_multiword_factors_of_length_at_least_two(ws,t);assert(bool(plan)==ok.back());if(plan){S out;for(auto [i,l,k]:*plan){assert(i<ws.size()&&l+k<=ws[i].size()&&k>=2);out+=ws[i].substr(l,k);}assert(out==t);}++checks;
        int alphabet=int(g()%6)+1,n=g()%11;auto s=gen(n,alphabet),a=gen(n,alphabet),b=gen(n,alphabet),key=S{};for(int j=0;j<alphabet;++j)key+=char('a'+j);auto apply=[&](const S& code){S w;for(char c:s)w+=code[c-'a'];return w;};std::optional<S> best;do{auto w=apply(key);if(a<=w&&w<=b&&(!best||w<*best))best=w;}while(std::next_permutation(key.begin(),key.end()));
        auto p=relabel_word_into_lexicographic_interval(s,a,b,alphabet);assert(bool(p)==bool(best));if(p){assert(apply(*p)==*best);auto x=*p;std::sort(x.begin(),x.end());assert(x==key);}++checks;
    }}
static void local(){words("ab",6,[](S s){std::set<S> seen{s};std::vector<S> todo{s};Z best=s.size();for(Z i=0;i<todo.size();++i){auto w=todo[i];best=std::min(best,w.size());for(Z j=0;j+1<w.size();++j)if(w[j]==w[j+1])for(char c:S("abc")){auto x=w;x.erase(j,1);x[j]=c;if(seen.insert(x).second)todo.push_back(x);}}
    auto p=shortest_by_equal_pair_repaint_merge(s,'c');auto got=s;for(auto [i,c]:p.steps){assert(i+1<got.size()&&got[i]==got[i+1]);got.erase(i,1);got[i]=c;}assert(got.size()==best&&p.length==best);if(!p.steps.empty())assert(got=="c");++checks;
    seen={s};for(int n=0;n<=5;++n){assert(*seen.begin()==least_word_after_exact_reversals_or_mirror_appends(s,n));++checks;std::set<S> next;for(auto& w:seen){S rev(w.rbegin(),w.rend());next.insert(rev);next.insert(w+rev);}seen.swap(next);}
    auto score=[](const S& w){int x=w.empty()?0:2;for(Z i=1;i<w.size();++i)x+=1+(w[i]!=w[i-1]);return x;};for(auto a:{"a","b","ac","abc"}){int high=0;for(Z i=0;i<=s.size();++i)for(char c:S(a)){auto w=s;w.insert(i,1,c);high=std::max(high,score(w));}auto v=*maximize_typing_transitions_by_one_insertion(s,a);auto w=s;w.insert(v.index,1,v.letter);assert(v.score==std::uint64_t(high)&&score(w)==high);++checks;}
    std::set<S> reach{s};todo={s};for(Z i=0;i<todo.size();++i){auto w=todo[i];for(char c:S("ab")){auto j=w.find(c);if(j!=w.npos){auto x=w;x.erase(j,1);if(reach.insert(x).second)todo.push_back(x);}}}words("ab",5,[&](S t){auto a=erase_chosen_letters_first_occurrences(s,t);assert(bool(a)==reach.contains(t));if(a){auto w=s;for(Z j=0;j<a->size();++j){auto i=(*a)[j]-j;assert(w.find(w[i])==i);w.erase(i,1);}assert(w==t);}++checks;});
});}
static void scores(){std::map<std::pair<S,bool>,long long> cache;auto score=[&](auto&& self,S w,bool first)->long long{if(w.empty())return 0;auto key=std::pair{w,first};if(cache.contains(key))return cache[key];long long v=first?-10000:10000;if(first)v=self(self,w,false);
    for(Z l=0;l<w.size();++l){int sum=0;for(auto r=l+1;r<=w.size();++r){sum+=w[r-1]-'a'+1;if((r-l)%2==(first?0:1)){auto t=w;t.erase(l,r-l);auto got=self(self,t,!first)+(first?sum:-sum);v=first?std::max(v,got):std::min(v,got);}}}return cache[key]=v;};words("abc",6,[&](S s){assert(even_odd_factor_take_game_margin(s)==score(score,s,true));++checks;});
    std::mt19937 g(54);for(int z=0;z<1400;++z){int d=0,max=0;S s;std::map<int,std::vector<S>> want;for(int i=0;i<30;++i){int k=g()%4;if(k==0&&d){s+=')';--d;}else if(k==1){s+='(';++d;max=std::max(max,d);}else{if(!s.empty()&&s.back()=='x')s+='_';S w(g()%5+1,'x');s+=w;want[d].push_back(w);}}s+=S(d,')');auto levels=word_runs_by_parenthesis_depth(s);assert(levels.size()==Z(max+1));for(int i=0;i<=max;++i){Z best=0;for(auto& w:want[i])best=std::max(best,w.size());assert(levels[i].words==want[i].size()&&levels[i].longest==best);}++checks;}}
int main(){brackets();assembly();local();scores();std::cout<<checks<<" independent checks\n";}
