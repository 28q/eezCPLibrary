#include "../daily/algorithm/BinaryImageQuadtree.hpp"
#include "../daily/algorithm/CheckerPatchRepaints.hpp"
#include "../daily/algorithm/SkiWaypointThreshold.hpp"
#include "../daily/algorithm/SharedDoorsForTwo.hpp"
#include "../daily/algorithm/TerritoryExpansionTurns.hpp"
#include "../daily/algorithm/TwoRowClearingDuel.hpp"
#include "../daily/algorithm/SkylineHeightIncreases.hpp"
#include "../daily/algorithm/PopulationBorderAveraging.hpp"
#include "../daily/algorithm/DisjointPaintCoatGains.hpp"
#include "../daily/algorithm/ComfortableCowClosure.hpp"
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks = 0;
void ck(bool b) {
  ++checks;
  if (!b) {
    std::cerr << "failed check " << checks << '\n';
    std::abort();
  }
}
bool adj(int u, int v, int w) { return std::abs(u / w - v / w) + std::abs(u % w - v % w) == 1; }
void test() {
  std::mt19937 rng(115823);
  auto ri = [&](int k) { return static_cast<int>(rng() % k); };
  for (int rep = 0; rep < 950; ++rep) {
    int h = 1 + ri(3), w = 1 + ri(3), n = h * w;
    Matrix scores(h, std::vector<std::int32_t>(w));
    Bits g(h, std::string(w, '0')), doors(h, std::string(w, '.'));
    for (int v = 0; v < n; ++v) {
      scores[v / w][v % w] = ri(8);
      g[v / w][v % w] = "01"[ri(2)];
      doors[v / w][v % w] = ".*##"[ri(4)];
    }
    int side = 1 << ri(4);
    Bits image(side, std::string(side, '0'));
    for (auto &r : image) {
      for (auto &x : r) {
        x = "01"[ri(2)];
      }
    }
    auto encode = [&](auto &&self, int i, int j, int size) -> std::string {
      bool homogeneous = true;
      for (int r = i; r < i + size; ++r) {
        for (int c = j; c < j + size; ++c) {
          if (image[r][c] != image[i][j]) {
            homogeneous = false;
          }
        }
      }
      if (homogeneous) {
        return std::string(1, image[i][j]);
      }
      int k = size / 2;
      return "(" + self(self, i, j, k) + self(self, i, j + k, k) + self(self, i + k, j, k) +
             self(self, i + k, j + k, k) + ")";
    };
    auto code = binary_image_quadtree(image);
    ck(code == encode(encode, 0, 0, side) && expand_binary_image_quadtree(side, code) == image);
    int a = 1 + ri(h), b = 1 + ri(w);
    auto edit = checker_patch_repaints(g, a, b);
    int best = 100;
    bool witness = false;
    for (int i = 0; i <= h - a; ++i) {
      for (int j = 0; j <= w - b; ++j) {
        for (int color = 0; color < 2; ++color) {
          int cost = 0;
          for (int r = 0; r < a; ++r) {
            for (int c = 0; c < b; ++c) {
              cost += (g[i + r][j + c] - '0') != ((r + c + color) % 2);
            }
          }
          best = std::min(best, cost);
          if (edit.upper_left == Cell{i, j} && edit.first_color - '0' == color &&
              edit.edits == cost) {
            witness = true;
          }
        }
      }
    }
    ck(witness && edit.edits == best);
    std::vector<Cell> waypoints;
    for (int j = 0; j < n; ++j) {
      if (ri(3) == 0) {
        waypoints.push_back({j / w, j % w});
      }
    }
    if (!waypoints.empty()) {
      waypoints.push_back(waypoints[0]);
    }
    int bound = 0;
    for (; bound < 8; ++bound) {
      if (waypoints.empty()) {
        break;
      }
      std::vector<bool> reach(n);
      reach[waypoints[0].r * w + waypoints[0].c] = true;
      for (int z = 0; z < n; ++z) {
        for (int u = 0; u < n; ++u) {
          if (reach[u]) {
            for (int v = 0; v < n; ++v) {
              if (adj(u, v, w) && abs(scores[u / w][u % w] - scores[v / w][v % w]) <= bound) {
                reach[v] = true;
              }
            }
          }
        }
      }
      if (std::all_of(waypoints.begin(), waypoints.end(),
                      [&](Cell p) { return reach[p.r * w + p.c]; })) {
        break;
      }
    }
    ck(ski_waypoint_threshold(scores, waypoints) == bound);
    int one = ri(n), two = ri(n);
    doors[one / w][one % w] = doors[two / w][two % w] = '.';
    std::vector<int> ds;
    for (int v = 0; v < n; ++v) {
      if (doors[v / w][v % w] == '#') {
        ds.push_back(v);
      }
    }
    std::optional<int> least;
    for (int mask = 0; mask < (1 << int(ds.size())); ++mask) {
      auto q = doors;
      for (int v = 0; v < int(ds.size()); ++v) {
        if (mask >> v & 1) {
          q[ds[v] / w][ds[v] % w] = '.';
        }
      }
      std::vector<bool> can(n);
      for (int i = 0; i < n; ++i) {
        if (q[i / w][i % w] == '.' &&
            (i / w == 0 || i / w == h - 1 || i % w == 0 || i % w == w - 1)) {
          can[i] = true;
        }
      }
      for (int it = 0; it < n; ++it) {
        for (int u = 0; u < n; ++u) {
          if (can[u]) {
            for (int v = 0; v < n; ++v) {
              if (adj(u, v, w) && q[v / w][v % w] == '.') {
                can[v] = true;
              }
            }
          }
        }
      }
      int cost = std::popcount(unsigned(mask));
      if (can[one] && can[two] && (!least || cost < *least)) {
        least = cost;
      }
    }
    ck(shared_doors_for_two(doors, {one / w, one % w}, {two / w, two % w}) == least);
    int p = 1 + ri(4);
    std::vector<int> speeds(p);
    for (auto &s : speeds) {
      s = 1 + ri(5);
    }
    Matrix owners(h, std::vector<std::int32_t>(w));
    for (auto &r : owners) {
      for (auto &v : r) {
        v = ri(8) < 2 ? ri(p) : ri(3) ? -1 : -2;
      }
    }
    auto owned = territory_expansion_turns(owners, speeds);
    for (int turn = 0; turn < n; ++turn) {
      bool any = false;
      for (int who = 0; who < p; ++who) {
        for (int z = 0; z < speeds[who]; ++z) {
          auto old = owners;
          for (int v = 0; v < n; ++v) {
            if (old[v / w][v % w] == -1) {
              for (int u = 0; u < n; ++u) {
                if (adj(u, v, w) && old[u / w][u % w] == who) {
                  owners[v / w][v % w] = who;
                  any = true;
                  break;
                }
              }
            }
          }
        }
      }
      if (!any) {
        break;
      }
    }
    std::vector<int> counts(p);
    for (auto &r : owners) {
      for (int v : r) {
        if (v >= 0) {
          ++counts[v];
        }
      }
    }
    ck(owned.owner == owners && owned.counts == counts);
    int m = 1 + ri(9);
    Matrix two_rows(2, std::vector<std::int32_t>(m));
    for (auto &r : two_rows) {
      for (auto &x : r) {
        x = ri(10);
      }
    }
    auto game = two_row_clearing_duel(two_rows);
    int minimax = 999, attained = -1, second = -1;
    for (int u = 0; u < m; ++u) {
      int maximum = -1;
      for (int v = 0; v < m; ++v) {
        int val = 0;
        for (int j = 0; j <= v; ++j) {
          if (j > u) {
            val += two_rows[0][j];
          }
        }
        for (int j = v; j < m; ++j) {
          if (j < u) {
            val += two_rows[1][j];
          }
        }
        maximum = std::max(maximum, val);
        if (u == game.first_down && v == game.second_down) {
          second = val;
        }
      }
      minimax = std::min(minimax, maximum);
      if (u == game.first_down) {
        attained = maximum;
      }
    }
    ck(minimax == attained && attained == second && second == game.second_score);
    auto skyline = skyline_height_increases(scores);
    auto signature = [&](const Matrix &mat) {
      std::vector<int> row(h, -20), col(w, -20);
      for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
          row[i] = std::max(row[i], mat[i][j]);
          col[j] = std::max(col[j], mat[i][j]);
        }
      }
      return std::pair{row, col};
    };
    auto sig = signature(scores);
    int rise = 0;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        auto mat = scores;
        while (true) {
          ++mat[i][j];
          if (signature(mat) != sig) {
            break;
          }
        }
        --mat[i][j];
        rise += mat[i][j] - scores[i][j];
        ck(mat[i][j] == skyline.board[i][j]);
      }
    }
    ck(skyline.total_increase == rise && signature(skyline.board) == sig);
    int low = 1 + ri(7), high = low + ri(5);
    auto population = population_border_averaging(scores, low, high);
    auto city = scores;
    int days = 0;
    for (;; ++days) {
      std::vector<std::vector<bool>> edge(n, std::vector<bool>(n));
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          int d = std::abs(city[i / w][i % w] - city[j / w][j % w]);
          edge[i][j] = i == j || (adj(i, j, w) && low <= d && d <= high);
        }
      }
      for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            edge[i][j] = edge[i][j] || (edge[i][k] && edge[k][j]);
          }
        }
      }
      auto next = city;
      for (int v = 0; v < n; ++v) {
        int sum = 0, qty = 0;
        for (int u = 0; u < n; ++u) {
          if (edge[v][u]) {
            sum += city[u / w][u % w];
            ++qty;
          }
        }
        next[v / w][v % w] = sum / qty;
      }
      if (next == city) {
        break;
      }
      city = std::move(next);
    }
    ck(population.days == days && population.board == city);
    int want = ri(5);
    std::vector<int> boxes{0};
    for (int y = 0; y < h; ++y) {
      for (int yy = y + 1; yy <= h; ++yy) {
        for (int x = 0; x < w; ++x) {
          for (int xx = x + 1; xx <= w; ++xx) {
            int mask = 0;
            for (int i = y; i < yy; ++i) {
              for (int j = x; j < xx; ++j) {
                mask |= 1 << (i * w + j);
              }
            }
            boxes.push_back(mask);
          }
        }
      }
    }
    auto amount = [&](int mask) {
      int exact = 0;
      for (int i = 0; i < n; ++i) {
        exact += scores[i / w][i % w] + ((mask >> i) & 1) == want;
      }
      return exact;
    };
    auto painted = disjoint_paint_coat_gains(scores, want);
    int maximum = 0;
    for (int i : boxes) {
      for (int j : boxes) {
        if (!(i & j)) {
          maximum = std::max(maximum, amount(i | j));
        }
      }
    }
    int covered = 0;
    for (auto r : painted.rectangles) {
      ck(r.top >= 0 && r.left >= 0 && r.bottom <= h && r.right <= w && r.top < r.bottom &&
         r.left < r.right);
      for (int i = r.top; i < r.bottom; ++i) {
        for (int j = r.left; j < r.right; ++j) {
          ck(!(covered >> (i * w + j) & 1));
          covered |= 1 << (i * w + j);
        }
      }
    }
    ck(painted.rectangles.size() <= 2 && maximum == painted.exact_cells &&
       amount(covered) == maximum);
    std::vector<Cell> request;
    for (int j = 1 + ri(15); j > 0; --j) {
      request.push_back({ri(5) - 2, ri(5) - 2});
    }
    auto extra = comfortable_cow_closure(request);
    using Pt = std::pair<int, int>;
    std::set<Pt> seeds;
    std::size_t idx = 0;
    for (auto [r, c] : request) {
      seeds.insert({r, c});
      auto cows = seeds;
      while (true) {
        auto prev = cows;
        for (auto [i, j] : prev) {
          std::set<Pt> free;
          for (Pt p : {Pt{i + 1, j}, Pt{i - 1, j}, Pt{i, j + 1}, Pt{i, j - 1}}) {
            if (!prev.contains(p)) {
              free.insert(p);
            }
          }
          if (free.size() == 1) {
            cows.insert(*free.begin());
          }
        }
        if (cows == prev) {
          break;
        }
      }
      ck(cows.size() - seeds.size() == extra[idx++]);
    }
  }
  {
    bool error = false;
    try {
      (void)expand_binary_image_quadtree(2, "(00)");
    } catch (const std::invalid_argument &) {
      error = true;
    }
    ck(error);
  }
  ck(expand_binary_image_quadtree(2, "(0000)") == Bits({"00", "00"}));
}
} // namespace
int main() {
  test();
  std::cout << checks << " checks\n";
}
