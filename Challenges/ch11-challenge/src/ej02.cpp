// Exercise 2: Gaussian elimination with partial pivoting
// The full statement is in the Challenge document.
#include "ml/linear.hpp"
#include <cmath>
#include <stdexcept>

namespace ml {

Vec solve(Mat A, Vec b) {
   auto m = b.size();
   for(auto c{0uz};c<m;c+=1){
      auto p=c;
      for (auto r{0uz};r<m;r+=1){
         if(std::abs(A[r][c])>std::abs(A[p][c])){p=r;}
      }
      if(std::abs(A[p][c])<1e-12){throw std::runtime_error("singular");}   //Error S1: Sintaxis al escribir el error. RuntimeError -> std:runtime_error
      std::swap(A[p],A[c]);
      std::swap(b[p],b[c]);
      for(auto r{c+1};r<m;r+=1){       // Error S2: Error de índices sobre los que iterar
         auto const f=A[r][c]/A[c][c];    //Error F1: Falta parte de la fórmula
         for(auto k{c};k<m;k+=1){
            A[r][k]-=f*A[c][k];     //Error S3: Error símbolo de operación
         }  
         b[r] -= f * b[c];    //Error F2: Falta actualizar b
      }
   }
   return back_substitute(A, b);
}


double determinant(Mat A) {
   auto det{1.0};
   auto m = A.size();      //Error S4: A en lugar de b
   for(auto c{0uz};c<m;c+=1){
      auto p=c;
      for (auto r{c+1};r<m;r+=1){   //Error S2: Índices igual que antes
         if(std::abs(A[r][c])>std::abs(A[p][c])){p=r;}
      }
      if(std::abs(A[p][c])<1e-12){return 0.0;}
      if(p!=c){
         std::swap(A[p],A[c]);
         auto copy=det;
         det=-copy;     //Error S5: copy->det
      }
      det*=A[c][c];
      for(auto r{c+1};r<m;r+=1){ //Error S2: De nuevo índices
         auto const f=A[r][c]/A[c][c];    //Error F1: falta misma parte de la fórmula que antes
         for(auto k{c};k<m;k+=1){
            A[r][k]-=f*A[c][k];     //Error S3: Mismo error signo operación
         }
      }
   }
   return det;
}

} // namespace ml
