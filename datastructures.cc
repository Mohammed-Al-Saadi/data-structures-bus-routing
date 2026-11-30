// Datastructures.cc

#include <cstdlib>
#include <cassert>
#include <utility>

#include "datastructures.hh"

#include <random>

#include <cmath>

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{

}

Datastructures::~Datastructures()
{

}

int Datastructures::stop_count()
{
    return stops.size();
}

void Datastructures::clear_all()
{
    stops.clear();
    regions.clear();   
    stop_to_region.clear();

}

std::vector<StopID> Datastructures::all_stops()
{
    std::vector<StopID> all_stop_ids;

    for (auto const& stop : stops)
    {
        all_stop_ids.push_back(stop.first);
    }

    return all_stop_ids;
}
bool Datastructures::add_stop(StopID id, const Name& name, Coord xy)
{
    if (stops.find(id) != stops.end()){
        return false;
    };

    stops.emplace(id, Stop{name, xy});
    
    return true;

}

Name Datastructures::get_stop_name(StopID id)
{
    auto it = stops.find(id);

    if (it == stops.end())
    {
        return NO_NAME;
    }

    return it->second.name;
}

Coord Datastructures::get_stop_coord(StopID id)
{
    auto it = stops.find(id);

    if (it == stops.end())
    {
        return NO_COORD;
    }

    return it->second.coord;
}

std::vector<StopID> Datastructures::stops_alphabetically()
{
    std::vector<StopID> results;

    for (auto const& stop : stops) {
        results.push_back(stop.first);
    }

    std::sort(results.begin(), results.end(), [this](StopID a, StopID b) {
        return stops.at(a).name < stops.at(b).name;
    });

    return results;
}

std::vector<StopID> Datastructures::stops_coord_order()
{
    std::vector<StopID> stop_ids;

    for (auto const& stop : stops) {
        stop_ids.push_back(stop.first);
    }

    std::sort(stop_ids.begin(), stop_ids.end(), [this](StopID a, StopID b) {

        auto distance_a =
            (stops.at(a).coord.x * stops.at(a).coord.x) +
            (stops.at(a).coord.y * stops.at(a).coord.y);

        auto distance_b =
            (stops.at(b).coord.x * stops.at(b).coord.x) +
            (stops.at(b).coord.y * stops.at(b).coord.y);

        if (distance_a != distance_b) {
            return distance_a < distance_b;
        }

        return stops.at(a).coord.y < stops.at(b).coord.y;
    });

    return stop_ids;
}
std::vector<StopID> Datastructures::find_stops(Name const& name)
{
    std::vector<StopID> stops_ids;
    std::for_each(stops.begin(), stops.end(), [&stops_ids, &name](auto const& stop){

    if (stop.second.name == name) 
    {
    stops_ids.push_back(stop.first);
    }
    });
    return stops_ids;
}

bool Datastructures::change_stop_name(StopID id, const Name& newname)
{
    auto it = stops.find(id);
    if(it == stops.end()){
        return false;
    }
    it->second.name = newname;
    return true;

}

bool Datastructures::change_stop_coord(StopID id, Coord newcoord)
{
    auto it = stops.find(id);
    if(it == stops.end()){
        return false;
    }
    it->second.coord = newcoord;
    return true;
}


bool Datastructures::add_region(RegionID id, const Name& name)
{
   auto it = regions.find(id);
   if (it != regions.end()){
    return false;
   }
   regions.emplace(id, Region{name});
   return true;
}


Name Datastructures::get_region_name(RegionID id)
{
    auto it = regions.find(id);
    if (it == regions.end()){
        return NO_NAME;
    };
    return it->second.name;
}

std::vector<RegionID> Datastructures::all_regions()
{
    std::vector<RegionID> region_ids;
    std::for_each(regions.begin(), regions.end(),[&region_ids](auto const& region){
        region_ids.push_back(region.first);
    });
    return region_ids;

}

bool Datastructures::add_stop_to_region(StopID id, RegionID parentid)
{
    auto it_stop = stops.find(id);
    if (it_stop == stops.end()) {
        return false;
    }

    auto it_region = regions.find(parentid);
    if (it_region == regions.end()) {
        return false;
    }

    if (stop_to_region.find(id) != stop_to_region.end()) {
        return false;
    }

    it_region->second.ids.insert(id);
    stop_to_region.emplace(id, parentid);

    return true;
}

