#include "priceparser.h"
#include <charconv>
#include <cstddef>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace {

void strip_carriage_return(std::string_view &line) {
  if (!line.empty() && line.back() == '\r') {
    line.remove_suffix(1);
  }
}

} // namespace
bool PriceParser::parse_row(std::string_view line, std::string &date_out,
                            double &close_out) const {
  strip_carriage_return(line);
  auto fields = split_fields(line);

  if (fields.size() < 8) {
    return false; // truncated row
  }

  std::string_view close_text = fields[4];
  const char *first = close_text.data();
  const char *last = close_text.data() + close_text.size();

  double value = 0.0;
  auto [ptr, err] = std::from_chars(first, last, value);

  if (err != std::errc{} || ptr != last) {
    return false;
  }

  date_out.assign(fields[0]);
  close_out = value;
  return true;
}

// Shared by the single-delimiter formats (CSV, TSV).
std::vector<std::string_view> PriceParser::split_on(std::string_view line,
                                                    char delimiter) {
  std::vector<std::string_view> fields;
  std::size_t start = 0;
  while (true) {
    std::size_t end = line.find(delimiter, start);
    if (end == std::string_view::npos) {
      fields.push_back(line.substr(start));
      break;
    }
    fields.push_back(line.substr(start, end - start));
    start = end + 1;
  }
  return fields;
}
