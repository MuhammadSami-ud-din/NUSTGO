#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
#include <queue>
#include <algorithm>
#include <limits>

using namespace std;

struct Edge
{
    int to;
    double w;
};

struct pathResult
{
    vector<int> path;
    double distance = 0 ;
    bool found = false;
};

class Graph
{
public:
    vector<vector<Edge>> adj;
    vector<string> names;
    vector<pair<double, double>> coords;
    unordered_map<string, int> idOf;
    int edgeCount = 0;

    static double haversine(double lat1, double lon1, double lat2, double lon2)
    {
        const double R = 6371000.0;
        const double toRad = M_PI / 180.0;
        double dLat = (lat2 - lat1) * toRad;
        double dLon = (lon2 - lon1) * toRad;
        double a = sin(dLat / 2) * sin(dLat / 2) +
                   cos(lat1 * toRad) * cos(lat2 * toRad) *
                       sin(dLon / 2) * sin(dLon / 2);
        return 2 * R * asin(sqrt(a));
    }

    int addNode(const string &name, double lat, double lon)
    {
        if (idOf.count(name))
        {
            cerr << "Duplicate Entry Skippped:" << name << "\n";
            return idOf[name];
        }

        int id = names.size();
        names.push_back(name);
        coords.push_back({lat, lon});
        adj.emplace_back();
        idOf[name] = id;
        return id;
    }

    void addEdge(int u, int v)
    {

        double w = haversine(coords[u].first, coords[u].second, coords[v].first, coords[v].second);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edgeCount++;
    }

    bool loadNodes(const string &file)
    {
        ifstream in(file);
        if (!in)
        {
            cerr << "Cannot Open file." << "\n";
            return false;
        }
        string line;
        while (getline(in, line))
        {
            if (line.empty() || line[0] == '#')
                continue;
            for (char &c : line)
                if (c == ',')
                    c = ' ';
            stringstream ss(line);
            string name;
            double lat, lon;
            if (!(ss >> name >> lat >> lon))
            {
                cerr << "Bad node line: " << line << "\n";
                continue;
            }
            addNode(name, lat, lon);
        }
        return true;
    }

    bool loadEdges(const string &file)
    {
        ifstream in(file);
        if (!in)
        {
            cerr << "Cannot Open file." << "\n";
            return false;
        }
        string line;
        while (getline(in, line))
        {
            if (line.empty() || line[0] == '#')
                continue;
            for (char &c : line)
                if (c == ',')
                    c = ' ';
            stringstream ss(line);
            string u, v;

            if (!(ss >> u >> v))
            {
                cerr << "Bad edge line: " << line << "\n";
                continue;
            }
            if (!idOf.count(u) || !idOf.count(v))
            {
                cerr << "Unknown place in edge: " << u << " " << v << "\n";
                continue;
            }
            addEdge(idOf[u], idOf[v]);
        }
        return true;
    }

    void printMap() const
    {
        for (size_t i = 0; i < names.size(); i++)
        {
            cout << names[i] << "->";
            for (const auto &e : adj[i])
            {
                cout << names[e.to] << "(" << int(round(e.w)) << "m) ";
            }
            cout << "\n";
        }
    }

    void warnIsolated() const
    {
        for (size_t i = 0; i < names.size(); i++)
        {
            if (adj[i].empty())
            {
                cout << "WARNING: no edges for " << names[i] << "\n";
            }
        }
    }

    pathResult dijkstra(int start, int end) const
    {
        const double INF = numeric_limits<double>::infinity();
        int n = names.size();
        vector<double> distance(n, INF);
        vector<int> parent(n, -1);

        using p = pair<double, int>;
        priority_queue<p, vector<p>, greater<p>> pq;

        distance[start] = 0;
        pq.push({0, start});

        while (!pq.empty())
        {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > distance[u])
                continue;
            if (u == end)
                break;

            for (const Edge &e : adj[u])
            {
                double nd = d + e.w;
                if (nd < distance[e.to])
                {
                    distance[e.to] = nd;
                    parent[e.to] = u;
                    pq.push({nd, e.to});
                }
            }
        }

        pathResult result;
        if (distance[end] == INF)
            return result; // not found
        result.found = true;
        result.distance = distance[end];
        for (int v = end; v != -1; v = parent[v])
            result.path.push_back(v);
        reverse(result.path.begin(), result.path.end());
        return result;
    }

    pathResult BFS(int start, int end) const
    {
        int n = names.size();
        vector<int> parent(n, -1);
        vector<bool> visited(n, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            if (u == end)
                break;

            for (const Edge &e : adj[u])
            {
                if (!visited[e.to])
                {
                    visited[e.to] = true;
                    parent[e.to] = u;
                    q.push(e.to);
                }
            }
        }

        pathResult result;
        if (visited[end] == false)
            return result; // not found
        result.found = true;

        for (int v = end; v != -1; v = parent[v])
            result.path.push_back(v);
        reverse(result.path.begin(), result.path.end());

        for (size_t i = 0; i + 1 < result.path.size(); i++)
            for (const Edge &e : adj[result.path[i]])
                if (e.to == result.path[i + 1])
                {
                    result.distance += e.w;
                    break;
                }
        return result;
    }
};
