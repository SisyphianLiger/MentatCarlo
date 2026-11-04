#include "formatdetector.h"
#include "datatype.h"
#include "priceparser.h"
#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

FormatDetector::FormatDetector(const ParserRegistry &registry)
    : registry_{registry} {}

std::optional<DataType>
FormatDetector::detect(const std::filesystem::path &path) const {

  constexpr std::array<char, 4> zip{'P', 'K', '\3', '\4'};

  std::error_code err;
  if (!std::filesystem::is_regular_file(path, err)) {
    return std::nullopt;
  }

  if (!std::filesystem::file_size(path, err)) {
    return std::nullopt;
  }

  std::ifstream in{path, std::ios::binary};
  std::array<char, 4> buffer{};

  in.read(buffer.data(), buffer.size());

  if (in.gcount() == 4 && zip == buffer) {
    return DataType::xlsx;
  }

  if (!in) {
    return std::nullopt;
  }

  std::ifstream data_processor_stream{path};
  std::string line{};

  std::getline(data_processor_stream, line);
  std::vector<std::string> line_output = {};

  while (line_output.size() < 5 && std::getline(data_processor_stream, line)) {
    if (line.empty() || line == "\r") {
      continue;
    }
    line_output.push_back(line);
  }

  return data_processor(path.extension(), line_output);
}

std::optional<DataType> FormatDetector::data_processor(
    const std::filesystem::path &extension,
    const std::vector<std::string> &line_output) const {

  std::optional<DataType> best_type{std::nullopt};
  int best_score{0};

  std::string date_out{};
  double close_out{};

  for (DataType type : {DataType::csv, DataType::tsv, DataType::txt}) {
    int score{0};
    std::unique_ptr<PriceParser> parser = registry_.make(type);

    if (!parser)
      continue;

    for (const std::string &row : line_output) {
      if (parser->parse_row(row, date_out, close_out)) {
        score++;
      }
    }

    if (score > best_score || (score == best_score && best_score != 0 &&
                               parser->extension() == extension)) {
      best_type = type;
      best_score = score;
    }
  }

  return best_type;
}
