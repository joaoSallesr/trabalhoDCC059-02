#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Parâmetros de execução lidos da linha de comando
struct Options {
    std::string instance;       // arquivo de instância ou pasta com instâncias
    std::string algorithm;      // "guloso", "randomizado" ou "reativo"
    std::vector<double> alphas; // um ou mais valores de alpha
    int iterations = 0;         // número de construções por execução
    int block = 0;              // tamanho do bloco (reativo)
    int runs = 1;               // número de execuções
    bool hasSeed = false;       // true se --seed foi informado
    uint32_t seed = 0;          // semente base
    std::string csv = "results.csv";
    bool saveSolution = false; // grava solution.txt - única instância
};

enum class ParseStatus { Ok, Help, Error };

// Lê os argumentos. Em caso de erro, imprime a mensagem e retorna ParseStatus::Error.
ParseStatus parseOptions(int argc, char* argv[], Options& opt);

void printUsage();