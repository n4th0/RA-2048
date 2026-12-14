// Exercise 1: normal equations and squared error
// The full statement is in the Challenge document.
#include "ml/linear.hpp"

namespace ml {

Normal normal_equations(Dataset const& d) {
   auto const m = d.X[0].size();
   Normal ne{Mat(m, Vec(m, 0.0)), Vec(m, 0.0)};
   // ◉◉YOUR CODE◉◉
   return ne;
}

double squared_error(Vec const& w, Dataset const& d) {
   // ◉◉YOUR CODE◉◉
   return 0;
}

} // namespace ml
