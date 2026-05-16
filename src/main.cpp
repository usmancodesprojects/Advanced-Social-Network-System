#include <iostream>
#include <string>
#include <limits>
#include "SocialNetwork.h"

// --- Utility helpers ----------------------------------------------------------
void clearInput() {
    // Reset invalid input so menu loops can continue safely.
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int val;
    std::cout << prompt;
    while (!(std::cin >> val)) {
        clearInput();
        std::cout << "  Invalid. " << prompt;
    }
    clearInput();
    return val;
}

std::string readLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

// --- Banner -------------------------------------------------------------------
void printBanner() {
    std::cout << "\n";
    std::cout << "  +==================================================+\n";
    std::cout << "  |          S O C I A L L I N K  v1.0              |\n";
    std::cout << "  |     Advanced Social Network Backend System       |\n";
    std::cout << "  +==================================================+\n\n";
}

// --- Menus --------------------------------------------------------------------
void showMainMenu() {
    std::cout << "\n  ============ MAIN MENU ============\n";
    std::cout << "  [1] User & Network Management\n";
    std::cout << "  [2] Friendship Management\n";
    std::cout << "  [3] Messaging System\n";
    std::cout << "  [4] Posts & News Feed\n";
    std::cout << "  [5] Algorithms & Analytics\n";
    std::cout << "  [6] Undo Last Action\n";
    std::cout << "  [0] Exit\n";
    std::cout << "  -----------------------------------\n";
}

void showUserMenu() {
    std::cout << "\n  ---- User & Network ----\n";
    std::cout << "  [1] Add User\n";
    std::cout << "  [2] Remove User\n";
    std::cout << "  [3] View User Profile\n";
    std::cout << "  [4] List All Users\n";
    std::cout << "  [5] Add Interest to User\n";
    std::cout << "  [6] Set User Online/Offline\n";
    std::cout << "  [0] Back\n";
}

void showFriendMenu() {
    std::cout << "\n  ---- Friendship ----\n";
    std::cout << "  [1] Follow (Add Friendship A -> B)\n";
    std::cout << "  [2] Unfollow (Remove Friendship)\n";
    std::cout << "  [3] View Friends of User\n";
    std::cout << "  [4] Record Interaction\n";
    std::cout << "  [0] Back\n";
}

void showMsgMenu() {
    std::cout << "\n  ---- Messaging ----\n";
    std::cout << "  [1] Send Message\n";
    std::cout << "  [2] Read Next Message (Inbox)\n";
    std::cout << "  [3] Check Inbox Count\n";
    std::cout << "  [0] Back\n";
}

void showPostMenu() {
    std::cout << "\n  ---- Posts & News Feed ----\n";
    std::cout << "  [1] Create Post\n";
    std::cout << "  [2] Like a Post\n";
    std::cout << "  [3] Comment on a Post\n";
    std::cout << "  [4] View News Feed\n";
    std::cout << "  [5] View All Posts\n";
    std::cout << "  [0] Back\n";
}

void showAnalyticsMenu() {
    std::cout << "\n  ---- Algorithms & Analytics ----\n";
    std::cout << "  [1] Friend Recommendations\n";
    std::cout << "  [2] Strongest Connection Path (Dijkstra)\n";
    std::cout << "  [3] Detect Communities (SCC)\n";
    std::cout << "  [4] Match Users by Interest\n";
    std::cout << "  [5] User Ranking by Activity\n";
    std::cout << "  [0] Back\n";
}

// --- Module handlers ----------------------------------------------------------

void handleUsers(SocialNetwork& sn) {
    // User profile operations: add/remove/list/status/interests.
    while (true) {
        showUserMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            std::string name = readLine("  Name: ");
            int age = readInt("  Age: ");
            int id = sn.addUser(name, age);
            std::cout << "  OK User created. ID = " << id << "\n";
        }
        else if (choice == 2) {
            int uid = readInt("  User ID to remove: ");
            std::cout << (sn.removeUser(uid) ? "  OK Removed.\n" : "  X Not found.\n");
        }
        else if (choice == 3) {
            int uid = readInt("  User ID: ");
            sn.printUser(uid);
        }
        else if (choice == 4) {
            MyVector<int> ids = sn.getAllUserIDs();
            std::cout << "\n  All Users (" << ids.size() << "):\n";
            for (int i = 0; i < ids.size(); i++) {
                const User& u = sn.getUser(ids[i]);
                std::cout << "    #" << u.userID << "  " << u.name
                          << "  (age=" << u.age << ")"
                          << "  score=" << u.activityScore
                          << "  " << (u.status == UserStatus::ONLINE ? "[ONLINE]" : "[OFFLINE]") << "\n";
            }
        }
        else if (choice == 5) {
            int uid = readInt("  User ID: ");
            std::string interest = readLine("  Interest: ");
            sn.addInterest(uid, interest);
            std::cout << "  OK Interest added.\n";
        }
        else if (choice == 6) {
            int uid = readInt("  User ID: ");
            int s = readInt("  [1] Online  [2] Offline: ");
            if (s == 1) sn.setOnline(uid);
            else        sn.setOffline(uid);
            std::cout << "  OK Status updated.\n";
        }
    }
}