bool Datastructures::add_subregion_to_region(RegionID id, RegionID parentid)
{

    auto find_parent = regions.find(parentid);
    if (find_parent == regions.end()){
        return false;
    }
    auto find_subre = regions.find(id);

    if (find_subre == regions.end()){
        return false;
    }
    if (find_subre->second.parent != NO_REGION) {
        return false;
    }

    find_parent->second.subregions.insert(id);

    find_subre->second.parent = parentid;
    return true;
}
std::vector<RegionID> Datastructures::stop_regions(StopID id)
{
    std::vector<RegionID> results;

    if (stops.find(id) == stops.end()) {
        return {NO_REGION};
    }

    auto it = stop_to_region.find(id);

    if (it == stop_to_region.end()) {
        return results;
    }

    RegionID current = it->second;

    while (current != NO_REGION) {

        results.push_back(current);

        auto region_it = regions.find(current);

        if (region_it == regions.end()) {
            break;
        }

        current = region_it->second.parent;
    }

    return results;

    // My first implementation searched through all regions to find the stop's region.
    // After discussing the implementation with AI, I added stop_to_region to find
    // the region directly and improve the performance of this operation.

  /*  

    std::for_each(regions.begin(), regions.end(),
        [&results, id](auto const& entry) {

            if (entry.second.ids.find(id) != entry.second.ids.end()) {
                results.push_back(entry.first);
            }
        });

    if (results.empty()) {
        return results;
    }

    RegionID current = results[0];

    while (current != NO_REGION) {

        auto parent_it = regions.find(current);

        if (parent_it == regions.end()) {
            break;
        }

        RegionID parent = parent_it->second.parent;

        if (parent == NO_REGION) {
            break;
        }

        results.push_back(parent);

        current = parent;
    }

    return results; */
}
std::vector<StopID> Datastructures::stops_closest_to(StopID id)
{
    std::vector<std::pair<StopID, long long>> distances;
    std::vector<StopID> results;
    auto it = stops.find(id);
    if (it == stops.end()) {
        return {NO_STOP};
    }
    Coord given_coord = it->second.coord;
    for (auto const& stop : stops) {

        if (stop.first == id) {
            continue;
        }
        long long dx = static_cast<long long>(stop.second.coord.x) - given_coord.x;
        long long dy = static_cast<long long>(stop.second.coord.y) - given_coord.y;
        long long distance = dx * dx + dy * dy;
        distances.push_back({stop.first, distance});
    }
    auto count = std::min<std::size_t>(5, distances.size());
    // Sort only the five closest stops.
    std::partial_sort(
        distances.begin(),
        distances.begin() + count,
        distances.end(),
        [&](auto const& a, auto const& b) {

            if (a.second == b.second) {
                return stops.at(a.first).coord.y <
                       stops.at(b.first).coord.y;
            }

            return a.second < b.second;
        }
    );
    for (int i = 0; i < 5 && i < distances.size(); ++i) {
            results.push_back(distances[i].first);
        }
    return results;
    
// My first implementation used std::sort(), which had O(N log N) time complexity.
// After discussing the implementation with AI, I changed it to std::partial_sort().
// Since we only need the five closest stops, the time complexity is now O(N).

/* 
    std::sort(distances.begin(), distances.end(),
        [&](auto const& a, auto const& b) {
            if (a.second == b.second) {
                return stops.at(a.first).coord.y <
                       stops.at(b.first).coord.y;
            }
            return a.second < b.second;
        });
 */
}

bool Datastructures::remove_stop(StopID id)
{
    auto it_s = stops.find(id);
    if (it_s == stops.end()){
        return false;
    }
    auto it_r = stop_to_region.find(id);

    if (it_r != stop_to_region.end()) {
        auto region = regions.find(it_r->second);

        if (region != regions.end()) {
            region->second.ids.erase(id);
        }

        stop_to_region.erase(it_r);
    }
    stops.erase(it_s);
    return true;

}

std::pair<Coord,Coord> Datastructures::region_bounding_box(RegionID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

RegionID Datastructures::stops_common_region(StopID /*id1*/, StopID /*id2*/)
{
    // replace with your implementation
    throw NotImplemented();
}


bool Datastructures::add_route(RouteID /*id*/, std::vector<StopID> /*stops*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<RouteID> Datastructures::all_routes()
{
    // replace with your implementation
    throw NotImplemented();
}

bool Datastructures::remove_route(RouteID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::pair<RouteID, StopID>> Datastructures::routes_from(StopID /*stopid*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<StopID> Datastructures::route_stops(RouteID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

void Datastructures::clear_routes()
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_any(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();

}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_least_stops(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_with_cycle(StopID /*fromstop*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_shortest_distance(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();
}


