// Datastructures.cc

#include <cstdlib>
#include <cassert>
#include <utility>

#include "datastructures.hh"

#include <random>
#include <queue>
#include <cmath>
#include <climits>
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
    routes.clear();
    outgoing.clear();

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
    for (std::size_t i = 0; i < 5 && i < distances.size(); ++i) {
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

    std::vector<RouteID> affected;
    for (auto const& route : routes) {
        if (std::find(route.second.begin(), route.second.end(), id)
            != route.second.end()) {
            affected.push_back(route.first);
        }
    }
    for (RouteID route_id : affected) {
        remove_route(route_id);
    }
    return true;

}

std::pair<Coord, Coord> Datastructures::region_bounding_box(RegionID id)
{
    auto it = regions.find(id);

    if (it == regions.end()) {
        return {NO_COORD, NO_COORD};
    }

    int min_x = std::numeric_limits<int>::max();
    int min_y = std::numeric_limits<int>::max();
    int max_x = std::numeric_limits<int>::min();
    int max_y = std::numeric_limits<int>::min();

    bool found = false;

    std::vector<RegionID> pending;
    pending.push_back(id);

    while (!pending.empty()) {

        RegionID current = pending.back();
        pending.pop_back();

        auto region = regions.find(current);

        if (region == regions.end()) {
            continue;
        }

        for (auto stop_id : region->second.ids) {

            auto stop = stops.find(stop_id);

            if (stop == stops.end()) {
                continue;
            }

            Coord coord = stop->second.coord;

            min_x = std::min(min_x, coord.x);
            min_y = std::min(min_y, coord.y);

            max_x = std::max(max_x, coord.x);
            max_y = std::max(max_y, coord.y);

            found = true;
        }

        for (auto subregion : region->second.subregions) {
            pending.push_back(subregion);
        }
    }

    if (!found) {
        return {NO_COORD, NO_COORD};
    }

    return {
        {min_x, min_y},
        {max_x, max_y}
    };
}
RegionID Datastructures::stops_common_region(StopID id1, StopID id2)
{
    if (stops.find(id1) == stops.end() ||
        stops.find(id2) == stops.end()) {
        return NO_REGION;
    }

    auto first = stop_regions(id1);
    auto second = stop_regions(id2);

    for (auto region : first) {

        if (std::find(second.begin(), second.end(), region)
            != second.end()) {

            return region;
        }
    }

    return NO_REGION;
}

bool Datastructures::add_route(RouteID id, std::vector<StopID> stops)
{
    if (routes.find(id) != routes.end() || stops.size() < 2) {
        return false;
    }

    for (auto stop_id : stops) {
        if (this->stops.find(stop_id) == this->stops.end()) {
            return false;
        }
    }

    routes.emplace(id, stops);

    for (std::size_t i = 0; i + 1 < stops.size(); ++i) {

        outgoing[stops[i]].push_back(
            {id, stops[i + 1]}
        );
    }

    return true;
}
std::vector<RouteID> Datastructures::all_routes()
{
    std::vector<RouteID> result;

    for (auto const& route : routes) {
        result.push_back(route.first);
    }

    std::sort(result.begin(), result.end());
    return result;
}
bool Datastructures::remove_route(RouteID id)
{
    auto it = routes.find(id);

    if (it == routes.end()) {
        return false;
    }

    for (std::size_t i = 0; i + 1 < it->second.size(); ++i) {

        StopID current = it->second[i];
        StopID next = it->second[i + 1];

        auto connections = outgoing.find(current);

        if (connections != outgoing.end()) {

            auto& list = connections->second;

            list.erase(
                std::remove(list.begin(), list.end(),
                    std::make_pair(id, next)),
                list.end()
            );

            if (list.empty()) {
                outgoing.erase(connections);
            }
        }
    }

    routes.erase(it);

    return true;
}
std::vector<std::pair<RouteID, StopID>>
Datastructures::routes_from(StopID stopid)
{
    if (stops.find(stopid) == stops.end()) {
        return {};
    }

    auto it = outgoing.find(stopid);

    if (it == outgoing.end()) {
        return {};
    }

    return it->second;
}

std::vector<StopID> Datastructures::route_stops(RouteID id)
{
    auto it = routes.find(id);

    if (it == routes.end()) {
        return {};
    }

    return it->second;
}
void Datastructures::clear_routes()
{
    routes.clear();
    outgoing.clear();
}

