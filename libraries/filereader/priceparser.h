#pragma once
#include "datatype.h"
#include <string>
#include <string_view>
#include <vector>

class PriceParser {
public:
  virtual ~PriceParser() = default;
  bool parse_row(std::string_view line, std::string &date_out,
                 double &close_out) const;

  virtual DataType type() const = 0;
  virtual std::string_view extension() const = 0;

protected:
  static std::vector<std::string_view> split_on(std::string_view line,
                                                char delimiter);

  virtual std::vector<std::string_view>
  split_fields(std::string_view line) const = 0;
};
