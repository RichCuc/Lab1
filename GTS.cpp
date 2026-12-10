#include "Manager.h"
#include "Utils.h"
#include <iostream>
#include <queue>

bool Manager::hasConnection(int idIn, int idOut) const
{
    for (const auto& item : pipes)
    {
        if (item.second.GetId1() == idIn && item.second.GetId2() == idOut)
            return true;
    }
    return false;
}

bool Manager::readStationPair(int& idIn, int& idOut) const
{
    if (!readNetworkInt("Input ID KC in: ", idIn) ||
        !readNetworkInt("Input ID KC out: ", idOut)) return false;
    if (!kcs.count(idIn) || !kcs.count(idOut))
    {
        std::cout << "Wrong KC IDs! Both stations must exist.\n";
        std::cerr << "Wrong KC IDs!\n";
        return false;
    }
    return true;
}

void Manager::connect()
{
    std::cerr << "Connect KC\n";
    int idIn, idOut, diameter;
    if (!readStationPair(idIn, idOut)) return;
    if (idIn == idOut)
    {
        std::cout << "Cannot connect KC to itself!\n";
        std::cerr << "Cannot connect KC to itself!\n";
        return;
    }
    if (hasConnection(idIn, idOut))
    {
        std::cout << "Connection already exists!\n";
        std::cerr << "Connection already exists!\n";
        return;
    }
    while (true)
    {
        if (!readNetworkInt("Input diameter (500, 700, 1000, 1400): ", diameter)) return;
        if (validDiameter(diameter)) break;
        std::cout << "Wrong diameter!\n";
        std::cerr << "Wrong diameter!\n";
    }

    int id = 0;
    for (const auto& item : pipes)
    {
        const Pipe& pipe = item.second;
        if (pipe.GetMmpipe() == diameter && pipe.GetId1() == 0 && !pipe.GetRemontpipe())
        {
            id = item.first;
            break;
        }
    }
    if (id == 0)
    {
        std::cout << "No free working pipe. Create new Pipe.\n";
        Pipe newPipe;
        if (!readconsolpipe(newPipe, diameter)) return;
        id = PipeID++;
        pipes.emplace(id, newPipe);
        std::cerr << "Created Pipe ID: " << id << "\n";
    }
    pipes.at(id).SetConnection(idIn, idOut);
    std::cout << "KC " << idIn << " -> Pipe " << id << " -> KC " << idOut << "\n";
    std::cerr << "Connected: " << idIn << " -> Pipe " << id << " -> " << idOut << "\n";
}

void Manager::deleteStationConnections(int id)
{
    for (auto& item : pipes)
    {
        Pipe& pipe = item.second;
        if (pipe.GetId1() == id || pipe.GetId2() == id)
        {
            pipe.SetConnection(0, 0);
            std::cerr << "Disconnected Pipe ID: " << item.first << "\n";
        }
    }
}

void Manager::lookConnections()
{
    std::cerr << "Look connections\n";
    bool found = false;
    for (const auto& item : pipes)
    {
        const Pipe& pipe = item.second;
        if (pipe.GetId1() == 0) continue;
        found = true;
        std::cout << "KC " << pipe.GetId1() << " -> Pipe " << item.first
            << " -> KC " << pipe.GetId2() << "\n";
    }
    if (!found)
    {
        std::cout << "No connections!\n";
        return;
    }
    int id;
    if (!readNetworkInt("Input Pipe ID to disconnect (0.Back): ", id) || id == 0) return;
    if (!pipes.count(id) || pipes.at(id).GetId1() == 0)
    {
        std::cout << "Connection not found!\n";
        std::cerr << "Connection not found!\n";
        return;
    }
    pipes.at(id).SetConnection(0, 0);
    std::cout << "Connection deleted. Pipe is free.\n";
    std::cerr << "Disconnected Pipe ID: " << id << "\n";
}

