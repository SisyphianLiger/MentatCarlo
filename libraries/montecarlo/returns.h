#pragma once
#include "estimate.h"
#include "pricehistory.h"
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

std::vector<double> log_returns(std::span<const double> closes);

std::optional<Estimate> estimate_from(const PriceHistory &history,
                                      std::size_t lookback_days);
