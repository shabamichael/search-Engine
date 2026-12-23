#include "Document.h"
#include "Metadata.h"

#include <iostream>
#include <utility>
#include <vector>

int main() {
  using namespace search::core;

  Metadata metadata;
  metadata.category = "Programming";
  metadata.source = "Local Database";
  metadata.tags = {"C++", "Algorithms", "Data Structures"};

  Document document(1, "Introduction to C++",
                    "C++ is a general-purpose programming language.",
                    "Michael Shaba", std::move(metadata));

  std::cout << "Document ID: " << document.getId() << '\n';

  std::cout << "Title: " << document.getTitle() << '\n';

  std::cout << "Content: " << document.getContent() << '\n';
  std::cout << "Author: " << document.getAuthor() << '\n';

  std::cout << "Category: " << document.getMetadata().category << '\n';

  std::cout << "Source: " << document.getMetadata().source << '\n';

  std::cout << "Tags:\n";
  for (const auto &tag : document.getMetadata().tags) {
    std::cout << " - " << tag << '\n';
  }
    return 0;
}