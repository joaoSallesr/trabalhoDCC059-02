#include "utils/csvWriter.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace {

const char* HEADER =
    "data_hora,instancia,algoritmo,alpha,iteracoes,bloco,semente,execucao,tempo_s,ramificacoes,"
    "melhor_alpha";

template <typename T> void appendOptional(std::ostringstream& out, const std::optional<T>& value) {
    if (value.has_value())
        out << *value;
    out << ',';
}

} // namespace

CsvWriter::CsvWriter(const std::string& path) : path(path) {}

void CsvWriter::write(const CsvRow& row) const {
    bool needsHeader = !fs::exists(path) || fs::file_size(path) == 0;

    std::ostringstream line;
    if (needsHeader)
        line << HEADER << '\n';

    line << row.datetime << ',' << row.instance << ',' << row.algorithm << ',';
    appendOptional(line, row.alpha);
    appendOptional(line, row.iterations);
    appendOptional(line, row.block);
    appendOptional(line, row.seed);
    char seconds[32];
    snprintf(seconds, sizeof(seconds), "%.6f", row.seconds);
    line << row.run << ',' << seconds << ',' << row.branchNodes << ',';
    if (row.bestAlpha.has_value())
        line << *row.bestAlpha;
    line << '\n';

    std::ofstream f(path, std::ios::app);
    if (!f.is_open())
        throw std::runtime_error("Não foi possível abrir " + path);
    f << line.str();
}