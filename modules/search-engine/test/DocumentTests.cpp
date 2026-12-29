#include "search/core/Document.h"

#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace search::core {
namespace {

using namespace std::chrono;

sys_days Today()
{
  return floor<days>(system_clock::now());
}

sys_days PastDate()
{
  return sys_days{year{2000} / month{1} / day{1}};
}

void ExpectInvalidArgument(const auto &operation, std::string_view message)
{
  try {
    operation();
    FAIL() << "Expected std::invalid_argument";
  } catch (const std::invalid_argument &error) {
    EXPECT_EQ(error.what(), message);
  }
}

TEST(DocumentTest, StoresAndReturnsDocumentFieldsAndMetadata)
{
  Metadata metadata{
      "Programming",
      "Local Database",
      PastDate(),
      {"C++", "Algorithms", "Data Structures"}};

  Document document(42, "C++ Search", "An in-memory search-engine document", "Ada", metadata);

  EXPECT_EQ(document.getId(), 42U);
  EXPECT_EQ(document.getTitle(), "C++ Search");
  EXPECT_EQ(document.getContent(), "An in-memory search-engine document");
  EXPECT_EQ(document.getAuthor(), "Ada");
  EXPECT_EQ(document.getMetadata().category, "Programming");
  EXPECT_EQ(document.getMetadata().source, "Local Database");
  ASSERT_TRUE(document.getMetadata().publicationDate.has_value());
  EXPECT_EQ(*document.getMetadata().publicationDate, PastDate());
  EXPECT_EQ(document.getMetadata().tags,
            (std::vector<std::string>{"C++", "Algorithms", "Data Structures"}));
}

TEST(DocumentTest, RejectsZeroDocumentId)
{
  ExpectInvalidArgument(
      [] {
        Document document(0, "Title", "Content", "Author", Metadata{});
      },
      "Document ID cannot be zero.");
}

TEST(DocumentTest, RejectsEmptyTitle)
{
  ExpectInvalidArgument(
      [] {
        Document document(1, "", "Content", "Author", Metadata{});
      },
      "Document title cannot be empty");
}

TEST(DocumentTest, RejectsEmptyAuthor)
{
  ExpectInvalidArgument(
      [] {
        Document document(1, "Title", "Content", "", Metadata{});
      },
      "Document Author cannot be empty");
}

TEST(DocumentTest, AllowsEmptyContent)
{
  Document document(1, "Title", "", "Author", Metadata{});

  EXPECT_TRUE(document.getContent().empty());
}

TEST(DocumentTest, RejectsFuturePublicationDate)
{
  Metadata metadata;
  metadata.publicationDate = Today() + days{1};

  ExpectInvalidArgument(
      [&metadata] {
        Document document(1, "Title", "Content", "Author", metadata);
      },
      "Publication date cannot be in the future!");
}

TEST(DocumentTest, AllowsPastPublicationDate)
{
  Metadata metadata;
  metadata.publicationDate = PastDate();

  Document document(1, "Title", "Content", "Author", std::move(metadata));

  ASSERT_TRUE(document.getMetadata().publicationDate.has_value());
  EXPECT_EQ(*document.getMetadata().publicationDate, PastDate());
}

TEST(DocumentTest, AllowsMaximumDocumentId)
{
  Document document(std::numeric_limits<Document::DocumentId>::max(), "Title",
                    "Content", "Author", Metadata{});

  EXPECT_EQ(document.getId(), std::numeric_limits<Document::DocumentId>::max());
}

static_assert(noexcept(std::declval<const Document &>().getId()));
static_assert(noexcept(std::declval<const Document &>().getTitle()));
static_assert(noexcept(std::declval<const Document &>().getContent()));
static_assert(noexcept(std::declval<const Document &>().getAuthor()));
static_assert(noexcept(std::declval<const Document &>().getMetadata()));

} // namespace
} // namespace search::core
