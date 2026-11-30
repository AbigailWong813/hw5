/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <cstdlib>

Search::Search(Mothership &mothership)
    : mothership(mothership),
    seafloorSurvey(mothership),
    safeLimits(mothership.getRobotCount(), TETHER_LENGTH),
    robotSelector(mothership.getRobotCount()) 
{
  const std::vector<Location>& abysses = mothership.getAbysses();

  // Find the first abyss for each robot if exists
  for (const Location& loc : abysses) {
      int robot = loc.robot;
      int segment = loc.segment;
      
      // If this abyss is closer than the current safe limit, update it
      if (segment-1 < safeLimits[robot]) {
          safeLimits[robot] = segment-1;
      }
  }

  // Now, push all robots into the priority queue for the first time
  for (int i = 0; i < mothership.getRobotCount(); i++) {
      // Initial signal is 0, initial furthest distance can travel is safeLimits[i]
      // Version starts at 0
      if(safeLimits[i]>mothership.getRobotPosition(i)){
        //RobotSelector::QueueEntry entry = {i, 0, 0, safeLimits[i]};
        robotSelector.push(i, 0, safeLimits[i] - mothership.getRobotPosition(i));
      }
  }
}

SearchResult Search::findShipwreck()
{
  RobotSelector::robotComp comp;
  if(!robotSelector.cleanTop()){
    return SearchResult{false, Location{}};
  }
  RobotSelector::QueueEntry curr_robot = robotSelector.takeTop();
  int currRobotID = curr_robot.robot;
  if(currRobotID != mothership.getActiveRobot()){
    mothership.switchToRobot(currRobotID);
  }
  int drivenThisTurn = 0;
  //while loop? add later
  while(robotSelector.cleanTop()){
    int safeDistance = safeLimits[currRobotID] - mothership.getRobotPosition(currRobotID);
    DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));
    Location loc = {currRobotID, mothership.getRobotPosition(currRobotID)};
    if (result.reason == DriveStopReason::ShipwreckFound){
        return SearchResult{true, loc};
    }
    if(result.reason == DriveStopReason::DebrisFound){
      seafloorSurvey.recordDebris(loc);
      int N = mothership.getRobotCount();
      for (int d = -1; d <= 1; d += 2) {
          int n = (loc.robot + d + N) % N;
          if (n == loc.robot) continue;
          int pos = mothership.getRobotPosition(n);
          int remaining = safeLimits[n] - pos;
          if (remaining > 0 && std::abs(loc.segment - pos) <= SIGNAL_RANGE) {
              robotSelector.push(n, seafloorSurvey.getSignalStrength({n, pos}), remaining);
          }
      }
    }
  
    int pos = mothership.getRobotPosition(currRobotID);
    int remaining = safeLimits[currRobotID] - pos;
    drivenThisTurn += result.segmentsMoved;
    bool haveOther = robotSelector.cleanTop();
    //check if nextRobot.version == robotInfos[nextRobot.robot].version
    if(remaining <= 0 && !haveOther){
      return SearchResult{false, Location{}};
    }

    if(haveOther){
      int mySignal = seafloorSurvey.getSignalStrength({currRobotID, pos});
      RobotSelector::QueueEntry me = {currRobotID, 0, mySignal, remaining};
      bool shouldSwitch = false;
      RobotSelector::QueueEntry top = robotSelector.nextRobot.top();
      if(remaining<=0 || (top.signal > mySignal)){
        shouldSwitch = true;
      }else if(top.signal == mySignal && drivenThisTurn >= 10000){
        if (comp(me, top)) {
          shouldSwitch = true;
        }
      }
      if(shouldSwitch){
        if(remaining > 0){
          robotSelector.push(currRobotID, mySignal, remaining);
        }
        curr_robot = robotSelector.takeTop();
        currRobotID = curr_robot.robot;
        mothership.switchToRobot(currRobotID);
        drivenThisTurn = 0;
      }
      /*
      if(remaining<=0 || comp(me, robotSelector.nextRobot.top())){
        if(remaining>0){
          robotSelector.push(currRobotID, seafloorSurvey.getSignalStrength(loc), remaining);
        }
        curr_robot = robotSelector.takeTop();
        currRobotID = curr_robot.robot;
        mothership.switchToRobot(currRobotID);
      }
        */
    }
  }

  //complete current active robot before confirming
  while(mothership.getRobotPosition(currRobotID) < safeLimits[currRobotID]){
    int safeDistance = safeLimits[currRobotID] - mothership.getRobotPosition(currRobotID);
    DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));
    Location loc = {currRobotID, mothership.getRobotPosition(currRobotID)};
    if (result.reason == DriveStopReason::ShipwreckFound){
        return SearchResult{true, loc};
    }
  }

  return SearchResult{false, Location{}};

}
