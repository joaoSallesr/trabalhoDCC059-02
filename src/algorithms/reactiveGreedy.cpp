#include "algorithms/reactiveGreedy.h"

#include <cmath>
#include <stdexcept>

#include "algorithms/randomizedGreedy.h"

namespace {

// Expoente de amplificação (delta): as médias dos alphas são muito próximas,
// então sem ele as probabilidades praticamente não se alteram
constexpr double DELTA = 50.0;

// Sorteia o índice de um alpha por roleta, de acordo com as probabilidades atuais.
size_t drawAlphaIndex(const std::vector<double>& probabilities, std::mt19937& gen) {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    double r = dist(gen);
    double acc = 0.0;
    for (size_t i = 0; i < probabilities.size(); i++) {
        acc += probabilities[i];
        if (r < acc)
            return i;
    }
    return probabilities.size() - 1;
}

// Recalcula as probabilidades: quanto menor a média de ramificações de um alpha
// (em relação ao melhor valor encontrado), maior a probabilidade dele.
void updateProbabilities(std::vector<double>& probabilities, const std::vector<int>& timesUsed,
                         const std::vector<double>& sumPerAlpha, double overallMean,
                         int bestValue) {
    std::vector<double> quality(probabilities.size());
    double total = 0.0;

    for (size_t i = 0; i < probabilities.size(); i++) {
        double mean = timesUsed[i] > 0 ? sumPerAlpha[i] / timesUsed[i] : overallMean;
        quality[i] = std::pow((bestValue + 1.0) / (mean + 1.0), DELTA);
        total += quality[i];
    }

    for (size_t i = 0; i < probabilities.size(); i++)
        probabilities[i] = quality[i] / total;
}

} // namespace

ReactiveResult reactiveGreedyAlgorithm(const Graph& g, const std::vector<double>& alphas,
                                       int numIter, int blockSize, std::mt19937& gen) {
    if (alphas.empty())
        throw std::invalid_argument("Lista de alphas vazia");
    if (numIter <= 0)
        throw std::invalid_argument("Numero de iteracoes deve ser positivo");
    if (blockSize <= 0)
        throw std::invalid_argument("Tamanho do bloco deve ser positivo");

    const size_t k = alphas.size();
    std::vector<double> probabilities(k, 1.0 / k);
    std::vector<int> timesUsed(k, 0);
    std::vector<double> sumPerAlpha(k, 0.0);
    double totalSum = 0.0;

    // Primeira iteração
    size_t chosen = drawAlphaIndex(probabilities, gen);
    Solution best = randomizedConstruction(g, alphas[chosen], gen);
    double bestAlpha = alphas[chosen];
    timesUsed[chosen]++;
    sumPerAlpha[chosen] += best.getNumBranchNodes();
    totalSum += best.getNumBranchNodes();

    for (int it = 1; it < numIter; it++) {
        // Fim de bloco: atualiza as probabilidades
        if (it % blockSize == 0)
            updateProbabilities(probabilities, timesUsed, sumPerAlpha, totalSum / it,
                                best.getNumBranchNodes());

        chosen = drawAlphaIndex(probabilities, gen);
        Solution s = randomizedConstruction(g, alphas[chosen], gen);
        int value = s.getNumBranchNodes();

        timesUsed[chosen]++;
        sumPerAlpha[chosen] += value;
        totalSum += value;

        if (value < best.getNumBranchNodes()) {
            best = s;
            bestAlpha = alphas[chosen];
        }
    }

    ReactiveResult result(best);
    result.bestAlpha = bestAlpha;
    result.meanValue = totalSum / numIter;
    result.alphas = alphas;
    result.finalProbabilities = probabilities;
    result.timesUsed = timesUsed;
    result.meanValuePerAlpha.resize(k);
    for (size_t i = 0; i < k; i++)
        result.meanValuePerAlpha[i] = timesUsed[i] > 0 ? sumPerAlpha[i] / timesUsed[i] : 0.0;

    return result;
}
