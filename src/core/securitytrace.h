#pragma once

#include "graph.h"
#include "queue.h"

#include <vector>

class SecurityTrace
{
private:
    Queue<int> frontier;
    std::vector<bool> discovered;
    bool active = false;

public:
    void start(const Graph &graph, int origin);
    std::vector<int> advance(const Graph &graph);
    bool isActive() const;
};
