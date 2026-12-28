#include "search/core/Document.h"
#include "search/Metadata.h"

#include <iostream>
#include <utility>

int main() {
  using namespace search::core;

  Metadata metadata;
  metadata.category = "Programming";
  metadata.source = "Local Database";
  metadata.tags = {"C++", "Algorithms", "Data Structures"};
  metadata.publicationDate = std::chrono::sys_days{
      std::chrono::year{2025} / std::chrono::month{12} / std::chrono::day{23}};

  Document document(1, "Introduction to C++",
                    "C++ is a general-purpose programming language.",
                    "Michael Shaba", std::move(metadata));

  std::cout << "Document ID: " << document.getId() << '\n';

  std::cout << "Title: " << document.getTitle() << '\n';

  std::cout << "Content: " << document.getContent() << '\n';
  std::cout << "Author: " << document.getAuthor() << '\n';

  std::cout << "Category: " << document.getMetadata().category << '\n';

  std::cout << "Source: " << document.getMetadata().source << '\n';

  if (document.getMetadata().publicationDate.has_value()) {
    std::cout
        << "Publication Date: "
        << std::chrono::year_month_day{*document.getMetadata().publicationDate}
        << '\n';
  }

  std::cout << "Tags:\n";
  for (const auto &tag : document.getMetadata().tags) {
    std::cout << " - " << tag << '\n';
  }

  return 0;
}