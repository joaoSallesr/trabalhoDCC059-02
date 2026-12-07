#pragma once

#include <cstdint>
#include <optional>
#include <string>

struct CsvRow {
    std::string datetime;
    std::string instance;
    std::string algorithm;
    std::optional<double> alpha;
    std::optional<int> iterations;
    std::optional<int> block;
    std::optional<uint32_t> seed;
    int run = 1;
    double seconds = 0.0;
    int branchNodes = 0;
    std::optional<double> bestAlpha; // reativo: alpha que gerou a melhor solução
};

class CsvWriter {
  private:
    std::string path;

  public:
    explicit CsvWriter(const std::string& path);

    // Acrescenta uma linha ao arquivo
    void write(const CsvRow& row) const;
};