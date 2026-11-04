#include "csvparser.h"

DataType CsvParser::type() const { return DataType::csv; }

std::string_view CsvParser::extension() const { return ".csv"; }

std::vector<std::string_view>
CsvParser::split_fields(std::string_view line) const {
  return split_on(line, ',');
}
