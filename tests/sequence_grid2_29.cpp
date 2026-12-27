#include "../daily/algorithm/LineHeightMowing.hpp"
#include "../daily/algorithm/CompassArrowRetention.hpp"
#include "../daily/algorithm/CornerlessBalancedBlade.hpp"
#include "../daily/algorithm/GreedyCheckerSquarePeeling.hpp"
#include "../daily/algorithm/RectangleMinimumCutReward.hpp"
#include "../daily/algorithm/ArithmeticCenterCompletion.hpp"
#include "../daily/algorithm/DirectionalMarketLocation.hpp"
#include "../daily/algorithm/LayeredDiamondLanding.hpp"
#include "../daily/algorithm/BlockedLineSplitGame.hpp"
#include "../daily/algorithm/DoubledBlockHamiltonTour.hpp"
#include <iostream>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  if (!b) {
    throw std::logic_error("case " + std::to_string(checks));
  }
  ++checks;
}
std::mt19937 rng(29123);
int rd(int n) { return rng() % n; }
void pointwise() {
  for (int it = 0; it < 1500; ++it) {
    int h = 1 + rd(3), w = 1 + rd(3);
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (int &v : r) {
        v = rd(3);
      }
    }
    bool ok = false;
    int power = 1;
    for (int i = 0; i < h + w; ++i) {
      power *= 3;
    }
    for (int code = 0; code < power && !ok; ++code) {
      int x = code;
      std::vector<int> line(h + w);
      for (int &v : line) {
        v = x % 3;
        x /= 3;
      }
      ok = true;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          ok &= std::min(line[r], line[h + c]) == a[r][c];
        }
      }
    }
    auto plan = line_height_mowing(a, 2);
    ck(bool(plan) == ok);
    if (plan) {
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          ck(std::min(plan->first[r], plan->second[c]) == a[r][c]);
        }
      }
    }
  }
  for (int it = 0; it < 3000; ++it) {
    Matrix a(3, std::vector<int>(3));
    for (auto &r : a) {
      for (int &v : r) {
        v = rd(13) - 6;
      }
    }
    auto score = [&](int mid) {
      a[1][1] = mid;
      int s = 0;
      for (int r = 0; r < 3; ++r) {
        s += a[r][0] + a[r][2] == 2 * a[r][1];
        s += a[0][r] + a[2][r] == 2 * a[1][r];
      }
      return s + (a[0][0] + a[2][2] == 2 * mid) + (a[2][0] + a[0][2] == 2 * mid);
    };
    int best = 0;
    for (int k = -8; k <= 8; ++k) {
      best = std::max(best, score(k));
    }
    auto v = arithmetic_center_completion(a);
    ck(v.first == best && score(v.second) == best);
  }
  for (int it = 0; it < 3000; ++it) {
    int q = rd(9), p = rd(18);
    std::vector<MarketVoter> vs(p);
    for (auto &v : vs) {
      v = {rd(q + 1), rd(q + 1), "NESW"[rd(4)]};
    }
    int opt = -1, bx = 0, by = 0;
    for (int x = 0; x <= q; ++x) {
      for (int y = 0; y <= q; ++y) {
        int sc = 0;
        for (auto v : vs) {
          sc += (v.direction == 'E' && x > v.x) || (v.direction == 'W' && x < v.x) ||
                (v.direction == 'N' && y > v.y) || (v.direction == 'S' && y < v.y);
        }
        if (opt < sc) {
          opt = sc;
          bx = x;
          by = y;
        }
      }
    }
    auto pnt = directional_market_location(q, vs);
    ck(pnt.x == bx && pnt.y == by && pnt.votes == opt);
  }
}
void cuts() {
  for (int it = 0; it < 1500; ++it) {
    int h = 1 + rd(7), w = 1 + rd(7);
    Bits a(h, std::string(w, '0'));
    Matrix val(h, std::vector<int>(w));
    for (int i = 0; i < h * w; ++i) {
      a[i / w][i % w] += rd(2);
      val[i / w][i % w] = rd(5);
    }
    auto v = greedy_checker_square_peeling(a);
    int index = 0;
    for (;;) {
      int best = 0, rr = 0, cc = 0;
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          for (int d = 1; r + d <= h && c + d <= w; ++d) {
            bool ok = true;
            for (int y = r; y < r + d && ok; ++y) {
              for (int x = c; x < c + d; ++x) {
                ok &= a[y][x] != 'X' &&
                      int(a[y][x] - '0') == ((a[r][c] - '0') ^ ((x - c + y - r) & 1));
              }
            }
            if (!ok) {
              break;
            }
            if (best < d) {
              best = d;
              rr = r;
              cc = c;
            }
          }
        }
      }
      if (!best) {
        break;
      }
      ck(index < int(v.size()) && v[index].size == best && v[index].first == Cell{rr, cc});
      ++index;
      for (int r = rr; r < rr + best; ++r) {
        for (int c = cc; c < cc + best; ++c) {
          a[r][c] = 'X';
        }
      }
    }
    ck(index == int(v.size()));
    int max = 0, br = 0, bc = 0;
    for (int n = 3; n <= std::min(w, h); ++n) {
      for (int r = 0; r + n <= h; ++r) {
        for (int c = 0; c + n <= w; ++c) {
          int xx = 0, yy = 0;
          for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
              if ((i == 0 || i == n - 1) && (j == 0 || j == n - 1)) {
                continue;
              }
              xx += val[r + i][c + j] * (2 * j - n + 1);
              yy += val[r + i][c + j] * (2 * i - n + 1);
            }
          }
          if (xx == 0 && yy == 0 && n > max) {
            max = n;
            br = r;
            bc = c;
          }
        }
      }
    }
    auto blade = cornerless_balanced_blade(val);
    ck(bool(blade) == bool(max) &&
       (!blade || (blade->first == max && blade->second == Cell{br, bc})));
  }
  for (int it = 0; it < 700; ++it) {
    int h = 1 + rd(2), w = 1 + rd(3), n = h * w;
    Matrix a(h, std::vector<int>(w));
    for (auto &r : a) {
      for (int &v : r) {
        v = rd(9) - 4;
      }
    }
    int best = -100;
    auto f = [&](auto &&self, const std::vector<unsigned> &parts, int score) -> void {
      if (int(parts.size()) == n) {
        best = std::max(best, score);
        return;
      }
      for (int k = 0; k < int(parts.size()); ++k) {
        auto mask = parts[k];
        int mn = 100;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1U) {
            mn = std::min(mn, a[i / w][i % w]);
          }
        }
        for (int dir = 0; dir < 2; ++dir) {
          for (int split = 1; split < (dir ? h : w); ++split) {
            unsigned half = 0;
            for (int i = 0; i < n; ++i) {
              if ((mask >> i & 1U) && (dir ? i / w : i % w) < split) {
                half |= 1U << i;
              }
            }
            if (!half || half == mask) {
              continue;
            }
            auto next = parts;
            next[k] = half;
            next.push_back(mask ^ half);
            self(self, next, score + mn);
          }
        }
      }
    };
    f(f, {(1U << n) - 1}, 0);
    ck(rectangle_minimum_cut_reward(a) == best);
  }
}
void arrows() {
  for (int it = 0; it < 450; ++it) {
    int h = 1 + rd(2), w = 1 + rd(3);
    Bits a(h, std::string(w, '.'));
    std::vector<int> pts;
    std::string dirs = "^>v<";
    for (int i = 0; i < h * w; ++i) {
      if (rd(3)) {
        pts.push_back(i);
        a[i / w][i % w] = dirs[rd(4)];
      }
    }
    auto cost = [&](const Bits &b) {
      int k = 0;
      for (int i : pts) {
        k += b[i / w][i % w] != a[i / w][i % w];
        int d = dirs.find(b[i / w][i % w]), r = i / w, c = i % w;
        do {
          r += detail::dr[d];
          c += detail::dc[d];
          if (r < 0 || c < 0 || r >= h || c >= w) {
            return 99;
          }
        } while (b[r][c] == '.');
      }
      return k;
    };
    int best = 99;
    for (int s = 0; s < (1 << int(pts.size() * 2)); ++s) {
      auto b = a;
      for (int j = 0; j < int(pts.size()); ++j) {
        b[pts[j] / w][pts[j] % w] = dirs[(s >> (2 * j)) & 3];
      }
      best = std::min(best, cost(b));
    }
    auto p = compass_arrow_retention(a);
    ck((!p && best == 99) || (p && p->first == best && cost(p->second) == best));
  }
}
void split_games() {
  for (int h = 1; h <= 3; ++h) {
    for (int w = 1; w <= 3; ++w) {
      int n = h * w;
      for (int forbid = 0; forbid < (1 << n); ++forbid) {
        Bits b(h, std::string(w, '.'));
        for (int i = 0; i < n; ++i) {
          if (forbid >> i & 1) {
            b[i / w][i % w] = '#';
          }
        }
        std::vector<int> memo(1 << n, -1);
        int wins = 0;
        auto solve = [&](auto &&self, int used) -> int {
          if (memo[used] >= 0) {
            return memo[used];
          }
          std::set<int> got;
          int good = 0;
          for (int i = 0; i < n; ++i) {
            if (!((used | forbid) >> i & 1)) {
              for (int step = 0; step < 2; ++step) {
                bool unsafe = false;
                int next = used | 1 << i;
                for (int sign : {-1, 1}) {
                  int r = i / w, c = i % w;
                  while (true) {
                    if (step) {
                      r += sign;
                    } else {
                      c += sign;
                    }
                    if (r < 0 || c < 0 || r >= h || c >= w || (used >> (r * w + c) & 1)) {
                      break;
                    }
                    unsafe |= forbid >> (r * w + c) & 1;
                    next |= 1 << (r * w + c);
                  }
                }
                if (!unsafe) {
                  int v = self(self, next);
                  got.insert(v);
                  good += v == 0;
                }
              }
            }
          }
          int g = 0;
          while (got.count(g)) {
            ++g;
          }
          if (!used) {
            wins = good;
          }
          return memo[used] = g;
        };
        int g = solve(solve, 0);
        auto ans = blocked_line_split_game(b);
        ck(ans.grundy == g && ans.winning == wins);
      }
    }
  }
}
void routes() {
  for (int it = 0; it < 2200; ++it) {
    int h = 1 + rd(7), w = 1 + rd(7);
    Bits a(h, std::string(w, '0'));
    int count = 0;
    for (auto &r : a) {
      for (char &x : r) {
        x += rd(2);
        count += x == '1';
      }
    }
    std::set<std::pair<int, int>> span;
    if (a[0][0] == '1') {
      span.emplace(0, 0);
    }
    for (int t = 0; t < h * w; ++t) {
      for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
          if (a[r][c] == '1') {
            for (int d = 0; d < 4; ++d) {
              if (span.count({r + detail::dr[d], c + detail::dc[d]})) {
                span.emplace(r, c);
              }
            }
          }
        }
      }
    }
    auto p = doubled_block_hamilton_tour(a);
    ck(bool(p) == (count && int(span.size()) == count));
    if (p) {
      std::set<std::pair<int, int>> seen;
      int r = 0, c = 0;
      for (char z : *p) {
        ck(r >= 0 && c >= 0 && r < 2 * h && c < 2 * w && a[r / 2][c / 2] == '1' &&
           seen.emplace(r, c).second);
        int d = std::string("NESW").find(z);
        r += detail::dr[d];
        c += detail::dc[d];
      }
      ck(int(seen.size()) == 4 * count && r == 0 && c == 0);
    }
  }
  using Point = std::pair<int, int>;
  using Occupied = std::set<Point>;
  std::map<Occupied, double> states{{{}, 1}};
  for (int n = 0; n <= 15; ++n) {
    for (int x = -8; x <= 8; ++x) {
      for (int y = 0; y <= 7; ++y) {
        double val = 0;
        for (const auto &[grid, p] : states) {
          if (grid.count({x, y})) {
            val += p;
          }
        }
        ck(std::abs(layered_diamond_landing(n, x, y) - val) < 1e-12L);
      }
    }
    std::map<Occupied, double> next;
    for (auto &[grid, prob] : states) {
      auto drop = [&](auto &&self, int x, int y, double p) -> void {
        if (!y) {
          auto g = grid;
          g.emplace(x, y);
          next[g] += p;
          return;
        }
        bool left = grid.count({x - 1, y - 1}), right = grid.count({x + 1, y - 1});
        if (left && right) {
          auto g = grid;
          g.emplace(x, y);
          next[g] += p;
        } else if (!left && !right && y >= 2 && !grid.count({x, y - 2})) {
          self(self, x, y - 2, p);
        } else {
          if (!left) {
            self(self, x - 1, y - 1, right ? p : p * .5);
          }
          if (!right) {
            self(self, x + 1, y - 1, left ? p : p * .5);
          }
        }
      };
      drop(drop, 0, 20, prob);
    }
    states = std::move(next);
  }
}
} // namespace
int main() {
  pointwise();
  cuts();
  arrows();
  split_games();
  routes();
  std::cout << checks << " independent grid comparisons\n";
}
