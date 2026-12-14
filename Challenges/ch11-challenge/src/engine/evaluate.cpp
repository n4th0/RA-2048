// Perceptron engine, block D: evaluation and deployment
#include "ml/ml.hpp"
#include <cmath>
#include <format>
#include <ostream>

namespace ml {

// Confusion matrix and weighted error
Confusion confusion(Vec const& w, Dataset const& d) {
   Confusion c;
   for (auto n{0uz}; n < d.y.size(); n += 1) {
      auto const ok = d.y[n] * signal(w, d.X[n]) > 0;
      if (d.y[n] > 0) {
         (ok ? c.tp : c.fn) += 1;
      } else {
         (ok ? c.tn : c.fp) += 1;
      }
   }
   return c;
}

double weighted_error(Confusion const& c, double cost_fn, double cost_fp) {
   auto const n = c.tp + c.fp + c.fn + c.tn;
   return (cost_fn * c.fn + cost_fp * c.fp) / n;
}

// Hoeffding
double hoeffding_bound(double eps, int n, double m) {
   return 2 * m * std::exp(-2 * eps * eps * n);
}

double hoeffding_epsilon(int n, double delta, double m) {
   return std::sqrt(std::log(2 * m / delta) / (2.0 * n));
}

int min_samples(double eps, double delta, double m) {
   return static_cast<int>(std::ceil(std::log(2 * m / delta) / (2 * eps * eps)));
}

// Weights for Pong
Vec to_raw_weights(Vec const& w, Standardizer const& s) {
   Vec raw(w.size());
   raw[0] = w[0];
   for (auto i{1uz}; i < w.size(); i += 1) {
      raw[i] = w[i] / s.sd[i];
      raw[0] -= w[i] * s.mean[i] / s.sd[i];
   }
   return raw;
}

void write_weights(std::ostream& out, std::string const& name, Vec const& up,
                   Vec const& down) {
   out << "#@name " << name << '\n';
   for (auto const* w : {&up, &down}) {
      for (auto i{0uz}; i < w->size(); i += 1) {
         out << (i ? " " : "") << std::format("{:.10g}", (*w)[i]);
      }
      out << '\n';
   }
}

} // namespace ml
