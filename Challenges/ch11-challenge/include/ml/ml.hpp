// Machine Learning engine, first part: the perceptron engine for Pong, already
// solved in src/engine/. You can replace it with your own.
//
// Everything is in the namespace ml. The functions marked "engine" are already
// done there; the ones marked "given" are in src/given.cpp.
#pragma once
#include <array>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <utility>
#include <vector>
#include "ml/rng.hpp"

namespace ml {

using Vec = std::vector<double>;

//------------------------------------------------------------------------
// Block A. Data
//------------------------------------------------------------------------

// A table read from a CSV: the header names and the cells, as text
struct Table {
   std::vector<std::string>              columns;
   std::vector<std::vector<std::string>> rows;
};

// A dataset ready to learn from: row n is (X[n], y[n])
struct Dataset {
   std::vector<Vec> X;       // inputs, each one with x0 = 1 first
   std::vector<int> y;       // labels: +1 or -1
   std::vector<int> match;   // match each row comes from
};

// (given) Splits a line into cells by the separator
std::vector<std::string> split(std::string const& line, char sep);
// (given) Appends row i of "from" to "to"
void push_row(Dataset& to, Dataset const& from, std::size_t i);

// (engine) reads a CSV with a header and ';' as separator
Table read_csv(std::istream& in);
// (engine) position of the column "name" in the header, or -1 if it is not there
int column_index(Table const& t, std::string const& name);

// (engine) builds the Dataset with the columns "features" as inputs.
// The label is +1 in the rows whose action ("action") is "target", and -1 in the rest
Dataset make_dataset(Table const& t, std::vector<std::string> const& features,
                     int target);

// (engine) splits by whole matches: a fraction "test_fraction" of the matches
// goes to test (second) and the rest to training (first)
std::pair<Dataset, Dataset> split_by_match(Dataset const& d, double test_fraction,
                                           Rng& rng);

//------------------------------------------------------------------------
// Block B. Preparation
//------------------------------------------------------------------------

// (engine) how many labels there are of each class: {number of -1, number of +1}
std::array<int, 2> class_counts(std::vector<int> const& y);
// (engine) equalizes the classes by removing rows of the majority class, at random
Dataset undersample(Dataset const& d, Rng& rng);

// (engine) keeps the rows of the rallies whose result ("rally_result") is
// "result", without the first "skip" frames of each rally
Table filter_rallies(Table const& t, int result, int skip);

// Mean and standard deviation of each input (input 0, x0 = 1, is left as it is)
struct Standardizer {
   Vec mean;
   Vec sd;
};
// (engine) computes the mean and the standard deviation of each input
Standardizer fit_standardizer(Dataset const& train);
// (engine) standardizes the inputs: (x - mean) / sd
void standardize(Standardizer const& s, Dataset& d);

//------------------------------------------------------------------------
// Block C. Perceptron
//------------------------------------------------------------------------

// (engine) the perceptron signal: s = w · x
double signal(Vec const& w, Vec const& x);
// (engine) fraction of well classified rows (y · s > 0)
double accuracy(Vec const& w, Dataset const& d);

struct PlaResult {
   Vec  w;
   int  updates{};      // updates done
   bool converged{};    // true if every row ends up well classified
};
// (engine) PLA from the weights w, with at most max_updates updates
PlaResult pla(Dataset const& d, Vec w, int max_updates);

struct PocketResult {
   Vec    w;            // the best weights found
   double accuracy{};   // their accuracy on d
   int    update{};     // update where they were found (0: the initial ones)
};
// (engine) PLA correcting a random misclassified row and keeping the best
// weights, by accuracy, in the "pocket"
PocketResult pocket(Dataset const& d, Vec w, int max_updates, Rng& rng);

//------------------------------------------------------------------------
// Block D. Evaluation and deployment
//------------------------------------------------------------------------

struct Confusion {
   int tp{}, fp{}, fn{}, tn{};   // true and false positives and negatives
};
// (engine) confusion matrix of w on d
Confusion confusion(Vec const& w, Dataset const& d);
// (engine) mean cost per row with those costs (a right answer costs 0)
double weighted_error(Confusion const& c, double cost_fn, double cost_fp);

// (engine) Hoeffding bound for M hypotheses: 2 M e^(-2 eps^2 N)
double hoeffding_bound(double eps, int n, double m);
// (engine) tolerance eps that guarantees the bound delta with N data and M hypotheses
double hoeffding_epsilon(int n, double delta, double m);
// (engine) minimum N for the tolerance eps and the bound delta with M hypotheses
int min_samples(double eps, double delta, double m);

// (engine) weights for unstandardized data, equivalent to w on standardized data
Vec to_raw_weights(Vec const& w, Standardizer const& s);
// (engine) writes an AI in Pong's weights format
void write_weights(std::ostream& out, std::string const& name, Vec const& up,
                   Vec const& down);

} // namespace ml
