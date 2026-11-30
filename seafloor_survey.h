/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>
#include <algorithm>

#include "mothership.h"

class SeafloorSurvey
{
public:
  // Constructor pre-sizes the vector to match getRobotCount()
  explicit SeafloorSurvey(const Mothership& mothership)
    : debrisLocations(mothership.getRobotCount()) {}
  
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE

private:
  //std::vector<Location> debrisLocations; // TOY APPROACH

  // int discoveriesRecorded = 0; // EXAMPLE
  std::vector<std::vector<int>> debrisLocations;
};
