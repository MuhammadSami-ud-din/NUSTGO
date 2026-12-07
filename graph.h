#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
using namespace std;

struct Edge { int to; double w; };   // w = meters

class Graph {
public:
    vector<vector<Edge>> adj;
    vector<string> names;
    vector<pair<double,double>> coords;      // lat, lon
    unordered_map<string,int> idOf;
    int edgeCount = 0;

    // Straight-line distance between two lat/lon points, in meters
    static double haversine(double lat1, double lon1, double lat2, double lon2) {
        const double R = 6371000.0;
        const double toRad = M_PI / 180.0;
        double dLat = (lat2 - lat1) * toRad;
        double dLon = (lon2 - lon1) * toRad;
        double a = sin(dLat / 2) * sin(dLat / 2) +
                   cos(lat1 * toRad) * cos(lat2 * toRad) *
                   sin(dLon / 2) * sin(dLon / 2);
        return 2 * R * asin(sqrt(a));
    }

    int addNode(const string& name, double lat, double lon) {
        if (idOf.count(name)) {
            cerr << "Duplicate node skipped: " << name << "\n";
            return idOf[name];
        }
        int id = names.size();
        names.push_back(name);
        coords.push_back({lat, lon});
        adj.emplace_back();
        idOf[name] = id;
        return id;
    }

    void addEdge(int u, int v) {
        double w = haversine(coords[u].first, coords[u].second,
                             coords[v].first, coords[v].second);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});            // walkable both ways
        edgeCount++;
    }

    bool loadNodes(const string& file) {
        ifstream in(file);
        if (!in) { cerr << "Cannot open " << file << "\n"; return false; }
        string line;
        while (getline(in, line)) {
            if (line.empty() || line[0] == '#') continue;
            // tolerate stray commas
            for (char& c : line) if (c == ',') c = ' ';
            stringstream ss(line);
            string name; double lat, lon;
            if (!(ss >> name >> lat >> lon)) {
                cerr << "Bad node line: " << line << "\n";
                continue;
            }
            addNode(name, lat, lon);
        }
        return true;
    }

    bool loadEdges(const string& file) {
        ifstream in(file);
        if (!in) { cerr << "Cannot open " << file << "\n"; return false; }
        string line;
        while (getline(in, line)) {
            if (line.empty() || line[0] == '#') continue;
            stringstream ss(line);
            string a, b;
            if (!(ss >> a >> b)) {
                cerr << "Bad edge line: " << line << "\n";
                continue;
            }
            if (!idOf.count(a) || !idOf.count(b)) {
                cerr << "Unknown place in edge: " << a << " " << b << "\n";
                continue;
            }
            addEdge(idOf[a], idOf[b]);
        }
        return true;
    }

    void printMap() const {
        for (size_t i = 0; i < names.size(); i++) {
            cout << names[i] << " -> ";
            for (auto& e : adj[i])
                cout << names[e.to] << "(" << (int)round(e.w) << "m) ";
            cout << "\n";
        }
    }

    void warnIsolated() const {
        for (size_t i = 0; i < names.size(); i++)
            if (adj[i].empty())
                cout << "WARNING: no edges for " << names[i] << "\n";
    }
};