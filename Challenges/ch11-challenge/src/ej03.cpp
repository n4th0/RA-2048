// Exercise 3: linear regression to classify
// The full statement is in the Challenge document.
#include "ml/linear.hpp"

namespace ml {

Vec linreg(Dataset const& d) {
   // ◉◉YOUR CODE◉◉
   return Vec(d.X[0].size(), 0.0);
}

PlaSpeedup pla_speedup(Dataset const& d, int max_updates) {
   // ◉◉YOUR CODE◉◉
   return {0, 0};
}

} // namespace ml
