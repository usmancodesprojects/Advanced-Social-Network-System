#pragma once
#include <string>
#include "MyVector.h"
#include "MyLinkedList.h"
#include "MyContainers.h"
#include "User.h"

struct Edge {
    // Directed friendship edge: from the adjacency owner to "to".
    // Weight is derived from interactions, messages, and shared interests.
    int to;
    double weight;
    int interactions;
    int messages;
    int sharedInterests;

    Edge() : to(-1), weight(0), interactions(0), messages(0), sharedInterests(0) {}
    Edge(int t, int inter, int msg, int si)
        : to(t), weight(0), interactions(inter), messages(msg), sharedInterests(si) {
        recalcWeight();
    }

    void recalcWeight() {
        // Relationship strength formula used by recommendations and paths.
        weight = interactions * 0.5 + messages * 0.3 + sharedInterests * 0.2;
    }

    bool operator==(const Edge& o) const { return to == o.to; }
};

struct AdjEntry {
    // One adjacency-list record per user.
    int userID;
    MyLinkedList<Edge> edges;

    AdjEntry() : userID(-1) {}
    AdjEntry(int id) : userID(id) {}

    bool operator==(const AdjEntry& o) const { return userID == o.userID; }
};

class Graph {
private:
    // Vector-backed lookup tables are used instead of STL maps/hash maps.
    struct PathNode {
        int userID;
        double dist;
        int prev;

        PathNode() : userID(-1), dist(0), prev(-1) {}
        PathNode(int id, double d, int p) : userID(id), dist(d), prev(p) {}
    };

    struct VisitEntry {
        int userID;
        bool visited;

        VisitEntry() : userID(-1), visited(false) {}
        VisitEntry(int id, bool v = false) : userID(id), visited(v) {}
    };

    struct ReverseAdjEntry {
        int userID;
        MyLinkedList<int> edges;

        ReverseAdjEntry() : userID(-1) {}
        ReverseAdjEntry(int id) : userID(id) {}
    };

    MyVector<User> users;
    MyVector<AdjEntry> adj;
    int nextID;

    // Linear lookup keeps the implementation custom and STL-free.
    int findUserIndex(int uid) const {
        for (int i = 0; i < users.size(); i++)
            if (users[i].userID == uid) return i;
        return -1;
    }

    int findAdjIndex(int uid) const {
        for (int i = 0; i < adj.size(); i++)
            if (adj[i].userID == uid) return i;
        return -1;
    }

    int findPathIndex(const MyVector<PathNode>& nodes, int uid) const {
        for (int i = 0; i < nodes.size(); i++)
            if (nodes[i].userID == uid) return i;
        return -1;
    }

    int findVisitIndex(const MyVector<VisitEntry>& visited, int uid) const {
        for (int i = 0; i < visited.size(); i++)
            if (visited[i].userID == uid) return i;
        return -1;
    }

    int findReverseIndex(const MyVector<ReverseAdjEntry>& revAdj, int uid) const {
        for (int i = 0; i < revAdj.size(); i++)
            if (revAdj[i].userID == uid) return i;
        return -1;
    }

    MyLinkedList<Edge>* getAdjList(int uid) {
        int idx = findAdjIndex(uid);
        return idx == -1 ? nullptr : &adj[idx].edges;
    }

    const MyLinkedList<Edge>* getAdjList(int uid) const {
        int idx = findAdjIndex(uid);
        return idx == -1 ? nullptr : &adj[idx].edges;
    }

    bool isVisited(const MyVector<VisitEntry>& visited, int uid) const {
        int idx = findVisitIndex(visited, uid);
        return idx != -1 && visited[idx].visited;
    }

    void setVisited(MyVector<VisitEntry>& visited, int uid, bool value) const {
        int idx = findVisitIndex(visited, uid);
        if (idx != -1) visited[idx].visited = value;
    }

