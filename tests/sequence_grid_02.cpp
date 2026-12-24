// Independent board-state oracles and witnesses for ten fixed grid problems.
#include "../daily/algorithm/CheckerboardLineSwaps.hpp"
#include "../daily/algorithm/PalindromicBoardResidue.hpp"
#include "../daily/algorithm/ThreeCornerBoardFlips.hpp"
#include "../daily/algorithm/UniformMonotonePathFlips.hpp"
#include "../daily/algorithm/ToroidalBoardShifts.hpp"
#include "../daily/algorithm/OthelloOneMove.hpp"
#include "../daily/algorithm/BoardParityRepair.hpp"
#include "../daily/algorithm/BinaryMarginSwitchPlan.hpp"
#include "../daily/algorithm/MonochromeGuillotineCuts.hpp"
#include "../daily/algorithm/SimultaneousLineErosion.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily::board;
int checks;void ck(bool v){++checks;assert(v);}
Bits bits(int h,int w,int v){Bits x(h,std::string(w,'0'));for(int i=0;i<h;++i)for(int j=0;j<w;++j)x[i][j]+=((v>>(i*w+j))&1);return x;}
int code(const Bits& a){int v=0,k=0;for(const auto& r:a)for(char c:r)v|=(c-'0')<<k++;return v;}
Matrix mat(const Bits& a){Matrix v;for(const auto& r:a){v.push_back({});for(char c:r)v.back().push_back(c-'0');}return v;}
int pc(int x){return std::popcount(static_cast<unsigned>(x));}
bool chess(const Bits& a){for(int i=0;i<int(a.size());++i)for(int j=0;j<int(a[i].size());++j)if((i&&a[i][j]==a[i-1][j])||(j&&a[i][j]==a[i][j-1]))return false;return true;}
bool pal(const Bits& a){int h=int(a.size()),w=int(a[0].size());for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(a[i][j]!=a[h-1-i][j]||a[i][j]!=a[i][w-1-j])return false;return true;}
int parity(const Bits& a){int h=int(a.size()),w=int(a[0].size()),v=0;for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(a[i][j]=='1')v^=(1<<i)|(1<<(h+j));return v;}
bool has_path(const Bits& a){int h=int(a.size()),w=int(a[0].size());std::vector<std::vector<bool>> v(h,std::vector<bool>(w));for(int i=0;i<h;++i)for(int j=0;j<w;++j)v[i][j]=a[i][j]==a[0][0]&&((i&&v[i-1][j])||(j&&v[i][j-1])||(i==0&&j==0));return v.back().back();}
void bit_oracles(int h,int w){
 int n=1<<(h*w),lines=1<<(h+w);std::vector<int> ds(n,-1),todo,ps(lines,99);std::array<std::vector<int>,4> good;
 for(int m=0;m<n;++m){auto a=bits(h,w,m);if(chess(a)){ds[m]=0;todo.push_back(m);}if(pal(a))good[pc(m)%4].push_back(m);ps[parity(a)]=std::min(ps[parity(a)],pc(m));}
 for(size_t k=0;k<todo.size();++k){auto a=bits(h,w,todo[k]);auto visit=[&](Bits b){int y=code(b);if(ds[y]<0){ds[y]=ds[todo[k]]+1;todo.push_back(y);}};
  for(int i=0;i<h;++i)for(int j=0;j<i;++j){auto b=a;std::swap(b[i],b[j]);visit(b);}
  for(int i=0;i<w;++i)for(int j=0;j<i;++j){auto b=a;for(auto& r:b)std::swap(r[i],r[j]);visit(b);}
 }
 for(int m=0;m<n;++m){auto a=bits(h,w,m);auto swap=checkerboard_line_swaps(a);ck(bool(swap)==(ds[m]>=0));if(swap){auto b=a;for(auto [i,j]:swap->rows)std::swap(b[i],b[j]);for(auto [i,j]:swap->columns)for(auto& r:b)std::swap(r[i],r[j]);ck(chess(b)&&int(swap->rows.size()+swap->columns.size())==ds[m]);}
  for(int s=0;s<4;++s){int best=99;for(int x:good[s])best=std::min(best,pc(x^m));auto v=palindromic_board_residue(a,s);ck(bool(v)==(best!=99));if(v){auto b=a;for(auto c:*v)b[c.r][c.c]^=1;ck(int(v->size())==best&&pal(b)&&pc(code(b))%4==s);}}
  auto f=three_corner_board_flips(bits(h,w,0),a);ck(bool(f)==(m==0||(h>=2&&w>=2)));if(f){auto b=bits(h,w,0);for(auto tri:*f){int top=h,l=w,bt=-1,r=-1;std::set<int> cells;for(auto c:tri){ck(c.r>=0&&c.r<h&&c.c>=0&&c.c<w);cells.insert(c.r*w+c.c);top=std::min(top,c.r);l=std::min(l,c.c);bt=std::max(bt,c.r);r=std::max(r,c.c);b[c.r][c.c]^=1;}ck(cells.size()==3&&bt-top==1&&r-l==1);}ck(b==a);}
  for(int s=0;s<lines;++s){auto v=board_parity_repair(a,bits(1,h,s)[0],bits(1,w,s>>h)[0]);int opt=ps[s^parity(a)];ck(bool(v)==(opt!=99));if(v){auto b=a;for(auto c:*v)b[c.r][c.c]^=1;ck(parity(b)==s&&int(v->size())==opt);}}
  std::vector<std::uint32_t> rp(h),cp(w);for(int i=0;i<h;++i)rp[i]=(m%3)?(i*i+1):UINT32_MAX;for(int j=0;j<w;++j)cp[j]=(m%4)?j:0;
  std::uint64_t best=UINT64_MAX;for(int s=0;s<lines;++s){auto b=a;std::uint64_t cost=0;for(int i=0;i<h;++i)if((s>>i)&1){for(auto& x:b[i])x^=1;cost+=rp[i];}for(int j=0;j<w;++j)if((s>>(h+j))&1){for(auto& r:b)r[j]^=1;cost+=cp[j];}if(has_path(b))best=std::min(best,cost);}
  auto v=uniform_monotone_path_flips(a,rp,cp);ck(v&&v->cost==best);auto b=a;std::uint64_t cost=0;for(int i:v->rows){cost+=rp[i];for(auto& x:b[i])x^=1;}for(int j:v->columns){cost+=cp[j];for(auto& r:b)r[j]^=1;}ck(cost==best&&int(v->path.size())==h+w-1);
  int pi=0,pj=0;for(auto c:v->path){ck(b[c.r][c.c]==b[0][0]&&((c.r==0&&c.c==0)||(c.r==pi+1&&c.c==pj)||(c.r==pi&&c.c==pj+1)));pi=c.r;pj=c.c;}ck(pi==h-1&&pj==w-1);
 }
}
void morph(int h,int w){int n=1<<(h*w);for(int p=0;p<n;p+=(h*w>6?31:1)){auto a=bits(h,w,p);std::vector<bool> reach(n);std::vector<int> q{p};reach[p]=true;
  for(size_t t=0;t<q.size();++t){auto b=bits(h,w,q[t]);for(int i=0;i<h;++i)for(int j=0;j<i;++j)for(int k=0;k<w;++k)for(int l=0;l<k;++l)if(b[i][k]==b[j][l]&&b[i][l]==b[j][k]&&b[i][k]!=b[i][l]){
    int z=q[t]^(1<<(i*w+k))^(1<<(i*w+l))^(1<<(j*w+k))^(1<<(j*w+l));if(!reach[z]){q.push_back(z);reach[z]=true;}}}
  for(int t=0;t<n;++t){auto b=bits(h,w,t);auto v=binary_margin_switch_plan(a,b);ck(bool(v)==reach[t]);if(v){auto c=a;for(auto m:*v){ck(c[m.r][m.c]==c[m.s][m.d]&&c[m.r][m.d]==c[m.s][m.c]&&c[m.r][m.c]!=c[m.r][m.d]);for(int i:{m.r,m.s})for(int j:{m.c,m.d})c[i][j]^=1;}ck(c==b);}
   auto ans=toroidal_board_shifts(mat(a),mat(b));std::set<std::pair<int,int>> expected;for(int r=0;r<h;++r)for(int c=0;c<w;++c){bool ok=true;for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(a[(i+r)%h][(j+c)%w]!=b[i][j])ok=false;if(ok)expected.emplace(r,c);}ck(ans.size()==expected.size());for(auto x:ans)ck(expected.erase({x.r,x.c})==1);}
 }}
