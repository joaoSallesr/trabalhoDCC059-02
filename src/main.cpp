#include <stdio.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "algorithms/greedy.h"
#include "algorithms/randomizedGreedy.h"
#include "algorithms/reactiveGreedy.h"
#include "graph/graph.h"
#include "graph/instanceReader.h"
#include "solution/solution.h"
#include "solution/solutionVerifier.h"
#include "utils/csvWriter.h"
#include "utils/options.h"
#include "utils/seed.h"

namespace fs = std::filesystem;

namespace {
// Lista os arquivos de instância
std::vector<std::string> listInstances(const std::string& path) {
    std::vector<std::string> files;

    if (fs::is_directory(path)) {
        for (const auto& entry : fs::recursive_directory_iterator(path))
            if (entry.is_regular_file() && entry.path().extension() == ".txt")
                files.push_back(entry.path().string());
        std::sort(files.begin(), files.end());
    } else {
        files.push_back(path);
    }

    return files;
}

// Executa o algoritmo e verifica a solução
bool runOnce(const Graph& g, const std::string& instanceName, const Options& opt, double alpha,
             uint32_t seed, int run, const CsvWriter& csv, int& branchNodes, double& seconds,
             std::optional<Solution>& bestSolution) {
    bool isGreedy = (opt.algorithm == "guloso");
    bool isReactive = (opt.algorithm == "reativo");
    std::mt19937 gen(seed);

    auto start = std::chrono::steady_clock::now();
    std::optional<Solution> result;
    std::optional<double> bestAlpha;
    if (isGreedy)
        result = greedyAlgorithm(g);
    else if (isReactive) {
        ReactiveResult reactive =
            reactiveGreedyAlgorithm(g, opt.alphas, opt.iterations, opt.block, gen);
        result = reactive.best;
        bestAlpha = reactive.bestAlpha;
    } else
        result = randomizedGreedyAlgorithm(g, alpha, opt.iterations, gen);
    Solution s = *result;
    seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

    std::string error;
    if (!verifySolution(g, s, error)) {
        fprintf(stderr, "[%s] solucao invalida (alpha=%g, seed=%u): %s\n", instanceName.c_str(),
                alpha, seed, error.c_str());
        return false;
    }

    branchNodes = s.getNumBranchNodes();

    CsvRow row;
    row.datetime = currentDatetime();
    row.instance = instanceName;
    row.algorithm = opt.algorithm;
    row.run = run;
    row.seconds = seconds;
    row.branchNodes = branchNodes;
    if (!isGreedy) {
        // No reativo há vários alphas, então a coluna alpha fica vazia
        if (!isReactive)
            row.alpha = alpha;
        else {
            row.block = opt.block;
            row.bestAlpha = bestAlpha;
        }
        row.iterations = opt.iterations;
        row.seed = seed;
    }
    csv.write(row);

    // Guarda a melhor solução para gravar
    if (!bestSolution.has_value() || branchNodes < bestSolution->getNumBranchNodes())
        bestSolution = s;

    return true;
}

// Roda as execuções de uma instância para um alpha e imprime o resumo
int runGroup(const Graph& g, const std::string& instanceName, const Options& opt, double alpha,
             uint32_t baseSeed, const CsvWriter& csv, std::optional<Solution>& bestSolution) {
    int runs = (opt.algorithm == "guloso") ? 1 : opt.runs;

    int failures = 0, okRuns = 0, best = 0;
    double sumBranch = 0.0, sumSeconds = 0.0;

    for (int r = 1; r <= runs; r++) {
        uint32_t seed = baseSeed + static_cast<uint32_t>(r - 1);
        int branchNodes = 0;
        double seconds = 0.0;

        try {
            if (!runOnce(g, instanceName, opt, alpha, seed, r, csv, branchNodes, seconds,
                         bestSolution)) {
                failures++;
                continue;
            }
        } catch (const std::exception& e) {
            fprintf(stderr, "[%s] erro na execucao %d: %s\n", instanceName.c_str(), r, e.what());
            failures++;
            continue;
        }

        best = (okRuns == 0) ? branchNodes : std::min(best, branchNodes);
        sumBranch += branchNodes;
        sumSeconds += seconds;
        okRuns++;
    }

    if (okRuns > 0) {
        if (opt.algorithm == "guloso")
            printf("%-32s %-11s melhor=%d tempo=%.4fs\n", instanceName.c_str(),
                   opt.algorithm.c_str(), best, sumSeconds);
        else if (opt.algorithm == "reativo")
            printf("%-32s %-11s melhor=%d media=%.2f tempo_medio=%.4fs\n", instanceName.c_str(),
                   opt.algorithm.c_str(), best, sumBranch / okRuns, sumSeconds / okRuns);
        else
            printf("%-32s %-11s alpha=%-6g melhor=%d media=%.2f tempo_medio=%.4fs\n",
                   instanceName.c_str(), opt.algorithm.c_str(), alpha, best, sumBranch / okRuns,
                   sumSeconds / okRuns);
    }

    return failures;
}

} // namespace

int main(int argc, char* argv[]) {
    Options opt;
    ParseStatus status = parseOptions(argc, argv, opt);
    if (status == ParseStatus::Help)
        return 0;
    if (status == ParseStatus::Error)
        return 1;

    uint32_t baseSeed = opt.hasSeed ? opt.seed : generateSeed();
    printf("Seed base: %u\n", baseSeed);

    CsvWriter csv(opt.csv);
    std::vector<std::string> files = listInstances(opt.instance);

    // Guloso ignora alpha; o reativo recebe a lista inteira de alphas de uma vez
    std::vector<double> alphas = (opt.algorithm == "guloso" || opt.algorithm == "reativo")
                                     ? std::vector<double>{0.0}
                                     : opt.alphas;

    int failures = 0, skipped = 0;

    for (const std::string& file : files) {
        std::string name = fs::path(file).filename().string();

        try {
            Graph g = readInstance(file);

            if (!g.isConnected()) {
                fprintf(stderr, "[%s] grafo desconexo, instancia ignorada\n", name.c_str());
                skipped++;
                continue;
            }

            // Melhor solução entre todas as execuções
            std::optional<Solution> bestSolution;

            for (double alpha : alphas)
                failures += runGroup(g, name, opt, alpha, baseSeed, csv, bestSolution);

            if (opt.saveSolution && bestSolution.has_value())
                bestSolution->printSolution();
        } catch (const std::exception& e) {
            fprintf(stderr, "[%s] erro: %s\n", name.c_str(), e.what());
            failures++;
        }
    }

    printf("\nInstancias: %zu | ignoradas: %d | execucoes com falha: %d | resultados em %s\n",
           files.size(), skipped, failures, opt.csv.c_str());

    return failures > 0 ? 1 : 0;
}