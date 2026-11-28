#include "percentile.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

double percentile(std::span<double> values, double q) {
  if (values.empty()) {
    throw std::invalid_argument("No values for the calculation");
  };

  if (q > 1 || q < 0 || std::isnan(q)) {
    throw std::invalid_argument("NaN counts as not in 0,1");
  }

  double position = q * (values.size() - 1);
  std::size_t k = static_cast<std::size_t>(std::floor(position));
  auto index = values.begin() + k;

  std::nth_element(values.begin(), index, values.end());
  if (position == std::floor(position)) {

    return *index;
  }
  double value_k = *index;
  double value_next = *std::min_element(index + 1, values.end());
  double frac = position - k;

  return value_k + frac * (value_next - value_k);
}
