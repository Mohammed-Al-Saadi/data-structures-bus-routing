// The main program (provided by the course), COMP.CS.300
//
// DO ****NOT**** EDIT THIS FILE!
// (Preferably do not edit this even temporarily. And if you still decide to do so
//  (for debugging, for example), DO NOT commit any changes to git, but revert all
//  changes later. Otherwise you won't be able to get any updates/fixes to this
//  file from git!)

#include <string>
using std::string;
using std::getline;

#include <iostream>
using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::flush;
using std::noskipws;

#include <iomanip>
using std::setfill;
using std::setw;

#include <istream>
using std::istream;

#include <ostream>
using std::ostream;

#include <fstream>
using std::ifstream;

#include <sstream>
using std::istringstream;
using std::ostringstream;
using std::stringstream;

#include <iomanip>
using std::setw;

#include <tuple>
using std::tuple;
using std::make_tuple;
using std::get;

#include <regex>
using std::regex_match;
using std::regex_search;
using std::smatch;
using std::regex;
using std::sregex_token_iterator;

#include <algorithm>
using std::find_if;
using std::find;
using std::reverse;
using std::binary_search;
using std::max_element;
using std::max;
using std::min;
using std::sort;
using std::all_of;
using std::transform;

#include <iterator>
using std::back_inserter;

#include <random>
using std::minstd_rand;
using std::uniform_int_distribution;

#include <vector>
using std::vector;

#include <map>
using std::map;

#include <set>
using std::set;

#include <array>
using std::array;

#include <ctime>
using std::time;

#include <utility>
using std::pair;
using std::swap;

#include <cstdlib>
using std::div;

#include <limits>
using std::numeric_limits;

#include <cassert>


#include "mainprogram.hh"

#include "datastructures.hh"

#ifdef GRAPHICAL_GUI
#include "mainwindow.hh"
#endif

string const MainProgram::PROMPT = "> ";

MainProgram::CmdResult MainProgram::cmd_stop_count(std::ostream& output, MatchIter begin, MatchIter end)
{
    assert( begin == end && "Impossible number of parameters!");

    output << "Number of stops: " << ds_.stop_count() << endl;

    return {};
}

MainProgram::CmdResult MainProgram::cmd_clear_all(std::ostream& output, MatchIter begin, MatchIter end)
{
    assert(begin == end && "Invalid number of parameters");

    ds_.clear_all();
    init_primes();

    output << "Cleared everything." << endl;

    view_dirty = true;

    return {};
}

MainProgram::CmdResult MainProgram::cmd_all_stops(std::ostream& output, MatchIter begin, MatchIter end)
{
    assert( begin == end && "Impossible number of parameters!");

    auto stops = ds_.all_stops();
    if (stops.empty())
    {
        output << "No stops!" << endl;
    }

    sort(stops.begin(), stops.end());
    return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, stops}};
}

MainProgram::CmdResult MainProgram::cmd_add_stop(std::ostream& /*output*/, MatchIter begin, MatchIter end)
{
    string idstr = *begin++;
    string name = *begin++;
    string xstr = *begin++;
    string ystr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);
    Coord xy = {convert_string_to<int>(xstr), convert_string_to<int>(ystr)};

    bool success = ds_.add_stop(id, name, xy);
    if (!success) { id = NO_STOP; }

    view_dirty = true;
    return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, {id}}};
}

MainProgram::CmdResult MainProgram::cmd_stop_name(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);

    auto name = ds_.get_stop_name(id);
    if (name == NO_NAME)
    {
        return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {NO_STOP}}};
    }
    else
    {
        output << "Stop ID " << id << " has name '" << name << "'" << endl;
        return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {id}}};
    }
}

MainProgram::CmdResult MainProgram::cmd_stop_coord(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);

    auto coord = ds_.get_stop_coord(id);
    if (coord == NO_COORD)
    {
        return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {NO_STOP}}};
    }
    else
    {
        output << "Stop ID " << id << " is in position ";
        print_coord(coord, output);
        return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {id}}};
    }
}

MainProgram::CmdResult MainProgram::cmd_add_region(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    string name = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RegionID>(idstr);

    bool success = ds_.add_region(id, name);

    if (success)
    {
        view_dirty = true;
        return {ResultType::STOPIDLIST, CmdResultStopIDs{id, {}}};
    }
    else
    {
        output << "Adding region failed." << endl;
        return {};
    }
}

MainProgram::CmdResult MainProgram::cmd_region_name(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RegionID>(idstr);

    auto result = ds_.get_region_name(id);
    if (result == NO_NAME)
    {
        return {ResultType::REGIONIDLIST, MainProgram::CmdResultRegionIDs{NO_REGION}};
    }
    else
    {
        output << "Region ID " << id << " has name '" << result << "'" << endl;
        return {ResultType::REGIONIDLIST, MainProgram::CmdResultRegionIDs{id}};
    }
}

MainProgram::CmdResult MainProgram::cmd_find_stops(std::ostream& output, MatchIter begin, MatchIter end)
{
    string name = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto result = ds_.find_stops(name);
    if (result.empty())
    {
        output << "No stops found!" << std::endl;
    }

    sort(result.begin(), result.end());
    return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, result}};
}

MainProgram::CmdResult MainProgram::cmd_change_stop_name(std::ostream& /*output*/, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    string newname = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);

    bool success = ds_.change_stop_name(id, newname);
    if (!success) { id = NO_STOP; }

    view_dirty = true;
    return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, {id}}};
}

MainProgram::CmdResult MainProgram::cmd_change_stop_coord(std::ostream& /*output*/, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    string xstr = *begin++;
    string ystr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);
    Coord xy = {convert_string_to<int>(xstr), convert_string_to<int>(ystr)};

    bool success = ds_.change_stop_coord(id, xy);
    if (!success) { id = NO_STOP; }

    view_dirty = true;
    return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, {id}}};
}

MainProgram::CmdResult MainProgram::cmd_all_regions(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    assert( begin == end && "Impossible number of parameters!");

    auto result = ds_.all_regions();
    if (result.empty())
    {
        output << "No regions!" << endl;
    }

    sort(result.begin(), result.end());
    return {ResultType::REGIONIDLIST, result};
}

MainProgram::CmdResult MainProgram::cmd_add_stop_to_region(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string sourceidstr = *begin++;
    string targetidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto sourceid = convert_string_to<StopID>(sourceidstr);
    auto targetid = convert_string_to<RegionID>(targetidstr);

    view_dirty = true;

    bool ok = ds_.add_stop_to_region(sourceid, targetid);
    if (ok)
    {
        auto sourcename = ds_.get_stop_name(sourceid);
        auto targetname = ds_.get_region_name(targetid);
        output << "Added stop " << sourcename << " to region " << targetname << endl;
    }
    else
    {
        output << "Adding stop to region failed!" << endl;
    }

    return {ResultType::STOPIDLIST, CmdResultStopIDs{targetid, {sourceid}}};
}

MainProgram::CmdResult MainProgram::cmd_add_subregion_to_region(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string sourceidstr = *begin++;
    string targetidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto sourceid = convert_string_to<RegionID>(sourceidstr);
    auto targetid = convert_string_to<RegionID>(targetidstr);

    view_dirty = true;

    bool ok = ds_.add_subregion_to_region(sourceid, targetid);
    if (ok)
    {
        auto sourcename = ds_.get_region_name(sourceid);
        auto targetname = ds_.get_region_name(targetid);
        output << "Added subregion " << sourcename << " to region " << targetname << endl;
    }
    else
    {
        output << "Adding subregion to region failed!" << endl;
    }

    return {ResultType::REGIONIDLIST, CmdResultRegionIDs{sourceid, targetid}};
}

MainProgram::CmdResult MainProgram::cmd_stop_regions(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);

    auto result = ds_.stop_regions(id);
    if (result.empty())
    {
        output << "Stop ";
        print_stop(id, output, false);
        output << "doesn't belong to any regions." << endl;
    }
    else
    {
        output << "Region hierarchy for stop ";
        print_stop(id, output);
    }
    return {ResultType::REGIONIDLIST, result};
}

MainProgram::CmdResult MainProgram::cmd_region_bounding_box(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RegionID>(idstr);

    auto [mincoord, maxcoord] = ds_.region_bounding_box(id);
    auto name = ds_.get_region_name(id);
    output << "Stops in region " << name << " (and its subregions) are within ";
    print_coord(mincoord, output, false);
    output << " - ";
    print_coord(maxcoord, output, false);
    output << endl;

    return {ResultType::REGIONIDLIST, CmdResultRegionIDs{id}};
}

MainProgram::CmdResult MainProgram::cmd_stops_closest_to(std::ostream& /*output*/, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
  string idstr = *begin++;
  assert( begin == end && "Impossible number of parameters!");

  auto id = convert_string_to<StopID>(idstr);

  auto result = ds_.stops_closest_to(id);
  return {ResultType::STOPIDLIST, CmdResultStopIDs{NO_REGION, result}};
}

MainProgram::CmdResult MainProgram::cmd_stops_common_region(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string id1str = *begin++;
    string id2str = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id1 = convert_string_to<StopID>(id1str);
    auto id2 = convert_string_to<StopID>(id2str);

    auto result = ds_.stops_common_region(id1, id2);
    if (result == NO_REGION)
    {
        output << "No common region found!" << endl;
        // return {};
    }

    return {ResultType::STOPIDLIST, CmdResultStopIDs{result, {id1, id2}}};
}

