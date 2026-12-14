// Perceptron engine, block C: perceptron
#include "ml/ml.hpp"


namespace ml {

// Signal and accuracy
double signal(Vec const& w, Vec const& x) {
   auto s{0.0};
   for (auto i{0uz}; i < w.size(); i += 1) { s += w[i] * x[i]; }
   return s;
}

double accuracy(Vec const& w, Dataset const& d) {
   auto ok{0};
   for (auto n{0uz}; n < d.y.size(); n += 1) {
      if (d.y[n] * signal(w, d.X[n]) > 0) { ok += 1; }
   }
   return static_cast<double>(ok) / d.y.size();
}

// PLA
PlaResult pla(Dataset const& d, Vec w, int max_updates) {
   auto updates{0};
   while (true) {
      auto n{0uz};   // the first misclassified row
      while (n < d.y.size() && d.y[n] * signal(w, d.X[n]) > 0) { n += 1; }
      if (n == d.y.size()) { return {w, updates, true}; }
      if (updates == max_updates) { return {w, updates, false}; }
      for (auto i{0uz}; i < w.size(); i += 1) { w[i] += d.y[n] * d.X[n][i]; }
      updates += 1;
   }
}

// Pocket
PocketResult pocket(Dataset const& d, Vec w, int max_updates, Rng& rng) {
   PocketResult best{w, accuracy(w, d), 0};
   for (auto u{1}; u <= max_updates && best.accuracy < 1.0; u += 1) {
      std::vector<std::size_t> wrong;   // the misclassified rows
      for (auto n{0uz}; n < d.y.size(); n += 1) {
         if (d.y[n] * signal(w, d.X[n]) <= 0) { wrong.push_back(n); }
      }
      auto const n = wrong[rng.below(wrong.size())];
      for (auto i{0uz}; i < w.size(); i += 1) { w[i] += d.y[n] * d.X[n][i]; }
      auto const acc = accuracy(w, d);
      if (acc > best.accuracy) { best = {w, acc, u}; }
   }
   return best;
}

} // namespace ml
