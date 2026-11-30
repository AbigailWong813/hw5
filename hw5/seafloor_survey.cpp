/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

void SeafloorSurvey::recordDebris(Location location)
{
  /* TOY APPROACH*/
  //debrisLocations.push_back(location);
  debrisLocations[location.robot].push_back(location.segment);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int min_seg = location.segment-500;
  int max_seg = location.segment+500;

  int strength = 0;
  int numRobots = static_cast<int>(debrisLocations.size());
  if(numRobots==0){
    return 0;
  }

  for (int i = -1; i < 2; i++){
    if (numRobots == 1 && i != 0) continue;
    if (numRobots == 2 && i == -1) continue;
    int curr_robot = (location.robot + i + numRobots) % numRobots;

    //wrap if 0 or last robot
    if(curr_robot < 0){
      curr_robot = debrisLocations.size()-1;
    }else if (curr_robot > static_cast<int>(debrisLocations.size()-1)){
      curr_robot = 0;
    }

    //lower_bound returns first element greater or equal to
    auto it_lower = std::lower_bound(debrisLocations[curr_robot].begin(), debrisLocations[curr_robot].end(), min_seg);
    //upper_bound returns first element strictly greater
    auto it_upper = std::upper_bound(debrisLocations[curr_robot].begin(), debrisLocations[curr_robot].end(), max_seg);

    //if out of range this will return 0 (i.e. if both are end() or upper points to index 0)
    strength += std::distance(it_lower, it_upper);    
  }

  return strength;

}

/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/