MainProgram::CmdResult MainProgram::cmd_all_routes(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    assert( begin == end && "Impossible number of parameters!");

    auto result = ds_.all_routes();
    if (result.empty())
    {
        output << "No routes!" << endl;
    }

    sort(result.begin(), result.end());

    unsigned int i = 1;
    for (auto const& id : result)
    {
        output << i <<". " << id << endl;
        ++i;
    }

    return {};
}

MainProgram::CmdResult MainProgram::cmd_add_route(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    string stopsstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RouteID>(idstr);

    vector<StopID> stops;
    smatch stop;
    auto sbeg = stopsstr.cbegin();
    auto send = stopsstr.cend();
    for ( ; regex_search(sbeg, send, stop, stops_regex_); sbeg = stop.suffix().first)
    {
        stops.push_back(convert_string_to<StopID>(stop[1]));
    }

    if (stops.size() < 2)
    {
        output << "A route must have at least 2 stops, only " << stops.size() << " stops given!" << endl;
        return {};
    }

    bool ok = ds_.add_route(id, stops);
    if (ok)
    {
        output << "Added route " << id << " :" << endl;

        std::vector<std::tuple<StopID, StopID, RouteID, Distance>> result;
        auto previd = NO_STOP;
        for (auto stopid : stops)
        {
            if (previd != NO_STOP)
            {
                result.emplace_back(previd, stopid, id, NO_DISTANCE);
            }
            previd = stopid;
        }
        result.emplace_back(previd, NO_STOP, NO_ROUTE, NO_DISTANCE);
        return {ResultType::JOURNEY, CmdResultRoutes{result}};
    }
    else
    {
        output << "Adding route failed!" << endl;
        return {};
    }
}

MainProgram::CmdResult MainProgram::cmd_routes_from(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);

    auto result = ds_.routes_from(id);
    if (result.empty())
    {
        output << "No routes from stop ";
        print_stop(id, output);
    }

    sort(result.begin(), result.end());
    vector<tuple<StopID, StopID, RouteID, Distance>> routes;
    transform(result.begin(), result.end(), back_inserter(routes),
              [id](auto route)mutable{ return make_tuple(id, route.second, route.first, NO_DISTANCE); });

    return {ResultType::ROUTES, routes};
}

MainProgram::CmdResult MainProgram::cmd_route_stops(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RouteID>(idstr);

    auto stops = ds_.route_stops(id);

    if (stops.empty())
    {
        output << "No stops returned!" << endl;
        return {};
    }

    vector<tuple<StopID, StopID, RouteID, Duration>> result;
    transform(stops.begin()+1, stops.end(), back_inserter(result),
              [id, previd=stops.front()](auto stopid)mutable{ auto res = make_tuple(previd, stopid, id, NO_DISTANCE); previd = stopid; return res; });
    result.push_back({stops.back(), NO_STOP, NO_ROUTE, NO_DISTANCE});

    return {ResultType::JOURNEY, CmdResultRoutes{result}};
}

MainProgram::CmdResult MainProgram::cmd_remove_stop(std::ostream& output, MatchIter begin, MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<StopID>(idstr);
    auto name = ds_.get_stop_name(id);
    bool success = ds_.remove_stop(id);
    if (success)
    {
        output << "Stop " << name << " removed." << endl;
        view_dirty = true;
        return {};
    }
    else
    {
        return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {NO_STOP}}};
    }
}

MainProgram::CmdResult MainProgram::cmd_clear_routes(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    assert( begin == end && "Impossible number of parameters!");

    ds_.clear_routes();
    output << "All routes removed." << std::endl;

    return {};
}

MainProgram::CmdResult MainProgram::cmd_journey_any(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string fromidstr = *begin++;
    string toidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto fromid = convert_string_to<StopID>(fromidstr);
    auto toid = convert_string_to<StopID>(toidstr);

    auto steps = ds_.journey_any(fromid, toid);

    vector<tuple<StopID, StopID, RouteID, Distance>> result;

    if (steps.empty())
    {
        output << "No journey found!" << endl;
    }
    else if (steps.front() == make_tuple(NO_STOP, NO_ROUTE, NO_DISTANCE))
    {
        output << "Starting or destination stop not found!" << endl;
    }
    else
    {
        auto [stopid, routeid, dist] = steps.front();
        for (auto iter = steps.begin()+1; iter != steps.end(); ++iter)
        {
            auto& [nstopid, nrouteid, ndist] = *iter;
            result.emplace_back(stopid, nstopid, NO_ROUTE, dist);
            stopid = nstopid; routeid = nrouteid; dist = ndist;
        }
        result.emplace_back(stopid, NO_STOP, NO_ROUTE, dist);
    }

    return {ResultType::JOURNEY, result};
}

MainProgram::CmdResult MainProgram::cmd_remove_route(std::ostream &output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string idstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto id = convert_string_to<RouteID>(idstr);

    bool ok = ds_.remove_route(id);
    if (ok)
    {
        output << "Removed route " << id << endl;
    }
    else
    {
        output << "Removing route " << id << " failed!" << endl;
    }

    return {};
}

MainProgram::CmdResult MainProgram::cmd_journey_least_stops(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string fromidstr = *begin++;
    string toidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto fromid = convert_string_to<StopID>(fromidstr);
    auto toid = convert_string_to<StopID>(toidstr);

    auto steps = ds_.journey_least_stops(fromid, toid);

    vector<tuple<StopID, StopID, RouteID, Distance>> result;

    if (steps.empty())
    {
        output << "No journey found!" << endl;
    }
    else if (steps.front() == make_tuple(NO_STOP, NO_ROUTE, NO_DISTANCE))
    {
        output << "Starting or destination stop not found!" << endl;
    }
    else
    {
        auto [stopid, routeid, dist] = steps.front();
        for (auto iter = steps.begin()+1; iter != steps.end(); ++iter)
        {
            auto& [nstopid, nrouteid, ndist] = *iter;
            result.emplace_back(stopid, nstopid, routeid, dist);
            stopid = nstopid; routeid = nrouteid; dist = ndist;
        }
        result.emplace_back(stopid, NO_STOP, NO_ROUTE, dist);
    }

    return {ResultType::JOURNEY, result};
}

MainProgram::CmdResult MainProgram::cmd_journey_shortest_distance(std::ostream& output, MatchIter begin, MatchIter end)
{
    string fromidstr = *begin++;
    string toidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto fromid = convert_string_to<StopID>(fromidstr);
    auto toid = convert_string_to<StopID>(toidstr);

    auto steps = ds_.journey_shortest_distance(fromid, toid);

    vector<tuple<StopID, StopID, RouteID, Distance>> result;

    if (steps.empty())
    {
        output << "No journey found!" << endl;
    }
    else if (steps.front() == make_tuple(NO_STOP, NO_ROUTE, NO_DISTANCE))
    {
        output << "Starting or destination stop not found!" << endl;
    }
    else
    {
        auto [stopid, routeid, dist] = steps.front();
        for (auto iter = steps.begin()+1; iter != steps.end(); ++iter)
        {
            auto& [nstopid, nrouteid, ndist] = *iter;
            result.emplace_back(stopid, nstopid, routeid, dist);
            stopid = nstopid; routeid = nrouteid; dist = ndist;
        }
        result.emplace_back(stopid, NO_STOP, NO_ROUTE, dist);
    }

    return {ResultType::JOURNEY, result};
}

MainProgram::CmdResult MainProgram::cmd_journey_with_cycle(std::ostream& output, MainProgram::MatchIter begin, MainProgram::MatchIter end)
{
    string fromidstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    auto fromid = convert_string_to<StopID>(fromidstr);

    auto steps = ds_.journey_with_cycle(fromid);

    if (steps.empty())
    {
        output << "No journey found!" << endl;
        return {};
    }

    if (steps.front() == make_tuple(NO_STOP, NO_ROUTE, NO_DISTANCE))
    {
        output << "Starting stop not found!" << endl;
        return {};
    }

    if (steps.size() < 2)
    {
        output << "Too short journey (" << steps.size() << ") to contain cycles!" << endl;
        return {};
    }

    auto laststop = std::get<0>(steps.back());
    auto cycbeg = std::find_if(steps.begin(), steps.end()-1, [laststop](auto const& e){ return std::get<0>(e) == laststop; });
    if (cycbeg == steps.end())
    {
        output << "No cycle found in returned journey!";
        // return {};
    }

    // // If necessary, swap cycle so that it starts with smaller wayid
    // if ((cycbeg+1) < (steps.end()-2))
    // {
    //     auto wayfirst = std::get<1>(*cycbeg);
    //     auto waylast = std::get<1>(*(steps.end()-2));
    //     if (waylast < wayfirst)
    //     {
    //        std::reverse(cycbeg+1, steps.end()-1);
    //        // Rotate the wayids to fix the reversed order
    //        auto firstid = std::get<1>(*cycbeg);
    //        for (auto i = cycbeg; i != steps.end()-2; ++i)
    //        {
    //            std::get<1>(*i) = std::get<1>(*(i+1));
    //        }
    //        std::get<1>(*(steps.end()-2)) = firstid;
    //     }
    // }

    vector<tuple<StopID, StopID, RouteID, Distance>> result;
    auto [stopid, routeid, dist] = steps.front();
    for (auto iter = steps.begin()+1; iter != steps.end(); ++iter)
    {
        auto& [nstopid, nrouteid, ndist] = *iter;
        result.emplace_back(stopid, nstopid, routeid, dist);
        stopid = nstopid; routeid = nrouteid; dist = ndist;
    }
    result.emplace_back(stopid, NO_STOP, NO_ROUTE, dist);

    return {ResultType::JOURNEY, result};
}

