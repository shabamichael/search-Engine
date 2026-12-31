#include "search/Metadata.h"
#include "search/core/Document.h"
#include "search/core/DocumentRepository.h"
#include <gtest/gtest.h>

// using test fixture - to initialise all objects and data
//  required for the test to prevent repeating setup in every test
// This helper creates test documents without repeating the constructor code in
// every test

class DocumentRepositoryTests : public ::testing::Test {

protected:
  Metadata metadata;
  DocumentRepository repository_;

  DocumentRepositoryTests() {
    metadata.category = "Programming";
    metadata.source = "Local Database";
    metadata.tags = {"C++", "Algorithms", "Data Structures"};
    metadata.publicationDate =
        std::chrono::sys_days{std::chrono::year{2025} / std::chrono::month{12} /
                              std::chrono::day{23}};
  }

  Document createDocument(DocumentId id,
                          const std::string &title = "C++ Programming") {

    return Document(id, title, "C++ is a general-purpose programming language.",
                    "Michael Shaba", metadata);
  }
};

// Test 1: Repository should initially be empty.
TEST_F(DocumentRepositoryTests, InitiallyEmpty) {
  EXPECT_TRUE(repository_.empty());
  EXPECT_EQ(repository_.size(), 0);
}

// Test 2: Add a document successfully.
TEST_F(DocumentRepositoryTests, AddsDocumentSuccessfully) {
  const bool inserted = repository_.addDocument(createDocument(1));

  EXPECT_TRUE(inserted);
  EXPECT_FALSE(repository_.empty());
  EXPECT_NE(repository_.size(), 0);
  EXPECT_EQ(repository_.size(), 1);
}

// Test 3: Reject duplicate document IDs.
TEST_F(DocumentRepositoryTests, RejectsDuplicateDocumentId) {
  EXPECT_TRUE(repository_.addDocument(createDocument(1)));
  EXPECT_FALSE(repository_.addDocument(createDocument(1)));
  EXPECT_EQ(repository_.size(), 1);
  EXPECT_FALSE(repository_.empty());
}

// Test 4: Find an existing document.
TEST_F(DocumentRepositoryTests, FindsExistingDocument) {
  const bool inserted = repository_.addDocument(createDocument(1));
  const Document *document = repository_.findDocument(1);

  ASSERT_NE(document, nullptr);
  EXPECT_EQ(document->getId(), 1);
  EXPECT_EQ(document->getTitle(), "C++ Programming");
}

// Test 5: Return nullptr for a missing document.
TEST_F(DocumentRepositoryTests, ReturnsNullptrForMissingDocument) {
  const Document *document = repository_.findDocument(100);
  ASSERT_TRUE(document == nullptr);
  ASSERT_EQ(document, nullptr);
  EXPECT_EQ(document, nullptr);
}

// Test 6: Update an existing document.
TEST_F(DocumentRepositoryTests, UpdatesExistingDocument) {
  const bool inserted = repository_.addDocument(createDocument(1));
  const bool updated =
      repository_.updateDocument(createDocument(1, "Advanced C++23"));

  EXPECT_TRUE(updated);

  const Document *document = repository_.findDocument(1);
  ASSERT_NE(document, nullptr);
  EXPECT_EQ(document->getTitle(), "Advanced C++23");
  EXPECT_TRUE(!repository_.empty());
  EXPECT_EQ(!repository_.size(), 0);
}

// Test 7: Cannot update a missing document.
TEST_F(DocumentRepositoryTests, CannotUpdateMissingDocument) {
  const bool updated = repository_.updateDocument(createDocument(100));
  EXPECT_FALSE(updated);
}

// Test 8: Remove an existing document.
TEST_F(DocumentRepositoryTests, RemovesExistingDocument) {
  const bool inserted = repository_.addDocument(createDocument(1));

  EXPECT_TRUE(repository_.removeDocument(1));
  EXPECT_TRUE(repository_.empty());
  EXPECT_EQ(repository_.size(), 0);
}

// Test 9: Cannot remove a missing document.
TEST_F(DocumentRepositoryTests, CannotRemoveMissingDocument) {
  EXPECT_FALSE(repository_.removeDocument(100));
}

// Test 10: Clear all documents.
TEST_F(DocumentRepositoryTests, ClearsAllDocuments) {
  const bool inserted = repository_.addDocument(createDocument(1));
  const bool insert = repository_.addDocument(createDocument(2));

  repository_.clear();

  EXPECT_TRUE(repository_.empty());
  EXPECT_EQ(repository_.size(), 0);
}