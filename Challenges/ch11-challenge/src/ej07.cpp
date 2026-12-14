// Exercise 7: polynomial transformation
// The full statement is in the Challenge document.
#include "ml/linear.hpp"

namespace ml {

Vec poly_features(Vec const& x, int degree) {
   Vec z{1.0};
   // ◉◉YOUR CODE◉◉
   return z;
}

Dataset transform(Dataset const& d, int degree) {
   Dataset z{{}, d.y, d.match};
   // ◉◉YOUR CODE◉◉
   return z;
}

} // namespace ml