void handleFriendships(SocialNetwork& sn) {
    // Directed graph operations: follow, unfollow, inspect edges, update weight.
    while (true) {
        showFriendMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            int from = readInt("  From (User ID): ");
            int to   = readInt("  To   (User ID): ");
            std::cout << (sn.addFriendship(from, to) ? "  OK Friendship added.\n" : "  X Could not add.\n");
        }
        else if (choice == 2) {
            int from = readInt("  From (User ID): ");
            int to   = readInt("  To   (User ID): ");
            std::cout << (sn.removeFriendship(from, to) ? "  OK Removed.\n" : "  X Not found.\n");
        }
        else if (choice == 3) {
            int uid = readInt("  User ID: ");
            sn.printFriends(uid);
        }
        else if (choice == 4) {
            int from = readInt("  From (User ID): ");
            int to   = readInt("  To   (User ID): ");
            sn.recordInteraction(from, to);
            std::cout << "  OK Interaction recorded & edge weight updated.\n";
        }
    }
}

void handleMessaging(SocialNetwork& sn) {
    // FIFO inbox operations backed by the custom queue.
    while (true) {
        showMsgMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            int from = readInt("  Your User ID: ");
            int to   = readInt("  Recipient ID: ");
            std::string msg = readLine("  Message: ");
            std::cout << (sn.sendMessage(from, to, msg) ? "  OK Sent.\n" : "  X Failed (recipient not found).\n");
        }
        else if (choice == 2) {
            int uid = readInt("  Your User ID: ");
            if (!sn.hasMessages(uid)) {
                std::cout << "  Inbox is empty.\n";
            } else {
                Message m = sn.readMessage(uid);
                std::cout << "  +- Message from #" << m.fromID << " ---------\n";
                std::cout << "  |  " << m.content << "\n";
                std::cout << "  +--------------------------------\n";
            }
        }
        else if (choice == 3) {
            int uid = readInt("  User ID: ");
            std::cout << "  Messages in inbox: " << sn.messageCount(uid) << "\n";
        }
    }
}

void handlePosts(SocialNetwork& sn) {
    while (true) {
        showPostMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            int uid = readInt("  Author User ID: ");
            std::string content = readLine("  Post content: ");
            int pid = sn.createPost(uid, content);
            std::cout << "  OK Post created. Post ID = " << pid << "\n";
        }
        else if (choice == 2) {
            int pid = readInt("  Post ID to like: ");
            std::cout << (sn.likePost(pid) ? "  OK Liked.\n" : "  X Post not found.\n");
        }
        else if (choice == 3) {
            int uid = readInt("  User ID (view their feed): ");
            MyVector<Post> feedPosts = sn.getNewsFeed(uid);
            if (feedPosts.empty()) {
                std::cout << "  Feed is empty (follow users or they haven't posted).\n";
            } else {
                std::cout << "\n  -- News Feed --------------------------\n";
                for (int i = 0; i < feedPosts.size(); i++) {
                    const Post& p = feedPosts[i];
                    std::cout << "  [Post #" << p.postID << "] by User #" << p.authorID
                              << "  likes " << p.likes << "\n";
                    std::cout << "    " << p.content << "\n\n";
                }
            }
        }
        else if (choice == 4) {
            const MyVector<Post>& posts = sn.getAllPosts();
            std::cout << "\n  All Posts (" << posts.size() << "):\n";
            for (int i = 0; i < posts.size(); i++) {
                std::cout << "  [#" << posts[i].postID << "] User#" << posts[i].authorID
                          << " likes" << posts[i].likes << ": " << posts[i].content << "\n";
            }
        }
    }
}

void printPostWithComments(const Post& p) {
    std::cout << "  [Post #" << p.postID << "] by User #" << p.authorID
              << "  likes=" << p.likes << "\n";
    std::cout << "    " << p.content << "\n";
    for (int j = 0; j < p.comments.size(); j++) {
        std::cout << "      [Comment #" << p.comments[j].commentID
                  << " by User #" << p.comments[j].userID << "] "
                  << p.comments[j].content << "\n";
    }
}

