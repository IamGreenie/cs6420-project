#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>
#include "alg_myers.h"

#include <stdexcept>
#include <string>

TEST_CASE("1. Myers and dynamic programming agree on exact and edited strings", "[myers]")
{
  CHECK(MyersBitVector::distance("GATTACA", "GATTACA") == 0);
  CHECK(MyersBitVector::distance("kitten", "sitting") == 3);
  CHECK(MyersBitVector::distance("flaw", "lawn") == 2);
  CHECK(MyersBitVector::distance("abc", "xyz") == 3);
  CHECK(MyersBitVector::distance("ab", "ba") == 2);
  CHECK(MyersBitVector::distance("GATTACA", "GATTACA") ==
        LevenshteinDistance::distance("GATTACA", "GATTACA"));
}

TEST_CASE("2. Empty inputs produce insertion and deletion distances", "[myers]")
{
  CHECK(MyersBitVector::distance("", "") == 0);
  CHECK(MyersBitVector::distance("", "abc") == 3);
  CHECK(MyersBitVector::distance("abc", "") == 3);
}

TEST_CASE("3. Repeated bytes are matched at the correct pattern positions", "[myers]")
{
  CHECK(MyersBitVector::distance("AAAA", "AA") == 2);
  CHECK(MyersBitVector::distance("ABAB", "BABA") == 2);
  CHECK(MyersBitVector::distance("BANANA", "ANANAS") == 2);
}

TEST_CASE("4. The full 64-bit pattern width is supported", "[myers]")
{
  const std::string pattern(64, 'A');
  const std::string changed = std::string(63, 'A') + 'C';
  CHECK(MyersBitVector::distance(pattern, changed) == 1);
  CHECK(MyersBitVector::distance(pattern, changed) ==
        LevenshteinDistance::distance(pattern, changed));
}

TEST_CASE("5. Bit-vector results match DP across short binary strings", "[myers]")
{
  const std::string alphabet = "ab";
  for (std::size_t first_length = 0; first_length <= 5; ++first_length)
  {
    const std::size_t first_count = std::size_t{1} << first_length;
    for (std::size_t first_value = 0; first_value < first_count; ++first_value)
    {
      std::string first(first_length, 'a');
      for (std::size_t i = 0; i < first_length; ++i)
      {
        if ((first_value & (std::size_t{1} << i)) != 0)
        {
          first[i] = alphabet[1];
        }
      }

      for (std::size_t second_length = 0; second_length <= 5; ++second_length)
      {
        const std::size_t second_count = std::size_t{1} << second_length;
        for (std::size_t second_value = 0; second_value < second_count; ++second_value)
        {
          std::string second(second_length, 'a');
          for (std::size_t i = 0; i < second_length; ++i)
          {
            if ((second_value & (std::size_t{1} << i)) != 0)
            {
              second[i] = alphabet[1];
            }
          }
          CHECK(MyersBitVector::distance(first, second) ==
                LevenshteinDistance::distance(first, second));
        }
      }
    }
  }
}