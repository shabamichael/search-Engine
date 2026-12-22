#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

class Document {
private:
  std::string title;

public:
  std::string getTitle() const;
};

#endif