MainProgram::CmdResult MainProgram::cmd_random_add(std::ostream& output, MatchIter begin, MatchIter end)
{
    string sizestr = *begin++;
    string minxstr = *begin++;
    string minystr = *begin++;
    string maxxstr = *begin++;
    string maxystr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    unsigned int size = convert_string_to<unsigned int>(sizestr);

    Coord def_min{1, 1};
    Coord def_max{100, 100};
    Coord min = def_min;
    Coord max = def_max;
    if (!minxstr.empty() && !minystr.empty() && !maxxstr.empty() && !maxystr.empty())
    {
        min.x = convert_string_to<unsigned int>(minxstr);
        min.y = convert_string_to<unsigned int>(minystr);
        max.x = convert_string_to<unsigned int>(maxxstr);
        max.y = convert_string_to<unsigned int>(maxystr);
    }
    else
    {
        auto stops = ds_.all_stops();
        if (!stops.empty())
        {
            // Find out bounding box
            min = {std::numeric_limits<int>::max(), std::numeric_limits<int>::max()};
            max = {std::numeric_limits<int>::min(), std::numeric_limits<int>::min()};
            for (auto  place : stops)
            {
                auto [x,y] = ds_.get_stop_coord(place);
                if (x < min.x) { min.x = x; }
                if (y < min.y) { min.y = y; }
                if (x > max.x) { max.x = x; }
                if (y > max.y) { max.y = y; }
            }
        }
    }

    if (min == max)
    {
        min = def_min;
        max = def_max;
    }

    add_random_stops_regions(size, nullptr, min, max);

    output << "Added: " << size << " stops." << endl;

    view_dirty = true;

    return {};
}

void MainProgram::add_random_stops_regions(unsigned int size, Stopwatch* watchp, Coord min, Coord max)
{
    for (unsigned int i = 0; i < size; ++i)
    {
        auto name = n_to_name(random_stops_added_);
        auto id = n_to_stopid(random_stops_added_);

        int x = random<int>(min.x, max.x);
        int y = random<int>(min.y, max.y);

        if (watchp) { watchp->start(); }
        ds_.add_stop(id, name, {x, y});
        if (watchp) { watchp->stop(); }

        // Add a new area for every 10 places
        if (random_stops_added_ % 10 == 0)
        {
            auto regionid = n_to_regionid(random_regions_added_);
            if (watchp) { watchp->start(); }
            ds_.add_region(regionid, convert_to_string(regionid));
            if (watchp) { watchp->stop(); }
            // Add area as subarea so that we get a binary tree
            if (random_regions_added_ > 0)
            {
//                auto parentid = random<decltype(random_regions_added_)>(0, random_regions_added_);
                auto parentid = n_to_regionid(random_regions_added_ / 2);
                if (watchp) { watchp->start(); }
                ds_.add_subregion_to_region(regionid, parentid);
                if (watchp) { watchp->stop(); }
            }
            ++random_regions_added_;
        }

        ++random_stops_added_;
    }
}

void MainProgram::add_random_routes(unsigned int n, Stopwatch *watchp)
{
    for (unsigned int i=0; i<n; ++i)
    {
        ++random_routes_added_;

        auto id = n_to_routeid(random_routes_added_);
        auto c1 = n_to_stopid(random(decltype(random_stops_added_)(0),random_stops_added_));
        auto c2 = n_to_stopid(random(decltype(random_stops_added_)(0),random_stops_added_));
        if (c1 != c2)
        {
            if (watchp) { watchp->start(); }
            ds_.add_route(id, {c1,c2});
            if (watchp) { watchp->stop(); }
        }
    }
}

MainProgram::CmdResult MainProgram::cmd_random_route_network(std::ostream& output, MatchIter begin, MatchIter end)
{
    string xroadstr = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    unsigned int xroadnum = convert_string_to<unsigned int>(xroadstr);

    create_random_route_network(output, xroadnum);

    return {};
}

//
// Test commands
//

void MainProgram::test_random_add(Stopwatch& watch)
{
    add_random_stops_regions(1, &watch);
}

void MainProgram::test_stop_name(Stopwatch& watch)
{
    if (random_stops_added_ > 0) // Don't do anything if there's no places
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.get_stop_name(id);
        watch.stop();
    }
}

void MainProgram::test_stop_coord(Stopwatch& watch)
{
    if (random_stops_added_ > 0) // Don't do anything if there's no places
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.get_stop_coord(id);
        watch.stop();
    }
}

void MainProgram::test_find_stops(Stopwatch& watch)
{
    // Choose random number to remove
    if (random_stops_added_ > 0) // Don't find if there's nothing to find
    {
        auto name = n_to_name(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.find_stops(name);
        watch.stop();
    }
}

void MainProgram::test_change_stop_name(Stopwatch& watch)
{
  if (random_stops_added_ > 0) // Don't do anything if there's no places
  {
      auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
      auto newname = n_to_name(random<decltype(random_stops_added_)>(0, random_stops_added_));
      watch.start();
      ds_.change_stop_name(id, newname);
      watch.stop();
  }
}

void MainProgram::test_change_stop_coord(Stopwatch& watch)
{
  if (random_stops_added_ > 0) // Don't do anything if there's no places
  {
      auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
      int x = random<int>(1, 10000);
      int y = random<int>(1, 10000);

      watch.start();
      ds_.change_stop_coord(id, {x,y});
      watch.stop();
  }
}

void MainProgram::test_region_name(Stopwatch& watch)
{
    if (random_regions_added_ > 0)
    {
        auto id = n_to_regionid(random<decltype(random_regions_added_)>(0, random_regions_added_));
        watch.start();
        ds_.get_region_name(id);
        watch.stop();
    }
}

void MainProgram::test_stop_regions(Stopwatch& watch)
{
    if (random_stops_added_ > 0) // Don't do anything if there's no places
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.stop_regions(id);
        watch.stop();
    }
}

void MainProgram::test_region_bounding_box(Stopwatch& watch)
{
    if (random_regions_added_ > 0) // Don't do anything if there's no places
    {
        auto id = n_to_regionid(random<decltype(random_regions_added_)>(0, random_regions_added_));
        watch.start();
        ds_.region_bounding_box(id);
        watch.stop();
    }
}

void MainProgram::test_stops_closest_to(Stopwatch& watch)
{
    if (random_stops_added_ > 0) // Don't do anything if there's no places
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.stops_closest_to(id);
        watch.stop();
    }
}

void MainProgram::test_remove_stop(Stopwatch& watch)
{
    // Choose random number to remove
    if (random_stops_added_ > 0) // Don't remove if there's nothing to remove
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.remove_stop(id);
        watch.stop();
    }
}

void MainProgram::test_stops_common_region(Stopwatch& watch)
{
    if (random_stops_added_ > 0) // Don't do anything if there's no places
    {
        auto id1 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        auto id2 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.stops_common_region(id1, id2);
        watch.stop();
    }
}

void MainProgram::test_routes_from(Stopwatch& watch)
{
    if (random_routes_added_ > 0) // Don't do anything if there's no ways
    {
        auto id = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
        watch.start();
        ds_.routes_from(id);
         watch.stop();
    }
}

void MainProgram::test_route_stops(Stopwatch& watch)
{
    if (random_routes_added_ > 0)
    {
        auto id = n_to_routeid(random<decltype(random_routes_added_)>(0, random_routes_added_));
        watch.start();
        ds_.route_stops(id);
        watch.stop();
    }
}

void MainProgram::test_remove_route(Stopwatch& watch)
{
    if (random_routes_added_ > 0)
    {
        auto id = n_to_routeid(random<decltype(random_routes_added_)>(0, random_routes_added_));
        watch.start();
        ds_.remove_route(id);
        watch.stop();
    }
}

void MainProgram::test_journey_any(Stopwatch& watch)
{
    auto id1 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
    auto id2 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));

    watch.start();
    ds_.journey_any(id1, id2);
    watch.stop();
}

void MainProgram::test_journey_least_stops(Stopwatch& watch)
{
    auto id1 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
    auto id2 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));

    watch.start();
    ds_.journey_least_stops(id1, id2);
    watch.stop();
}

void MainProgram::test_journey_shortest_distance(Stopwatch& watch)
{
    auto id1 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));
    auto id2 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));

    watch.start();
    ds_.journey_shortest_distance(id1, id2);
    watch.stop();
}

void MainProgram::test_journey_with_cycle(Stopwatch& watch)
{
    auto id1 = n_to_stopid(random<decltype(random_stops_added_)>(0, random_stops_added_));

    watch.start();
    ds_.journey_with_cycle(id1);
    watch.stop();
}

// Can be used in the perftest command to skip the actual command (only test adding)
void MainProgram::test_comment(Stopwatch& /*watch*/)
{
}



