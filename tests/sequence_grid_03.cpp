#include "../daily/algorithm/DeficientSquareTrominoes.hpp"
#include "../daily/algorithm/GridStoneRedistribution.hpp"
#include "../daily/algorithm/MinesweeperRevealPlan.hpp"
#include "../daily/algorithm/MudPlankCover.hpp"
#include "../daily/algorithm/PairedMazeCommands.hpp"
#include "../daily/algorithm/RookRoundDecomposition.hpp"
#include "../daily/algorithm/SingleBoxPushMaze.hpp"
#include "../daily/algorithm/TetrominoHardDrop.hpp"
#include "../daily/algorithm/Tile2048Swipe.hpp"
#include "../daily/algorithm/TwoSheetOverlay.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <numeric>
using namespace eez::daily::board;
static int checks;void ck(bool v){++checks;assert(v);}
Bits bit(int h,int w,int m){Bits a(h,std::string(w,'0'));for(int i=0;i<h;++i)for(int j=0;j<w;++j)a[i][j]+=((m>>(i*w+j))&1);return a;}
int pc(int m){return std::popcount(static_cast<unsigned>(m));}
void covers(){
 for(int m=0;m<512;++m){auto g=bit(3,3,m);
  int legal=511^m;std::vector<int> reveal(9);
  for(int s=0;s<9;++s)if((legal>>s)&1){int z=(1<<s);bool again=true;
   while(again){int old=z;for(int k=0;k<9;++k)if((old>>k)&1){int nb=0;for(int j=0;j<9;++j)if(std::max(std::abs(k/3-j/3),std::abs(k%3-j%3))<=1)nb|=1<<j;if(!(nb&m))z|=nb;}again=old!=z;}reveal[s]=z;}
  int opt=9;for(int s=0;s<512;++s)if(!(s&m)&&pc(s)<opt){int v=0;for(int k=0;k<9;++k)if((s>>k)&1)v|=reveal[k];if(v==legal)opt=pc(s);}
  auto plan=minesweeper_reveal_plan(g);int final=0;for(auto c:plan)final|=reveal[c.r*3+c.c];ck(final==legal&&int(plan.size())==opt);
  std::vector<int> pieces;for(int i=0;i<3;++i)for(int l=0;l<3;++l)for(int r=l;r<3;++r){int a=0,b=0;for(int j=l;j<=r;++j){a|=1<<(3*i+j);b|=1<<(3*j+i);}if((a&m)==a)pieces.push_back(a);if((b&m)==b)pieces.push_back(b);}
  std::array<int,512> dp;dp.fill(10);dp[0]=0;for(int x=0;x<512;++x)for(int s:pieces)dp[x|s]=std::min(dp[x|s],dp[x]+1);
  auto p=mud_plank_cover(g);int res=0;for(auto s:p){ck(s.from.r==s.to.r||s.from.c==s.to.c);for(int i=s.from.r;i<=s.to.r;++i)for(int j=s.from.c;j<=s.to.c;++j)res|=1<<(i*3+j);}ck(res==m&&int(p.size())==dp[m]);
 }
 for(int n:{1,2,4,8,16})for(int r=0;r<n;++r)for(int c=0;c<n;++c){auto p=deficient_square_trominoes(n,{r,c});std::vector<int> seen(n*n);seen[r*n+c]=1;
  for(auto a:p){std::set<int> cs;int top=n,l=n,b=-1,rr=-1;for(auto x:a){ck(x.r>=0&&x.c>=0&&x.r<n&&x.c<n);++seen[x.r*n+x.c];top=std::min(top,x.r);l=std::min(l,x.c);b=std::max(b,x.r);rr=std::max(rr,x.c);cs.insert(x.r*n+x.c);}ck(b-top==1&&rr-l==1&&cs.size()==3);}ck(std::all_of(seen.begin(),seen.end(),[](int v){return v==1;}));}
}
void overlays(){for(int a=0;a<16;++a)for(int b=0;b<16;++b){std::set<int> targets;
 auto shifted=[](int x,int di,int dj){int v=0;for(int k=0;k<4;++k)if((x>>k)&1){int i=k/2+di,j=k%2+dj;if(i<0||i>=2||j<0||j>=3)return -1;v|=1<<(i*3+j);}return v;};
 for(int i=-2;i<=2;++i)for(int j=-2;j<=3;++j)for(int r=-2;r<=2;++r)for(int c=-2;c<=3;++c){int x=shifted(a,i,j),y=shifted(b,r,c);if(x>=0&&y>=0)targets.insert(x|y);}
 for(int k=0;k<64;++k){auto x=two_sheet_overlay(bit(2,2,a),bit(2,2,b),bit(2,3,k));ck(bool(x)==bool(targets.count(k)));if(x){auto u=x->first_offset,v=x->second_offset;ck((shifted(a,u.r,u.c)|shifted(b,v.r,v.c))==k);}}}}
