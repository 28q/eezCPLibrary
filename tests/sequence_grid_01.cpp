// Independent finite board oracles and witness replay.
#include "../daily/algorithm/CrossLightsOutPlan.hpp"
#include "../daily/algorithm/FixedRectangleBitBrush.hpp"
#include "../daily/algorithm/LineOverwriteRecovery.hpp"
#include "../daily/algorithm/MonochromeLayerPrinter.hpp"
#include "../daily/algorithm/OrderedSubmatrixDeletion.hpp"
#include "../daily/algorithm/PrefixRectangleUnitPlan.hpp"
#include "../daily/algorithm/RectangleStampCoverage.hpp"
#include "../daily/algorithm/SingleFloodRecolor.hpp"
#include "../daily/algorithm/SlidingTileReachability.hpp"
#include "../daily/algorithm/SquareOverwriteRecovery.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
using namespace eez::daily::board;
static int checks;
static void check(bool v){++checks;assert(v);}
Bits bits(int h,int w,int s){Bits v(h,std::string(w,'0'));for(int i=0;i<h;++i)for(int j=0;j<w;++j)v[i][j]+=int((s>>(i*w+j))&1);return v;}
Matrix mat(int h,int w,int s,int base=3){Matrix m(h,std::vector<std::int32_t>(w));for(auto& r:m)for(auto& x:r){x=s%base;s/=base;}return m;}
std::vector<int> distance(int count,const std::vector<int>& gen,int start,bool paint){
    std::vector<int>d(count,-1),q{start};d[start]=0;
    for(size_t i=0;i<q.size();++i)for(int m:gen){int nxt=paint?(q[i]|m):(q[i]^m);if(d[nxt]<0){d[nxt]=d[q[i]]+1;q.push_back(nxt);}}
    return d;
}
int rectmask(int w,int i,int j,int a,int b){int m=0;for(int y=i;y<i+a;++y)for(int x=j;x<j+b;++x)m|=1<<(y*w+x);return m;}
void brushes(){
 for(int h=1;h<=3;++h)for(int w=1;w<=3;++w){int size=1<<(h*w);const auto z=bits(h,w,0);
  std::vector<int> crosses;
  for(int i=0;i<h;++i)for(int j=0;j<w;++j){int m=0;for(int r=0;r<h;++r)for(int c=0;c<w;++c)if(std::abs(r-i)+std::abs(c-j)<=1)m|=1<<(r*w+c);crosses.push_back(m);}
  auto dd=distance(size,crosses,0,false);
  for(int k=0;k<size;++k){auto res=cross_lights_out(z,bits(h,w,k));check((res.verdict==LightsVerdict::solved)==(dd[k]>=0));if(dd[k]>=0){int y=0;for(auto [i,j]:res.presses)y^=crosses.at(i*w+j);check(y==k&&int(res.presses.size())==dd[k]);}}
  for(int a=1;a<=h+1;++a)for(int b=1;b<=w+1;++b){std::vector<int> gen;
   for(int i=0;i<=h-a;++i)for(int j=0;j<=w-b;++j)gen.push_back(rectmask(w,i,j,a,b));
   auto d=distance(size,gen,0,false);
   for(int k=0;k<size;++k){auto t=bits(h,w,k);auto v=fixed_rectangle_bit_brush(z,t,a,b);check(bool(v)==(d[k]>=0));if(v){int x=0;for(auto [i,j]:*v){check(i>=0&&j>=0&&i<=h-a&&j<=w-b);x^=rectmask(w,i,j,a,b);}check(x==k&&int(v->size())==d[k]);}}
   const int step=h*w<=6?1:101;
   for(int s=0;s<size;s+=step){auto ds=distance(size,gen,s,true);for(int k=0;k<size;++k){auto v=rectangle_stamp_coverage(bits(h,w,s),bits(h,w,k),a,b);
    check(bool(v)==(ds[k]>=0));if(v){int x=s;for(auto [i,j]:*v){check(i>=0&&j>=0&&i<=h-a&&j<=w-b);x|=rectmask(w,i,j,a,b);}check(x==k);}}}
  }
 }
 check(cross_lights_out({"00","00"},{"10","00"},1).verdict==LightsVerdict::width_limit);
 check(cross_lights_out({"0"},{"1"},1).presses.size()==1);
}
struct Paint{int i,j,a,b,col;};
Matrix painted(Matrix x,Paint m){for(int i=m.i;i<m.i+m.a;++i)for(int j=m.j;j<m.j+m.b;++j)x[i][j]=m.col;return x;}
void printers(){
 const int h=2,w=3,colors=3;Matrix zero=mat(h,w,0);
 for(int mode=0;mode<3;++mode){std::vector<Paint> moves;
    for(int c=1;c<=colors;++c)for(int i=0;i<h;++i)for(int j=0;j<w;++j)for(int a=1;a<=h-i;++a)for(int b=1;b<=w-j;++b){
      if(mode==1&&!(a==2&&b==2))continue;
      if(mode==2&&!(a==1&&b==w)&&!(b==1&&a==h))continue;
      moves.push_back({i,j,a,b,c});}
    using State=std::pair<Matrix,int>;std::set<State> seen{{zero,0}};std::set<Matrix> good{zero};std::queue<State> q;q.emplace(zero,0);
    while(!q.empty()){auto [v,used]=q.front();q.pop();for(auto m:moves){if(mode==0&&(used>>(m.col-1)&1))continue;State n={painted(v,m),mode==0?(used|(1<<(m.col-1))):0};
        if(seen.insert(n).second){good.insert(n.first);q.push(n);}}}
    for(int s=0;s<4096;++s){Matrix t=mat(h,w,s,4),v=zero;bool ok=good.count(t);
      if(mode==0){auto p=monochrome_layer_printer(t);check(bool(p)==ok);if(!p)continue;std::set<int> used;for(auto m:*p){check(used.insert(m.color).second);v=painted(v,{m.top,m.left,m.bottom-m.top,m.right-m.left,m.color});}}
      if(mode==1){auto p=square_overwrite_recovery(t);check(bool(p)==ok);if(!p)continue;for(auto m:*p)v=painted(v,{m.r,m.c,2,2,m.color});}
      if(mode==2){auto p=line_overwrite_recovery(t);check(bool(p)==ok);if(!p)continue;for(auto m:*p)v=painted(v,m.row?Paint{m.index,0,1,w,m.color}:Paint{0,m.index,h,1,m.color});}
      check(v==t);
    }
 }
}
Matrix flood(Matrix a,int r,int c,int v){
  Matrix sel=a;for(auto& row:sel)for(auto& x:row)x=0;sel[r][c]=1;int col=a[r][c];bool again=true;
  while(again){again=false;for(int i=0;i<2;++i)for(int j=0;j<3;++j)if(a[i][j]==col&&!sel[i][j]&&
  ((i&&sel[i-1][j])||(i<1&&sel[i+1][j])||(j&&sel[i][j-1])||(j<2&&sel[i][j+1]))){sel[i][j]=1;again=true;}}
  for(int i=0;i<2;++i)for(int j=0;j<3;++j)if(sel[i][j])a[i][j]=v;
  return a;
}
void others(){
 for(int s=0;s<64;++s){auto p=mat(2,3,s,2);std::set<Matrix> good{p};
  for(int r=0;r<2;++r)for(int c=0;c<3;++c)for(int x:{0,1,2})good.insert(flood(p,r,c,x));
  for(int k=0;k<729;++k){auto t=mat(2,3,k);auto f=single_flood_recolor(p,t);check(bool(f)==bool(good.count(t)));if(f){Matrix v=p;for(auto m:*f)v=flood(v,m.seed.r,m.seed.c,m.color);check(v==t&&f->size()<=1);}}
  std::set<Matrix> sub;for(int mr=0;mr<4;++mr)for(int mc=0;mc<8;++mc){Matrix a;for(int i=0;i<2;++i)if((mr>>i)&1){a.push_back({});for(int j=0;j<3;++j)if((mc>>j)&1)a.back().push_back(p[i][j]);}sub.insert(a);}
  for(int r=0;r<=2;++r)for(int c=0;c<=3;++c)for(int m=0;m<(1<<(r*c));++m){auto t=mat(r,c,m,2);auto res=ordered_submatrix_deletion(p,t);check(bool(res)==bool(sub.count(t)));if(res){Matrix v;for(int i:res->rows){v.push_back({});for(int j:res->columns)v.back().push_back(p[i][j]);}check(v==t);}}
 }
 for(auto [h,w]:{Cell{1,4},Cell{4,1},Cell{2,2},Cell{2,3},Cell{3,2}}){int n=h*w;auto p=mat(h,w,0);for(int i=0;i<n;++i)p[i/w][i%w]=i;
  std::set<Matrix> reached{p};std::queue<Matrix> q;q.push(p);
  while(!q.empty()){auto x=q.front();q.pop();int k=0;while(x[k/w][k%w])++k;for(int j=0;j<n;++j)if(std::abs(k/w-j/w)+std::abs(k%w-j%w)==1){auto y=x;std::swap(y[k/w][k%w],y[j/w][j%w]);if(reached.insert(y).second)q.push(y);}}
  std::vector<int> a(n);std::iota(a.begin(),a.end(),0);do{auto t=p;for(int i=0;i<n;++i)t[i/w][i%w]=a[i];check(sliding_tile_reachable(t,p)==bool(reached.count(t)));}while(std::next_permutation(a.begin(),a.end()));
 }
 Matrix z=mat(2,2,0);std::map<Matrix,int>dist{{z,0}};std::queue<Matrix> q;q.push(z);
 while(!q.empty()){auto s=q.front();q.pop();int d=dist[s];auto res=prefix_rectangle_unit_plan(z,s);check(res&&res->moves==std::uint64_t(d));auto y=z;
  for(auto m:res->runs)for(int i=0;i<m.bottom;++i)for(int j=0;j<m.right;++j)y[i][j]+=static_cast<std::int32_t>(m.signed_count);
  check(y==s);if(d>=5)continue;
  for(int h=1;h<=2;++h)for(int w=1;w<=2;++w)for(int x:{-1,1}){auto t=s;for(int i=0;i<h;++i)for(int j=0;j<w;++j)t[i][j]+=x;if(dist.emplace(t,d+1).second)q.push(t);}
 }
 auto full=prefix_rectangle_unit_plan({{INT32_MIN}},{{INT32_MAX}});check(full&&full->moves==UINT32_MAX);
}
int main(){brushes();printers();others();bool bad=false;try{(void)sliding_tile_reachable({{0,0}},{{0,1}});}catch(const std::invalid_argument&){bad=true;}check(bad);
 check(single_flood_recolor({},{})->empty());check(ordered_submatrix_deletion({{1}},{}).has_value());check(!prefix_rectangle_unit_plan({{}},{}));
 check(monochrome_layer_printer({{1,1,1,1},{1,2,2,1},{1,2,2,1},{1,1,1,1}}).has_value());
 check(monochrome_layer_printer({{1,1,1,1},{1,1,3,3},{1,1,3,4},{5,5,1,4}}).has_value());
 check(!monochrome_layer_printer({{1,2,1},{2,1,2},{1,2,1}}));
 check(ordered_submatrix_deletion({{1,2,3,4,5},{6,7,8,9,10},{11,12,13,14,15},{16,17,18,19,20}},{{6,8,9},{16,18,19}}).has_value());
 std::cout<<"grid batch 01: "<<checks<<" assertions passed\n";}
