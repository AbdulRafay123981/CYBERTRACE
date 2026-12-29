#pragma once

#include <string>
#include <vector>

enum class NodeType
{
    Entry,
    Standard,
    DataStore,
    Firewall,
    Registry,
    Security
};

struct NetworkNode
{
    int id;
    std::string name;
    NodeType type;
    int rating;
    bool captured = false;
    bool revealed = true;
};

class Graph
{
private:
    std::vector<NetworkNode> nodes;
    std::vector<std::vector<int>> adjacency;

public:
    int addNode(const std::string &name, NodeType type, int rating = 1);
    bool addEdge(int first, int second);
    int nodeCount() const;
    const NetworkNode *node(int id) const;
    NetworkNode *node(int id);
    const std::vector<int> &neighbours(int id) const;
    bool areConnected(int first, int second) const;
};
