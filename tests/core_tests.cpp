#include "../src/core/account_bst.h"
#include "../src/core/account_avl.h"
#include "../src/core/credential_table.h"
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
    assert(trace.advance(graph).at(0) == entry);
    assert(trace.advance(graph).at(0) == relay);
    assert(trace.advance(graph).at(0) == registry);
    assert(!trace.isActive());

    AccountBST accounts;
    assert(accounts.insert({30, "Root", "Admin", "Full Access"}));
    assert(accounts.insert({20, "Backup", "Service", "Read"}));
    assert(accounts.insert({50, "Gateway", "Service", "Network"}));
    assert(accounts.insert({40, "FW-Daemon", "Firewall Service", "Firewall Override"}));
    assert(accounts.insert({60, "Audit", "Auditor", "Logs"}));
    assert(!accounts.insert({40, "Duplicate", "None", "None"}));
    assert(accounts.lowerBound(36)->id == 40);
    assert(accounts.find(40) != nullptr);
    assert(accounts.remove(40));
    assert(accounts.find(40) == nullptr);
    assert(accounts.inOrder().size() == 4);

    CredentialTable credentials(5);
    assert(credentials.insert("root.key", "ACCESS-40"));
    assert(credentials.find("root.key") != nullptr);
    assert(*credentials.find("root.key") == "ACCESS-40");
    assert(credentials.erase("root.key"));
    assert(credentials.find("root.key") == nullptr);

    AccountAVL balanced;
    assert(balanced.insert({10, "A", "Service", "Read"}));
    assert(balanced.insert({20, "B", "Service", "Read"}));
    assert(balanced.insert({30, "C", "Service", "Read"}));
    assert(balanced.insert({40, "D", "Service", "Read"}));
    assert(balanced.insert({50, "E", "Service", "Read"}));
    assert(balanced.height() <= 3);
    assert(balanced.find(30) != nullptr);
    assert(balanced.remove(30));
    assert(balanced.find(30) == nullptr);
    assert(balanced.inOrder().size() == 4);

    return 0;
}
