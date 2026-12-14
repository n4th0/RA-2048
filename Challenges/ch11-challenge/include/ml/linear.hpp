// Machine Learning engine, second part: linear models, nonlinear transformations,
// VC bounds, and bias and variance.
//
// It builds on the perceptron engine (ml.hpp). Each function says in which exercise
// you write it; the ones marked "given" are already done in src/given.cpp.
#pragma once
#include <iosfwd>
#include <string>
#include <vector>
#include "ml/ml.hpp"

namespace ml {

using Mat = std::vector<Vec>;   // a matrix stored by rows: A[i][j] is row i, column j

//------------------------------------------------------------------------
// Block A. Linear regression
//------------------------------------------------------------------------

// The normal equations of linear regression: A w = b
struct Normal {
   Mat A;   // XᵀX: (d+1) x (d+1)
   Vec b;   // Xᵀy: d+1
};
// Exercise 1: computes A = XᵀX and b = Xᵀy adding the contribution of each row;
// the rows with y = +1 count double
Normal normal_equations(Dataset const& d);
// Exercise 1: weighted mean squared error: Σ c (wᵀx - y)² / Σ c, with c = 2 if
// y = +1 and c = 1 otherwise
double squared_error(Vec const& w, Dataset const& d);

// Exercise 2: solves A w = b by Gaussian elimination with partial pivoting
Vec solve(Mat A, Vec b);
// Exercise 2: determinant of A by Gaussian elimination with partial pivoting
double determinant(Mat A);
// (given) solves U w = c, with U upper triangular (back substitution)
Vec back_substitute(Mat const& U, Vec const& c);

// Exercise 3: linear regression: the weights that solve the normal equations
Vec linreg(Dataset const& d);
struct PlaSpeedup {
   int from_zero{};     // PLA updates starting from w = 0
   int from_linreg{};   // PLA updates starting from the regression weights
};
// Exercise 3: compares PLA from w = 0 and from linear regression; -1 if PLA does
// not converge
PlaSpeedup pla_speedup(Dataset const& d, int max_updates);

//------------------------------------------------------------------------
// Block B. Logistic regression
//------------------------------------------------------------------------

// Exercise 4: the logistic function θ(s) = 1 / (1 + e^-s)
double sigmoid(double s);
// Exercise 4: cross-entropy error: (1/N) Σ ln(1 + e^(-y wᵀx)), without overflow
double cross_entropy(Vec const& w, Dataset const& d);

// Exercise 5: gradient of the cross-entropy at w
Vec gradient(Vec const& w, Dataset const& d);
// Exercise 5: gradient descent: "steps" steps of size eta / (1 + t) from w
Vec logistic_gd(Dataset const& d, Vec w, double eta, int steps);

// Exercise 6: one epoch of stochastic gradient descent (SGD): every row once, in
// an order shuffled with rng
Vec sgd_epoch(Dataset const& d, Vec w, double eta, Rng& rng);
struct SgdResult {
   Vec w;
   int epochs{};   // epochs done
};
// Exercise 6: epochs of SGD until no weight changes more than tol in an epoch,
// with at most max_epochs
SgdResult logistic_sgd(Dataset const& d, Vec w, double eta, double tol, int max_epochs,
                       Rng& rng);

//------------------------------------------------------------------------
// Block C. Transformations and complexity
//------------------------------------------------------------------------

// Exercise 7: polynomial transformation Φ of degree 1, 2 or 3 of x (WITHOUT x0:
// only the inputs)
Vec poly_features(Vec const& x, int degree);
// Exercise 7: the same Dataset with every input transformed
Dataset transform(Dataset const& d, int degree);

// Exercise 8: Ω of the VC bound, with m_H(2N) <= (2N)^dvc (without the +1), at
// most 1
double vc_bound(int n, int dvc, double delta);
// Exercise 8: minimum N for Ω <= eps, iterating from N = 1000 until it changes 10
// or less
int vc_sample_size(double eps, int dvc, double delta);

struct SweepRow {
   int degree{};       // degree of Φ
   int weights{};      // number of weights (= d_VC of the perceptron in Z)
   double e_in{};      // classification error on training
   double e_test{};    // classification error on test
};
// Exercise 9: for each degree from 1 to max_degree, trains with SGD from linear
// regression and measures E_in and E_test
std::vector<SweepRow> complexity_sweep(Dataset const& train, Dataset const& test,
                                       int max_degree, double eta, int epochs, Rng& rng);

//------------------------------------------------------------------------
// Block D. Bias and variance
//------------------------------------------------------------------------

// A hypothesis of one variable: h(x) = a·x + b
struct Line {
   double a{};
   double b{};
};
// Exercise 10: H0, the constant that best fits two points (a = 0)
Line fit_h0(double x1, double y1, double x2, double y2);
// Exercise 10: H1, the line through the origin h(x) = a·x that best fits the points
Line fit_h1(double x1, double y1, double x2, double y2);

using Target = double (*)(double);                       // target function f
using Fit = Line (*)(double, double, double, double);    // fit_h0 or fit_h1

// Exercise 11: average hypothesis of K datasets of 2 points with random x in
// [-1, 1], at least 0.01 apart
Line average_hypothesis(Target f, Fit fit, int k, Rng& rng);

struct BiasVariance {
   double bias{};
   double var{};
};
// Exercise 12: bias and variance with K datasets of 2 points, measured at the
// center of "grid" equal intervals of [-1, 1]
BiasVariance bias_variance(Target f, Fit fit, int k, int grid, Rng& rng);

//------------------------------------------------------------------------
// Given routines
//------------------------------------------------------------------------

// N random points in [-1, 1]² labelled by a random line (separable).
// If target is not null, it receives the weights of the line
Dataset make_linear_problem(int n, Rng& rng, Vec* target = nullptr);
// The target function of the bias and variance lecture: sin(πx)
double sin_pi(double x);
// The 7 inputs of pong play --obs legacy, in their order
inline std::vector<std::string> const kLegacyInputs{
   "jugadorVY", "enemigoYRel", "enemigoVY", "pelotaXRel", "pelotaYRel", "pelotaVX",
   "pelotaVY"};
// Writes a model for Pong (linear:FILE agent). The "features" line, with the names of
// the inputs, is written only if they are not kLegacyInputs
void write_linear_model(std::ostream& out, std::string const& name, int degree,
                        std::vector<std::string> const& features, Standardizer const& s,
                        Vec const& up, Vec const& down);

} // namespace ml
