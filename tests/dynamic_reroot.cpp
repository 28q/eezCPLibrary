#include "../fast/tree/DynamicReroot.hpp"
#include <cassert>
#include <random>
#include <string>
struct Policy{
 using I=long long;static constexpr I mod=998244353;
 using vertex_type=I;struct A{I x,y;};using edge_type=A;using value_type=A;struct map_type{I a,b,p,q,k;};
 A identity()const{return {0,0};}
 A combine(A a,A b)const{return {(a.x+b.x)%mod,(a.y+b.y)%mod};}
 A finish(I v,A x)const{return {(x.x+v)%mod,(x.y+1)%mod};}
 A lift(A e,A v)const{return {(e.x*v.x+e.y*v.y)%mod,v.y};}
 map_type pass(I v,A e,A a,A b)const{A c=finish(v,combine(a,b));return {e.x,e.y,c.x,c.y,1};}
 map_type identity_map()const{return {1,0,0,0,1};}
 map_type constant(A v)const{return {0,0,v.x,v.y,0};}
 A apply(map_type a,A b)const{return {(a.a*b.x+a.b*b.y+a.p)%mod,(a.k*b.y+a.q)%mod};}
 map_type compose(map_type a,map_type b)const{return {a.a*b.a%mod,(a.a*b.b+a.b*b.k)%mod,(a.a*b.p+a.b*b.q+a.p)%mod,(a.k*b.q+a.q)%mod,a.k*b.k};}
};
using D=eez::fast::DynamicReroot<Policy>;
using A=Policy::A;
bool eq(A a,A b){return a.x==b.x&&a.y==b.y;}
struct Ref{
 std::vector<long long> weights;
 std::vector<D::Edge> edges;
 std::vector<std::vector<int>> adj;
 std::vector<int> order,back;
 std::vector<A> sub;
 Ref(const std::vector<long long>& a,const std::vector<D::Edge>& e):weights(a),edges(e),adj(a.size()),back(a.size()),sub(a.size()){
  for(int i=0;i<int(e.size());++i){adj[e[i].u].push_back(2*i);adj[e[i].v].push_back(2*i+1);}
  order.reserve(a.size());
 }
 int to(int id)const{return id%2? edges[id/2].u:edges[id/2].v;}
 A lift(int id,A a)const{return Policy{}.lift(id%2? edges[id/2].vu:edges[id/2].uv,a);}
 A root(int r,int omit=-1){
  order.clear();order.push_back(r);back[r]=-1;
  for(size_t i=0;i<order.size();++i){
   int u=order[i];for(int a:adj[u])if(a!=back[u]&&a/2!=omit){int v=to(a);back[v]=a^1;order.push_back(v);}
  }
  for(auto i=order.rbegin();i!=order.rend();++i){
   int u=*i;A z{weights[u],1};
   for(int a:adj[u])if(a!=back[u]&&a/2!=omit)z=Policy{}.combine(z,lift(a^1,sub[to(a)]));
   sub[u]=z;
  }
  return sub[r];
 }
 std::vector<A> all(){
  root(0);auto a=sub;
  for(size_t i=1;i<order.size();++i){
   int v=order[i],edge=back[v],p=to(edge);
   A part=lift(edge,sub[v]);
   A rest{(a[p].x-part.x+Policy::mod)%Policy::mod,(a[p].y-part.y+Policy::mod)%Policy::mod};
   a[v]=Policy{}.combine(sub[v],lift(edge^1,rest));
  }
  return a;
 }
};

struct Ordered{
 using value_type=std::string;using vertex_type=char;using edge_type=char;
 struct map_type{std::string a,b;bool keep;};
 std::string identity()const{return {};}
 std::string combine(std::string a,std::string b)const{return a+b;}
 std::string finish(char v,std::string x)const{return x+v;}
 std::string lift(char e,std::string x)const{return e+x;}
 map_type pass(char v,char e,std::string a,std::string b)const{return {a+e,b+v,true};}
 map_type identity_map()const{return {{},{},true};}
 map_type constant(std::string x)const{return {x,{},false};}
 std::string apply(map_type f,std::string x)const{return f.a+(f.keep?x:f.b)+(f.keep?f.b:"");}
 map_type compose(map_type f,map_type g)const{
  if(!f.keep)return f;
  if(!g.keep)return constant(apply(f,apply(g,{})));
  return {f.a+g.a,g.b+f.b,true};
 }
};
int main(){
 eez::fast::DynamicReroot<Ordered> ordered({'A','B','C'},{{0,2,'x','z'},{0,1,'w','y'}},{});
 assert(ordered.root(0)=="zCyBA"&&ordered.root(1)=="wzCAB"&&ordered.root(2)=="xyBAC");
 ordered.set_vertex(2,'D');
 assert(ordered.message(1,0)=="zDA"&&ordered.root(1)=="wzDAB");

 std::mt19937 rng(4831);
 for(int tc=0;tc<300;++tc){
  int n=2+rng()%36;
  auto value=[&]{return static_cast<long long>(rng()%Policy::mod);};
  auto random_edge=[&]{return A{value(),value()};};
  std::vector<long long> a(n);for(auto&x:a)x=value();
  std::vector<D::Edge> e;
  for(int i=1;i<n;++i)if(rng()%4 || e.empty()){
   int u=i,v=rng()%i;if(rng()%2)std::swap(u,v);
   e.push_back({u,v,random_edge(),random_edge()});
  }
  std::shuffle(e.begin(),e.end(),rng);
  D d(a,e,{});Ref ref(a,e);
  for(int step=0;step<120;++step){
   int id=rng()%e.size(),v=rng()%n;
   if(step%2){auto x=random_edge(),y=random_edge();d.set_edge(id,x,y);ref.edges[id].uv=x;ref.edges[id].vu=y;}
   else{auto x=value();d.set_vertex(v,x);ref.weights[v]=x;}
   assert(eq(d.root(v),ref.root(v)));
   for(int u:{e[id].u,e[id].v})assert(eq(d.message(id,u),ref.root(u,id)));
  }
 }
 D single({8},{},{});assert(eq(single.root(0),A{8,1}));
 int rejected=0;
 try{(void)single.root(1);}catch(const std::out_of_range&){++rejected;}
 try{D invalid({1,2,3},{{0,1,{1,0},{1,0}},{0,1,{1,0},{1,0}}},{});}
 catch(const std::invalid_argument&){++rejected;}
 assert(rejected==2);
}
