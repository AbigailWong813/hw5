#pragma once
#include <queue>
#include <vector>

class RobotSelector{
public:

    RobotSelector(int n) : robotInfos(n, 0) {}

    /*
    struct RobotInfo  { 
        int version; 
    };  // N of these, indexed by ID
    */

    struct QueueEntry { 
        int robot; int version; int signal; int distance; 
    }; // many, inside the queue

    struct robotComp{
        bool operator()(const QueueEntry& a, const QueueEntry& b) const {
            if (a.signal != b.signal) {
                return a.signal < b.signal;
            }
            if (a.distance != b.distance) {
                return a.distance < b.distance;    // smaller non-zero distance is higher priority
            }
            if (a.robot != b.robot) {
                return a.robot < b.robot;
            }
            return a.version < b.version;
        }
    };

    void push(int robot, int signal, int distance);
    bool cleanTop();
    QueueEntry takeTop();

    std::vector<int> robotInfos; 
    std::priority_queue<QueueEntry, std::vector<QueueEntry>, robotComp> nextRobot;

};