// Exercise 11: the average hypothesis
// The full statement is in the Challenge document.
#include "ml/linear.hpp"
#include <cmath>

namespace ml {

Line average_hypothesis(Target f, Fit fit, int k, Rng& rng) {
   Line sum{0.0, 0.0};
   for (int n=0; n<k; n++){
      double x1 = rng.uniform() * 2.0 - 1.0;
      double x2 = rng.uniform() * 2.0 - 1.0;
      while (std::abs(x2 - x1) < 0.01) {
         x2 = rng.uniform() * 2.0 - 1.0;
      }

      auto g = fit(x1, f(x1), x2, f(x2));
      sum.a+=g.a;
      sum.b+=g.b;
   }
   return{sum.a/k, sum.b/k};
}

} // namespace ml
