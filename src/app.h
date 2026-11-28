#pragma once
#include "filereader.h"
#include "forecast.h"
#include "futuredates.h"
#include "plotdata.h"
#include "pricehistory.h"
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

struct GLFWwindow;

class App {
public:
  App();

  App(const App &) = delete;
  App &operator=(const App &) = delete;
  App(App &&) = delete;
  App &operator=(App &&) = delete;

  ~App();
  void run();

private:
  GLFWwindow *window_{};
  const char *glsl_version_{};

  FileReader reader_;
  std::vector<std::string> tickers_;
  std::vector<double> future_dates_;
  std::optional<std::size_t> selected_;
  std::optional<PriceHistory> history_;
  PlotSeries series_;
  ForecastInputs forecast_;
  std::optional<Bands> bands_;
};