void handlePostsFinal(SocialNetwork& sn) {
    // Post, like, comment, and feed workflow.
    while (true) {
        showPostMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            int uid = readInt("  Author User ID: ");
            std::string content = readLine("  Post content: ");
            int pid = sn.createPost(uid, content);
            if (pid == -1) std::cout << "  Could not create post (user not found).\n";
            else std::cout << "  Post created. Post ID = " << pid << "\n";
        }
        else if (choice == 2) {
            int uid = readInt("  Your User ID: ");
            int pid = readInt("  Post ID to like: ");
            std::cout << (sn.likePost(uid, pid)
                ? "  Liked.\n"
                : "  Could not like (invalid user/post or already liked).\n");
        }
        else if (choice == 3) {
            int uid = readInt("  Your User ID: ");
            int pid = readInt("  Post ID to comment on: ");
            std::string text = readLine("  Comment: ");
            int cid = sn.commentPost(uid, pid, text);
            if (cid == -1) std::cout << "  Could not comment (invalid user or post).\n";
            else std::cout << "  Comment added. Comment ID = " << cid << "\n";
        }
        else if (choice == 4) {
            int uid = readInt("  User ID (view their feed): ");
            MyVector<Post> feedPosts = sn.getNewsFeed(uid);
            if (feedPosts.empty()) {
                std::cout << "  Feed is empty (follow users or they haven't posted).\n";
            } else {
                std::cout << "\n  News Feed\n";
                for (int i = 0; i < feedPosts.size(); i++) {
                    printPostWithComments(feedPosts[i]);
                    std::cout << "\n";
                }
            }
        }
        else if (choice == 5) {
            const MyVector<Post>& posts = sn.getAllPosts();
            std::cout << "\n  All Posts (" << posts.size() << "):\n";
            for (int i = 0; i < posts.size(); i++) {
                printPostWithComments(posts[i]);
            }
        }
    }
}

void handleAnalytics(SocialNetwork& sn) {
    // Algorithm menu: recommendations, Dijkstra path, SCC, matching, ranking.
    while (true) {
        showAnalyticsMenu();
        int choice = readInt("  Choice: ");
        if (choice == 0) return;

        if (choice == 1) {
            int uid = readInt("  User ID: ");
            MyVector<Recommendation> recs = sn.recommendFriends(uid, 5);
            if (recs.empty()) {
                std::cout << "  No recommendations available.\n";
            } else {
                std::cout << "\n  -- Friend Recommendations -------------\n";
                for (int i = 0; i < recs.size(); i++) {
                    std::cout << "  " << (i+1) << ". #" << recs[i].userID
                              << " " << recs[i].name
                              << "  [score=" << recs[i].score << "]\n";
                }
            }
        }
        else if (choice == 2) {
            int src = readInt("  Source User ID: ");
            int dst = readInt("  Destination User ID: ");
            MyVector<int> path = sn.strongestPath(src, dst);
            if (path.empty()) {
                std::cout << "  No path found.\n";
            } else {
                std::cout << "  Strongest path: ";
                for (int i = 0; i < path.size(); i++) {
                    if (i > 0) std::cout << " -> ";
                    std::cout << "#" << path[i];
                    if (sn.userExists(path[i]))
                        std::cout << "(" << sn.getUser(path[i]).name << ")";
                }
                std::cout << "\n";
            }
        }
        else if (choice == 3) {
            MyVector<MyVector<int>> sccs = sn.detectCommunities();
            std::cout << "\n  -- Communities (SCCs) -----------------\n";
            std::cout << "  Found " << sccs.size() << " communities:\n";
            for (int i = 0; i < sccs.size(); i++) {
                std::cout << "  Community " << (i+1) << ": ";
                for (int j = 0; j < sccs[i].size(); j++) {
                    int uid = sccs[i][j];
                    std::cout << "#" << uid;
                    if (sn.userExists(uid)) std::cout << "(" << sn.getUser(uid).name << ")";
                    if (j < sccs[i].size()-1) std::cout << ", ";
                }
                std::cout << "\n";
            }
        }
        else if (choice == 4) {
            std::string interest = readLine("  Interest to search: ");
            MyVector<int> matches = sn.matchByInterest(interest);
            std::cout << "  Users with interest '" << interest << "': ";
            if (matches.empty()) { std::cout << "None\n"; continue; }
            for (int i = 0; i < matches.size(); i++) {
                std::cout << "#" << matches[i];
                if (sn.userExists(matches[i])) std::cout << "(" << sn.getUser(matches[i]).name << ")";
                if (i < matches.size()-1) std::cout << ", ";
            }
            std::cout << "\n";
        }
        else if (choice == 5) {
            MyVector<int> ranked = sn.rankUsersByActivity();
            std::cout << "\n  -- User Rankings (by Activity) --------\n";
            for (int i = 0; i < ranked.size(); i++) {
                int uid = ranked[i];
                const User& u = sn.getUser(uid);
                std::cout << "  " << (i+1) << ". #" << uid << " " << u.name
                          << "  [score=" << u.activityScore << "]\n";
            }
        }
    }
}

