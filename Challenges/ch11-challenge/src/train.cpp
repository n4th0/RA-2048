// train: trains Pong's two linear models ("do I press up?" and "do I press down?")
// with logistic regression over a polynomial transformation Φ.
//
//   ./train [options] DATA.csv [MORE-DATA.csv ...]
//
// For each problem:
//   filter rallies -> Dataset -> split by match -> standardize -> balance train
//   -> complexity sweep (degree 1 to --sweep)
//   -> Φ of the chosen degree -> linear regression (starting point)
//   -> logistic regression with SGD -> evaluate on test
// and it writes the model for Pong (agent linear:FILE).
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <format>
#include <fstream>
#include <print>
#include <stdexcept>
#include <string_view>
#include "ml/linear.hpp"

namespace {

struct Options {
   std::vector<std::string> files;
   std::vector<std::string> features{ml::kLegacyInputs};   // the input columns
   std::string out{"equipo.model"};
   std::string name{"Equipo"};
   bool filter{true};
   int result{1};
   int skip{10};
   double test{0.25};
   std::uint64_t seed{1};
   int degree{2};
   int sweep{3};
   double eta{0.01};
   double tol{0.001};
   int epochs{200};
   double delta{0.05};
};

void usage() {
   std::print(R"(Uso: ./train [opciones] DATOS.csv [MAS-DATOS.csv ...]

  -o FICHERO        modelo para el Pong (linear:FICHERO)          [equipo.model]
  --name NOMBRE     nombre de tu IA (sale en el marcador)         [Equipo]
  --features A,B    columnas de entrada, separadas por comas       [las 7 de
                    --obs legacy]. Con --obs full: my_y, my_vy, rival_y,
                    rival_vy y, por pelota K, bK_x, bK_y, bK_vx, bK_vy
  --degree Q        grado de Φ del modelo final: 1, 2 o 3          [2]
  --sweep Q         barrido de complejidad de grado 1 a Q (0: no)  [3]
  --eta E           tamaño del paso de SGD                         [0.01]
  --epochs N        máximo de épocas de SGD                        [200]
  --tol T           SGD para si los pesos cambian menos de T       [0.001]
  --result R        filtro: peloteos con rally_result = R          [1: ganados]
  --skip K          filtro: sin los K primeros frames del peloteo  [10]
  --no-filter       sin filtrar
  --test F          fracción de partidas para test                 [0.25]
  --seed S          semilla del reparto, el equilibrado y SGD      [1]
  --delta D         Hoeffding y VC: la garantía es 1 - D           [0.05]
)");
}

// Is it a column that Pong can use as an input? The ones of --obs legacy, the ones of
// --obs full (bK_... with a ball K from 0 to 7) and the measures of the world
bool is_input(std::string const& name) {
   static std::vector<std::string> const kOthers{"my_y",   "my_vy",     "rival_y",
                                                 "rival_vy", "width",   "height",
                                                 "my_len", "rival_len", "accel",
                                                 "vmax"};
   static std::vector<std::string> const kBall{"_x", "_y", "_vx", "_vy"};
   auto const in = [](std::vector<std::string> const& v, std::string const& s) {
      return std::find(v.begin(), v.end(), s) != v.end();
   };
   if (in(ml::kLegacyInputs, name) || in(kOthers, name)) { return true; }
   // bK_x, bK_y, bK_vx or bK_vy, with K from 0 to 7
   return name.size() >= 4 && name[0] == 'b' && name[1] >= '0' && name[1] <= '7' &&
          in(kBall, name.substr(2));
}

// Balls that the inputs need in a match: K + 1 for bK_..., 1 for the legacy ones
int balls_needed(std::vector<std::string> const& features) {
   auto n{0};
   for (auto const& f : features) {
      if (f[0] == 'b' && f.size() >= 4 && f[2] == '_') {
         n = std::max(n, f[1] - '0' + 1);
      } else if (std::find(ml::kLegacyInputs.begin(), ml::kLegacyInputs.end(), f) !=
                 ml::kLegacyInputs.end()) {
         n = std::max(n, 1);
      }
   }
   return n;
}

template <typename T>
T number(std::string_view opt, std::string_view v) {
   T out{};
   auto const [p, ec] = std::from_chars(v.data(), v.data() + v.size(), out);
   if (ec != std::errc{} || p != v.data() + v.size()) {
      throw std::runtime_error(std::format("{}: '{}' no es un número", opt, v));
   }
   return out;
}

Options parse(int argc, char** argv) {
   Options o;
   std::vector<std::string_view> a(argv + 1, argv + argc);
   for (auto i{0uz}; i < a.size(); i += 1) {
      // the value that follows the option
      auto val = [&]() -> std::string_view {
         if (i + 1 >= a.size()) {
            throw std::runtime_error(std::format("{} necesita un valor", a[i]));
         }
         i += 1;
         return a[i];
      };
      auto const opt = a[i];
      if (opt == "-h" || opt == "--help") {
         usage();
         std::exit(0);
      } else if (opt == "-o") {
         o.out = val();
      } else if (opt == "--name") {
         o.name = val();
      } else if (opt == "--features") {
         o.features = ml::split(std::string{val()}, ',');
      } else if (opt == "--degree") {
         o.degree = number<int>(opt, val());
      } else if (opt == "--sweep") {
         o.sweep = number<int>(opt, val());
      } else if (opt == "--eta") {
         o.eta = number<double>(opt, val());
      } else if (opt == "--epochs") {
         o.epochs = number<int>(opt, val());
      } else if (opt == "--tol") {
         o.tol = number<double>(opt, val());
      } else if (opt == "--result") {
         o.result = number<int>(opt, val());
      } else if (opt == "--skip") {
         o.skip = number<int>(opt, val());
      } else if (opt == "--no-filter") {
         o.filter = false;
      } else if (opt == "--test") {
         o.test = number<double>(opt, val());
      } else if (opt == "--seed") {
         o.seed = number<std::uint64_t>(opt, val());
      } else if (opt == "--delta") {
         o.delta = number<double>(opt, val());
      } else if (opt.starts_with("-")) {
         throw std::runtime_error(std::format("opción desconocida {}", opt));
      } else {
         o.files.emplace_back(opt);
      }
   }
   if (o.files.empty()) {
      usage();
      std::exit(1);
   }
   if (o.degree < 1 || o.degree > 3) {
      throw std::runtime_error("--degree debe ser 1, 2 o 3");
   }
   for (auto i{0uz}; i < o.features.size(); i += 1) {
      auto const& f = o.features[i];
      if (!is_input(f)) {
         throw std::runtime_error(std::format(
            "--features: '{}' no es una entrada (ver ./train --help)", f));
      }
      if (std::count(o.features.begin(), o.features.begin() + i, f) > 0) {
         throw std::runtime_error(std::format("--features: '{}' está repetida", f));
      }
   }
   if (o.sweep < 0 || o.sweep > 3) {
      throw std::runtime_error("--sweep debe estar entre 0 y 3");
   }
   return o;
}

// Joins several CSV files with the same header. Each file numbers its matches
// from 1: so they do not get mixed, those of file k become k * 100000 + match
ml::Table load_all(std::vector<std::string> const& files) {
   ml::Table all;
   for (auto k{0uz}; k < files.size(); k += 1) {
      std::ifstream in(files[k]);
      if (!in) { throw std::runtime_error("no se puede abrir " + files[k]); }
      auto t = ml::read_csv(in);
      if (k == 0) {
         all.columns = t.columns;
      } else if (t.columns != all.columns) {
         throw std::runtime_error(files[k] + ": la cabecera no coincide");
      }
      auto const m = ml::column_index(t, "match");
      if (m < 0) { throw std::runtime_error(files[k] + ": no tiene la columna match"); }
      for (auto& row : t.rows) {
         row[m] = std::to_string(static_cast<long>(k) * 100000 + std::stol(row[m]));
         all.rows.push_back(std::move(row));
      }
   }
   return all;
}

struct Trained {
   ml::Vec w;
   ml::Standardizer st;
};

// Trains and evaluates one problem
Trained train_one(std::string_view title, ml::Table const& table, int target,
                  Options const& o) {
   std::println("\n=== {} (action = {}) ===", title, target);
   auto data = ml::make_dataset(table, o.features, target);
   ml::Rng rng{o.seed};
   auto [train, test] = ml::split_by_match(data, o.test, rng);
   auto const ct = ml::class_counts(train.y);
   auto const cs = ml::class_counts(test.y);
   if (train.y.empty() || test.y.empty() || ct[1] == 0 || cs[1] == 0) {
      throw std::runtime_error("faltan datos: graba más partidas o cambia el filtro");
   }
   // Mean and deviation of the whole training set (before balancing): they are the
   // same in both problems, which have the same inputs, and Pong standardizes once
   auto const st = ml::fit_standardizer(train);
   ml::standardize(st, train);
   ml::standardize(st, test);
   auto balanced = ml::undersample(train, rng);
   auto const n = static_cast<int>(balanced.y.size());
   std::println("Entrenamiento equilibrado: {} filas; test: {} filas ({} de +1)", n,
                test.y.size(), cs[1]);

   // Linear regression as a classifier (without transforming). Inputs that depend on
   // each other (pelotaYRel, b0_y and my_y, for example) make the system singular
   try {
      auto const wl = ml::linreg(balanced);
      std::println("Regresión lineal:   E_in {:.3f}   E_test {:.3f}   (error cuadrático "
                   "en train {:.3f})", 1 - ml::accuracy(wl, balanced),
                   1 - ml::accuracy(wl, test), ml::squared_error(wl, balanced));
   } catch (std::runtime_error const&) {
      std::println("Regresión lineal:   sistema singular (hay entradas que dependen unas "
                   "de otras); el modelo final empieza en w = 0");
   }

   if (o.sweep > 0) {
      std::println("Barrido de complejidad (SGD, {} épocas, eta {}):", o.epochs / 4,
                   o.eta);
      std::println("  grado  pesos   E_in    E_test   Ω (VC, garantía {:.0f} %)",
                   100 * (1 - o.delta));
      ml::Rng srng{o.seed + 1};
      auto const rows =
         ml::complexity_sweep(balanced, test, o.sweep, o.eta, o.epochs / 4, srng);
      for (auto const& r : rows) {
         std::println("  {:>5}  {:>5}   {:.3f}   {:.3f}    {:.2f}", r.degree, r.weights,
                      r.e_in, r.e_test, ml::vc_bound(n, r.weights, o.delta));
      }
   }

   // Final model: Φ of degree --degree, linear regression as a starting point, SGD
   auto const z = ml::transform(balanced, o.degree);
   auto const zt = ml::transform(test, o.degree);
   ml::Vec w0(z.X[0].size(), 0.0);
   try {
      w0 = ml::linreg(z);
   } catch (std::runtime_error const&) {}   // singular system: start from 0
   ml::Rng grng{o.seed + 2};
   auto const fit = ml::logistic_sgd(z, w0, o.eta, o.tol, o.epochs, grng);
   auto const e_test = 1 - ml::accuracy(fit.w, zt);
   auto const eps = ml::hoeffding_epsilon(static_cast<int>(zt.y.size()), o.delta, 1);
   std::println("Logística, grado {} ({} pesos, {} épocas): E_in {:.3f}   "
                "E_test {:.3f} ± {:.3f} (Hoeffding)", o.degree, fit.w.size(), fit.epochs,
                1 - ml::accuracy(fit.w, z), e_test, eps);
   std::println("  entropía cruzada: train {:.3f}   test {:.3f}",
                ml::cross_entropy(fit.w, z), ml::cross_entropy(fit.w, zt));
   return {fit.w, st};
}

} // namespace

