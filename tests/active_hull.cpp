#include "../fast/geometry/ActiveHull.hpp"
#include <cassert>
#include <random>
using H = eez::fast::ActiveHull;
using P = H::Point;
using W = __int128_t;
struct HullOracle{
 const std::vector<P>&p;
 std::vector<int> s;
 std::vector<unsigned char> alive;
 HullOracle(const std::vector<P>&a):p(a),s(a.size()),alive(a.size(),1){
  std::iota(s.begin(),s.end(),0);
  std::sort(s.begin(),s.end(),[&](int x,int y){return p[x]!=p[y]?p[x]<p[y]:x<y;});
 }
 int min(long long a,long long b) const {
  auto val=[&](int i){return W(a)*p[i].first+W(b)*p[i].second;};
  int x=-1;for(int i:s)if(alive[i]&&(x<0||val(i)<val(x)))x=i;return x;
 }
 W cross(int a,int b,int c) const {
  auto [x,y]=p[a];auto [u,v]=p[b];auto [s0,t]=p[c];
  return W((long long)u-x)*((long long)t-y)-W((long long)v-y)*((long long)s0-x);
 }
 std::vector<int> boundary() const {
  std::vector<int> reps,low,up,res;
  std::vector<std::vector<int>> ids;
  for(int i:s)if(alive[i]){
   if(reps.empty() || p[i]!=p[reps.back()]){
    reps.push_back(i);ids.emplace_back();
   }
   ids.back().push_back(i);
  }
  auto put=[&](std::vector<int>&o,int i){
   while(o.size()>=2 && cross(reps[o[o.size()-2]],reps[o.back()],reps[i])<0)o.pop_back();
   o.push_back(i);
  };
  for(int i=0;i<int(reps.size());++i)put(low,i);
  for(int i=int(reps.size())-1;i>=0;--i)put(up,i);
  auto append=[&](int x){res.insert(res.end(),ids[x].begin(),ids[x].end());};
  for(int i:low)append(i);
  if(!std::equal(low.begin(),low.end(),up.rbegin(),up.rend()))
   for(int i=1;i+1<int(up.size());++i)append(up[i]);
  return res;
 }
};
int main(){
    std::mt19937 rng(16127);
    for(int tc=0;tc<500;++tc) {
        int n=rng()%41;
        std::vector<P> input(n);
        for(auto& [x,y]:input) {
            x=int(rng()%19)-9;y=int(rng()%19)-9;
            if(tc%9==0)y=x;
            if(tc%7==0)x=x<0?INT32_MIN:INT32_MAX;
            if(tc%5==0)y=y<0?INT32_MIN:INT32_MAX;
        }
        H h(input,tc%2==0);
        HullOracle o(input);
        if(tc%2)std::fill(o.alive.begin(),o.alive.end(),0);
        for(int q=0;q<110;++q) {
            if(q%9==0){
                auto expected=o.boundary();
                assert(h.peel_boundary()==expected);
                for(int i:expected)o.alive[i]=0;
            }else if(n){
                int i=rng()%n;bool active=rng()%2;
                assert(h.set_active(i,active)==(o.alive[i]!=active));
                o.alive[i]=active;
                assert(h.is_active(i)==active);
            }
            assert(h.size()==std::count(o.alive.begin(),o.alive.end(),1));
            for(auto [a,b]:std::vector<std::pair<long long,long long>>{
                    {int(rng()%61)-30,int(rng()%61)-30},{LLONG_MIN,LLONG_MAX},{0,0}}){
                assert(h.minimum(a,b).value_or(-1)==o.min(a,b));
            }
            assert(h.boundary()==o.boundary());
        }
        if(tc%3==0){
            auto layers=eez::fast::convex_layers(input);
            HullOracle initial(input);std::vector<int> want(n);
            int gone=0;
            for(int z=1;gone<n;++z) {
                for(int i:initial.boundary()){want[i]=z;initial.alive[i]=0;++gone;}
            }
            assert(layers==want);
        }
    }
    H empty({});
    assert(empty.peel_boundary().empty() && !empty.minimum(0,0));
    int bad=0;
    try { (void)empty.is_active(-1); } catch(const std::out_of_range&) {++bad;}
    try { (void)empty.set_active(0,true); } catch(const std::out_of_range&) {++bad;}
    assert(bad==2);
    std::vector<P> squares;
    for(int r=1;r<=2000;++r)
        for(P a:std::vector<P>{ {-r,-r},{-r,r},{r,r},{r,-r} })squares.push_back(a);
    auto levels=eez::fast::convex_layers(squares);
    for(int i=0;i<int(squares.size());++i)assert(levels[i]==2000-i/4);
}
