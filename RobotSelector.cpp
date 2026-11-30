#include "RobotSelector.h"

void RobotSelector::push(int robot, int signal, int distance) {
    ++robotInfos[robot];                       // new "current" version
    nextRobot.push({robot, robotInfos[robot], signal, distance});
}

// pop stale entries off the top; returns false if the queue ends up empty
bool RobotSelector::cleanTop() {
    while (!nextRobot.empty() && nextRobot.top().version != robotInfos[nextRobot.top().robot]) {
        nextRobot.pop();
    }
    return !nextRobot.empty();
}

// take the top robot to drive; bumping makes any leftover entries for it stale
RobotSelector::QueueEntry RobotSelector::takeTop() {
    QueueEntry e = nextRobot.top();
    nextRobot.pop();
    ++robotInfos[e.robot];
    return e;
}