int neighbour(int u,int d,int walls){int y=u/3+std::array<int,4>{-1,0,1,0}[d],x=u%3+std::array<int,4>{0,1,0,-1}[d];return y>=0&&y<2&&x>=0&&x<3&&!(walls>>(y*3+x)&1)?y*3+x:-1;}
void mazes(){for(int mask=0;mask<64;++mask){auto f=bit(2,3,mask);for(auto& r:f)for(auto& c:r)c=c=='1'?'#':'.';
 for(int a=0;a<6;++a)for(int b=0;b<6;++b)if(!((mask>>a)&1)&&!((mask>>b)&1)){
   std::array<int,36> ds;ds.fill(99);std::queue<int> todo;todo.push(a*6+b);ds[a*6+b]=0;int best=99;
   while(!todo.empty()){int s=todo.front();todo.pop();if(s/6==s%6)best=std::min(best,ds[s]);for(int d=0;d<4;++d){int u=neighbour(s/6,d,mask),v=neighbour(s%6,d,mask);if(u<0)u=s/6;if(v<0)v=s%6;int k=6*u+v;if(ds[k]==99){ds[k]=ds[s]+1;todo.push(k);}}}
   auto z=paired_maze_commands(f,{a/3,a%3},{b/3,b%3});ck((z.verdict==MazeVerdict::solved)==(best<99));if(best<99){ck(int(z.commands.size())==best);int u=a,v=b;for(char c:z.commands){int d=int(std::string("URDL").find(c)),x=neighbour(u,d,mask),y=neighbour(v,d,mask);if(x>=0)u=x;if(y>=0)v=y;}ck(u==v);}
   if(a==b)continue;
   ds.fill(99);std::deque<int> dq{6*a+b};ds[6*a+b]=0;while(!dq.empty()){int s=dq.front();dq.pop_front();for(int d=0;d<4;++d){int x=neighbour(s/6,d,mask),y=s%6;if(x<0)continue;int push=x==y;if(push)y=neighbour(y,d,mask);if(y<0)continue;int k=6*x+y;if(ds[k]>ds[s]+push){ds[k]=ds[s]+push;if(push)dq.push_back(k);else dq.push_front(k);}}}
   for(int t=0;t<6;++t)if(!((mask>>t)&1)){int val=99;for(int i=0;i<6;++i)val=std::min(val,ds[6*i+t]);auto p=single_box_push_maze(f,{a/3,a%3},{b/3,b%3},{t/3,t%3});ck((p.verdict==MazeVerdict::solved)==(val!=99));if(val!=99){
     ck(int(p.commands.size())==val);int man=a,box=b;for(auto c:p.commands){int d=int(std::string("URDL").find(c));int behind=neighbour(box,d^2,mask);std::set<int> v{man};for(int z_=0;z_<6;++z_)for(int j=0;j<6;++j)if(v.count(j))for(int k=0;k<4;++k){int y=neighbour(j,k,mask);if(y>=0&&y!=box)v.insert(y);}ck(v.count(behind));man=box;box=neighbour(box,d,mask);ck(box>=0);}ck(box==t);}}
  }}
}
void stones(){using S=std::array<int,4>;std::vector<S> samples;for(int i=0;i<=5;++i)for(int j=0;i+j<=5;++j)for(int k=0;i+j+k<=5;++k)samples.push_back({i,j,k,5-i-j-k});auto board=[](S p){return Matrix{{p[0],p[1]},{p[2],p[3]}};};
 for(auto a:samples){std::queue<S> q;q.push(a);std::map<S,int> ds{{a,0}};while(!q.empty()){auto x=q.front();q.pop();for(int i=0;i<4;++i)if(x[i])for(int b:{i^1,i^2}){auto y=x;--y[i];++y[b];if(ds.emplace(y,ds[x]+1).second)q.push(y);}}
 for(auto b:samples){auto p=grid_stone_redistribution(board(a),board(b));ck(p.verdict==StoneVerdict::solved&&p.steps==ds[b]);auto x=a;int steps=0;for(auto [s,t]:p.routes){ck(x[2*s.r+s.c]>0);--x[2*s.r+s.c];++x[2*t.r+t.c];steps+=std::abs(s.r-t.r)+std::abs(s.c-t.c);}ck(x==b&&steps==p.steps);}}
 ck(grid_stone_redistribution({{100,0}},{{0,100}},10).verdict==StoneVerdict::unit_limit);
}
void rooks(){std::vector<std::array<int,3>> perm;std::array<int,3> x{0,1,2};do{perm.push_back(x);}while(std::next_permutation(x.begin(),x.end()));
 std::set<Matrix> all;Matrix z(3,std::vector<std::int32_t>(3));std::vector<Matrix> todo{z};all.insert(z);
 for(int round=0;round<3;++round){std::vector<Matrix> n;for(auto t:todo)for(auto s:perm){auto u=t;for(int i=0;i<3;++i)++u[i][s[i]];if(all.insert(u).second)n.push_back(u);}todo=std::move(n);}
 for(auto a:all){auto v=rook_round_decomposition(a);ck(bool(v));Matrix r=z;std::int64_t k=0;for(auto run:v->runs){auto sorted=run.column;std::sort(sorted.begin(),sorted.end());ck(sorted==std::vector<int>({0,1,2})&&run.repeat>0);k+=run.repeat;for(int i=0;i<3;++i)r[i][run.column[i]]+=run.repeat;}ck(r==a&&k==v->rounds);}
 for(int s=0;s<512;++s){Matrix a(3,std::vector<std::int32_t>(3));for(int k=0;k<9;++k)a[k/3][k%3]=(s>>k)&1;ck(bool(rook_round_decomposition(a))==bool(all.count(a)));}
 ck(rook_round_decomposition({{INT32_MAX,0},{0,INT32_MAX}})->runs.size()==1);
}
void swipe() {
    for (int s=0;s<4096;++s) {
        int v=s; Tile2048Board a(1,std::vector<std::uint64_t>(6));
        for (auto& x:a[0]) {int k=v%4; v/=4; x=k?(1U<<k):0;}
        for (char dir:{'L','R'}) {
            auto y=a[0];
            if (dir=='R') std::reverse(y.begin(),y.end());
            std::vector<bool> merged(6); std::uint64_t score=0;
            for (int i=0;i<6;++i) {
                if (!y[i]) continue;
                int j=i;
                while (j>0&&!y[j-1]) {std::swap(y[j],y[j-1]); --j;}
                if (j>0&&y[j-1]==y[j]&&!merged[j-1]) {
                    y[j-1]*=2; score+=y[j-1]; y[j]=0; merged[j-1]=true;
                }
            }
            if (dir=='R') std::reverse(y.begin(),y.end());
            auto z=tile_2048_swipe(a,dir); ck(z.board[0]==y&&z.score==score&&z.changed==(a!=z.board));
        }
    }
    const auto t=std::uint64_t(1)<<62;
    auto v=tile_2048_swipe({{t,t,t,t}},'L'); ck(!v.score&&v.board[0][0]==2*t);
}
void tetris(){
 // Independently enumerate absolute occupied cells; verify landing, line removal & all matching drops on fixed SRS-free rules.
 std::map<char,std::vector<std::string>> glyph{{'I',{"####"}},{'O',{"##","##"}},{'T',{"###",".#."}},{'L',{"#.","#.","##"}},{'J',{".#",".#","##"}},{'S',{".##","##."}},{'Z',{"##.",".##"}}};
 for(int bottom=0;bottom<15;++bottom){Bits a={"0000","0000","0000",bit(1,4,bottom)[0]};for(auto [kind,g]:glyph){std::map<Bits,std::set<std::pair<int,int>>> all;std::set<Bits> unique;for(int k=0;k<4;++k){int h=int(g.size()),w=int(g[0].size());if(unique.insert(g).second){for(int j=0;j<=4-w;++j){int t=-1;for(int i=0;i<=4-h;++i){bool ok=true;for(int r=0;r<h;++r)for(int c=0;c<w;++c)if(g[r][c]=='#'&&a[i+r][j+c]=='1')ok=false;if(!ok)break;t=i;}if(t<0)continue;auto b=a;for(int r=0;r<h;++r)for(int c=0;c<w;++c)if(g[r][c]=='#')b[t+r][j+c]='1';std::erase(b,"1111");while(b.size()<4)b.insert(b.begin(),"0000");all[b].emplace(k,j);}}
 Bits turned(w,std::string(h,'.'));for(int r=0;r<h;++r)for(int c=0;c<w;++c)turned[c][h-1-r]=g[r][c];g=turned;}
 for(auto [b,states]:all){auto placements=tetromino_hard_drops(a,b,kind);ck(placements.size()==states.size());for(auto p:placements)ck(states.erase({p.quarter_turns,p.left})==1);}
 }}
}
int main(){covers();overlays();mazes();stones();rooks();swipe();tetris();ck(paired_maze_commands({"..."},{0,0},{0,2},0).verdict==MazeVerdict::state_limit);std::cout<<"grid batch 03: "<<checks<<" assertions passed\n";}