// --- Demo data loader ---------------------------------------------------------
void loadDemoData(SocialNetwork& sn) {
    std::cout << "\n  Loading demo data...\n";

    // Create users
    int ali   = sn.addUser("Ali",    22);
    int sara  = sn.addUser("Sara",   25);
    int usman = sn.addUser("Usman",  30);
    int hina  = sn.addUser("Hina",   28);
    int omar  = sn.addUser("Omar",   21);
    int zara  = sn.addUser("Zara",   24);

    // Interests
    sn.addInterest(ali,   "AI");      sn.addInterest(ali,   "Gaming");
    sn.addInterest(sara,  "AI");      sn.addInterest(sara,  "Music");
    sn.addInterest(usman, "Sports");  sn.addInterest(usman, "Gaming");
    sn.addInterest(hina,  "Music");   sn.addInterest(hina,  "Travel");
    sn.addInterest(omar,  "AI");      sn.addInterest(omar,  "Travel");
    sn.addInterest(zara,  "Gaming");  sn.addInterest(zara,  "Music");

    // Friendships (directed)
    sn.addFriendship(ali,   sara);
    sn.addFriendship(sara,  ali);
    sn.addFriendship(ali,   usman);
    sn.addFriendship(usman, ali);
    sn.addFriendship(sara,  hina);
    sn.addFriendship(hina,  sara);
    sn.addFriendship(usman, omar);
    sn.addFriendship(omar,  zara);
    sn.addFriendship(zara,  hina);

    // Some interactions & messages
    sn.recordInteraction(ali, sara);
    sn.recordInteraction(ali, sara);
    sn.recordInteraction(ali, usman);
    sn.sendMessage(ali, sara, "Hey Sara! How are you?");
    sn.sendMessage(sara, ali, "Doing great! You?");
    sn.sendMessage(usman, omar, "Game tonight?");

    // Posts
    sn.createPost(ali,   "Just finished reading a paper on AI transformers!");
    sn.createPost(sara,  "Loving the new playlist I made. Music heals the soul.");
    sn.createPost(usman, "Great match today. Sports builds character!");
    sn.createPost(hina,  "Travel tip: Always carry a power bank.");
    sn.likePost(sara, 1);
    sn.likePost(usman, 1);
    sn.likePost(ali, 2);
    sn.likePost(hina, 3);
    sn.commentPost(sara, 1, "This is a great read.");
    sn.commentPost(ali, 2, "Share the playlist!");

    // Online statuses
    sn.setOnline(ali);
    sn.setOnline(sara);
    sn.setOnline(omar);

    std::cout << "  OK Demo data loaded (6 users, 9 friendships, 4 posts).\n";
    std::cout << "  User IDs: Ali=" << ali << " Sara=" << sara
              << " Usman=" << usman << " Hina=" << hina
              << " Omar=" << omar << " Zara=" << zara << "\n";
}

// --- Main ---------------------------------------------------------------------
int main() {
    SocialNetwork sn;
    printBanner();

    std::cout << "  Load demo data? [1=Yes / 0=No]: ";
    int loadDemo;
    std::cin >> loadDemo;
    clearInput();
    if (loadDemo == 1) loadDemoData(sn);

    while (true) {
        showMainMenu();
        int choice = readInt("  Choice: ");

        switch (choice) {
            case 0:
                std::cout << "\n  Goodbye! SocialLink shutting down.\n\n";
                return 0;
            case 1: handleUsers(sn);      break;
            case 2: handleFriendships(sn); break;
            case 3: handleMessaging(sn);  break;
            case 4: handlePostsFinal(sn); break;
            case 5: handleAnalytics(sn);  break;
            case 6:
                if (!sn.undo())
                    std::cout << "  Nothing to undo.\n";
                break;
            default:
                std::cout << "  Invalid option.\n";
        }
    }

    return 0;
}
