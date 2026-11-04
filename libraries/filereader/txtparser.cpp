#include "txtparser.h"
#include <cstddef>
#include <string_view>
#include <vector>

DataType TxtParser::type() const { return DataType::txt; }

std::string_view TxtParser::extension() const { return ".txt"; }

std::vector<std::string_view>
TxtParser::split_fields(std::string_view line) const {
  constexpr std::string_view blanks = " \t";
  std::vector<std::string_view> fields;

  std::size_t start = line.find_first_not_of(blanks);
  while (start != std::string_view::npos) {
    std::size_t end = line.find_first_of(blanks, start);
    if (end == std::string_view::npos) {
      fields.push_back(line.substr(start));
      break;
    }
    fields.push_back(line.substr(start, end - start));
    start = line.find_first_not_of(blanks, end);
  }
  return fields;
}
