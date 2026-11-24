#pragma once
#include "../libraries/filereader/pricehistory.h"
#include <optional>
#include <string_view>
#include <vector>

std::optional<double> to_epoch_seconds(std::string_view date);

struct PlotSeries {
  std::vector<double> x; // dates, as seconds since 1970-01-01
  std::vector<double> y; // closes
  std::size_t skipped{}; // rows dropped because their date was bad
};

PlotSeries make_series(const PriceHistory &history);
