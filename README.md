README – Advanced Social Network System (C++)
Project Overview
This is a CLI-based backend simulation of a social network (similar to Facebook/LinkedIn) built in C++.
It manages users, weighted friendships, messaging, activity feeds, friend recommendations, shortest connection paths, community detection, interest-based matching, and user ranking – using efficient data structures and algorithms.

Features Implemented
User & Network Management – Add/remove users and friendships.

Weighted Friendship Graph – Edge weights based on interactions, messages, shared interests.

Friend Recommendation – Suggests friends using mutual friends, interests, and interaction levels (priority queue).

Shortest Connection Path – Strongest connection path (maximum weight path) between two users.

Messaging System – Send/receive messages with correct order (queue per user).

News Feed Generation – Shows recent & popular posts from friends (sorted by recency/popularity).

Activity Tracking – Logs likes/comments/posts; supports undo of recent actions (stack).

Community Detection – Identifies user groups (e.g., via DFS/BFS or Union-Find).

Interest-Based Matching – Efficiently finds users with similar interests (hash maps / inverted index).

User Ranking System – Ranks users by activity & engagement scores (sorting / heap).
