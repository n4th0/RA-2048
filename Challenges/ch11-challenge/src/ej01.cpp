// Exercise 1: normal equations and squared error
// The full statement is in the Challenge document.
#include "ml/linear.hpp"

namespace ml {

Normal normal_equations(Dataset const& d) {
   auto const m = d.X[0].size();
   Normal ne{Mat(m, Vec(m, 0.0)), Vec(m, 0.0)};
   for (auto n{0uz};n<d.y.size();n+=1){
      auto c{0.0};
      auto const& x= d.X[n];
      if (d.y[n]==1){c=2.0;}
      else{c=1.0;}
      for(auto i{0uz};i<m;i+=1){
         for(auto j{0uz};j<m;j+=1){
            ne.A[i][j]+=c*x[i]*x[j];
         }
         ne.b[i]+=c*x[i]*d.y[n];
      }
   }
   return ne;
}

double squared_error(Vec const& w, Dataset const& d) {
   auto sum{0.0};
   auto den{0.0};
   for (auto n{0uz};n<d.y.size();n+=1){
      auto c{0.0};
      if(d.y[n]==1){c=2.0;}
      else{c=1.0;}
      auto p=signal(w,d.X[n])-d.y[n];
      sum+=c*p*p;
      den+=c;
   }
   return sum/den;
}

} // namespace ml
