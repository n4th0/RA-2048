// ejercicios: experiments with synthetic data, where we know f and can measure E_out for
// real (like the exercises of the Caltech course).
//
//   ./ejercicios [seed]
//
// 1. Linear regression to classify: E_in, E_out, and PLA from the regression.
// 2. Logistic regression with SGD: E_out (cross-entropy) and epochs.
// 3. Bias and variance with f(x) = sin(πx) and two points: H0 against H1.
#include <charconv>
#include <cmath>
#include <print>
#include <string_view>
#include "ml/linear.hpp"

namespace {

// n new random points in [-1, 1]², labelled by the target line f
ml::Dataset fresh_points(ml::Vec const& f, int n, ml::Rng& rng) {
   ml::Dataset d;
   for (auto i{0}; i < n; i += 1) {
      auto const x1 = 2 * rng.uniform() - 1;
      auto const x2 = 2 * rng.uniform() - 1;
      ml::Vec const x{1.0, x1, x2};
      d.X.push_back(x);
      d.y.push_back(ml::signal(f, x) >= 0 ? +1 : -1);
      d.match.push_back(0);
   }
   return d;
}

} // namespace

int main(int argc, char** argv) {
   std::uint64_t seed{1};
   if (argc > 1) {
      std::string_view const a = argv[1];
      std::from_chars(a.data(), a.data() + a.size(), seed);
   }
   ml::Rng rng{seed};

   std::println("1. Regresión lineal para clasificar (N = 100, 1000 repeticiones)");
   auto e_in{0.0};
   auto e_out{0.0};
   for (auto r{0}; r < 1000; r += 1) {
      ml::Vec f;
      auto const d = ml::make_linear_problem(100, rng, &f);
      auto const w = ml::linreg(d);
      e_in += 1 - ml::accuracy(w, d);
      e_out += 1 - ml::accuracy(w, fresh_points(f, 1000, rng));
   }
   std::println("   E_in medio {:.3f}   E_out medio {:.3f}", e_in / 1000, e_out / 1000);
   auto from_zero{0.0};
   auto from_lin{0.0};
   for (auto r{0}; r < 1000; r += 1) {
      auto const d = ml::make_linear_problem(10, rng);
      auto const s = ml::pla_speedup(d, 100000);
      from_zero += s.from_zero;
      from_lin += s.from_linreg;
   }
   std::println("   PLA con N = 10: {:.1f} actualizaciones desde w = 0 y {:.1f} desde "
                "la regresión", from_zero / 1000, from_lin / 1000);

   std::println("\n2. Regresión logística con SGD (N = 100, eta = 0.01, para si "
                "|Δw| < 0.01; 100 repeticiones)");
   auto ce_out{0.0};
   auto epochs{0.0};
   for (auto r{0}; r < 100; r += 1) {
      ml::Vec f;
      auto const d = ml::make_linear_problem(100, rng, &f);
      auto const fit = ml::logistic_sgd(d, ml::Vec(3, 0.0), 0.01, 0.01, 100000, rng);
      ce_out += ml::cross_entropy(fit.w, fresh_points(f, 1000, rng));
      epochs += fit.epochs;
   }
   std::println("   E_out (entropía cruzada) medio {:.3f}   épocas medias {:.0f}",
                ce_out / 100, epochs / 100);

   std::println("\n3. Sesgo y varianza: f(x) = sin(πx), 2 puntos (10000 conjuntos, "
                "101 puntos de medida)");
   for (auto [name, fit] : {std::pair{"H0 (constante)", &ml::fit_h0},
                            std::pair{"H1 (a·x)      ", &ml::fit_h1}}) {
      auto const g = ml::average_hypothesis(ml::sin_pi, fit, 10000, rng);
      auto const bv = ml::bias_variance(ml::sin_pi, fit, 10000, 101, rng);
      auto no_minus_zero = [](double v) { return std::abs(v) < 0.005 ? 0.0 : v; };
      std::println("   {}: ḡ(x) = {:.2f}·x {:+.2f}   sesgo {:.2f}   varianza {:.2f}   "
                   "E_out {:.2f}", name, no_minus_zero(g.a), no_minus_zero(g.b), bv.bias,
                   bv.var, bv.bias + bv.var);
   }
}
