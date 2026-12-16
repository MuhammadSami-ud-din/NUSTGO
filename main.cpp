#include "graph1.h"
#include <cctype>

bool isJunction(const string& s) {
    return s.size() > 1 && s[0] == 'J' && isdigit((unsigned char)s[1]);
}

void listPlaces(const Graph& g) {
    cout << "\nPlaces:\n";
    for (const string& n : g.names)
        if (!isJunction(n)) cout << "  " << n << "\n";
}

// Ask for a place name; returns -1 if unknown
int askPlace(const Graph& g, const string& label) {
    string s;
    cout << label << ": ";
    cin >> s;
    auto it = g.idOf.find(s);
    if (it == g.idOf.end()) {
        cout << "Unknown place. Use option 3 to see the names.\n";
        return -1;
    }
    return it->second;
}

void showResult(const Graph& g, const pathResult& r, bool hideJunctions) {
    if (!r.found) { cout << "No route found.\n"; return; }
    for (size_t i = 0; i < r.path.size(); i++) {
        const string& nm = g.names[r.path[i]];
        bool middle = (i != 0 && i + 1 != r.path.size());
        if (hideJunctions && middle && isJunction(nm)) continue;
        cout << nm;
        if (i + 1 < r.path.size()) cout << " -> ";
    }
    cout << "\nSteps (edges): " << r.path.size() - 1
         << " | Distance: " << (int)round(r.distance ) << " m"
         << " | ~" << (int)ceil(r.distance / 80.0) << " min walk\n";
}

int main() {
    Graph g;
    if (!g.loadNodes("data/nodes.txt") || !g.loadEdges("data/edges.txt"))
        return 1;
    cout << "Loaded " << g.names.size() << " nodes, "
         << g.edgeCount << " edges\n";

    int choice;
    while (true) {
        cout << "\n=== NUST Route Finder ===\n"
             << "1. Shortest distance (Dijkstra)\n"
             << "2. Fewest stops (BFS)\n"
             << "3. List places\n"
             << "4. Print map\n"
             << "5. Compare both routes\n"
             << "0. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) break;

        if (choice == 0) break;
        else if (choice == 3) listPlaces(g);
        else if (choice == 4) g.printMap();
        else if (choice == 1 || choice == 2 || choice == 5) {
            int a = askPlace(g, "From");
            if (a < 0) continue;
            int b = askPlace(g, "To");
            if (b < 0) continue;

            if (choice == 1 || choice == 5) {
                cout << "\n[Dijkstra - shortest distance]\n";
                showResult(g, g.dijkstra(a, b), true);
            }
            if (choice == 2 || choice == 5) {
                cout << "\n[BFS - fewest stops]\n";
                showResult(g, g.BFS(a, b), true);
            }
        }
        else cout << "Invalid choice.\n";
    }
    cout << "Bye.\n";
}