using Box=std::array<int,4>;using Pieces=std::set<Box>;
std::vector<Pieces> all_part(int h,int w){std::set<Pieces> seen;std::vector<Pieces> v{{{0,0,h,w}}};seen.insert(v[0]);for(size_t i=0;i<v.size();++i){auto a=v[i];for(auto s:a){auto [t,l,b,r]=s;auto add=[&](Box x,Box y){auto n=a;n.erase(s);n.insert(x);n.insert(y);if(seen.insert(n).second)v.push_back(n);};for(int k=t+1;k<b;++k)add({t,l,k,r},{k,l,b,r});for(int k=l+1;k<r;++k)add({t,l,b,k},{t,k,b,r});}}return v;}
bool mono(const Matrix& a,Box x){auto [t,l,b,r]=x;for(int i=t;i<b;++i)for(int j=l;j<r;++j)if(a[i][j]!=a[t][l])return false;return true;}
void reduce(int h,int w){auto parts=all_part(h,w);for(int s=0;s<(1<<(h*w));++s){auto a=mat(bits(h,w,s));int best=h*w;for(const auto& p:parts)if(int(p.size())<best&&std::all_of(p.begin(),p.end(),[&](Box x){return mono(a,x);}))best=int(p.size());auto plan=monochrome_guillotine_cuts(a);ck(plan.verdict==CutVerdict::solved&&int(plan.cuts.size())==best-1);Pieces p{{0,0,h,w}};for(auto x:plan.cuts){auto [t,l,b,r,hor,k]=x;ck(p.erase({t,l,b,r})==1);if(hor){ck(t<k&&k<b);p.insert({t,l,k,r});p.insert({k,l,b,r});}else{ck(l<k&&k<r);p.insert({t,l,b,k});p.insert({t,k,b,r});}}for(auto x:p)ck(mono(a,x));}}
void erosion(int h,int w){for(int s=0;s<(1<<(h*w));++s){auto a=mat(bits(h,w,s));auto out=simultaneous_line_erosion(a);std::vector<int> rr(h),cc(w);std::iota(rr.begin(),rr.end(),0);std::iota(cc.begin(),cc.end(),0);int k=0;
 for(;;){std::vector<int> r,c;for(int i:rr)if(cc.size()>=2&&std::all_of(cc.begin(),cc.end(),[&](int j){return a[i][j]==a[i][cc[0]];}))r.push_back(i);for(int j:cc)if(rr.size()>=2&&std::all_of(rr.begin(),rr.end(),[&](int i){return a[i][j]==a[rr[0]][j];}))c.push_back(j);if(r.empty()&&c.empty())break;ck(k<int(out.rounds.size()));auto v=out.rounds[k++];std::sort(v.rows.begin(),v.rows.end());std::sort(v.columns.begin(),v.columns.end());ck(v.rows==r&&v.columns==c);for(int i:r)std::erase(rr,i);for(int j:c)std::erase(cc,j);}
 ck(k==int(out.rounds.size())&&out.rows==rr&&out.columns==cc);}}