std::vector<std::tuple<StopID, RouteID, Distance>>
Datastructures::journey_any(StopID fromstop, StopID tostop)
{
    if (stops.find(fromstop) == stops.end() ||
        stops.find(tostop) == stops.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }

    if (fromstop == tostop) {
        return {{fromstop, NO_ROUTE, 0}};
    }

    std::queue<StopID> q;

    std::unordered_set<StopID> visited;

    std::unordered_map<StopID,
        std::pair<StopID, RouteID>> previous;

    q.push(fromstop);
    visited.insert(fromstop);

    bool found = false;

    while (!q.empty()) {

        StopID current = q.front();
        q.pop();

        auto it = outgoing.find(current);

        if (it == outgoing.end()) {
            continue;
        }

        for (auto const& connection : it->second) {

            RouteID route = connection.first;
            StopID next = connection.second;

            if (visited.find(next) != visited.end()) {
                continue;
            }

            visited.insert(next);
            previous[next] = {current, route};

            if (next == tostop) {
                found = true;
                break;
            }

            q.push(next);
        }

        if (found) {
            break;
        }
    }

    if (!found) {
        return {};
    }

    std::vector<StopID> path;
    std::vector<RouteID> used_routes;

    StopID current = tostop;

    while (current != fromstop) {

        path.push_back(current);

        auto prev = previous.at(current);

        used_routes.push_back(prev.second);

        current = prev.first;
    }

    path.push_back(fromstop);

    std::reverse(path.begin(), path.end());
    std::reverse(used_routes.begin(), used_routes.end());

    std::vector<std::tuple<StopID, RouteID, Distance>> result;

    Distance total = 0;

    for (std::size_t i = 0; i < path.size(); ++i) {

        if (i + 1 == path.size()) {
            result.push_back({path[i], NO_ROUTE, total});
            break;
        }

        Coord a = stops.at(path[i]).coord;
        Coord b = stops.at(path[i + 1]).coord;

        Distance distance = static_cast<Distance>(
            std::sqrt(
                std::pow(static_cast<double>(b.x) - a.x, 2) +
                std::pow(static_cast<double>(b.y) - a.y, 2)
            )
        );

        total += distance;

        result.push_back({
            path[i],
            used_routes[i],
            total - distance
        });
    }

    return result;
}


