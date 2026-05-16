#pragma once
#include <string>
#include <iostream>
#include "Graph.h"
#include "Social.h"
#include "MyContainers.h"

// ---------------------------------------------
//  Action (for undo system)
// ---------------------------------------------
enum class ActionType {
    ADD_FRIENDSHIP, REMOVE_FRIENDSHIP,
    LIKE_POST, CREATE_POST, SEND_MESSAGE, ADD_USER, ADD_COMMENT
};

struct Action {
    ActionType type;
    int param1, param2, param3;
    std::string strParam;
    Edge edgeSnapshot;
    bool hasEdgeSnapshot;

    Action() : type(ActionType::ADD_USER), param1(-1), param2(-1), param3(-1),
               hasEdgeSnapshot(false) {}
    Action(ActionType t, int p1, int p2 = -1, const std::string& s = "", int p3 = -1)
        : type(t), param1(p1), param2(p2), param3(p3), strParam(s),
          hasEdgeSnapshot(false) {}
    bool operator==(const Action& o) const {
        return type == o.type && param1 == o.param1 && param2 == o.param2;
    }
};

// ---------------------------------------------
//  Recommendation entry
// ---------------------------------------------
struct Recommendation {
    int userID;
    std::string name;
    double score;
    bool operator>(const Recommendation& o) const { return score > o.score; }
    bool operator==(const Recommendation& o) const { return userID == o.userID; }
};

// ---------------------------------------------
//  SocialNetwork  -  main controller
// ---------------------------------------------
class SocialNetwork {
private:
    // Controller composes graph, messaging, feed, and undo modules.
    Graph          graph;
    MessagingSystem msgSystem;
    NewsFeed       feed;
    MyStack<Action> undoStack;

    static const int UNDO_LIMIT = 5;

    void pushAction(const Action& a) {
        // Only actions pushed here can be reversed by undo().
        undoStack.push(a);
    }

public:
    SocialNetwork() : undoStack(UNDO_LIMIT) {}

    // -- User management ------------------------------------------
    int addUser(const std::string& name, int age) {
        int id = graph.addUser(name, age);
        msgSystem.registerUser(id);
        pushAction(Action(ActionType::ADD_USER, id, -1, name));
        return id;
    }

    bool removeUser(int uid) {
        if (!graph.removeUser(uid)) return false;
        // Keep all modules consistent after a user disappears.
        msgSystem.unregisterUser(uid);
        feed.deleteUserActivity(uid);
        return true;
    }

    bool userExists(int uid) const { return graph.userExists(uid); }

    User& getUser(int uid) { return graph.getUser(uid); }

    void addInterest(int uid, const std::string& interest) {
        graph.addInterest(uid, interest);
        // Shared-interest part of friendship weight may change.
        graph.refreshSharedInterestWeights(uid);
    }

    void setOnline(int uid) { graph.setStatus(uid, UserStatus::ONLINE); }
    void setOffline(int uid) { graph.setStatus(uid, UserStatus::OFFLINE); }

    MyVector<int> getAllUserIDs() const { return graph.getAllUserIDs(); }
    int userCount() const { return graph.userCount(); }

    // -- Friendship -----------------------------------------------
    bool addFriendship(int from, int to) {
        bool ok = graph.addFriendship(from, to, 1, 0);
        if (ok) pushAction(Action(ActionType::ADD_FRIENDSHIP, from, to));
        return ok;
    }

    bool removeFriendship(int from, int to) {
        // Snapshot old edge statistics so undo can restore the same weight.
        Edge* oldEdge = graph.getEdge(from, to);
        Action undoAction(ActionType::REMOVE_FRIENDSHIP, from, to);
        if (oldEdge) {
            undoAction.edgeSnapshot = *oldEdge;
            undoAction.hasEdgeSnapshot = true;
        }

        bool ok = graph.removeFriendship(from, to);
        if (ok) pushAction(undoAction);
        return ok;
    }

    bool areFriends(int from, int to) const { return graph.edgeExists(from, to); }

    void recordInteraction(int from, int to) {
        graph.updateEdgeWeight(from, to, 1, 0);
        graph.addActivityScore(from, 0.5);
    }

    // -- Messaging ------------------------------------------------
    bool sendMessage(int from, int to, const std::string& content) {
        bool ok = msgSystem.sendMessage(from, to, content);
        if (ok) {
            // Messages increase relationship strength in both directions if edges exist.
            graph.updateEdgeWeight(from, to, 0, 1);
            graph.updateEdgeWeight(to, from, 0, 1);
            graph.addActivityScore(from, 1.0);
            pushAction(Action(ActionType::SEND_MESSAGE, from, to, content));
        }
        return ok;
    }