MainProgram::CmdResult MainProgram::cmd_randseed(std::ostream& output, MatchIter begin, MatchIter end)
{
    string seedstr = *begin++;
    assert(begin == end && "Invalid number of parameters");

    unsigned long int seed = convert_string_to<unsigned long int>(seedstr);

    rand_engine_.seed(seed);
    init_primes();

    output << "Random seed set to " << seed << endl;

    return {};
}

MainProgram::CmdResult MainProgram::cmd_read(std::ostream& output, MatchIter begin, MatchIter end)
{
    string filename = *begin++;
    string silentstr =  *begin++;
    assert( begin == end && "Impossible number of parameters!");

    bool silent = !silentstr.empty();
    ostream* new_output = &output;

    ostringstream dummystr; // Given as output if "silent" is specified, the output is discarded
    if (silent)
    {
        new_output = &dummystr;
    }

    ifstream input(filename);
    if (input)
    {
        output << "** Commands from '" << filename << "'" << endl;
        command_parser(input, *new_output, PromptStyle::NORMAL);
        if (silent) { output << "...(output discarded in silent mode)..." << endl; }
        output << "** End of commands from '" << filename << "'" << endl;
    }
    else
    {
        output << "Cannot open file '" << filename << "'!" << endl;
    }

    return {};
}


MainProgram::CmdResult MainProgram::cmd_testread(std::ostream& output, MatchIter begin, MatchIter end)
{
    string infilename = *begin++;
    string outfilename = *begin++;
    assert( begin == end && "Impossible number of parameters!");

    ifstream input(infilename);
    if (input)
    {
        ifstream expected_output(outfilename);
        if (output)
        {
            stringstream actual_output;
            command_parser(input, actual_output, PromptStyle::NO_NESTING);

            vector<string> actual_lines;
            while (actual_output)
            {
                string line;
                getline(actual_output, line);
                if (!actual_output) { break; }
                actual_lines.push_back(line);
            }

            vector<string> expected_lines;
            while (expected_output)
            {
                string line;
                getline(expected_output, line);
                if (!expected_output) { break; }
                expected_lines.push_back(line);
            }

            string heading_actual = "Actual output";
            unsigned int actual_max_length = heading_actual.length();
            auto actual_max_iter = max_element(actual_lines.cbegin(), actual_lines.cend(),
                                               [](string s1, string s2){ return s1.length() < s2.length(); });
            if (actual_max_iter != actual_lines.cend())
            {
                actual_max_length = actual_max_iter->length();
            }

            string heading_expected = "Expected output";
            unsigned int expected_max_length = heading_expected.length();
            auto expected_max_iter = max_element(expected_lines.cbegin(), expected_lines.cend(),
                                                    [](string s1, string s2){ return s1.length() < s2.length(); });
            if (expected_max_iter != expected_lines.cend())
            {
                expected_max_length = expected_max_iter->length();
            }

            // New diff, algorithm converted from https://github.com/alexdzyoba/diff
            size_t expsize = expected_lines.size(), actsize = actual_lines.size();
            vector<vector<int>> c(expsize + 1, vector<int>(actsize + 1, 0));

            // Create LCS length matrix
            for (size_t i = 1; i <= expsize; ++i)
            {
                for (size_t j = 1; j <= actsize; ++j)
                {
                    if (expected_lines[i - 1] == actual_lines[j - 1])
                    {
                        c[i][j] = 1 + c[i - 1][j - 1];
                    }
                    else
                    {
                        c[i][j] = max(c[i - 1][j], c[i][j - 1]);
                    }
                }
            }

            size_t i = expsize, j = actsize;
            vector<tuple<char, string, string>> result;

            while (i > 0 || j > 0)
            {
                if (i > 0 && j > 0 && expected_lines[i - 1] == actual_lines[j - 1])
                {
                    result.emplace_back(' ', expected_lines[i - 1], actual_lines[j - 1]);
                    --i; --j;
                }
                else if (i > 0 && j > 0 && c[i][j] == c[i - 1][j - 1])
                {
                    // Lines differ but not part of LCS
                    result.emplace_back('*', expected_lines[i - 1], actual_lines[j - 1]);
                    --i; --j;
                }
                else if (j > 0 && (i == 0 || c[i][j - 1] >= c[i - 1][j]))
                {
                    result.emplace_back('+', "", actual_lines[j - 1]);
                    --j;
                }
                else
                {
                    result.emplace_back('-', expected_lines[i - 1], "");
                    --i;
                }
            }

            reverse(result.begin(), result.end());

            bool lines_ok = all_of(result.begin(), result.end(), [](auto const& res){ return std::get<0>(res) == ' ';});

            if (!lines_ok)
            {
                output << "Lines beginning with:" << endl;
                output << "  '+' are extra lines in actual output (not found in expected output)" << endl;
                output << "  '-' are missing lines in actual output (found in expected output)" << endl;
                output << "  '*' are different lines in actual output (compared to expected output)" << endl;
                output << "  " << heading_actual << string(actual_max_length - heading_actual.length(), ' ') << " | " << heading_expected << endl;
                output << "--" << string(actual_max_length, '-') << "-|-" << string(expected_max_length, '-') << endl;
                for (auto const& [diff, expected, actual] : result)
                {
                    output << diff << ' ' << actual << string(actual_max_length - actual.length(), ' ')
                           << " | " << expected << endl;
                }
                output << "**Differences found! (Lines beginning with '+', '-', or '*')**" << endl;
                test_status_ = TestStatus::DIFFS_FOUND;
            }
            else
            {
                output << "**No differences in output.**" << endl;
                if (test_status_ == TestStatus::NOT_RUN)
                {
                    test_status_ = TestStatus::NO_DIFFS;
                }
            }

            std::string commandstr = std::string("testread \"")+infilename+"\" \""+outfilename+"\"";
            test_history_.push_back({commandstr,lines_ok});
        }
        else
        {
            output << "Cannot open file '" << outfilename << "'!" << endl;
        }
    }
    else
    {
        output << "Cannot open file '" << infilename << "'!" << endl;
    }

    return {};
}

MainProgram::CmdResult MainProgram::cmd_stopwatch(std::ostream& output, MatchIter begin, MatchIter end)
{
    string on = *begin++;
    string off = *begin++;
    string next = *begin++;
    assert(begin == end && "Invalid number of parameters");

    if (!on.empty())
    {
        stopwatch_mode = StopwatchMode::ON;
        output << "Stopwatch: on" << endl;
    }
    else if (!off.empty())
    {
        stopwatch_mode = StopwatchMode::OFF;
        output << "Stopwatch: off" << endl;
    }
    else if (!next.empty())
    {
        stopwatch_mode = StopwatchMode::NEXT;
        output << "Stopwatch: on for the next command" << endl;
    }
    else
    {
        assert(!"Impossible stopwatch mode!");
    }

    return {};
}


string const stopidx = "([0-9]+)";
string const stopidxpart = "[0-9]+";
string const regionidx = "([a-zA-Z0-9]+)";
string const routeidx = "([a-zA-Z0-9]+)";
string const namex = "\"([a-zA-Z0-9 -]+)\"";
string const numx = "([0-9]+)";
string const coordx = "\\([[:space:]]*([0-9]+)[[:space:]]*,[[:space:]]*([0-9]+)[[:space:]]*\\)";
string const wsx = "[[:space:]]+";
string const cmdx = "[0-9a-zA-Z_#]+";

