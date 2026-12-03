#pragma once

#include "graph/graph.h"
#include "solution/solution.h"

#include <string>

// Verifica se a solução é uma árvore geradora e se o número de ramificações está correto
bool verifySolution(const Graph& g, const Solution& s, std::string& error);