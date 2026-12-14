// Perceptron engine, block A: data
#include "ml/ml.hpp"
#include <algorithm>
#include <cmath>
#include <istream>
#include <set>
#include <stdexcept>

namespace ml {

// Read the Pong CSV
Table read_csv(std::istream& in) {
   Table t;
   std::string line;
   if (!std::getline(in, line)) { return t; }
   if (!line.empty() && line.back() == '\r') { line.pop_back(); }
   t.columns = split(line, ';');
   while (std::getline(in, line)) {
      if (!line.empty() && line.back() == '\r') { line.pop_back(); }
      if (line.empty()) { continue; }
      t.rows.push_back(split(line, ';'));
   }
   return t;
}

int column_index(Table const& t, std::string const& name) {
   for (auto i{0uz}; i < t.columns.size(); i += 1) {
      if (t.columns[i] == name) { return static_cast<int>(i); }
   }
   return -1;
}

// From the CSV to a Dataset
Dataset make_dataset(Table const& t, std::vector<std::string> const& features,
                     int target) {
   auto col = [&t](std::string const& name) {
      auto const c = column_index(t, name);
      if (c < 0) { throw std::runtime_error("falta la columna " + name); }
      return c;
   };
   std::vector<int> fcols;
   for (auto const& f : features) { fcols.push_back(col(f)); }
   auto const action = col("action");
   auto const match = col("match");

   Dataset d;
   for (auto const& row : t.rows) {
      Vec x{1.0};
      for (auto const c : fcols) { x.push_back(std::stod(row[c])); }
      d.X.push_back(x);
      d.y.push_back(std::stoi(row[action]) == target ? +1 : -1);
      d.match.push_back(std::stoi(row[match]));
   }
   return d;
}

// Split training and test by match
std::pair<Dataset, Dataset> split_by_match(Dataset const& d, double test_fraction,
                                           Rng& rng) {
   std::set<int> const distinct(d.match.begin(), d.match.end());
   std::vector<int> ids(distinct.begin(), distinct.end());   // sorted, no repeats
   shuffle(ids, rng);
   auto const k = static_cast<std::size_t>(std::round(test_fraction * ids.size()));
   std::set<int> const test_ids(ids.begin(), ids.begin() + k);

   Dataset train;
   Dataset test;
   for (auto i{0uz}; i < d.y.size(); i += 1) {
      push_row(test_ids.contains(d.match[i]) ? test : train, d, i);
   }
   return {train, test};
}

} // namespace ml
