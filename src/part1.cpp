#include <iostream>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <random>
#include <string>
#include "alg_myers.h"

namespace
{
std::string random_string(std::size_t length, std::mt19937 &generator)
{
  static constexpr char alphabet[] = "ACGT";
  std::uniform_int_distribution<int> character(0, 3);
  std::string result(length, 'A');
  for (char &value : result)
  {
    value = alphabet[character(generator)];
  }
  return result;
}

template <typename Function>
double benchmark_microseconds(Function function, std::size_t repetitions)
{
  std::size_t checksum = 0;
  const auto start = std::chrono::steady_clock::now();
  for (std::size_t i = 0; i < repetitions; ++i)
  {
    checksum += function();
  }
  const auto end = std::chrono::steady_clock::now();
  if (checksum == static_cast<std::size_t>(-1))
  {
    std::cout << checksum;
  }
  return std::chrono::duration<double, std::micro>(end - start).count() / repetitions;
}
} // namespace

int main()
{
  std::mt19937 generator(6420);
  std::cout << "Global Levenshtein distance: Myers bit-vector vs. rolling-row DP\n"
            << "Myers pattern limit: 64 bytes; times are average microseconds per call.\n\n"
            << std::left << std::setw(10) << "Pattern" << std::setw(10) << "Text"
            << std::setw(10) << "Distance" << std::setw(14) << "DP (us)"
            << std::setw(14) << "Myers (us)" << std::setw(14) << "DP rows (B)"
            << std::setw(16) << "Myers masks (B)" << "Speedup\n";

  for (const std::size_t pattern_length : {8, 32, 64})
  {
    const std::string pattern = random_string(pattern_length, generator);
    for (const std::size_t edits : {std::size_t{0}, pattern_length / 4, pattern_length})
    {
      std::string text = pattern;
      for (std::size_t i = 0; i < edits; ++i)
      {
        text[i] = text[i] == 'A' ? 'C' : 'A';
      }

      const std::size_t dp_distance = LevenshteinDistance::distance(pattern, text);
      const std::size_t bit_distance = MyersBitVector::distance(pattern, text);
      if (dp_distance != bit_distance)
      {
        std::cerr << "Distance mismatch for pattern length " << pattern_length
                  << " and " << edits << " substitutions.\n";
        return 1;
      }

      const double dp_time = benchmark_microseconds(
          [&] { return LevenshteinDistance::distance(pattern, text); }, 1000);
      const double bit_time = benchmark_microseconds(
          [&] { return MyersBitVector::distance(pattern, text); }, 1000);
      std::cout << std::left << std::setw(10) << pattern_length << std::setw(10) << text.size()
                << std::setw(10) << bit_distance << std::setw(14) << std::fixed
                << std::setprecision(2) << dp_time << std::setw(14) << bit_time
                << std::setw(14) << 2 * (std::min(pattern_length, text.size()) + 1) * sizeof(std::size_t)
                << std::setw(16) << 256 * sizeof(std::uint64_t)
                << std::setprecision(2) << (bit_time == 0 ? 0 : dp_time / bit_time) << "x\n";
    }

    std::string longer_text = pattern + random_string(4096 - pattern_length, generator);
    const std::size_t dp_distance = LevenshteinDistance::distance(pattern, longer_text);
    const std::size_t bit_distance = MyersBitVector::distance(pattern, longer_text);
    if (dp_distance != bit_distance)
    {
      std::cerr << "Distance mismatch for text length " << longer_text.size() << ".\n";
      return 1;
    }

    const double dp_time = benchmark_microseconds(
        [&] { return LevenshteinDistance::distance(pattern, longer_text); }, 100);
    const double bit_time = benchmark_microseconds(
        [&] { return MyersBitVector::distance(pattern, longer_text); }, 100);
    std::cout << std::left << std::setw(10) << pattern_length << std::setw(10) << longer_text.size()
              << std::setw(10) << bit_distance << std::setw(14) << std::fixed
              << std::setprecision(2) << dp_time << std::setw(14) << bit_time
              << std::setw(14) << 2 * (std::min(pattern_length, longer_text.size()) + 1) * sizeof(std::size_t)
              << std::setw(16) << 256 * sizeof(std::uint64_t)
              << std::setprecision(2) << (bit_time == 0 ? 0 : dp_time / bit_time) << "x\n";
  }

  return 0;
}