vector<MainProgram::CmdInfo> MainProgram::cmds_ =
{
    {"add_stop", "StopID \"Name\" (x,y)", stopidx+wsx+namex+wsx+coordx, &MainProgram::cmd_add_stop, nullptr },
    {"random_add", "number_of_stops_to_add  [(minx,miny) (maxx,maxy)] (coordinates optional)", numx+"(?:"+wsx+coordx+wsx+coordx+")?",
     &MainProgram::cmd_random_add, &MainProgram::test_random_add },
    {"all_stops", "", "", &MainProgram::cmd_all_stops, nullptr },
    {"stop_name", "StopID", stopidx, &MainProgram::cmd_stop_name, &MainProgram::test_stop_name },
    {"stop_coord", "StopID", stopidx, &MainProgram::cmd_stop_coord, &MainProgram::test_stop_coord },
    {"add_region", "RegionID \"Name\"", regionidx+wsx+namex, &MainProgram::cmd_add_region, nullptr },
    {"all_regions", "", "", &MainProgram::cmd_all_regions, nullptr },
    {"region_name", "RegionID", regionidx, &MainProgram::cmd_region_name, &MainProgram::test_region_name },
    {"stop_count", "", "", &MainProgram::cmd_stop_count, nullptr },
    {"clear_all", "", "", &MainProgram::cmd_clear_all, nullptr },
    {"stops_alphabetically", "", "", &MainProgram::NoParStopListCmd<&Datastructures::stops_alphabetically>, &MainProgram::NoParStopListTestCmd<&Datastructures::stops_alphabetically> },
    {"stops_coord_order", "", "", &MainProgram::NoParStopListCmd<&Datastructures::stops_coord_order>, &MainProgram::NoParStopListTestCmd<&Datastructures::stops_coord_order> },
    {"stops_closest_to", "StopID", stopidx, &MainProgram::cmd_stops_closest_to, &MainProgram::test_stops_closest_to },
    {"stops_common_region", "ID1 ID2", stopidx+wsx+stopidx, &MainProgram::cmd_stops_common_region, &MainProgram::test_stops_common_region },
    {"remove_stop", "ID", stopidx, &MainProgram::cmd_remove_stop, &MainProgram::test_remove_stop },
    {"find_stops", "\"Name\"", namex, &MainProgram::cmd_find_stops, &MainProgram::test_find_stops },
    {"change_stop_name", "ID \"Newname\"", stopidx+wsx+namex, &MainProgram::cmd_change_stop_name, &MainProgram::test_change_stop_name },
    {"change_stop_coord", "ID (x,y))", stopidx+wsx+coordx, &MainProgram::cmd_change_stop_coord, &MainProgram::test_change_stop_coord },
    {"add_subregion_to_region", "SubregionID RegionID", regionidx+wsx+regionidx, &MainProgram::cmd_add_subregion_to_region, nullptr },
    {"add_stop_to_region", "StopID RegionID", stopidx+wsx+regionidx, &MainProgram::cmd_add_stop_to_region, nullptr },
    {"all_routes", "", "", &MainProgram::cmd_all_routes, nullptr },
    {"add_route", "RouteID StopID1 StopID2...", routeidx+"((?:"+wsx+stopidxpart+")+)", &MainProgram::cmd_add_route, nullptr },
    {"random_route_network", "number_of_extra_routes", numx, &MainProgram::cmd_random_route_network, nullptr },
    {"route_stops", "RouteID", routeidx, &MainProgram::cmd_route_stops, &MainProgram::test_route_stops },
    {"routes_from", "StopID", stopidx, &MainProgram::cmd_routes_from, &MainProgram::test_routes_from },
    {"clear_routes", "", "", &MainProgram::cmd_clear_routes, nullptr },
    {"remove_route", "RouteID", routeidx, &MainProgram::cmd_remove_route, &MainProgram::test_remove_route },
    {"stop_regions", "StopID", stopidx, &MainProgram::cmd_stop_regions, &MainProgram::test_stop_regions },
    {"region_bounding_box", "RegionID", regionidx, &MainProgram::cmd_region_bounding_box, &MainProgram::test_region_bounding_box },
    {"journey_any", "StopIDFrom StopIDTo", stopidx+wsx+stopidx, &MainProgram::cmd_journey_any, &MainProgram::test_journey_any },
    {"journey_least_stops", "StopIDFrom StopIDTo", stopidx+wsx+stopidx, &MainProgram::cmd_journey_least_stops, &MainProgram::test_journey_least_stops },
    {"journey_shortest_distance", "StopIDFrom StopIDTo", stopidx+wsx+stopidx, &MainProgram::cmd_journey_shortest_distance, &MainProgram::test_journey_shortest_distance },
    {"journey_with_cycle", "StopIDFrom", stopidx, &MainProgram::cmd_journey_with_cycle, &MainProgram::test_journey_with_cycle },
    {"quit", "", "", nullptr, nullptr },
    {"help", "", "", &MainProgram::help_command, nullptr },
    {"read", "\"in-filename\" [silent]", "\"([-a-zA-Z0-9 ./:_]+)\"(?:"+wsx+"(silent))?", &MainProgram::cmd_read, nullptr },
    {"testread", "\"in-filename\" \"out-filename\"", "\"([-a-zA-Z0-9 ./:_]+)\""+wsx+"\"([-a-zA-Z0-9 ./:_]+)\"", &MainProgram::cmd_testread, nullptr },
    {"perftest", "cmd1[;cmd2...][;extra_add] timeout repeat_count n1[;n2...] (parts in [] are optional, alternatives separated by |)",
     "("+cmdx+"(?:;"+cmdx+")*)"+wsx+numx+wsx+numx+wsx+"([0-9]+(?:;[0-9]+)*)", &MainProgram::cmd_perftest, nullptr },
    {"stopwatch", "on|off|next (alternatives separated by |)", "(?:(on)|(off)|(next))", &MainProgram::cmd_stopwatch, nullptr },
    {"random_seed", "new-random-seed-integer", numx, &MainProgram::cmd_randseed, nullptr },
    {"#", "comment text", ".*", &MainProgram::cmd_comment, &MainProgram::test_comment },
    // {"watchtest", "iterations", numx, &MainProgram::cmd_watchtest, nullptr },
};

void MainProgram::init_cmds()
{
    // Sort commands in alphabetical order
    sort(cmds_.begin(), cmds_.end(), [](auto const& l, auto const& r){ return l.cmd < r.cmd; });
}

// MainProgram::CmdResult MainProgram::cmd_watchtest(std::ostream &output, MatchIter begin, MatchIter end)
// {
//     unsigned int iterations = convert_string_to<unsigned int>(*begin++);
//     assert(begin == end && "Invalid number of parameters");

//     Stopwatch watch(true);
//     for (auto i=0u; i<iterations; ++i)
//     {
//         watch.start();
//         watch.stop();
//     }
//     output << "Stopwatch overhead after " << iterations << " empty iterations: " << endl
//            << "    " << watch.elapsed() << " s, " << watch.elapsed()/iterations << " s/iteration," << endl
//            << "    " << watch.count() << " operations, " << watch.count()/iterations << " operations/iteration" << endl;

//     return {};
// }

MainProgram::CmdResult MainProgram::help_command(std::ostream& output, MatchIter /*begin*/, MatchIter /*end*/)
{
    output << "Commands:" << endl;
    for (auto& i : cmds_)
    {
        output << "  " << i.cmd << " " << i.info << endl;
    }

    return {};
}

MainProgram::CmdResult MainProgram::cmd_perftest(std::ostream& output, MatchIter begin, MatchIter end)
{
#ifdef _GLIBCXX_DEBUG
    output << "WARNING: Debug STL enabled, performance will be worse than expected (maybe also asymptotically)!" << endl;
#endif // _GLIBCXX_DEBUG

    try {
    // Note: everything below is indented too little by one indentation level! (because of try block above)

    vector<string> graph_commands({"route_stops", "routes_from", "remove_route",
                                  "journey_any", "journey_least_stops", "journey_shortest_distance", "journey_with_cycle"});

    string commandstr = *begin++;
    unsigned int timeout = convert_string_to<unsigned int>(*begin++);
    unsigned int repeat_count = convert_string_to<unsigned int>(*begin++);
    string sizes = *begin++;
    assert(begin == end && "Invalid number of parameters");

    vector<string> testcmds;
    bool extra_add = false;
    bool graph_add = false;
    smatch scmd;
    auto cbeg = commandstr.cbegin();
    auto cend = commandstr.cend();
    for ( ; regex_search(cbeg, cend, scmd, commands_regex_); cbeg = scmd.suffix().first)
    {
        testcmds.push_back(scmd[1]);
        if (find(graph_commands.begin(), graph_commands.end(), scmd[1]) != graph_commands.end())
        {
            graph_add = true;
        }
    }

    auto extra_add_pos = find(testcmds.begin(), testcmds.end(), "extra_add");
    if (extra_add_pos != testcmds.end())
    {
        extra_add = true;
        testcmds.erase(extra_add_pos);
    }

    // Initialize test functions
    vector<void(MainProgram::*)(Stopwatch& watch)> testfuncs;
    output << "Testing commands: ";
    for (auto& i : testcmds)
    {
        auto pos = find_if(cmds_.begin(), cmds_.end(), [&i](auto const& cmd){ return cmd.cmd == i; });
        if (pos != cmds_.end() && pos->testfunc)
        {
            output << i << " ";
            testfuncs.push_back(pos->testfunc);
        }
        else
        {
            output << "(cannot test " << i << ") ";
        }
    }
    output << endl;
    if (graph_add) { output << "Adding also random ways (included in the 'add' column)" << endl; }
    if (extra_add) { output << "Doing 1 random add between commands (not included in measurements)" << endl; }
    output << endl;

    vector<unsigned int> init_ns;
    smatch size;
    auto sbeg = sizes.cbegin();
    auto send = sizes.cend();
    for ( ; regex_search(sbeg, send, size, sizes_regex_); sbeg = size.suffix().first)
    {
        init_ns.push_back(convert_string_to<unsigned int>(size[1]));
    }

    output << "Timeout for each N is " << timeout << " sec. " << endl;
    output << "For each N perform " << repeat_count << " random command(s) from:" << endl;

    if (testfuncs.empty())
    {
        output << "No commands to test!" << endl;
        return {};
    }

#ifdef USE_PERF_EVENT
    output << setw(7) << "N" << ", " << setw(12) << "add (sec)" << ", " << setw(12) << "add (count)" << ", " << setw(12) << "cmds (sec)" << ", "
           << setw(12) << "cmds (count)"  << ", " << setw(12) << "total (sec)" << ", " << setw(12) << "total (count)" << endl;
#else
    output << setw(7) << "N" << ", " << setw(12) << "add (sec)" << ", " << setw(12) << "cmds (sec)" << ", "
           << setw(12) << "total (sec)" << endl;
#endif
    flush_output(output);

    auto stop = false;
    for (unsigned int n : init_ns)
    {
        if (stop) { break; }

        output << setw(7) << n << ", " << flush;

        ds_.clear_all();
        init_primes();

        Stopwatch stopwatch(true); // Stopwatch for actual testing, use also instruction counting, if enabled
        Stopwatch towatch; // Stopwatch for detecting timeouts, no instruction counting
        towatch.start();

        // Add random places (+ areas)
        for (unsigned int i = 0; i < n / 1000; ++i)
        {
            add_random_stops_regions(1000, &stopwatch);

            if (towatch.elapsed() >= timeout)
            {
                output << "Timeout!" << endl;
                stop = true;
                break;
            }
            if (check_stop())
            {
                output << "Stopped!" << endl;
                stop = true;
                break;
            }
        }
        if (stop) { break; }

        if (n % 1000 != 0)
        {
            add_random_stops_regions(n % 1000, &stopwatch);
        }

        // Add random ways
        if (graph_add)
        {
            for (unsigned int i = 0; i < n / 1000; ++i)
            {
                add_random_routes(1000, &stopwatch);

                if (towatch.elapsed() >= timeout)
                {
                    output << "Timeout!" << endl;
                    stop = true;
                    break;
                }
                if (check_stop())
                {
                    output << "Stopped!" << endl;
                    stop = true;
                    break;
                }
            }
            if (stop) { break; }

            if (n % 1000 != 0)
            {
                add_random_routes(n % 1000, &stopwatch);
            }
        }

#ifdef USE_PERF_EVENT
        auto addcount = stopwatch.count();
#endif
        auto addsec = stopwatch.elapsed();

#ifdef USE_PERF_EVENT
        output << setw(12) << addsec << ", " << setw(12) << addcount << ", " << flush;
#else
        output << setw(12) << addsec << ", " << flush;
#endif

        for (unsigned int repeat = 0; repeat < repeat_count; ++repeat)
        {
            auto cmdpos = random(testfuncs.begin(), testfuncs.end());

            (this->**cmdpos)(stopwatch);
            if (extra_add)
            {
                add_random_stops_regions(1, &stopwatch);
            }

            if (repeat % 10 == 0)
            {
                if (towatch.elapsed() >= timeout)
                {
                    output << "Timeout!" << endl;
                    stop = true;
                    break;
                }
                if (check_stop())
                {
                    output << "Stopped!" << endl;
                    stop = true;
                    break;
                }
            }
        }
        if (stop) { break; }

#ifdef USE_PERF_EVENT
        auto totalcount = stopwatch.count();
#endif
        auto totalsec = stopwatch.elapsed();

#ifdef USE_PERF_EVENT
        output << setw(12) << totalsec-addsec << ", " << setw(12) << totalcount-addcount << ", " << setw(12) << totalsec << ", " << setw(12) << totalcount;
#else
        output << setw(12) << totalsec-addsec << ", " << setw(12) << totalsec;
#endif

//        unsigned long int maxmem;
//        string unit;
//        auto [maxmem, unit] = mempeak();
//        maxmem -=  startmem;
//        if (maxmem != 0)
//        {
//            output << ", memory " << maxmem << " " << unit;
//        }
        output << endl;
        flush_output(output);
    }

    output << "Perftest complete." << endl;

    ds_.clear_all();
    init_primes();

    }
    catch (NotImplemented const&)
    {
        // Clean up after NotImplemented
        ds_.clear_all();
        init_primes();
        throw;
    }

#ifdef _GLIBCXX_DEBUG
    output << "WARNING: Debug STL enabled, performance will be worse than expected (maybe also asymptotically)!" << endl;
#endif // _GLIBCXX_DEBUG

    return {};
}

