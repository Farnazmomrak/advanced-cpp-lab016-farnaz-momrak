#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept
{
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept
{
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept
{
    std::size_t count = 0;
    for (const auto &[vertex, neighbors] : adjacency_)
    {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex &vertex)
{
    if (containsVertex(vertex))
    {
        return false;
    }
    adjacency_[vertex] = {};
    return true;
}

bool Graph::addEdge(const Vertex &from, const Vertex &to, int weight)
{
    if (containsEdge(from, to))
    {
        return false;
    }
    addVertex(from);
    addVertex(to);
    adjacency_[from][to] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex &vertex)
{
    if (!containsVertex(vertex))
    {
        return false;
    }
    adjacency_.erase(vertex);
    for (auto &[_, neighbors] : adjacency_)
    {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex &from, const Vertex &to)
{
    auto it = adjacency_.find(from);
    if (it == adjacency_.end())
    {
        return false;
    }
    return it->second.erase(to) > 0;
}

bool Graph::containsVertex(const Vertex &vertex) const
{
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from))
    {
        return false;
    }
    const auto &neighbors = adjacency_.at(from);
    return neighbors.find(to) != neighbors.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex &vertex) const
{
    if (!containsVertex(vertex))
    {
        return {};
    }
    std::vector<Vertex> result;
    for (const auto &[neighbor, _] : adjacency_.at(vertex))
    {
        result.push_back(neighbor);
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex &from, const Vertex &to) const
{
    auto it = adjacency_.find(from);
    if (it == adjacency_.end())
    {
        return 0;
    }
    auto edge = it->second.find(to);
    if (edge == it->second.end())
    {
        return 0;
    }
    return edge->second;
}

std::size_t Graph::inDegree(const Vertex &vertex) const
{
    std::size_t count = 0;
    for (const auto &[_, neighbors] : adjacency_)
    {
        if (neighbors.find(vertex) != neighbors.end())
        {
            count++;
        }
    }
    return count;
}

std::size_t Graph::outDegree(const Vertex &vertex) const
{
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end())
    {
        return 0;
    }
    return it->second.size();
}

std::vector<Graph::Vertex> Graph::vertices() const
{
    std::vector<Vertex> result;
    for (const auto &[vertex, _] : adjacency_)
    {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const
{
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto &[from, neighbors] : adjacency_)
    {
        for (const auto &[to, _] : neighbors)
        {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex &start) const
{
    if (!containsVertex(start))
    {
        throw std::invalid_argument("Start vertex not found");
    }
    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited{start};
    std::queue<Vertex> q;
    q.push(start);
    while (!q.empty())
    {
        Vertex v = q.front();
        q.pop();
        result.push_back(v);
        for (const auto &n : neighbors(v))
        {
            if (visited.insert(n).second)
            {
                q.push(n);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex &start) const
{

    if (!containsVertex(start))
    {
        throw std::invalid_argument("Start vertex not found");
    }
    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> st;
    st.push(start);
    while (!st.empty())
    {
        Vertex v = st.top();
        st.pop();
        if (!visited.insert(v).second)
        {
            continue;
        }
        result.push_back(v);
        auto nbrs = neighbors(v);
        for (auto it = nbrs.rbegin(); it != nbrs.rend(); ++it)
        {
            if (!visited.count(*it))
            {
                st.push(*it);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from))
    {
        throw std::invalid_argument("From vertex not found");
    }
    if (!containsVertex(to))
    {
        throw std::invalid_argument("To vertex not found");
    }
    if (from == to)
    {
        return true;
    }
    auto reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex &from, const Vertex &to) const
{
    if (!containsVertex(from))
    {
        throw std::invalid_argument("From vertex not found");
    }
    if (!containsVertex(to))
    {
        throw std::invalid_argument("To vertex not found");
    }
    std::unordered_map<Vertex, Vertex> parent;
    std::unordered_set<Vertex> visited{from};
    std::queue<Vertex> q;
    q.push(from);
    while (!q.empty() && !visited.count(to))
    {
        Vertex v = q.front();
        q.pop();
        for (const auto &n : neighbors(v))
        {
            if (visited.insert(n).second)
            {
                parent[n] = v;
                q.push(n);
            }
        }
    }
    if (!visited.count(to))
    {
        return {}; // no path
    }
    std::vector<Vertex> path;
    for (Vertex cur = to; cur != from; cur = parent[cur])
    {
        path.push_back(cur);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const
{
    std::vector<Vertex> order;
    std::unordered_set<Vertex> seen;
    std::function<void(const Vertex &)> visit = [&](const Vertex &v)
    {
        seen.insert(v);
        for (const auto &n : neighbors(v))
        {
            if (!seen.count(n))
            {
                visit(n);
            }
        }
        order.push_back(v);
    };
    for (const auto &v : vertices())
    {
        if (!seen.count(v))
        {
            visit(v);
        }
    }

    // Pass 2: explore the transpose in reverse finish order
    Graph t = transpose();
    seen.clear();
    std::vector<std::vector<Vertex>> components;
    for (auto it = order.rbegin(); it != order.rend(); ++it)
    {
        if (seen.count(*it))
        {
            continue;
        }
        std::vector<Vertex> comp;
        std::stack<Vertex> st;
        st.push(*it);
        seen.insert(*it);
        while (!st.empty())
        {
            Vertex v = st.top();
            st.pop();
            comp.push_back(v);
            for (const auto &n : t.neighbors(v))
            {
                if (seen.insert(n).second)
                {
                    st.push(n);
                }
            }
        }
        std::sort(comp.begin(), comp.end());
        components.push_back(std::move(comp));
    }
    std::sort(components.begin(), components.end());
    return components;
}

bool Graph::isStronglyConnected() const
{
    if (empty())
    {
        return true;
    }
    return stronglyConnectedComponents().size() == 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex &vertex, std::unordered_map<Vertex, bool> &visited) const
{
    visited[vertex] = true;
    std::vector<Graph::Vertex> result;
    result.push_back(vertex);
    for (const auto &[neighbor, _] : adjacency_.at(vertex))
    {
        if (!visited[neighbor])
        {
            auto subresult = dfsVisit(neighbor, visited);
            result.insert(result.end(), subresult.begin(), subresult.end());
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const
{
    std::unordered_map<Vertex, std::size_t> indeg;
    for (const auto &v : vertices())
    {
        indeg[v] = inDegree(v);
    }
    std::priority_queue<Vertex, std::vector<Vertex>, std::greater<Vertex>> ready;
    for (const auto &[v, d] : indeg)
    {
        if (d == 0)
        {
            ready.push(v);
        }
    }
    std::vector<Vertex> result;
    while (!ready.empty())
    {
        Vertex v = ready.top();
        ready.pop();
        result.push_back(v);
        for (const auto &n : neighbors(v))
        {
            if (--indeg[n] == 0)
            {
                ready.push(n);
            }
        }
    }
    if (result.size() != adjacency_.size())
    {
        throw std::logic_error("Graph contains a cycle");
    }
    return result;
}

Graph Graph::transpose() const
{
    Graph t;
    for (const auto &[v, _] : adjacency_)
    {
        t.addVertex(v);
    }
    for (const auto &[from, nbrs] : adjacency_)
    {
        for (const auto &[to, w] : nbrs)
        {
            t.adjacency_[to][from] = w;
        }
    }
    return t;
}
