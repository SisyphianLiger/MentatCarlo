
#include "forecast.h"
#include "bands.h"
#include "pricehistory.h"
#include "returns.h"
#include "simparams.h"
#include "simulate.h"
#include <cstddef>
#include <optional>

std::optional<Bands> forecast(const PriceHistory &price_history,
                              const ForecastInputs &forecast_inputs) {

  auto estimate = estimate_from(price_history, forecast_inputs.lookback);
  if (!estimate) {
    return std::nullopt;
  }

  if (forecast_inputs.paths == 0 || forecast_inputs.days == 0) {
    return std::nullopt;
  }

  auto params = SimParams(price_history.close().back(), estimate->mu_daily(),
                          estimate->sigma_daily(), forecast_inputs.paths,
                          forecast_inputs.days, forecast_inputs.seed);

  auto sim = simulate(params);

  return Bands::from(sim);
}
