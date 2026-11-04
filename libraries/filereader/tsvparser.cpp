#include "tsvparser.h"
#include <string_view>
#include <vector>

DataType TsvParser::type() const { return DataType::tsv; }

std::string_view TsvParser::extension() const { return ".tsv"; }

std::vector<std::string_view>
TsvParser::split_fields(std::string_view line) const {
  return split_on(line, '\t');
}