int main(int argc, char** argv) {
   try {
      auto const o = parse(argc, argv);
      auto table = load_all(o.files);
      std::println("Leídas {} filas de {} fichero(s)", table.rows.size(),
                   o.files.size());
      // Each input must be a column of the data: if not, say how to record it
      for (auto const& f : o.features) {
         if (ml::column_index(table, f) >= 0) { continue; }
         auto const legacy = std::find(ml::kLegacyInputs.begin(), ml::kLegacyInputs.end(),
                                       f) != ml::kLegacyInputs.end();
         auto const how = legacy     ? std::string{"--obs legacy"}
                          : f[0] == 'b' ? std::format("--obs full y --balls {} o más",
                                                      f[1] - '0' + 1)
                                        : std::string{"--obs full"};
         throw std::runtime_error(std::format(
            "los datos no tienen la columna {}: graba con {}", f, how));
      }
      // A column that always has the same value tells nothing (and makes the normal
      // equations singular)
      for (auto const& f : o.features) {
         auto const c = ml::column_index(table, f);
         auto const same_as_first = [&](auto const& r) {
            return r[c] == table.rows[0][c];
         };
         if (!table.rows.empty() &&
             std::all_of(table.rows.begin(), table.rows.end(), same_as_first)) {
            throw std::runtime_error(std::format(
               "la columna {} vale siempre lo mismo en estos datos: quítala de "
               "--features", f));
         }
      }
      auto inputs = std::string{};
      for (auto const& f : o.features) { inputs += (inputs.empty() ? "" : ", ") + f; }
      std::println("Entradas ({}): {}", o.features.size(), inputs);
      if (o.filter) {
         table = ml::filter_rallies(table, o.result, o.skip);
         std::println("Filtro: peloteos con rally_result = {}, sin los {} primeros "
                      "frames: {} filas", o.result, o.skip, table.rows.size());
      }
      auto const up = train_one("Arriba", table, -1, o);
      auto const down = train_one("Abajo", table, +1, o);
      std::ofstream out(o.out);
      if (!out) { throw std::runtime_error("no se puede escribir " + o.out); }
      ml::write_linear_model(out, o.name, o.degree, o.features, up.st, up.w, down.w);
      // With inputs of ball K, the match needs K + 1 balls
      auto const n = balls_needed(o.features);
      auto const balls = n > 1 ? std::format(" -b {}", n) : std::string{};
      std::println("\nModelo escrito en {}. Pruébalo:", o.out);
      std::println("  ./bin/pong match{} -l linear:{} -r expert:2 -n 100 --headless",
                   balls, o.out);
      std::println("  ./bin/pong play{} -l linear:{} -r expert:2", balls, o.out);
   } catch (std::exception const& e) {
      std::println(stderr, "train: {}", e.what());
      return 1;
   }
}
