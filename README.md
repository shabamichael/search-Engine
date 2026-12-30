search-Engine

This C++ project focuses on developing a search engine that allows users to search a large database of information quickly and efficiently. Through this project, students can learn in-depth how memory, structs, and classes work. The Search Engine project involves creating a user interface that allows users to search the database using keywords, categories, and dates. The search engine will support local and remote data sources, including structured and unstructured data. It will also allow users to search and browse indexed data.

Technologies Required: C++ programming language, Data Structures, and Algorithms, Database Management, Memory Management.


Each document has:
- A unique identifier.
- A title.
- Text content.
- Metadata.
- A publication date.
- A category.
- A source.


Metadata

Describes the document
- Category
- Source
- Publication date
- Tags


Document

Represents searchable information
- Document ID
- Title
- Content
- Metadata object


We'll build the foundation before introducing the indexing and searching algorithms.
Our search engine needs a way to represent information that users can search.

Imagine that our database contains these documents:
ID	Title	Category
1	Introduction to C++	Programming
2	Understanding Algorithms	Computer Science
3	Database Management	Databases

Each document has:
- A unique identifier.
- A title.
- Text content.
- Metadata.
- A publication date.
- A category.
- A source.
We'll represent this information using two primary types:

Metadata

Describes the document
- Category
- Source
- Publication date
- Tags

Document

Represents searchable information
- Document ID
- Title
- Content
- Metadata object

Our design decision:
- Metadata will initially be a struct because it represents a collection of related attributes.
- Document will be a class because we want to enforce validation and protect its internal state.

A document identifier should be an unsigned integer with a fixed width of 64 bits.

This gives us a large identifier range:
\[
0 \text{ to } 2^{64}-1
\]
We will reserve zero as an invalid document identifier.
===================================================================================================
Search Engine development roadmap
1. Milestone 1 – Document model Completed
   
   - Metadata
   - Document
   - Constructors, getters and validation
   - GoogleTest unit tests

modules
├── CMakeLists.txt
└── search-engine
    ├── CMakeLists.txt
    ├── lib
    │   ├── CMakeLists.txt
    │   └── include
    │       └── search
    │           ├── core
    │           │   └── Document.h
    │           └── Metadata.h
    ├── src
    │   ├── core
    │   │   └── Document.cpp
    │   └── main.cpp
    └── test
        ├── CMakeLists.txt
        └── DocumentTests.cpp
        

2. Milestone 2 – Document management Next
   
   - DocumentRepository
   - Add documents
   - Retrieve documents
   - Update documents
   - Delete documents
   - Manage document IDs
3. Milestone 3 – Text processing
   - Tokenizer
   - Text normalization
   - Lowercase conversion
   - Punctuation removal
   - Word tokenization
   - Stop-word removal
4. Milestone 4 – Indexing
   - InvertedIndex
   - Word-to-document mapping
   - Term frequency
   - Index creation and updates
5. Milestone 5 – Search functionality
   - SearchEngine
   - Keyword searches
   - AND/OR queries
   - Category filtering
   - Publication-date filtering
   - Search result ranking
6. Milestone 6 – Persistent storage
   - SQLite integration
   - Document persistence
   - Index persistence
   - Database retrieval
7. Milestone 7 – User interface and data sources
   - Search interface
   - Local data sources
   - Remote data sources
   - Display and browse search results

Next implementation: DocumentRepository
1. What is DocumentRepository?
Your Document class represents one document.

However, a search engine needs to manage thousands or potentially millions of documents.

You therefore need a component responsible for managing a collection of documents.

For example:
DocumentRepository

Manages the document collection
Document 1

C++ Programming

Document 2

Machine Learning


Document 3

Data Structures

Document N

Other documents



It should provide operations such as:
Function	Responsibility
addDocument()	Add a new document
getDocument()	Retrieve a document by ID
updateDocument()	Update an existing document
removeDocument()	Delete a document
getAllDocuments()	Retrieve all documents
contains()	Check whether an ID exists
2. Suggested project structure
You can organize the next component like this:
modules/
└── search-engine/
    ├── include/
    │   └── core/
    │       ├── Document.hpp
    │       ├── Metadata.hpp
    │       └── DocumentRepository.hpp
    │
    ├── src/
    │   └── core/
    │       ├── Document.cpp
    │       ├── Metadata.cpp
    │       └── DocumentRepository.cpp
    │
    └── test/
        ├── DocumentTests.cpp
        ├── MetadataTests.cpp
        └── DocumentRepositoryTests.cpp


3. What should you test?
Before moving to the tokenizer, write unit tests for DocumentRepository.

Some important test cases:
- Adding a valid document succeeds.
- Adding a duplicate document ID is rejected.
- Retrieving an existing document returns the correct document.
- Retrieving a nonexistent document is handled correctly.
- Updating a document changes its stored content.
- Removing a document removes it from the collection.
- Retrieving all documents returns the expected collection.
4. Architectural consideration
I recommend initially implementing DocumentRepository using an in-memory container, such as std::unordered_map.

Later, you can introduce SQLite persistence behind a repository interface without making your Document class responsible for database operations.

This separation is important:
- Document represents document data.
- DocumentRepository manages document storage and retrieval.
- Tokenizer processes document content.
- InvertedIndex organizes searchable terms.
- SearchEngine coordinates searches.
