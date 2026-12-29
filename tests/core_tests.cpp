#include "../src/core/graph.h"
#include "../src/core/securitytrace.h"

#include <cassert>

int main()
{
    Graph graph;
    const int entry = graph.addNode("Entry", NodeType::Entry);
    const int relay = graph.addNode("Relay", NodeType::Standard);
    const int registry = graph.addNode("Registry", NodeType::Registry);

    assert(graph.addEdge(entry, relay));
    assert(graph.addEdge(relay, registry));
    assert(!graph.addEdge(entry, relay));
    assert(graph.neighbours(relay).size() == 2);

    SecurityTrace trace;
    trace.start(graph, entry);

    const auto firstPulse = trace.advance(graph);
    assert(firstPulse.size() == 1);
    assert(firstPulse[0] == entry);

    const auto secondPulse = trace.advance(graph);
    assert(secondPulse.size() == 1);
    assert(secondPulse[0] == relay);

    const auto thirdPulse = trace.advance(graph);
    assert(thirdPulse.size() == 1);
    assert(thirdPulse[0] == registry);

    assert(!trace.isActive());
    return 0;
}
