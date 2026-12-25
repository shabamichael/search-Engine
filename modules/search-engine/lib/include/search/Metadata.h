#ifndef SEARCH_ENGINE_METADATA_H
#define SEARCH_ENGINE_METADATA_H

#include <optional>
#include <string>
#include <chrono>
#include <vector>

struct Metadata {
  std::string category;
  std::string source;

  std::optional<std::chrono::sys_days> publicationDate;
  std::vector<std::string> tags;
};

#endif // SEARCH_ENGINE_METADATA_H