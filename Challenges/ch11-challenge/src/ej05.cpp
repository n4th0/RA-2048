// Exercise 5: gradient and gradient descent
// The full statement is in the Challenge document.
#include "ml/linear.hpp"
#include <cmath>

namespace ml {

Vec gradient(Vec const& w, Dataset const& d) {
   Vec g(w.size(), 0.0);
   // ◉◉YOUR CODE◉◉
   return g;
}

Vec logistic_gd(Dataset const& d, Vec w, double eta, int steps) {
   // ◉◉YOUR CODE◉◉
   return w;
}

} // namespace ml
