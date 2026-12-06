#include "utils/options.h"

#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace {

bool parseInt(const char* text, int& out) {
    char* end = nullptr;
    errno = 0;
    long value = std::strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value < INT_MIN || value > INT_MAX)
        return false;
    out = static_cast<int>(value);
    return true;
}

bool parseSeed(const char* text, uint32_t& out) {
    if (text[0] == '-')
        return false;
    char* end = nullptr;
    errno = 0;
    unsigned long long value = std::strtoull(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value > UINT32_MAX)
        return false;
    out = static_cast<uint32_t>(value);
    return true;
}

bool parseDouble(const std::string& text, double& out) {
    char* end = nullptr;
    errno = 0;
    double value = std::strtod(text.c_str(), &end);
    if (errno != 0 || end == text.c_str() || *end != '\0' || !std::isfinite(value))
        return false;
    out = value;
    return true;
}

// Converte "0.1,0.3,0.5" em {0.1, 0.3, 0.5}
bool parseDoubleList(const char* text, std::vector<double>& out) {
    std::stringstream ss(text);
    std::string token;
    out.clear();
    while (std::getline(ss, token, ',')) {
        double value;
        if (!parseDouble(token, value))
            return false;
        out.push_back(value);
    }
    return !out.empty();
}

ParseStatus fail(const std::string& message) {
    fprintf(stderr, "Erro: %s\n\n", message.c_str());
    printUsage();
    return ParseStatus::Error;
}

} // namespace

void printUsage() {
    printf("Uso: ./main --instancia <arquivo|pasta> --algoritmo <guloso|randomizado|reativo> "
           "[opcoes]\n"
           "\n"
           "  --instancia  <caminho>  arquivo de instancia ou pasta (percorre todos os .txt)\n"
           "  --algoritmo  <nome>     guloso | randomizado | reativo\n"
           "  --alpha      <a[,b,..]> valores de alpha (randomizado: roda um conjunto de\n"
           "                          execucoes por alpha; reativo: conjunto de alphas)\n"
           "  --iter       <n>        numero de construcoes por execucao\n"
           "  --bloco      <n>        tamanho do bloco (reativo)\n"
           "  --execucoes  <n>        numero de execucoes por instancia/alpha (padrao 1);\n"
           "                          a execucao r usa a semente (base + r - 1)\n"
           "  --seed       <n>        semente base (padrao: gerada por data/hora)\n"
           "  --csv        <arquivo>  arquivo de resultados (padrao results.csv)\n"
           "  --solucao               grava a solucao em solution.txt (uma instancia so)\n"
           "  --ajuda                 mostra esta mensagem\n"
           "\n"
           "Exemplos:\n"
           "  ./main --instancia instances/instance1.txt --algoritmo guloso\n"
           "  ./main --instancia instances --algoritmo randomizado --alpha 0.01,0.03,0.05 \\\n"
           "         --iter 30 --execucoes 10 --seed 1000\n");
}

ParseStatus parseOptions(int argc, char* argv[], Options& opt) {
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--ajuda" || arg == "-h") {
            printUsage();
            return ParseStatus::Help;
        }
        if (arg == "--solucao") {
            opt.saveSolution = true;
            continue;
        }

        // As demais opções recebem um valor
        if (i + 1 >= argc)
            return fail("faltou o valor de " + arg);
        const char* value = argv[++i];

        if (arg == "--instancia") {
            opt.instance = value;
        } else if (arg == "--algoritmo") {
            opt.algorithm = value;
        } else if (arg == "--alpha" || arg == "--alphas") {
            if (!parseDoubleList(value, opt.alphas))
                return fail(std::string("valor invalido para ") + arg + ": " + value);
        } else if (arg == "--iter") {
            if (!parseInt(value, opt.iterations))
                return fail(std::string("valor invalido para --iter: ") + value);
        } else if (arg == "--bloco") {
            if (!parseInt(value, opt.block))
                return fail(std::string("valor invalido para --bloco: ") + value);
        } else if (arg == "--execucoes") {
            if (!parseInt(value, opt.runs))
                return fail(std::string("valor invalido para --execucoes: ") + value);
        } else if (arg == "--seed") {
            if (!parseSeed(value, opt.seed))
                return fail(std::string("valor invalido para --seed: ") + value);
            opt.hasSeed = true;
        } else if (arg == "--csv") {
            opt.csv = value;
        } else {
            return fail("argumento desconhecido: " + arg);
        }
    }

    // Validações
    if (opt.instance.empty())
        return fail("--instancia e obrigatorio");

    if (opt.algorithm != "guloso" && opt.algorithm != "randomizado" && opt.algorithm != "reativo")
        return fail("--algoritmo deve ser guloso, randomizado ou reativo");

    if (opt.runs < 1)
        return fail("--execucoes deve ser >= 1");

    if (opt.algorithm != "guloso") {
        if (opt.alphas.empty())
            return fail("--alpha e obrigatorio para " + opt.algorithm);
        for (double a : opt.alphas)
            if (a < 0.0 || a > 1.0)
                return fail("--alpha deve estar em [0, 1]");
        if (opt.iterations <= 0)
            return fail("--iter deve ser > 0 para " + opt.algorithm);
    }

    if (opt.algorithm == "reativo" && opt.block <= 0)
        return fail("--bloco deve ser > 0 para o reativo");

    return ParseStatus::Ok;
}