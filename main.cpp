#include "graph.h"

int main() {
    Graph g;
    if (!g.loadNodes("data/nodes.txt") || !g.loadEdges("data/edges.txt"))
        return 1;

    cout << "Loaded " << g.names.size() << " nodes, "
         << g.edgeCount << " edges\n\n";
    g.printMap();
    cout << "\n";
    g.warnIsolated();
    return 0;
}