    int getPrev(const MyVector<PathNode>& nodes, int uid) const {
        int idx = findPathIndex(nodes, uid);
        return idx == -1 ? -1 : nodes[idx].prev;
    }

    void removeIncomingEdges(int uid) {
        // When a user is deleted, all other adjacency lists must forget it too.
        for (int i = 0; i < adj.size(); i++) {
            bool removed = true;
            while (removed) {
                removed = false;
                auto* cur = adj[i].edges.getHead();
                while (cur) {
                    if (cur->data.to == uid) {
                        adj[i].edges.remove(cur->data);
                        removed = true;
                        break;
                    }
                    cur = cur->next;
                }
            }
        }
    }

public:
    struct DijkstraResult {
        MyVector<PathNode> nodes;
    };

    Graph() : nextID(1) {}

    int addUser(const std::string& name, int age) {
        // Add user as a graph vertex and create its empty adjacency list.
        int id = nextID++;
        users.push_back(User(id, name, age));
        adj.push_back(AdjEntry(id));
        return id;
    }

    bool removeUser(int uid) {
        int userIdx = findUserIndex(uid);
        if (userIdx == -1) return false;

        users.removeAt(userIdx);

        int adjIdx = findAdjIndex(uid);
        if (adjIdx != -1) adj.removeAt(adjIdx);

        removeIncomingEdges(uid);
        return true;
    }

    bool userExists(int uid) const { return findUserIndex(uid) != -1; }

    User& getUser(int uid) { return users[findUserIndex(uid)]; }
    const User& getUser(int uid) const { return users[findUserIndex(uid)]; }

    void addInterest(int uid, const std::string& interest) {
        int idx = findUserIndex(uid);
        if (idx != -1) users[idx].addInterest(interest);
    }

    void setStatus(int uid, UserStatus s) {
        int idx = findUserIndex(uid);
        if (idx != -1) users[idx].status = s;
    }

    bool addFriendship(int from, int to, int interactions = 1, int messages = 0) {
        if (!userExists(from) || !userExists(to) || from == to) return false;

        MyLinkedList<Edge>* edgeList = getAdjList(from);
        if (!edgeList) return false;

        // Prevent duplicate directed edges.
        auto* cur = edgeList->getHead();
        while (cur) {
            if (cur->data.to == to) return false;
            cur = cur->next;
        }

        int si = getUser(from).sharedInterestsWith(getUser(to));
        edgeList->push_back(Edge(to, interactions, messages, si));
        return true;
    }

    bool addFriendshipWithStats(int from, int to, int interactions, int messages, int sharedInterests) {
        if (!addFriendship(from, to, interactions, messages)) return false;

        Edge* e = getEdge(from, to);
        if (!e) return false;
        e->sharedInterests = sharedInterests;
        e->recalcWeight();
        return true;
    }

    bool removeFriendship(int from, int to) {
        MyLinkedList<Edge>* edgeList = getAdjList(from);
        if (!edgeList) return false;

        auto* cur = edgeList->getHead();
        while (cur) {
            if (cur->data.to == to) return edgeList->remove(cur->data);
            cur = cur->next;
        }
        return false;
    }

    bool edgeExists(int from, int to) const {
        const MyLinkedList<Edge>* edgeList = getAdjList(from);
        if (!edgeList) return false;

        auto* cur = edgeList->getHead();
        while (cur) {
            if (cur->data.to == to) return true;
            cur = cur->next;
        }
        return false;
    }

