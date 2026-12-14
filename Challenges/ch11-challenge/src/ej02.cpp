// Exercise 2: Gaussian elimination with partial pivoting
// The full statement is in the Challenge document.
#include "ml/linear.hpp"
#include <cmath>
#include <stdexcept>

namespace ml {

Vec solve(Mat A, Vec b) {
   auto const n = b.size();
   // ◉◉YOUR CODE◉◉
   return back_substitute(A, b);
}


double determinant(Mat A) {
   auto det{1.0};
   // ◉◉YOUR CODE◉◉
   return det;
}

} // namespace ml