// Kahn's algorithm: start with stations that have no incoming edges.
void Manager::topologicalSort() const
{
    std::cerr << "Topological sort\n";
    if (kcs.empty())
    {
        std::cout << "Network is empty!\n";
        return;
    }
    std::unordered_map<int, int> inDegree;
    std::unordered_map<int, std::vector<int>> connections;
    for (const auto& item : kcs)
        inDegree[item.first] = 0;
    for (const auto& item : pipes)
    {
        const Pipe& pipe = item.second;
        if (pipe.GetId1() == 0) continue;
        connections[pipe.GetId1()].push_back(pipe.GetId2());
        inDegree[pipe.GetId2()]++;
    }
    std::queue<int> q;
    for (const auto& item : inDegree)
        if (item.second == 0) q.push(item.first);

    std::vector<int> sortedOrder;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        sortedOrder.push_back(u);
        for (int v : connections[u])
        {
            inDegree[v]--;
            if (inDegree[v] == 0) q.push(v);
        }
    }
    if (sortedOrder.size() != kcs.size())
    {
        std::cout << "Graph has a cycle! Topological sort impossible.\n";
        std::cerr << "Graph has a cycle!\n";
        return;
    }
    std::cout << "Topological order: ";
    std::cerr << "Topological order: ";
    for (int id : sortedOrder)
    {
        std::cout << id << " ";
        std::cerr << id << " ";
    }
    std::cout << "\n";
    std::cerr << "\n";
}

// Bellman-Ford algorithm. Free pipes and repaired pipes are not usable edges.
void Manager::findShortestPathBellmanFord() const
{
    std::cerr << "Shortest path\n";
    int startId, endId;
    if (!readStationPair(startId, endId)) return;
    const double infinity = std::numeric_limits<double>::infinity();
    std::unordered_map<int, double> dist;
    std::unordered_map<int, int> prev;
    for (const auto& item : kcs)
    {
        dist[item.first] = infinity;
        prev[item.first] = 0;
    }
    dist[startId] = 0.0;

    for (size_t i = 1; i < kcs.size(); ++i)
    {
        bool changed = false;
        for (const auto& item : pipes)
        {
            const Pipe& pipe = item.second;
            int u = pipe.GetId1();
            int v = pipe.GetId2();
            if (u == 0) continue;
            double weight = pipe.GetWeight();
            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                changed = true;
            }
        }
        if (!changed) break;
    }
    if (dist[endId] == infinity)
    {
        std::cout << "Path not found!\n";
        std::cerr << "Path not found!\n";
        return;
    }
    std::vector<int> path;
    for (int id = endId; id != 0; id = prev.at(id))
        path.push_back(id);
    std::reverse(path.begin(), path.end());
    std::cout << "Shortest path: ";
    std::cerr << "Shortest path: ";
    for (int id : path)
    {
        std::cout << id << " ";
        std::cerr << id << " ";
    }
    std::cout << "\nLength: " << dist[endId] << " km\n";
    std::cerr << "\nLength: " << dist[endId] << " km\n";
}

// Edmonds-Karp algorithm. The matrix contains residual capacities.
void Manager::findMaxFlow() const
{
    std::cerr << "Max flow\n";
    int sourceId, sinkId;
    if (!readStationPair(sourceId, sinkId)) return;
    if (sourceId == sinkId)
    {
        std::cout << "Max flow: 0 units (same KC)\n";
        std::cerr << "Max flow: 0 units (same KC)\n";
        return;
    }

    std::unordered_map<int, int> idToIndex;
    int n = static_cast<int>(kcs.size());
    int index = 0;
    for (const auto& item : kcs)
        idToIndex[item.first] = index++;

    std::vector<std::vector<double>> capacity(n, std::vector<double>(n, 0.0));
    for (const auto& item : pipes)
    {
        const Pipe& pipe = item.second;
        if (pipe.GetId1() == 0) continue;
        int u = idToIndex.at(pipe.GetId1());
        int v = idToIndex.at(pipe.GetId2());
        capacity[u][v] += pipe.GetCapacity();
    }
    int source = idToIndex.at(sourceId);
    int sink = idToIndex.at(sinkId);
    double maxFlow = 0.0;

    while (true)
    {
        std::vector<int> parent(n, -1);
        std::queue<int> q;
        q.push(source);
        parent[source] = source;
        while (!q.empty() && parent[sink] == -1)
        {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; ++v)
            {
                if (parent[v] == -1 && capacity[u][v] > 0)
                {
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        if (parent[sink] == -1) break;

        double flow = std::numeric_limits<double>::infinity();
        for (int v = sink; v != source; v = parent[v])
            flow = std::min(flow, capacity[parent[v]][v]);

        for (int v = sink; v != source; v = parent[v])
        {
            int u = parent[v];
            capacity[u][v] -= flow;
            capacity[v][u] += flow;
        }
        maxFlow += flow;
    }
    std::cout << "Max flow: " << maxFlow << " units\n";
    std::cerr << "Max flow: " << maxFlow << " units\n";
}
