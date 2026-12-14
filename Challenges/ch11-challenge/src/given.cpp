// Routines that are already solved
#include <cmath>
#include <format>
#include <numbers>
#include <ostream>
#include <sstream>
#include "ml/linear.hpp"

namespace ml {

std::vector<std::string> split(std::string const& line, char sep) {
   std::vector<std::string> cells;
   std::istringstream in(line);
   for (std::string cell; std::getline(in, cell, sep);) { cells.push_back(cell); }
   if (!line.empty() && line.back() == sep) { cells.emplace_back(); }   // empty last cell
   return cells;
}

void push_row(Dataset& to, Dataset const& from, std::size_t i) {
   to.X.push_back(from.X[i]);
   to.y.push_back(from.y[i]);
   to.match.push_back(from.match[i]);
}

Vec back_substitute(Mat const& U, Vec const& c) {
   auto const n = c.size();
   Vec w(n);
   for (auto r{0uz}; r < n; r += 1) {
      auto const i = n - 1 - r;   // from the last row up to the first
      auto s{c[i]};
      for (auto k{i + 1}; k < n; k += 1) { s -= U[i][k] * w[k]; }
      w[i] = s / U[i][i];
   }
   return w;
}

// A line through two random points p and q of [-1, 1]²: +1 on one side, -1 on the other
Dataset make_linear_problem(int n, Rng& rng, Vec* target) {
   auto u = [&rng] { return 2 * rng.uniform() - 1; };
   auto const px = u();
   auto const py = u();
   auto const qx = u();
   auto const qy = u();
   Vec const f{(qy - py) * px - (qx - px) * py, -(qy - py), qx - px};
   if (target != nullptr) { *target = f; }
   Dataset d;
   for (auto i{0}; i < n; i += 1) {
      auto const x1 = u();
      auto const x2 = u();
      Vec const x{1.0, x1, x2};
      d.X.push_back(x);
      d.y.push_back(signal(f, x) >= 0 ? +1 : -1);
      d.match.push_back(0);
   }
   return d;
}

double sin_pi(double x) {
   return std::sin(std::numbers::pi * x);
}

void write_linear_model(std::ostream& out, std::string const& name, int degree,
                        std::vector<std::string> const& features, Standardizer const& s,
                        Vec const& up, Vec const& down) {
   auto line = [&out](std::string const& key, Vec const& v, std::size_t from) {
      out << key;
      for (auto i{from}; i < v.size(); i += 1) {
         out << ' ' << std::format("{:.10g}", v[i]);
      }
      out << '\n';
   };
   out << "#@name " << name << '\n' << "degree " << degree << '\n';
   if (features != kLegacyInputs) {
      out << "features";
      for (auto const& f : features) { out << ' ' << f; }
      out << '\n';
   }
   line("mean", s.mean, 1);   // without input 0 (x0 = 1)
   line("sd", s.sd, 1);
   line("up", up, 0);
   line("down", down, 0);
}

} // namespace ml
