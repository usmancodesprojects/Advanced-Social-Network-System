#pragma once
#include <string>
#include "MyVector.h"

enum class UserStatus { ONLINE, OFFLINE };

struct User {
    // Basic user profile stored as a graph vertex.
    int    userID;
    std::string name;
    int    age;
    double activityScore;
    UserStatus status;
    MyVector<std::string> interests;

    User() : userID(-1), age(0), activityScore(0.0), status(UserStatus::OFFLINE) {}

    User(int id, const std::string& n, int a)
        : userID(id), name(n), age(a), activityScore(0.0), status(UserStatus::OFFLINE) {}

    void addInterest(const std::string& interest) {
        if (!interests.contains(interest))
            interests.push_back(interest);
    }

    // Shared interests contribute to friendship edge weight and recommendations.
    int sharedInterestsWith(const User& other) const {
        int count = 0;
        for (int i = 0; i < interests.size(); i++)
            if (other.interests.contains(interests[i]))
                count++;
        return count;
    }

    bool operator==(const User& o) const { return userID == o.userID; }
    bool operator!=(const User& o) const { return userID != o.userID; }
};