MainProgram::CmdResult MainProgram::cmd_comment(std::ostream& /*output*/, MatchIter /*begin*/, MatchIter /*end*/)
{
    return {};
}

bool MainProgram::command_parse_line(string inputline, ostream& output)
{
//    static unsigned int nesting_level = 0; // UGLY! Remember nesting level to print correct amount of >:s.
//    if (promptstyle != PromptStyle::NO_NESTING) { ++nesting_level; }

    if (inputline.empty()) { return true; }

    smatch match;
    bool matched = regex_match(inputline, match, cmds_regex_);
    if (matched)
    {
        assert(match.size() == 3);
        string cmd = match[1];
        string params = match[2];

        auto pos = find_if(cmds_.begin(), cmds_.end(), [cmd](CmdInfo const& ci) { return ci.cmd == cmd; });
        assert(pos != cmds_.end());

        smatch match2;
        bool matched2 = regex_match(params, match2, pos->param_regex);
        if (matched2)
        {
            if (pos->func)
            {
                assert(!match2.empty());

                Stopwatch stopwatch;
                bool use_stopwatch = (stopwatch_mode != StopwatchMode::OFF);
                // Reset stopwatch mode if only for the next command
                if (stopwatch_mode == StopwatchMode::NEXT) { stopwatch_mode = StopwatchMode::OFF; }

                if (use_stopwatch)
                {
                    stopwatch.start();
                }

                CmdResult result;
                try
                {
                    result = (this->*(pos->func))(output, ++(match2.begin()), match2.end());
                }
                catch (NotImplemented const& e)
                {
                    output << endl << "NotImplemented from cmd " << pos->cmd << " : " << e.what() << endl;
                    cerr << endl << "NotImplemented from cmd " << pos->cmd << " : " << e.what() << endl;
                }

                if (use_stopwatch)
                {
                    stopwatch.stop();
                }

                switch (result.first)
                {
                    case ResultType::NOTHING:
                    {
                        break;
                    }
                    case ResultType::STOPIDLIST:
                    {
                        auto& [region, stops] = std::get<CmdResultStopIDs>(result.second);
                        if (region != NO_REGION)
                        {
                            output << "Region: ";
                            print_region(region, output);
                        }
                        if (!stops.empty())
                        {
                            if (stops.size() == 1 && stops.front() == NO_STOP)
                            {
                                output << "Failed (NO_... returned)!!" << std::endl;
                            }
                            else
                            {
                                unsigned int num = 0;
                                for (auto id : stops)
                                {
                                    ++num;
                                    if (stops.size() > 1) { output << num << ". "; }
                                    print_stop(id, output);
                                }
                            }
                        }
                        break;
                    }
                    case ResultType::REGIONIDLIST:
                    {
                        auto& regions = std::get<CmdResultRegionIDs>(result.second);
                        if (!regions.empty())
                        {
                            if (regions.size() == 1 && regions.front() == NO_REGION)
                            {
                                output << "Failed (NO_... returned)!!" << std::endl;
                            }
                            else
                            {
                                unsigned int num = 0;
                                for (auto area : regions)
                                {
                                    ++num;
                                    if (regions.size() > 1) { output << num << ". "; }
                                    print_region(area, output);
                                }
                            }
                        }
                        break;
                    }
                    case ResultType::ROUTES:
                    {
                        auto& routes = std::get<CmdResultRoutes>(result.second);
                        if (!routes.empty())
                        {
                            if (routes.size() == 1 && get<0>(routes.front()) == NO_STOP)
                            {
                                output << "Failed (NO_... returned)!!" << std::endl;
                            }
                            else
                            {
                                unsigned int num = 1;
                                for (auto& [fromid, toid, routeid, distance] : routes)
                                {
                                    output << num << ". ";
                                    ++num;
                                    print_stop_brief(fromid, output, false);
                                    output << " - ";
                                    print_stop_brief(toid, output, false);
                                    if (routeid != NO_ROUTE) { output << " route " << routeid << " "; }
                                    output << endl;
                                }
                            }
                        }
                        break;
                    }
                    case ResultType::JOURNEY:
                    {
                        auto& journey = std::get<CmdResultRoutes>(result.second);
                        if (!journey.empty())
                        {
                            if (journey.size() == 1 && get<0>(journey.front()) == NO_STOP)
                            {
                                output << "Failed (NO_... returned)!!" << std::endl;
                            }
                            else
                            {
                                unsigned int num = 1;
                                for (auto& [stop, nextstop, wayid, distance] : journey)
                                {
                                    output << num << ". ";
                                    ++num;
                                    print_stop_brief(stop, output, false);
                                    if (distance != NO_DISTANCE) { output << " distance " << distance; }
                                    if (wayid != NO_ROUTE) { output << " route " << wayid; }
                                    output << endl;
                                }
                            }
                        }
                        break;
                    }
                    // case ResultType::CYCLE:
                    // {
                    //     auto& res = get<CmdResultCoords>(result.second);
                    //     if (!res.empty())
                    //     {
                    //         if (res.size() == 1 && res.front() == NO_COORD)
                    //         {
                    //             output << "Failed (...NO_COORD... returned)!" << endl;
                    //         }
                    //         else
                    //         {
                    //             unsigned int num = 0;
                    //             if (res.size() < 2)
                    //             {
                    //                 output << "Too small path for cycle!";
                    //             }
                    //             else
                    //             {
                    //                 auto cycbeg = find(res.begin(), res.end()-1, res.back());
                    //                 if (cycbeg == res.end())
                    //                 {
                    //                     output << "No cycle found in path!";
                    //                 }
                    //                 else
                    //                 {
                    //                     // Swap cycle so that it starts with smaller id
                    //                     if (((cycbeg+1) < (res.end()-2)) && (*(res.end()-2) < *(cycbeg+1)))
                    //                     {
                    //                         reverse(cycbeg+1, res.end()-1);
                    //                     }
                    //                     for (auto i = cycbeg; i != res.end(); ++i)
                    //                     {
                    //                         auto coord = *i;
                    //                         output << num << ". ";
                    //                         if (num > 0) { output << "-> "; }
                    //                         else { output << "   "; }
                    //                         print_coord(coord, output, false);
                    //                         output << endl;

                    //                         ++num;
                    //                     }
                    //                 }
                    //             }
                    //         }
                    //     }
                    //     break;
                    // }
                    default:
                    {
                        assert(false && "Unsupported result type!");
                    }
                }

                if (result != prev_result)
                {
                    prev_result = std::move(result);
                    view_dirty = true;
                }

                if (use_stopwatch)
                {
                    output << "Command '" << cmd << "': " << stopwatch.elapsed() << " sec" << endl;
                }
            }
            else
            { // No function to run = quit command
                return false;
            }
        }
        else
        {
            output << "Invalid parameters for command '" << cmd << "'!" << endl;
        }
    }
    else
    {
        output << "Unknown command!" << endl;
    }

    return true; // Signal continuing
}

