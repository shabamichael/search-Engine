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