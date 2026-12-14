// Exercise 6: stochastic gradient descent
// The full statement is in the Challenge document.
#include "ml/linear.hpp"
#include <algorithm>
#include <cmath>

namespace ml {

Vec sgd_epoch(Dataset const& d, Vec w, double eta, Rng& rng) {
   // ◉◉YOUR CODE◉◉
   return w;
}

SgdResult logistic_sgd(Dataset const& d, Vec w, double eta, double tol, int max_epochs,
                       Rng& rng) {
   // ◉◉YOUR CODE◉◉
   return {w, 0};
}

} // namespace ml
