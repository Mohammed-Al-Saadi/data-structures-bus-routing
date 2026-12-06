// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <tuple>
#include <utility>
#include <limits>
#include <algorithm>
#include <functional>
#include <source_location>

// Omat includet
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <cstddef>

// Types for IDs
using StopID = long int;
using RegionID = std::string;
using RouteID = std::string;
using Name = std::string;

// Return values for cases where required thing was not found
RouteID const NO_ROUTE = "!!NO_ROUTE!!";
StopID const NO_STOP = -1;
RegionID const NO_REGION = "!!NO_REGION!!";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "!!NO_NAME!!";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for a distance (in metres)
using Distance = int;

// Return value for cases where Distance is unknown
Distance const NO_DISTANCE = NO_VALUE;


// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// ---------------------------------------------------------------------------------------
// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // Estimate of performance: O(1)
    // Short rationale for estimate: unordered_map::size() returns the number of stops directly.
    int stop_count();

    // Estimate of performance: O(S + R)
    // Short rationale for estimate: All stops and regions are removed from their containers.
    void clear_all();

    // Estimate of performance: O(S)
    // Short rationale for estimate: The function goes through all stops and copies their IDs into a vector.
    std::vector<StopID> all_stops();

    // Estimate of performance: O(1) average
    // Short rationale for estimate: unordered_map::find() and emplace() take constant time on average.
    bool add_stop(StopID id, Name const& name, Coord xy);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The stop is searched using its ID in an unordered_map.
    Name get_stop_name(StopID);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The stop is searched using its ID in an unordered_map.
    Coord get_stop_coord(StopID id);


    // Estimate of performance: O(S log S)
    // Short rationale for estimate: All stop IDs are collected and then sorted by their names.
    std::vector<StopID> stops_alphabetically();

    // Estimate of performance: O(S log S)
    // Short rationale for estimate: All stop IDs are collected and sorted by their distance from the origin.
    std::vector<StopID> stops_coord_order();

    // Estimate of performance: O(S)
    // Short rationale for estimate: The function checks every stop to find matching names.
    std::vector<StopID> find_stops(Name const& name);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The stop is found using its ID and its name is updated.
    bool change_stop_name(StopID id, Name const& newname);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The stop is found using its ID and its coordinates are updated.
    bool change_stop_coord(StopID id, Coord newcoord);


    // Estimate of performance: O(1) average
    // Short rationale for estimate: The region is inserted into an unordered_map using its ID.
    bool add_region(RegionID id, Name const& name);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The region is searched using its ID in an unordered_map.
    Name get_region_name(RegionID id);

    // Estimate of performance: O(R)
    // Short rationale for estimate: The function goes through all regions and collects their IDs.
    std::vector<RegionID> all_regions();

    // Estimate of performance: O(1) average
    // Short rationale for estimate: The stop and region are searched using unordered_maps. The stop is then added to an unordered_set.
    bool add_stop_to_region(StopID id, RegionID parentid);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: Both regions are searched using an unordered_map, and the subregion is added to an unordered_set.
    bool add_subregion_to_region(RegionID id, RegionID parentid);

    // Estimate of performance: O(H) average
    // Short rationale for estimate: The stop's region is found using stop_to_region, and then the function follows the parent regions until there are no more parents.
    std::vector<RegionID> stop_regions(StopID id);

    // Estimate of performance: O(N)
    // Short rationale for estimate: We calculate distances for all stops and partially sort to find the five closest.
    std::vector<StopID> stops_closest_to(StopID id);

    // Estimate of performance: O(1) average
    // Short rationale for estimate: We use unordered_map to find and remove the stop and its region mapping.
    bool remove_stop(StopID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Visits the region and its subregions and checks their stops.
    std::pair<Coord, Coord> region_bounding_box(RegionID id);

    // Estimate of performance: O(n²)
    // Short rationale for estimate: Gets the regions of both stops and searches for a common region.
    RegionID stops_common_region(StopID id1, StopID id2);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Checks all stops in the route and stores their connections.
    bool add_route(RouteID id, std::vector<StopID> stops);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Goes through all routes and collects their IDs.
    std::vector<RouteID> all_routes();

    // Estimate of performance: O(n²)
    // Short rationale for estimate: Removes the route connections by searching through the outgoing connections.
    bool remove_route(RouteID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Finds the connections from a stop and copies them into a vector.
    std::vector<std::pair<RouteID, StopID>> routes_from(StopID stopid);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Finds the route and returns a copy of its stops.
    std::vector<StopID> route_stops(RouteID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Clears all stored routes and connections.
    void clear_routes();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Uses BFS to search for a path between two stops.
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_any(StopID fromstop, StopID tostop);

//    // Non-compulsory operations

    // Estimate of performance:
    // Short rationale for estimate:
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_least_stops(StopID fromstop, StopID tostop);

    // Estimate of performance:
    // Short rationale for estimate:
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_with_cycle(StopID fromstop);

    // Estimate of performance:
    // Short rationale for estimate:
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_shortest_distance(StopID fromstop, StopID tostop);

private:
    // Add stuff needed for your class implementation here
    // Explain below your rationale for choosing the data structures you use in
    // this class.
    struct Stop {
        Name name;
        Coord coord;
    };
    // unordered_map<StopID, Stop> stops:
    // Stores stops using their IDs as keys. An unordered_map
    // provides O(1) average search, insertion and removal.
    // This is useful because many operations search for stops by ID.
    std::unordered_map<StopID, Stop> stops;

    struct Region{
        Name name;
        // unordered_set<StopID> ids:
        // Stores the stops that belong to a region.
        // An unordered_set avoids duplicate IDs and provides
        // O(1) average insertion and search.
        std::unordered_set<StopID> ids;    

        // Stores the parent region of a region.
        // This allows us to move upwards in the region hierarchy
        // without searching through all regions.
        RegionID parent = NO_REGION;

        // unordered_set<RegionID> subregions:
        // Stores the direct subregions of a region.
        // An unordered_set provides efficient insertion and search
        // and prevents duplicate subregions.
        std::unordered_set<RegionID> subregions;
    };

    // unordered_map<RegionID, Region> regions:
    // Stores regions using their IDs as keys. An unordered_map
    // provides O(1) average search, insertion and removal.
    // This makes accessing regions efficient.
    std::unordered_map<RegionID, Region> regions;

    // unordered_map<StopID, RegionID> stop_to_region:
    // Stores the region belonging to each stop.
    // This allows stop_regions() to find the starting region
    // directly instead of checking every region.
    std::unordered_map<StopID, RegionID> stop_to_region;

    // Stores each route and its ordered stops.
    std::unordered_map<RouteID, std::vector<StopID>> routes;

    // Stores the next stops reachable from each stop.
    // Each pair contains the route ID and the next stop ID.
    std::unordered_map<StopID, std::vector<std::pair<RouteID, StopID>>> outgoing;

};

#endif // DATASTRUCTURES_HH