    Message readMessage(int uid) { return msgSystem.readNext(uid); }
    bool hasMessages(int uid) const { return msgSystem.hasMessages(uid); }
    int messageCount(int uid) const { return msgSystem.getMessageCount(uid); }

    // -- Posts / Feed ---------------------------------------------
    int createPost(int uid, const std::string& content) {
        if (!graph.userExists(uid)) return -1;

        int pid = feed.createPost(uid, content);
        graph.addActivityScore(uid, 2.0);
        pushAction(Action(ActionType::CREATE_POST, uid, pid, content));
        return pid;
    }

    bool likePost(int userID, int postID) {
        if (!graph.userExists(userID)) return false;

        bool ok = feed.likePost(userID, postID);
        if (ok) {
            graph.addActivityScore(userID, 0.5);
            pushAction(Action(ActionType::LIKE_POST, userID, postID));
        }
        return ok;
    }

    bool likePost(int postID) {
        MyVector<int> ids = graph.getAllUserIDs();
        if (ids.empty()) return false;
        return likePost(ids[0], postID);
    }

    bool unlikePost(int userID, int postID) {
        bool ok = feed.unlikePost(userID, postID);
        if (ok) graph.addActivityScore(userID, -0.5);
        return ok;
    }

    int commentPost(int userID, int postID, const std::string& content) {
        if (!graph.userExists(userID)) return -1;

        int cid = feed.addComment(postID, userID, content);
        if (cid != -1) {
            graph.addActivityScore(userID, 1.0);
            pushAction(Action(ActionType::ADD_COMMENT, userID, postID, content, cid));
        }
        return cid;
    }

    MyVector<Post> getNewsFeed(int uid) {
        MyVector<int> followed = graph.neighbours(uid);
        return feed.getFeed(uid, followed);
    }

    const MyVector<Post>& getAllPosts() const { return feed.getAllPosts(); }

    // -- Undo -----------------------------------------------------
    bool undo() {
        if (undoStack.empty()) return false;
        Action a = undoStack.top();
        undoStack.pop();

        // Each action type has its own reverse operation.
        switch (a.type) {
            case ActionType::ADD_FRIENDSHIP:
                graph.removeFriendship(a.param1, a.param2);
                std::cout << "  [Undo] Removed friendship " << a.param1 << " -> " << a.param2 << "\n";
                break;
            case ActionType::REMOVE_FRIENDSHIP:
                if (a.hasEdgeSnapshot) {
                    graph.addFriendshipWithStats(
                        a.param1, a.param2,
                        a.edgeSnapshot.interactions,
                        a.edgeSnapshot.messages,
                        a.edgeSnapshot.sharedInterests
                    );
                } else {
                    graph.addFriendship(a.param1, a.param2);
                }
                std::cout << "  [Undo] Restored friendship " << a.param1 << " -> " << a.param2 << "\n";
                break;
            case ActionType::LIKE_POST:
                if (unlikePost(a.param1, a.param2))
                    std::cout << "  [Undo] Unliked post " << a.param2 << "\n";
                else
                    std::cout << "  [Undo] Post like was already gone\n";
                break;
            case ActionType::CREATE_POST:
                if (feed.deletePost(a.param2)) {
                    graph.addActivityScore(a.param1, -2.0);
                    std::cout << "  [Undo] Deleted post " << a.param2 << "\n";
                } else {
                    std::cout << "  [Undo] Post was already deleted\n";
                }
                break;
            case ActionType::SEND_MESSAGE:
                if (msgSystem.retractLastMessage(a.param1, a.param2, a.strParam)) {
                    graph.updateEdgeWeight(a.param1, a.param2, 0, -1);
                    graph.updateEdgeWeight(a.param2, a.param1, 0, -1);
                    graph.addActivityScore(a.param1, -1.0);
                    std::cout << "  [Undo] Retracted last matching message\n";
                } else {
                    std::cout << "  [Undo] Message was already read or removed\n";
                }
                break;
            case ActionType::ADD_USER:
                if (removeUser(a.param1))
                    std::cout << "  [Undo] Removed user " << a.param1 << "\n";
                else
                    std::cout << "  [Undo] User was already removed\n";
                break;
            case ActionType::ADD_COMMENT:
                if (feed.deleteComment(a.param3)) {
                    graph.addActivityScore(a.param1, -1.0);
                    std::cout << "  [Undo] Deleted comment " << a.param3 << "\n";
                } else {
                    std::cout << "  [Undo] Comment was already deleted\n";
                }
                break;
        }
        return true;
    }

