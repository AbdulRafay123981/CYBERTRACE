#include "securitytrace.h"

void SecurityTrace::start(const Graph &graph, int origin)
{
    frontier.clear();
    discovered.assign(graph.nodeCount(), false);
    active = graph.node(origin) != nullptr;

    if (active)
    {
        frontier.enqueue(origin);
        discovered[origin] = true;
    }
}

std::vector<int> SecurityTrace::advance(const Graph &graph)
{
    std::vector<int> reached;
    const int layerSize = static_cast<int>(frontier.size());

    for (int i = 0; i < layerSize; ++i)
    {
        const int current = frontier.dequeue();
        reached.push_back(current);

        for (int neighbour : graph.neighbours(current))
        {
            if (!discovered[neighbour])
            {
                discovered[neighbour] = true;
                frontier.enqueue(neighbour);
            }
        }
    }

    if (frontier.empty())
        active = false;

    return reached;
}

bool SecurityTrace::isActive() const
{
    return active;
}
