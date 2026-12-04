#include "alg_myers.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

std::size_t MyersBitVector::distance(const std::string &pattern, const std::string &text)
{
  constexpr std::size_t word_bits = 64;
  if (pattern.size() > word_bits)
  {
    throw std::invalid_argument("MyersBitVector supports patterns of at most 64 bytes");
  }
  if (pattern.empty())
  {
    return text.size();
  }
  if (text.empty())
  {
    return pattern.size();
  }

  std::array<std::uint64_t, 256> equality_masks{};
  for (std::size_t i = 0; i < pattern.size(); ++i)
  {
    const auto character = static_cast<unsigned char>(pattern[i]);
    equality_masks[character] |= std::uint64_t{1} << i;
  }

  std::uint64_t positive = ~std::uint64_t{0};
  std::uint64_t negative = 0;
  const std::uint64_t last_pattern_bit = std::uint64_t{1} << (pattern.size() - 1);
  std::size_t score = pattern.size();

  for (unsigned char character : text)
  {
    const std::uint64_t equal = equality_masks[character];
    const std::uint64_t vertical = equal | negative;
    const std::uint64_t horizontal =
        (((equal & positive) + positive) ^ positive) | equal;
    std::uint64_t positive_horizontal = negative | ~(horizontal | positive);
    std::uint64_t negative_horizontal = positive & horizontal;

    if ((positive_horizontal & last_pattern_bit) != 0)
    {
      ++score;
    }
    else if ((negative_horizontal & last_pattern_bit) != 0)
    {
      --score;
    }

    positive_horizontal = (positive_horizontal << 1) | 1;
    negative_horizontal <<= 1;
    positive = negative_horizontal | ~(vertical | positive_horizontal);
    negative = positive_horizontal & vertical;
  }

  return score;
}

std::size_t LevenshteinDistance::distance(const std::string &first, const std::string &second)
{
  const std::string *shorter = &first;
  const std::string *longer = &second;
  if (shorter->size() > longer->size())
  {
    std::swap(shorter, longer);
  }

  std::vector<std::size_t> previous(shorter->size() + 1);
  std::vector<std::size_t> current(shorter->size() + 1);
  for (std::size_t column = 0; column <= shorter->size(); ++column)
  {
    previous[column] = column;
  }

  for (std::size_t row = 1; row <= longer->size(); ++row)
  {
    current[0] = row;
    for (std::size_t column = 1; column <= shorter->size(); ++column)
    {
      const std::size_t substitution_cost =
          (*longer)[row - 1] == (*shorter)[column - 1] ? 0 : 1;
      current[column] = std::min({
          previous[column] + 1,
          current[column - 1] + 1,
          previous[column - 1] + substitution_cost});
    }
    previous.swap(current);
  }

  return previous.back();
}
