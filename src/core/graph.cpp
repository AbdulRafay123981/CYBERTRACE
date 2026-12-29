#include "graph.h"

int Graph::addNode(const std::string &name, NodeType type, int rating)
{
    const int id = static_cast<int>(nodes.size());
    nodes.push_back({id, name, type, rating, false, true});
    adjacency.emplace_back();
    return id;
}

bool Graph::addEdge(int first, int second)
{
    if (!node(first) || !node(second) || first == second || areConnected(first, second))
        return false;

    adjacency[first].push_back(second);
    adjacency[second].push_back(first);
    return true;
}

int Graph::nodeCount() const
{
    return static_cast<int>(nodes.size());
}

const NetworkNode *Graph::node(int id) const
{
    if (id < 0 || id >= nodeCount())
        return nullptr;

    return &nodes[id];
}

NetworkNode *Graph::node(int id)
{
    if (id < 0 || id >= nodeCount())
        return nullptr;

    return &nodes[id];
}

const std::vector<int> &Graph::neighbours(int id) const
{
    static const std::vector<int> emptyList;

    if (!node(id))
        return emptyList;

    return adjacency[id];
}

bool Graph::areConnected(int first, int second) const
{
    if (!node(first) || !node(second))
        return false;

    for (int neighbour : adjacency[first])
    {
        if (neighbour == second)
            return true;
    }

    return false;
}