    int undoCount() const { return undoStack.size(); }

    // -- Friend Recommendation -------------------------------------
    MyVector<Recommendation> recommendFriends(int uid, int topN = 5) {
        if (!graph.userExists(uid)) return MyVector<Recommendation>();

        MyVector<int> allIDs = graph.getAllUserIDs();
        const User& me = graph.getUser(uid);
        MyVector<int> myFriends = graph.neighbours(uid);

        // Score each non-friend, non-self user.
        MyMinHeap<int> heap; // priority = -score, value = userID


        for (int i = 0; i < allIDs.size(); i++) {
            int cand = allIDs[i];
            if (cand == uid || myFriends.contains(cand)) continue;

            double score = 0.0;

            // Mutual friends
            MyVector<int> theirFriends = graph.neighbours(cand);
            for (int j = 0; j < myFriends.size(); j++)
                if (theirFriends.contains(myFriends[j])) score += 3.0;

            // Shared interests
            score += me.sharedInterestsWith(graph.getUser(cand)) * 2.0;

            // Activity score of candidate
            score += graph.getUser(cand).activityScore * 0.1;

            heap.push(-score, cand);
        }

        MyVector<Recommendation> result;
        int count = 0;
        while (!heap.empty() && count < topN) {
            auto top = heap.top(); heap.pop();
            Recommendation r;
            r.userID = top.value;
            r.name   = graph.getUser(top.value).name;
            r.score  = -top.priority;
            result.push_back(r);
            count++;
        }
        return result;
    }

    // -- Shortest (strongest) path ---------------------------------
    MyVector<int> strongestPath(int src, int dst) {
        return graph.getPath(src, dst);
    }

    // -- Community detection (SCC) ---------------------------------
    MyVector<MyVector<int>> detectCommunities() {
        return graph.findSCC();
    }

    // -- Interest-based matching -----------------------------------
    MyVector<int> matchByInterest(const std::string& interest) {
        MyVector<int> result;
        MyVector<int> allIDs = graph.getAllUserIDs();
        for (int i = 0; i < allIDs.size(); i++) {
            const User& u = graph.getUser(allIDs[i]);
            if (u.interests.contains(interest))
                result.push_back(allIDs[i]);
        }
        return result;
    }

    // -- User ranking by activity ----------------------------------
    MyVector<int> rankUsersByActivity() {
        MyVector<int> allIDs = graph.getAllUserIDs();
        MyMinHeap<int> heap;
        for (int i = 0; i < allIDs.size(); i++) {
            double score = graph.getUser(allIDs[i]).activityScore;
            heap.push(-score, allIDs[i]); // negate for max-heap behavior
        }
        MyVector<int> ranked;
        while (!heap.empty()) {
            ranked.push_back(heap.top().value);
            heap.pop();
        }
        return ranked;
    }

    // -- Display helpers -------------------------------------------
    void printUser(int uid) const {
        if (!graph.userExists(uid)) {
            std::cout << "  User not found.\n";
            return;
        }
        const User& u = graph.getUser(uid);
        std::cout << "  +- User #" << u.userID << " ----------------------\n";
        std::cout << "  |  Name   : " << u.name << "\n";
        std::cout << "  |  Age    : " << u.age << "\n";
        std::cout << "  |  Status : " << (u.status == UserStatus::ONLINE ? "Online" : "Offline") << "\n";
        std::cout << "  |  Score  : " << u.activityScore << "\n";
        std::cout << "  |  Interests: ";
        for (int i = 0; i < u.interests.size(); i++) {
            std::cout << u.interests[i];
            if (i < u.interests.size() - 1) std::cout << ", ";
        }
        std::cout << "\n  +------------------------------------\n";
    }

    void printFriends(int uid) const {
        if (!graph.userExists(uid)) { std::cout << "  User not found.\n"; return; }
        MyVector<int> nbrs = graph.neighbours(uid);
        std::cout << "  Friends of " << graph.getUser(uid).name << " (" << nbrs.size() << "):\n";
        for (int i = 0; i < nbrs.size(); i++) {
            const User& f = graph.getUser(nbrs[i]);
            Edge* e = const_cast<Graph&>(graph).getEdge(uid, nbrs[i]);
            std::cout << "    -> #" << f.userID << " " << f.name
                      << "  [weight=" << (e ? e->weight : 0) << "]\n";
        }
    }

    // Reference to graph (for display or debug)
    const Graph& getGraph() const { return graph; }
    Graph& getGraph() { return graph; }
};
