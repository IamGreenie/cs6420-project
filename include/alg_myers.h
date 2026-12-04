#ifndef ALG_MYERS_H
#define ALG_MYERS_H

#include <cstddef>
#include <string>

class MyersBitVector
{
public:
  static std::size_t distance(const std::string &pattern, const std::string &text);
};

class LevenshteinDistance
{
public:
  static std::size_t distance(const std::string &first, const std::string &second);
};

#endif
