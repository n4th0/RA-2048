// Perceptron engine, block B: preparation
#include "ml/ml.hpp"
#include <cmath>
#include <stdexcept>

namespace ml {

// Balance the classes
std::array<int, 2> class_counts(std::vector<int> const& y) {
   std::array<int, 2> c{0, 0};
   for (auto const v : y) { c[v > 0 ? 1 : 0] += 1; }
   return c;
}

Dataset undersample(Dataset const& d, Rng& rng) {
   auto const c = class_counts(d.y);
   auto const minority = c[1] <= c[0] ? +1 : -1;
   std::vector<std::size_t> major;
   for (auto i{0uz}; i < d.y.size(); i += 1) {
      if (d.y[i] != minority) { major.push_back(i); }
   }
   shuffle(major, rng);

   std::vector<bool> keep(d.y.size(), false);
   for (auto i{0uz}; i < d.y.size(); i += 1) { keep[i] = d.y[i] == minority; }
   for (auto k{0}; k < std::min(c[0], c[1]); k += 1) { keep[major[k]] = true; }

   Dataset out;
   for (auto i{0uz}; i < d.y.size(); i += 1) {
      if (keep[i]) { push_row(out, d, i); }
   }
   return out;
}

// Filter rallies
Table filter_rallies(Table const& t, int result, int skip) {
   auto const m = column_index(t, "match");
   auto const r = column_index(t, "rally");
   auto const f = column_index(t, "frame");
   auto const res = column_index(t, "rally_result");
   if (m < 0 || r < 0 || f < 0 || res < 0) {
      throw std::runtime_error("faltan columnas del peloteo");
   }

   Table out{t.columns, {}};
   std::string match;   // match of the previous row
   std::string rally;   // rally of the previous row
   auto start{0L};      // frame where the current rally started
   for (auto const& row : t.rows) {
      if (row[m] != match || row[r] != rally) {   // a new rally starts
         match = row[m];
         rally = row[r];
         start = std::stol(row[f]);
      }
      if (std::stoi(row[res]) == result && std::stol(row[f]) - start >= skip) {
         out.rows.push_back(row);
      }
   }
   return out;
}

// Standardize
Standardizer fit_standardizer(Dataset const& train) {
   auto const n = train.X.size();
   auto const dims = train.X[0].size();
   Standardizer s{Vec(dims, 0.0), Vec(dims, 1.0)};
   for (auto j{1uz}; j < dims; j += 1) {
      auto sum{0.0};
      for (auto const& x : train.X) { sum += x[j]; }
      s.mean[j] = sum / n;
      auto sq{0.0};
      for (auto const& x : train.X) { sq += (x[j] - s.mean[j]) * (x[j] - s.mean[j]); }
      auto const sd = std::sqrt(sq / n);
      s.sd[j] = sd > 0 ? sd : 1.0;
   }
   return s;
}

void standardize(Standardizer const& s, Dataset& d) {
   for (auto& x : d.X) {
      for (auto j{1uz}; j < x.size(); j += 1) { x[j] = (x[j] - s.mean[j]) / s.sd[j]; }
   }
}

} // namespace ml