    Edge* getEdge(int from, int to) {
        MyLinkedList<Edge>* edgeList = getAdjList(from);
        if (!edgeList) return nullptr;

        auto* cur = edgeList->getHead();
        while (cur) {
            if (cur->data.to == to) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    void updateEdgeWeight(int from, int to, int addInteractions = 0, int addMessages = 0) {
        if (!userExists(from) || !userExists(to)) return;

        Edge* e = getEdge(from, to);
        if (!e) return;

        e->interactions += addInteractions;
        e->messages += addMessages;
        if (e->interactions < 0) e->interactions = 0;
        if (e->messages < 0) e->messages = 0;
        e->sharedInterests = getUser(from).sharedInterestsWith(getUser(to));
        e->recalcWeight();
    }

    void refreshSharedInterestWeights(int uid) {
        // Adding an interest can affect every edge touching this user.
        if (!userExists(uid)) return;

        for (int i = 0; i < adj.size(); i++) {
            auto* cur = adj[i].edges.getHead();
            while (cur) {
                if (adj[i].userID == uid || cur->data.to == uid) {
                    cur->data.sharedInterests =
                        getUser(adj[i].userID).sharedInterestsWith(getUser(cur->data.to));
                    cur->data.recalcWeight();
                }
                cur = cur->next;
            }
        }
    }

    MyVector<int> getAllUserIDs() const {
        MyVector<int> ids;
        for (int i = 0; i < users.size(); i++)
            ids.push_back(users[i].userID);
        return ids;
    }

    int userCount() const { return users.size(); }

    MyVector<int> neighbours(int uid) const {
        MyVector<int> result;
        const MyLinkedList<Edge>* edgeList = getAdjList(uid);
        if (!edgeList) return result;

        auto* cur = edgeList->getHead();
        while (cur) {
            result.push_back(cur->data.to);
            cur = cur->next;
        }
        return result;
    }

    DijkstraResult dijkstra(int src) const {
        // Dijkstra is used for strongest path by treating 1/weight as cost.
        DijkstraResult res;
        MyVector<int> ids = getAllUserIDs();
        const double INF = 1e18;

        for (int i = 0; i < ids.size(); i++)
            res.nodes.push_back(PathNode(ids[i], INF, -1));

        int srcIdx = findPathIndex(res.nodes, src);
        if (srcIdx == -1) return res;

        res.nodes[srcIdx].dist = 0.0;

        MyMinHeap<int> pq;
        pq.push(0.0, src);

        while (!pq.empty()) {
            auto top = pq.top();
            pq.pop();

            int u = top.value;
            int uIdx = findPathIndex(res.nodes, u);
            if (uIdx == -1) continue;

            double du = top.priority;
            if (du > res.nodes[uIdx].dist + 1e-9) continue;

            const MyLinkedList<Edge>* edgeList = getAdjList(u);
            if (!edgeList) continue;

            auto* cur = edgeList->getHead();
            while (cur) {
                int v = cur->data.to;
                int vIdx = findPathIndex(res.nodes, v);
                if (vIdx == -1) {
                    cur = cur->next;
                    continue;
                }

                double w = cur->data.weight;
                // Stronger friendship has lower traversal cost.
                double cost = (w < 1e-9) ? 1e9 : (1.0 / w);
                double newDist = du + cost;

                if (newDist < res.nodes[vIdx].dist) {
                    res.nodes[vIdx].dist = newDist;
                    res.nodes[vIdx].prev = u;
                    pq.push(newDist, v);
                }
                cur = cur->next;
            }
        }

        return res;
    }

    MyVector<int> getPath(int src, int dst) const {
        // Reconstruct path from predecessor links produced by Dijkstra.
        MyVector<int> path;
        if (!userExists(src) || !userExists(dst)) return path;

        DijkstraResult res = dijkstra(src);
        int dstIdx = findPathIndex(res.nodes, dst);
        if (dstIdx == -1 || res.nodes[dstIdx].dist >= 1e17) return path;

        int cur = dst;
        while (cur != -1) {
            path.push_back(cur);
            cur = getPrev(res.nodes, cur);
        }

        int n = path.size();
        for (int i = 0; i < n / 2; i++) {
            int tmp = path[i];
            path[i] = path[n - 1 - i];
            path[n - 1 - i] = tmp;
        }
        return path;
    }

    void dfs1(int u, MyVector<VisitEntry>& visited, MyVector<int>& order) const {
        // First DFS pass for Kosaraju: store vertices by finish time.
        setVisited(visited, u, true);

        const MyLinkedList<Edge>* edgeList = getAdjList(u);
        if (edgeList) {
            auto* cur = edgeList->getHead();
            while (cur) {
                if (!isVisited(visited, cur->data.to))
                    dfs1(cur->data.to, visited, order);
                cur = cur->next;
            }
        }

        order.push_back(u);
    }

    void dfs2(int u, MyVector<VisitEntry>& visited,
              const MyVector<ReverseAdjEntry>& revAdj,
              MyVector<int>& component) const {
        // Second DFS pass on reversed graph builds one strongly connected component.
        setVisited(visited, u, true);
        component.push_back(u);

        int revIdx = findReverseIndex(revAdj, u);
        if (revIdx == -1) return;

        auto* cur = revAdj[revIdx].edges.getHead();
        while (cur) {
            if (!isVisited(visited, cur->data))
                dfs2(cur->data, visited, revAdj, component);
            cur = cur->next;
        }
    }

    MyVector<MyVector<int>> findSCC() const {
        // Kosaraju's algorithm for community detection.
        MyVector<int> ids = getAllUserIDs();
        MyVector<VisitEntry> visited;
        for (int i = 0; i < ids.size(); i++)
            visited.push_back(VisitEntry(ids[i], false));

        MyVector<int> order;
        for (int i = 0; i < ids.size(); i++)
            if (!isVisited(visited, ids[i]))
                dfs1(ids[i], visited, order);

        MyVector<ReverseAdjEntry> revAdj;
        for (int i = 0; i < ids.size(); i++)
            revAdj.push_back(ReverseAdjEntry(ids[i]));

        // Build the reversed graph using custom vectors and linked lists.
        for (int i = 0; i < adj.size(); i++) {
            int u = adj[i].userID;
            auto* cur = adj[i].edges.getHead();
            while (cur) {
                int revIdx = findReverseIndex(revAdj, cur->data.to);
                if (revIdx != -1) revAdj[revIdx].edges.push_back(u);
                cur = cur->next;
            }
        }

        for (int i = 0; i < visited.size(); i++)
            visited[i].visited = false;

        MyVector<MyVector<int>> sccs;
        for (int i = order.size() - 1; i >= 0; i--) {
            int u = order[i];
            if (!isVisited(visited, u)) {
                MyVector<int> comp;
                dfs2(u, visited, revAdj, comp);
                sccs.push_back(comp);
            }
        }
        return sccs;
    }

    MyVector<int> bfsDistance(int src) const {
        // Breadth-first traversal helper using the custom FIFO queue.
        MyVector<int> ids = getAllUserIDs();
        MyVector<PathNode> dist;
        MyVector<int> result;

        for (int i = 0; i < ids.size(); i++)
            dist.push_back(PathNode(ids[i], -1, -1));

        int srcIdx = findPathIndex(dist, src);
        if (srcIdx == -1) return result;
        dist[srcIdx].dist = 0;

        MyQueue<int> q;
        q.enqueue(src);

        while (!q.empty()) {
            int u = q.front();
            q.dequeue();

            int uIdx = findPathIndex(dist, u);
            MyVector<int> nbrs = neighbours(u);
            for (int i = 0; i < nbrs.size(); i++) {
                int v = nbrs[i];
                int vIdx = findPathIndex(dist, v);
                if (vIdx != -1 && dist[vIdx].dist < 0) {
                    dist[vIdx].dist = dist[uIdx].dist + 1;
                    q.enqueue(v);
                }
            }
        }

        for (int i = 0; i < dist.size(); i++)
            result.push_back(static_cast<int>(dist[i].dist));
        return result;
    }

    void addActivityScore(int uid, double delta) {
        int idx = findUserIndex(uid);
        if (idx != -1) users[idx].activityScore += delta;
    }
};