void MainProgram::command_parser(istream& input, ostream& output, PromptStyle promptstyle)
{

    auto initial_status = test_status_;
    auto initial_history = test_history_;
    test_status_ = TestStatus::NOT_RUN;
    test_history_.clear();

    string line;
    do
    {
//        output << string(nesting_level, '>') << " ";
        output << PROMPT;
        getline(input, line, '\n');

        if (promptstyle != PromptStyle::NO_ECHO)
        {
            output << line << endl;
        }

        if (!input) { break; }

        bool cont = command_parse_line(line, output);
        view_dirty = false; // No need to keep track of individual result changes
        if (!cont) { break; }
    }
    while (input);
    //    if (promptstyle != PromptStyle::NO_NESTING) { --nesting_level; }

    if (!test_history_.empty())
    {
        output << "Testread-tests performed:" << endl;
        for (auto [cmd, ok] : test_history_)
        {
            output << "  " << (ok ? "Passed: " : "Failed: ") << cmd << endl;
        }
    }
    test_history_ = initial_history;

    if (test_status_ != TestStatus::NOT_RUN)
    {
        output << "Testread-tests have been run, " << ((test_status_ == TestStatus::DIFFS_FOUND) ? "differences found!" : "no differences found.") << endl;
    }
    if (test_status_ == TestStatus::NOT_RUN || (test_status_ == TestStatus::NO_DIFFS && initial_status == TestStatus::DIFFS_FOUND))
    {
        test_status_ = initial_status;
    }

    view_dirty = true; // To be safe, assume that results have been changed
}

void MainProgram::setui(MainWindow* ui)
{
    ui_ = ui;
}

#ifdef GRAPHICAL_GUI
void MainProgram::flush_output(std::ostream& output)
{
    if (ui_)
    {
        if (auto soutput = dynamic_cast<ostringstream*>(&output))
        {
            ui_->output_text(*soutput);
        }
    }
}
#else
void MainProgram::flush_output(std::ostream& /*output*/)
{
}
#endif

bool MainProgram::check_stop() const
{
#ifdef GRAPHICAL_GUI
    if (ui_)
    {
        return ui_->check_stop_pressed();
    }
#endif
    return false;
}

std::array<unsigned long int, 20> const MainProgram::primes1{4943,   4951,   4957,   4967,   4969,   4973,   4987,   4993,   4999,   5003,
                                                             5009,   5011,   5021,   5023,   5039,   5051,   5059,   5077,   5081,   5087};
std::array<unsigned long int, 20> const MainProgram::primes2{81031,  81041,  81043,  81047,  81049,  81071,  81077,  81083,  81097,  81101,
                                                             81119,  81131,  81157,  81163,  81173,  81181,  81197,  81199,  81203,  81223};

MainProgram::MainProgram()
{
    rand_engine_.seed(time(nullptr));

    //    startmem = get<0>(mempeak());

    init_primes();
    init_regexs();
    init_cmds();
}

int MainProgram::mainprogram(int argc, char* argv[])
{
    vector<string> args(argv, argv+argc);

    if (args.size() < 1 || args.size() > 3)
    {
        cerr << "Usage: " + ((args.size() > 0) ? args[0] : "<program name>") + " [<command file>|--console|--command command]" << endl;
        return EXIT_FAILURE;
    }

    MainProgram mainprg;

    if (args.size() == 2 && args[1] != "--console")
    {
        string filename = args[1];
        ifstream input(filename);
        if (input)
        {
            mainprg.command_parser(input, cout, MainProgram::PromptStyle::NORMAL);
        }
        else
        {
            cout << "Cannot open file '" << filename << "'!" << endl;
        }
    }
    else if (args.size() == 3 && args[1] == "--command")
    {
        string instr = args[2];
        istringstream input(instr);
        if (input)
        {
            mainprg.command_parser(input, cout, MainProgram::PromptStyle::NORMAL);
        }
        else
        {
            cout << "Cannot use '" << instr << "' as input!" << endl;
        }
    }
    else
    {
        mainprg.command_parser(cin, cout, MainProgram::PromptStyle::NO_ECHO);
    }

    cerr << "Program ended normally." << endl;
    if (mainprg.test_status_ == TestStatus::DIFFS_FOUND)
    {
        return EXIT_FAILURE;
    }
    else
    {
        return EXIT_SUCCESS;
    }
}

void MainProgram::init_primes()
{
    // Initialize id generator
    prime1_ = primes1[random<int>(0, primes1.size())];
    prime2_ = primes2[random<int>(0, primes2.size())];
    random_stops_added_ = 0;
    random_regions_added_ = 0;
    random_routes_added_ = 0;
}

void MainProgram::create_random_route_network(std::ostream& output, int extraroutes)
{
    // Info on all xroads
    struct XInfo
    {
        StopID id;
        Coord xy;

        int component = -1;
        vector<unsigned long int> neighbours = {};

        bool operator<(XInfo right) const
        {
            return id < right.id;
        }
        bool operator==(XInfo right) const
        {
            return id == right.id;
        }
    };
    vector<XInfo> tset;

    // Add all stops as xroads
    auto stops = ds_.all_stops();
    tset.reserve(stops.size());
    transform(stops.begin(), stops.end(), back_inserter(tset), [this](auto id) ->XInfo { return {id, ds_.get_stop_coord(id)}; });

    // Remove duplicate xroads
    sort(tset.begin(), tset.end());
    tset.erase(unique(tset.begin(), tset.end()), tset.end());
    unsigned long int tsetn = tset.size();

    // A collection of all possible routes (indexed with combined xroad indices)
    vector<tuple<unsigned long int, unsigned long int, Distance>> routes;
    for (unsigned long int i1=0; i1<tset.size(); ++i1)
    {
        auto xy1 = tset[i1].xy;

        for (unsigned long int i2=i1+1; i2<tset.size(); ++i2)
        {
            auto xy2 = tset[i2].xy;
            auto dist = coorddist(xy1, xy2);

            routes.push_back({i1, i2, dist});
        }
    }

    // Shuffle ways first, then sort based on distance
    for (unsigned long int i1=0; i1<routes.size(); ++i1)
    {
        auto i2 = random<unsigned long int>(i1, routes.size());
        swap(routes[i1], routes[i2]);
    }
    sort(routes.begin(), routes.end(), [](auto l, auto r){ return get<2>(l) < get<2>(r); });

    int extras = extraroutes;
    bool connected = false;
    for(unsigned long int wi1=0; wi1<routes.size(); ++wi1)
    {
        auto [i1, i2, dist1] = routes[wi1];
        // Check if route intersects with an earlier route
        bool discard = false;
        for (unsigned long int wi2=0; wi2<wi1; ++wi2)
        {
            auto [i3, i4, dist2] = routes[wi2];
            if (doIntersect(tset[i1].xy, tset[i2].xy, tset[i3].xy, tset[i4].xy))
            {
                discard = true;
                break;
            }
        }
        if (discard) { continue; }

        if (!connected)
        {
            auto s1 = i1;
            while (tset[s1].component >= 0) { s1 = tset[s1].component; }
            auto s2 = i2;
            while (tset[s2].component >= 0) { s2 = tset[s2].component; }
            if (s1 == s2) { continue; } // Already connected
            tset[s2].component += tset[s1].component;
            tset[s1].component = s2;

            if (tset[s2].component == -static_cast<long int>(tsetn)) { connected = true; }
        }
        else // Adding extra routes
        {
            if (extras <= 0) { break; } // Connected and we've added "extras" extra routes already
            --extras;
        }

        // Add way to used ways
        tset[i1].neighbours.push_back(i2);
        tset[i2].neighbours.push_back(i1);
    }

    // Add routes
    ds_.clear_routes();
    unsigned long int routecount = 0;

    for (unsigned long int i1=0; i1<tset.size(); ++i1)
    {
        auto const &xinfo = tset[i1];

        // !!!!! There are now no "non-places", rather combine routes into a longer route.
        // // Skip all non-places which have <3 neighbours (used at most as intermediate points in a way or discarded)
        // if (!xinfo.is_place && xinfo.neighbours.size() < 3) { continue; }
        // Skip all non-places which have 2 neighbours (as intermediate points in a way)
        // if (!xinfo.is_place && xinfo.neighbours.size() == 2) { continue; }

        for (auto i2 : xinfo.neighbours)
        {
            vector<StopID> routestops;
            routestops.push_back(xinfo.id);

            unsigned long int endidx = i2;
            unsigned long int previdx = i1;
            bool discard = false;
            while (true)
            {
                auto const& einfo = tset[endidx];
                // if (einfo.is_place || einfo.neighbours.size() > 2) { break; } // Stop way at a place or crossroad
                if (einfo.neighbours.size() == 1)
                {
                    // discard = true; // Non-place dead-end: do not use
                    break;
                }
                // We have a non-place point with 2 neighbours: just a point in a way
                // Continue in the direction we did not come from
                assert(einfo.neighbours.size() == 2);
                routestops.push_back(einfo.id);
                if (einfo.neighbours[0] == previdx)
                {
                    previdx = endidx;
                    endidx = einfo.neighbours[1];
                }
                else
                {
                    assert(einfo.neighbours[1] == previdx);
                    previdx = endidx;
                    endidx = einfo.neighbours[0];
                }
            }

            if (!discard && xinfo < tset[endidx]) // Add only ways to bigger xinfo (to avoid duplicates)
            {
                routestops.push_back(tset[endidx].id);
                ds_.add_route("W"+convert_to_string(routecount), routestops);
                ++routecount;
            }
        }
    }

    output << "Created a random route network with " << routecount << " routes." << std::endl;
}

