
#include "plotdata.h"
#include "../libraries/filereader/pricehistory.h"
#include <array>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <optional>
#include <string_view>
#include <vector>

// to prevent linkage issues
namespace {

struct Series {
  std::vector<double> x, y;
};

std::optional<std::array<int, 3>>
parsefield(std::array<std::string_view, 3> date_time) {

  std::array<int, 3> output = {};
  for (int cnt{0}; cnt < 3; cnt++) {

    const char *first = date_time[cnt].data();
    const char *last = date_time[cnt].data() + date_time[cnt].size();
    int value = {};

    auto [ptr, err] = std::from_chars(first, last, value);

    if (err != std::errc{} || ptr != last) {
      return std::nullopt;
    }
    output[cnt] = value;
  }
  return output;
}
} // namespace

std::optional<double> to_epoch_seconds(std::string_view date) {

  if (date.length() != 10 || date.at(4) != '-' || date.at(7) != '-') {
    return std::nullopt;
  }

  std::string_view year = date.substr(0, 4);
  std::string_view month = date.substr(5, 2);
  std::string_view day = date.substr(8, 2);

  std::array<std::string_view, 3> date_array = {year, month, day};
  auto time_array = parsefield(date_array);

  if (!time_array) {
    return std::nullopt;
  }
  const auto [y, m, d] = *time_array;

  std::chrono::year_month_day ymd{std::chrono::year{y},
                                  std::chrono::month{static_cast<unsigned>(m)},
                                  std::chrono::day{static_cast<unsigned>(d)}};

  if (!ymd.ok()) {
    return std::nullopt;
  }

  std::chrono::sys_days days{ymd};
  auto since_epoch = days.time_since_epoch();
  auto secs = std::chrono::duration_cast<std::chrono::seconds>(since_epoch);

  return static_cast<double>(secs.count());
}

PlotSeries make_series(const PriceHistory &history) {
  PlotSeries plot{};

  plot.x.reserve(history.size());
  plot.y.reserve(history.size());

  for (std::size_t cnt{0}; cnt < history.size(); cnt++) {
    auto date = to_epoch_seconds(history.dates()[cnt]);
    if (!date) {
      plot.skipped++;
      continue;
    }
    plot.x.push_back(*date);
    plot.y.push_back(history.close()[cnt]);
  }

  return plot;
}
