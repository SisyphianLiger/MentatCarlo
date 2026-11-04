#include "parserregistry.h"
#include "csvparser.h"
#include "tsvparser.h"
#include "txtparser.h"
#include <memory>
#include <utility>

ParserRegistry &ParserRegistry::instance() {
  static ParserRegistry registry;
  return registry;
}

ParserRegistry::ParserRegistry() {
  add(DataType::csv, [] { return std::make_unique<CsvParser>(); });
  add(DataType::tsv, [] { return std::make_unique<TsvParser>(); });
  add(DataType::txt, [] { return std::make_unique<TxtParser>(); });
  // No xlsx entry on purpose: it's a zipped binary format, not line-based text.
}

void ParserRegistry::add(DataType type, Creator creator) {
  creators_.insert_or_assign(type, std::move(creator));
}

// Unknown type -> nullptr, so callers must check.
std::unique_ptr<PriceParser> ParserRegistry::make(DataType type) const {
  auto it = creators_.find(type);
  if (it == creators_.end()) {
    return nullptr;
  }
  return it->second();
}
