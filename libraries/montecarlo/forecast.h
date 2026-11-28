#pragma once

#include "bands.h"
#include "pricehistory.h"
#include <cstddef>
#include <cstdint>
#include <optional>

struct ForecastInputs {
  std::size_t lookback{252};
  std::size_t paths{10000};
  std::size_t days{252};
  std::uint64_t seed{42};
};

std::optional<Bands> forecast(const PriceHistory &, const ForecastInputs &);