void reversi(){for(int s=0;s<19683;s+=3){int v=s;Bits a(3,std::string(3,'.'));for(auto& row:a)for(auto& x:row){x=".BW"[v%3];v/=3;}
 for(char player:{'B','W'})for(int i=0;i<3;++i)for(int j=0;j<3;++j)if(a[i][j]=='.'){auto b=a;b[i][j]=player;int f=0;for(int r=0;r<3;++r)for(int c=0;c<3;++c)if(a[r][c]==player){int dr=r-i,dc=c-j;if(dr%2||dc%2)continue;int y=(r+i)/2,x=(c+j)/2;if(a[y][x]!='.'&&a[y][x]!=player){b[y][x]=player;++f;}}
 auto z=othello_one_move(a,b,player);ck(bool(z)==(f>0));if(z)ck(z->placed==Cell{i,j}&&int(z->flips.size())==f);}}
 ck(!othello_one_move({"BWW."},{"BBBB"},'W'));ck(othello_one_move({"BWW."},{"BBBB"},'B')->flips.size()==2);}
int main(){for(int h=1;h<=3;++h)for(int w=1;w<=3;++w){bit_oracles(h,w);morph(h,w);erosion(h,w);}reduce(2,3);reduce(3,3);erosion(3,4);reversi();
 ck(monochrome_guillotine_cuts({{1,2}},0).verdict==CutVerdict::state_limit);
 ck(!board_parity_repair({""},"1",""));ck(toroidal_board_shifts({},{}).size()==1);
 std::cout<<"grid batch 02: "<<checks<<" assertions passed\n";}