std::vector<std::tuple<StopID, RouteID, Distance>>
Datastructures::journey_least_stops(StopID fromstop, StopID tostop)
{
    return journey_any(fromstop, tostop);
}
std::vector<std::tuple<StopID, RouteID, Distance>>
Datastructures::journey_with_cycle(StopID fromstop)
{
    if (stops.find(fromstop) == stops.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }
    
    std::unordered_set<StopID> visited;
    std::unordered_set<StopID> active;
    std::vector<StopID> stack;
    std::vector<RouteID> stack_routes;

    auto edge_distance = [&](StopID first, StopID second) {
        long long dx = static_cast<long long>(stops.at(second).coord.x)
                     - stops.at(first).coord.x;
        long long dy = static_cast<long long>(stops.at(second).coord.y)
                     - stops.at(first).coord.y;
        return static_cast<Distance>(
            std::sqrt(static_cast<double>(dx * dx + dy * dy)));
    };

    std::function<std::vector<std::tuple<StopID, RouteID, Distance>>(StopID)>
        dfs = [&](StopID current) {
            visited.insert(current);
            active.insert(current);
            stack.push_back(current);

            auto it = outgoing.find(current);
            if (it != outgoing.end()) {
                for (auto const& connection : it->second) {
                    RouteID route = connection.first;
                    StopID next = connection.second;

                    if (active.find(next) != active.end()) {
                        auto target = std::find(stack.begin(), stack.end(), next);
                        if (target == stack.end()) {
                            continue;
                        }

                        std::size_t cycle_begin =
                            static_cast<std::size_t>(target - stack.begin());
                        std::vector<std::tuple<StopID, RouteID, Distance>> result;
                        Distance total = 0;
                        RouteID first_route =
                            stack_routes.empty() ? route : stack_routes.front();
                        result.emplace_back(stack.front(), first_route, total);

                        for (std::size_t i = 1; i <= cycle_begin; ++i) {
                            total += edge_distance(stack[i - 1], stack[i]);
                            RouteID route_for_next =
                                i < stack_routes.size() ? stack_routes[i] : route;
                            result.emplace_back(stack[i], route_for_next, total);
                        }

                        for (std::size_t i = cycle_begin + 1; i < stack.size(); ++i) {
                            total += edge_distance(stack[i - 1], stack[i]);
                            RouteID route_for_next = i + 1 < stack.size()
                                ? stack_routes[i]
                                : route;
                            result.emplace_back(stack[i], route_for_next, total);
                        }

                        total += edge_distance(current, next);
                        result.emplace_back(next, NO_ROUTE, total);
                        return result;
                    }

                    if (visited.find(next) == visited.end()) {
                        stack_routes.push_back(route);
                        auto result = dfs(next);
                        if (!result.empty()) {
                            return result;
                        }
                        stack_routes.pop_back();
                    }
                }
            }

            active.erase(current);
            stack.pop_back();
            return std::vector<std::tuple<StopID, RouteID, Distance>>{};
        };

    return dfs(fromstop);
}
std::vector<std::tuple<StopID, RouteID, Distance>>
Datastructures::journey_shortest_distance(StopID fromstop, StopID tostop)
{
    if (stops.find(fromstop) == stops.end() ||
        stops.find(tostop) == stops.end()) {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }

    if (fromstop == tostop) {
        return {{fromstop, NO_ROUTE, 0}};
    }

    using Item = std::pair<long long, StopID>;

    std::priority_queue<
        Item,
        std::vector<Item>,
        std::greater<Item>
    > pq;

    std::unordered_map<StopID, long long> distance;

    std::unordered_map<StopID,
        std::pair<StopID, RouteID>> previous;

    for (auto const& stop : stops) {
        distance[stop.first] = LLONG_MAX;
    }

    distance[fromstop] = 0;
    pq.push({0, fromstop});

    while (!pq.empty()) {

        auto current_item = pq.top();
        pq.pop();

        long long current_distance = current_item.first;
        StopID current = current_item.second;

        if (current_distance != distance[current]) {
            continue;
        }

        if (current == tostop) {
            break;
        }

        auto it = outgoing.find(current);

        if (it == outgoing.end()) {
            continue;
        }

        for (auto const& connection : it->second) {

            RouteID route = connection.first;
            StopID next = connection.second;

            Coord a = stops.at(current).coord;
            Coord b = stops.at(next).coord;

            long long dx = static_cast<long long>(b.x) - a.x;
            long long dy = static_cast<long long>(b.y) - a.y;

            long long edge_distance = static_cast<long long>(
                std::sqrt(
                    static_cast<double>(dx * dx + dy * dy)
                )
            );

            long long new_distance =
                current_distance + edge_distance;

            if (new_distance < distance[next]) {

                distance[next] = new_distance;

                previous[next] = {current, route};

                pq.push({new_distance, next});
            }
        }
    }

    if (distance[tostop] == LLONG_MAX) {
        return {};
    }

    std::vector<StopID> path;
    std::vector<RouteID> used_routes;

    StopID current = tostop;

    while (current != fromstop) {

        path.push_back(current);

        auto prev = previous.at(current);

        used_routes.push_back(prev.second);

        current = prev.first;
    }

    path.push_back(fromstop);

    std::reverse(path.begin(), path.end());
    std::reverse(used_routes.begin(), used_routes.end());

    std::vector<std::tuple<StopID, RouteID, Distance>> result;

    long long total = 0;

    for (std::size_t i = 0; i < path.size(); ++i) {

        if (i + 1 == path.size()) {

            result.push_back({
                path[i],
                NO_ROUTE,
                static_cast<Distance>(total)
            });

            break;
        }

        Coord a = stops.at(path[i]).coord;
        Coord b = stops.at(path[i + 1]).coord;

        long long dx = static_cast<long long>(b.x) - a.x;
        long long dy = static_cast<long long>(b.y) - a.y;

        long long edge_distance = static_cast<long long>(
            std::sqrt(
                static_cast<double>(dx * dx + dy * dy)
            )
        );

        result.push_back({
            path[i],
            used_routes[i],
            static_cast<Distance>(total)
        });

        total += edge_distance;
    }

    return result;
}