Distance MainProgram::coorddist(Coord p1, Coord p2)
{
    long long int deltax = p2.x - p1.x;
    long long int deltay = p2.y - p1.y;

    long long int distsq = deltax*deltax + deltay*deltay;

    return static_cast<Distance>(std::sqrt(distsq));
}

// The functions below are taken and modified from https://www.geeksforgeeks.org/check-if-two-given-line-segments-intersect/
// point q lies on line segment 'pr'
bool MainProgram::onSegment(Coord p, Coord q, Coord r)
{
    if (q.x <= max(p.x, r.x) && q.x >= min(p.x, r.x) &&
        q.y <= max(p.y, r.y) && q.y >= min(p.y, r.y))
       return true;

    return false;
}

// To find orientation of ordered triplet (p, q, r).
// The function returns following values
// 0 --> p, q and r are colinear
// 1 --> Clockwise
// 2 --> Counterclockwise
int MainProgram::orientation(Coord p, Coord q, Coord r)
{
    // See https://www.geeksforgeeks.org/orientation-3-ordered-points/
    // for details of below formula.
    int val = (q.y - p.y) * (r.x - q.x) -
              (q.x - p.x) * (r.y - q.y);

    if (val == 0) return 0;  // colinear

    return (val > 0)? 1: 2; // clock or counterclock wise
}

// The main function that returns true if line segment 'p1q1'
// and 'p2q2' intersect.
bool MainProgram::doIntersect(Coord p1, Coord q1, Coord p2, Coord q2)
{
    if ((p1 == p2 && q1 == q2) || (p1 == q2 && q1 == p2)) { return true; } // Same line
    if (p1 == p2 || p1 == q2 || q1 == p2 || q1 == q2) { return false; } // One same point, cannot intersect
    // Find the four orientations needed for general and
    // special cases
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);

    // General case
    if (o1 != o2 && o3 != o4)
        return true;

    // Special Cases
    // p1, q1 and p2 are colinear and p2 lies on segment p1q1
    if (o1 == 0 && onSegment(p1, p2, q1)) return true;

    // p1, q1 and q2 are colinear and q2 lies on segment p1q1
    if (o2 == 0 && onSegment(p1, q2, q1)) return true;

    // p2, q2 and p1 are colinear and p1 lies on segment p2q2
    if (o3 == 0 && onSegment(p2, p1, q2)) return true;

     // p2, q2 and q1 are colinear and q1 lies on segment p2q2
    if (o4 == 0 && onSegment(p2, q1, q2)) return true;

    return false; // Doesn't fall in any of the above cases
}

std::string MainProgram::print_stop(StopID id, ostream& output, bool nl)
{
    if (id != NO_STOP)
    {
        auto name = ds_.get_stop_name(id);
        auto xy = ds_.get_stop_coord(id);
        if (!name.empty())
        {
            output << name;
        }
        else
        {
            output << "*";
        }

         output << ": pos=";
         print_coord(xy, output, false);
         output << ", id=" << id;
         if (nl) { output << endl; }

        ostringstream retstream;
        retstream << id;
        return retstream.str();
    }
    else
    {
        output << "--NO_STOP--";
        if (nl) { output << endl; }
        return "";
    }
}

std::string MainProgram::print_stop_brief(StopID id, ostream& output, bool nl)
{
    if (id != NO_STOP)
    {
        auto name = ds_.get_stop_name(id);
        if (!name.empty())
        {
            output << name;
        }
        else
        {
            output << "*";
        }

         output << " (" << id << ")";
         if (nl) { output << endl; }

        ostringstream retstream;
        retstream << id;
        return retstream.str();
    }
    else
    {
        output << "--NO_STOP--";
        if (nl) { output << endl; }
        return "";
    }
}

std::string MainProgram::print_stop_name(StopID id, std::ostream &output, bool nl)
{
    if (id != NO_STOP)
    {
        auto name = ds_.get_stop_name(id);
        if (!name.empty())
        {
            output << name;
        }
        else
        {
            output << "*";
        }

        ostringstream retstream;
        retstream << name;
        if (nl) { output << endl; }
        return retstream.str();
    }
    else
    {
        output << "--NO_STOP--";
        if (nl) { output << endl; }
        return "";
    }
}

std::string MainProgram::print_region(RegionID id, std::ostream& output, bool nl)
{
    if (id != NO_REGION)
    {
        auto name = ds_.get_region_name(id);
        if (!name.empty())
        {
            output << name << ": id=" << id;
        }
        else
        {
            output << "*" << ": id=" << id;
        }
        ostringstream retstream;
        retstream << id;
        if (nl) { output << endl; }
        return retstream.str();
    }
    else
    {
        output << "--NO_REGION--";
        if (nl) { output << endl; }
        return "";
    }
}

std::string MainProgram::print_route(RouteID id, std::ostream &output, bool nl)
{
    if (id != NO_ROUTE)
    {
        output << "Route id " << id;
        ostringstream retstream;
        retstream << id;
        if (nl) { output << endl; }
        return retstream.str();
    }
    else
    {
        output << "--NO_ROUTE--";
        if (nl) { output << endl; }
        return "";
    }
}

std::string MainProgram::print_coord(Coord coord, std::ostream& output, bool nl)
{
    if (coord != NO_COORD)
    {
        output << "(" << coord.x << "," << coord.y << ")";
        ostringstream retstream;
        retstream << "(" << coord.x << "," << coord.y << ")";
        if (nl) { output << endl; }
        return retstream.str();
    }
    else
    {
        output << "(--NO_COORD--)";
        if (nl) { output << endl; }
        return "";
    }
}

Name MainProgram::n_to_name(unsigned long n)
{
    unsigned long int hash = prime1_*n + prime2_;
    string name;

    while (hash > 0)
    {
        auto hexnum = hash % 26;
        hash /= 26;
        name.push_back('a'+hexnum);
    }

    return name;
}

RegionID MainProgram::n_to_regionid(unsigned long n)
{
    std::ostringstream ostr;
    ostr << "G" << n;
    return ostr.str();
}

RouteID MainProgram::n_to_routeid(unsigned long n)
{
 std::ostringstream ostr;
 ostr << "R" << n;
 return ostr.str();
}

StopID MainProgram::n_to_stopid(unsigned long int n)
{
    unsigned long int hash = prime2_*n + prime1_;

    return hash % static_cast<unsigned long int>(std::numeric_limits<StopID>::max());
}

Coord MainProgram::n_to_coord(unsigned long n)
{
    unsigned long int hash = prime1_ * n + prime2_;
    hash = hash ^ (hash + 0x9e3779b9 + (hash << 6) + (hash >> 2)); // :-P

    return {static_cast<int>(hash % 1000), static_cast<int>((hash/1000) % 1000)};
}

void MainProgram::init_regexs()
{
    // Create regex <whitespace>(cmd1|cmd2|...)<whitespace>(.*)
    string cmds_regex_str = "[[:space:]]*(";
    bool first = true;
    for (auto& cmd : cmds_)
    {
        cmds_regex_str += (first ? "" : "|") + cmd.cmd;
        first = false;

        cmd.param_regex = regex(cmd.param_regex_str+"[[:space:]]*", std::regex_constants::ECMAScript | std::regex_constants::optimize);
    }
    cmds_regex_str += ")(?:[[:space:]]*$|"+wsx+"(.*))";
    cmds_regex_ = regex(cmds_regex_str, std::regex_constants::ECMAScript | std::regex_constants::optimize);
    stops_regex_ = regex("[[:space:]]?"+stopidx, std::regex_constants::ECMAScript | std::regex_constants::optimize);
    times_regex_ = regex(wsx+"([0-9][0-9]):([0-9][0-9]):([0-9][0-9])", std::regex_constants::ECMAScript | std::regex_constants::optimize);
    commands_regex_ = regex("("+cmdx+");?", std::regex_constants::ECMAScript | std::regex_constants::optimize);
    sizes_regex_ = regex(numx+";?", std::regex_constants::ECMAScript | std::regex_constants::optimize);
}
