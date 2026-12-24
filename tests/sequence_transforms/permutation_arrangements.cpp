#include "../../daily/algorithm/PermutationArrangementPlans.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <string>
using namespace eez::daily::arrangement;
using V=std::vector<int>;
using U=std::uint64_t;
using Graph=std::map<V,int>;
static U checks=0;
#define CHECK(c) do { ++checks; if(!(c)) {std::cerr<<"failure at line "<<__LINE__<<'\n';std::abort();} } while(false)
static V ident(int n){V a(n);std::iota(a.begin(),a.end(),0);return a;}
template<class Done,class Moves> Graph distances(const std::vector<V>& space,Done done,Moves moves){
    Graph dist;std::queue<V> qu;for(const auto& a:space)if(done(a)){dist[a]=0;qu.push(a);}
    while(!qu.empty()){auto a=qu.front();qu.pop();int d=dist.at(a);
        moves(a,[&](const V& b){if(dist.emplace(b,d+1).second)qu.push(b);});}
    return dist;
}
static auto swap_moves=[](const V& a,auto emit){auto b=a;for(int i=0;i<(int)a.size();++i)
    for(int j=0;j<i;++j){std::swap(b[i],b[j]);emit(b);std::swap(b[i],b[j]);}};
static bool one_cycle(const V& a){
    if(a.empty()) return true;
    int i=a[0],k=1;while(i!=0){i=a[i];++k;}return k==(int)a.size();
}
static bool paired(const V& a){for(int i=0;i<(int)a.size();i+=2) if((a[i]^1)!=a[i+1])return false;return true;}
static void test_perms(int n){
    auto a=ident(n);std::vector<V> all;
    do{all.push_back(a);}while(std::next_permutation(a.begin(),a.end()));
    auto cyc=distances(all,one_cycle,swap_moves);
    auto couples=(n%2==0)?distances(all,paired,swap_moves):Graph{};
    // Reverse a complete optional-swap pass, obtaining all predecessors.
    auto scan=distances(all,[&](const V& v){return v==ident(n);},[&](const V& v,auto emit){
        for(int mask=0;mask<(1<<std::max(0,n-1));++mask){
            V b=v;for(int j=n-2;j>=0;--j)if((mask>>j)&1)std::swap(b[j],b[j+1]);emit(b);
        }
    });
    for(auto p:all){
        auto cp=n?join_permutation_cycles(p):std::vector<Swap>{};auto b=p;
        for(auto [i,j]:cp)std::swap(b[i],b[j]);
        CHECK(one_cycle(b)&&(int)cp.size()==cyc.at(p));
        if(n%2==0){auto ws=seat_couples(p);b=p;for(auto [i,j]:ws)std::swap(b[i],b[j]);CHECK(paired(b)&&(int)ws.size()==couples.at(p));}
        CHECK(minimum_left_to_right_swap_passes(p)==scan.at(p));
        auto shifts=descending_prefix_rotations(p);b=p;
        for(int k=n;k>0;--k){int t=shifts[k-1];CHECK(0<=t&&t<k);std::rotate(b.begin(),b.begin()+k-t,b.begin()+k);}
        CHECK(b==ident(n));
        for(int mask=0;mask<(1<<n);++mask){b=p;for(int i=0;i<n;++i)b[i]=(b[i]+1)*((mask>>i&1)?-1:1);
            auto ops=burnt_pancake_plan(b);CHECK((int)ops.size()<=3*n);
            for(int k:ops){CHECK(1<=k&&k<=n);std::reverse(b.begin(),b.begin()+k);for(int j=0;j<k;++j)b[j]=-b[j];}
            for(int i=0;i<n;++i)CHECK(b[i]==i+1);
        }
    }
    for(int seed=0;seed<5;++seed){
        using Node=std::pair<U,V>;std::vector<std::uint32_t>w(n);
        for(int i=0;i<n;++i)w[i]=seed==4?UINT32_MAX-i:((i*i+3*i+seed*7)%(5+seed*3));
        std::map<V,U> dist;auto init=ident(n);dist[init]=0;
        std::priority_queue<Node,std::vector<Node>,std::greater<Node>> q;q.push({0,init});
        while(!q.empty()){auto [d,b]=q.top();q.pop();if(d!=dist.at(b))continue;
            for(int i=0;i<n;++i)for(int j=0;j<i;++j){
                U c=d+U(w[b[i]])+w[b[j]];std::swap(b[i],b[j]);
                if(!dist.count(b)||c<dist.at(b)){dist[b]=c;q.push({c,b});}std::swap(b[i],b[j]);}}
        for(const auto& p:all)CHECK(minimum_weighted_swap_cost(p,w)==dist.at(p));
    }
}
static std::vector<V> words(int n,int base){std::vector<V> curr{V{}};while(n--){std::vector<V> next;for(auto a:curr){a.push_back(0);for(int x=0;x<base;++x){a.back()=x;next.push_back(a);}}curr.swap(next);}return curr;}
static bool wiggle(const V& v){for(int i=1;i<(int)v.size();++i)if(i%2?(v[i-1]>=v[i]):(v[i-1]<=v[i]))return false;return true;}
static void test_words(int n){
    auto all=words(n,3);std::map<V,bool> wig;
    for(auto v:all){bool ok=wiggle(v);std::sort(v.begin(),v.end());wig[v]|=ok;}
    for(auto p:all){
        auto sorted=p;std::sort(sorted.begin(),sorted.end());auto w=strict_wiggle(p);
        CHECK(bool(w)==wig.at(sorted));if(w){CHECK(wiggle(*w));std::sort(w->begin(),w->end());CHECK(*w==sorted);}
        V best=p;
        for(int i=0;i<n;++i)for(int j=i+1;j<=n;++j){V v=p;std::reverse(v.begin()+i,v.begin()+j);best=std::min(best,v);}
        auto [l,r]=lexicographic_one_reversal(p);auto v=p;std::reverse(v.begin()+l,v.begin()+r);CHECK(v==best);
        auto ends=independent_sort_chunks(p);int chunks=0;
        if(n)for(int mask=0;mask<(1<<(n-1));++mask){auto b=p;int old=0,k=0;
            for(int j=1;j<=n;++j)if(j==n||(mask>>(j-1)&1)){std::sort(b.begin()+old,b.begin()+j);old=j;++k;}
            if(b==sorted)chunks=std::max(chunks,k);}
        CHECK(chunks==(int)ends.size());v=p;int old=0;for(int j:ends){std::sort(v.begin()+old,v.begin()+j);old=j;}CHECK(v==sorted);
        auto c=group_color_blocks(p,3);auto order=ident(3);U optimum=UINT64_MAX,own=0;
        do {int rank[3]{};for(int j=0;j<3;++j)rank[order[j]]=j;U inv=0;
            for(int i=0;i<n;++i)for(int j=0;j<i;++j)inv+=rank[p[j]]>rank[p[i]];
            if(order==c.order){own=inv;} optimum=std::min(optimum,inv);
        }while(std::next_permutation(order.begin(),order.end()));CHECK(c.cost==optimum&&own==optimum);
        if(n>5)continue;
        Graph d;V cur=p;
        auto dfs=[&](auto&& self,int i,int depth)->void{if(i==n){auto [it,ok]=d.emplace(cur,depth);if(!ok)it->second=std::min(it->second,depth);return;}
            self(self,i+1,depth);
            for(int end=i+2;end<=n;++end){std::reverse(cur.begin()+i,cur.begin()+end);self(self,end,depth+1);std::reverse(cur.begin()+i,cur.begin()+end);}};
        dfs(dfs,0,0);
        for(const auto& q:all){auto sol=minimum_disjoint_reversals(p,q);CHECK(bool(sol)==d.contains(q));
            if(sol){CHECK((int)sol->size()==d.at(q));auto b=p;int j=0;for(auto [i,e]:*sol){CHECK(j<=i&&i<e&&e<=n);std::reverse(b.begin()+i,b.begin()+e);j=e;}CHECK(b==q);}}
    }
}
static void test_marks(int n){
    auto all=words(n,2);
    for(int k=0;k<=n+1;++k){
        auto goal=[&](const V& v){int run=0;if(k==0)return true;for(int x:v){run=x?run+1:0;if(run>=k)return true;}return false;};
        auto graph=distances(all,goal,[&](const V& v,auto emit){V b=v;for(int i=1;i<n;++i){std::swap(b[i-1],b[i]);emit(b);std::swap(b[i-1],b[i]);}});
        for(const auto& p:all){auto z=gather_k_marks(p,k);CHECK(bool(z)==graph.contains(p));
            if(z){CHECK(z->cost==static_cast<U>(graph.at(p)));V marks;for(int i=0;i<n;++i)if(p[i])marks.push_back(i);
                U total=0;for(int i=0;i<k;++i)total+=std::abs(marks.at(z->first_mark+i)-(z->left+i));CHECK(total==z->cost);}}
    }
}
int main(){
    for(int n=0;n<=6;++n)test_perms(n);
    for(int n=0;n<=7;++n)test_words(n);
    for(int n=0;n<=9;++n)test_marks(n);
    CHECK(!minimum_disjoint_reversals(V{1},V{}));
    auto p=ident(200000);std::reverse(p.begin(),p.end());auto shifts=descending_prefix_rotations(p);
    CHECK(shifts.size()==p.size()&&minimum_left_to_right_swap_passes(p)==199999);
    CHECK(group_color_blocks({0,19,0,19},20).cost==1);
    bool invalid=false;try{(void)burnt_pancake_plan({std::numeric_limits<int>::min()});}catch(const std::invalid_argument&){invalid=true;}CHECK(invalid);
    std::cout<<checks<<" checks passed\n";
}
