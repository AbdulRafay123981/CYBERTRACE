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

    AccountBST deletionCases;
    deletionCases.insert({40, "A", "Service", "Read"});
    deletionCases.insert({20, "B", "Service", "Read"});
    deletionCases.insert({60, "C", "Service", "Read"});
    deletionCases.insert({50, "D", "Service", "Read"});
    deletionCases.insert({70, "E", "Service", "Read"});
    assert(deletionCases.remove(40));
    assert(deletionCases.find(40) == nullptr);
    assert(deletionCases.find(50) != nullptr);
    assert(deletionCases.find(60) != nullptr);

    CredentialTable credentials(5);
    assert(credentials.insert("root.key", "ACCESS-40"));
    assert(credentials.find("root.key") != nullptr);
    assert(*credentials.find("root.key") == "ACCESS-40");
    assert(credentials.erase("root.key"));
    assert(credentials.find("root.key") == nullptr);
    assert(credentials.insert("a", "first"));
    assert(credentials.insert("f", "second"));
    assert(*credentials.find("a") == "first");
    assert(*credentials.find("f") == "second");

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

    AccountAVL leftLeft;
    leftLeft.insert({30, "A", "S", "P"});
    leftLeft.insert({20, "B", "S", "P"});
    leftLeft.insert({10, "C", "S", "P"});
    assert(leftLeft.height() == 2);

    AccountAVL rightRight;
    rightRight.insert({10, "A", "S", "P"});
    rightRight.insert({20, "B", "S", "P"});
    rightRight.insert({30, "C", "S", "P"});
    assert(rightRight.height() == 2);

    AccountAVL leftRight;
    leftRight.insert({30, "A", "S", "P"});
    leftRight.insert({10, "B", "S", "P"});
    leftRight.insert({20, "C", "S", "P"});
    assert(leftRight.height() == 2);

    AccountAVL rightLeft;
    rightLeft.insert({10, "A", "S", "P"});
    rightLeft.insert({30, "B", "S", "P"});
    rightLeft.insert({20, "C", "S", "P"});
    assert(rightLeft.height() == 2);

    return 0;
}
