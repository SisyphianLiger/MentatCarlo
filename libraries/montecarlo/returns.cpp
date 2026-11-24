#include "returns.h"
#include "estimate.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

std::vector<double> log_returns(std::span<const double> closes) {

  if (closes.size() < 2) {
    return {};
  }

  std::vector<double> output{};
  output.reserve(closes.size() - 1);

  for (std::size_t i{1}; i < closes.size(); ++i) {
    output.push_back(std::log(closes[i] / closes[i - 1]));
  }
  return output;
}

std::optional<Estimate> estimate_from(const PriceHistory &history,
                                      std::size_t lookback_days) {

  const auto returns = log_returns(history.close());
  const auto minimum = std::min(returns.size(), lookback_days);

  std::span<const double> view = std::span(returns);

  auto estimation = Estimate::from_returns(view.last(minimum));

  return estimation;
}
