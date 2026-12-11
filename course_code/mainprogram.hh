// The main program (provided by the course), COMP.CS.300
//
// DO ****NOT**** EDIT THIS FILE!
// (Preferably do not edit this even temporarily. And if you still decide to do so
//  (for debugging, for example), DO NOT commit any changes to git, but revert all
//  changes later. Otherwise you won't be able to get any updates/fixes to this
//  file from git!)

#ifndef MAINPROGRAM_HH
#define MAINPROGRAM_HH


#ifdef QT_CORE_LIB
#ifndef NO_GRAPHICAL_GUI
#define GRAPHICAL_GUI
#endif
#endif


#include <string>
#include <random>
#include <regex>
#include <chrono>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <vector>
#include <array>
#include <utility>
#include <variant>
#include <cassert>
// #include <cerrno>
// #include <system_error>

#include "datastructures.hh"

using namespace std::string_literals;
static const auto VERSION = "1.0"s;

using Duration = int; // poistettu julkisesta rajapinnasta

class MainWindow; // In case there's UI

class MainProgram
{
public:
    MainProgram();


    class Stopwatch;

    enum class PromptStyle { NORMAL, NO_ECHO, NO_NESTING };
    enum class TestStatus { NOT_RUN, NO_DIFFS, DIFFS_FOUND };

    bool command_parse_line(std::string input, std::ostream& output);
    void command_parser(std::istream& input, std::ostream& output, PromptStyle promptstyle);

    void setui(MainWindow* ui);

    void flush_output(std::ostream& output);
    bool check_stop() const;

    static int mainprogram(int argc, char* argv[]);

private:
    Datastructures ds_;
    MainWindow* ui_ = nullptr;

    static std::string const PROMPT;

    std::minstd_rand rand_engine_;

    static std::array<unsigned long int, 20> const primes1;
    static std::array<unsigned long int, 20> const primes2;
    unsigned long int prime1_ = 0; // Will be initialized to random value from above
    unsigned long int prime2_ = 0; // Will be initialized to random value from above
    unsigned long int random_stops_added_ = 0; // Counter for random places added
    unsigned long int random_regions_added_ = 0; // Counter for random areas added
    unsigned long int random_routes_added_ = 0; // Counter for random routes added
    void init_primes();
    Name n_to_name(unsigned long int n);
    RegionID n_to_regionid(unsigned long int n);
    RouteID n_to_routeid(unsigned long int n);
    StopID n_to_stopid(unsigned long int n);
    Coord n_to_coord(unsigned long int n);


    enum class StopwatchMode { OFF, ON, NEXT };
    StopwatchMode stopwatch_mode = StopwatchMode::OFF;

    enum class ResultType { NOTHING, STOPIDLIST, REGIONIDLIST, JOURNEY, ROUTES };
    using CmdResultStopIDs = std::pair<RegionID, std::vector<StopID>>;
    using CmdResultRegionIDs = std::vector<RegionID>;
    using CmdResultRoutes = std::vector<std::tuple<StopID, StopID, RouteID, Distance>>;
    using CmdResult = std::pair<ResultType, std::variant<CmdResultStopIDs, CmdResultRegionIDs, CmdResultRoutes>>;
    CmdResult prev_result;
    bool view_dirty = true;

    TestStatus test_status_ = TestStatus::NOT_RUN;
    std::vector<std::pair<std::string, bool>> test_history_;

    using MatchIter = std::smatch::const_iterator;
    struct CmdInfo
    {
        std::string cmd;
        std::string info;
        std::string param_regex_str;
        CmdResult(MainProgram::*func)(std::ostream& output, MatchIter begin, MatchIter end);
        void(MainProgram::*testfunc)(Stopwatch& watch);
        std::regex param_regex = {};
    };
    static std::vector<CmdInfo> cmds_;
    static void init_cmds();

    // Regex objects and their initialization
    std::regex cmds_regex_;
    std::regex stops_regex_;
    std::regex times_regex_;
    std::regex commands_regex_;
    std::regex sizes_regex_;
    void init_regexs();


    CmdResult help_command(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stop_count(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_clear_all(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_all_stops(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_add_stop(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stop_name(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stop_coord(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_add_region(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_region_name(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_find_stops(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_change_stop_name(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_change_stop_coord(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_all_regions(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_add_stop_to_region(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_add_subregion_to_region(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stop_regions(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_region_bounding_box(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stops_closest_to(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stops_common_region(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_all_routes(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_add_route(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_routes_from(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_route_stops(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_remove_stop(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_clear_routes(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_journey_any(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_remove_route(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_journey_least_stops(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_journey_shortest_distance(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_journey_with_cycle(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_random_add(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_random_route_network(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_randseed(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_read(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_testread(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_stopwatch(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_perftest(std::ostream& output, MatchIter begin, MatchIter end);
    CmdResult cmd_comment(std::ostream& output, MatchIter begin, MatchIter end);

    void test_random_add(Stopwatch& watch);
    void test_stop_name(Stopwatch& watch);
    void test_stop_coord(Stopwatch& watch);
    void test_find_stops(Stopwatch& watch);
    void test_change_stop_name(Stopwatch& watch);
    void test_change_stop_coord(Stopwatch& watch);
    void test_region_name(Stopwatch& watch);
    void test_stop_regions(Stopwatch& watch);
    void test_region_bounding_box(Stopwatch& watch);
    void test_stops_closest_to(Stopwatch& watch);
    void test_remove_stop(Stopwatch& watch);
    void test_stops_common_region(Stopwatch& watch);
    void test_routes_from(Stopwatch& watch);
    void test_route_stops(Stopwatch& watch);
    void test_remove_route(Stopwatch& watch);
    void test_journey_any(Stopwatch& watch);
    void test_journey_least_stops(Stopwatch& watch);
    void test_journey_shortest_distance(Stopwatch& watch);
    void test_journey_with_cycle(Stopwatch& watch);
    void test_comment(Stopwatch& watch);

    void add_random_stops_regions(unsigned int size, Stopwatch* watchp, Coord min = {1,1}, Coord max = {10000, 10000});
    void add_random_routes(unsigned int n, Stopwatch* watchp);
    void create_random_route_network(std::ostream& output, int extraroutes);
    static Distance coorddist(Coord p1, Coord p2);
    // Helper functions for add_random_fibres
    static bool doIntersect(Coord p1, Coord q1, Coord p2, Coord q2);
    static bool onSegment(Coord p, Coord q, Coord r);
    static int orientation(Coord p, Coord q, Coord r);

    std::string print_stop(StopID id, std::ostream& output, bool nl = true);
    std::string print_stop_brief(StopID id, std::ostream& output, bool nl = true);
    std::string print_stop_name(StopID id, std::ostream& output, bool nl = true);
    std::string print_region(RegionID id, std::ostream& output, bool nl = true);
    std::string print_route(RouteID id, std::ostream& output, bool nl = true);
    std::string print_coord(Coord coord, std::ostream& output, bool nl = true);

    template <typename Type>
    Type random(Type start, Type end);
    template <typename To>
    static To convert_string_to(std::string from);
    template <typename From>
    static std::string convert_to_string(From from);

    template<StopID(Datastructures::*MFUNC)()>
    CmdResult NoParStopCmd(std::ostream& output, MatchIter begin, MatchIter end);

    template<std::vector<StopID>(Datastructures::*MFUNC)()>
    CmdResult NoParStopListCmd(std::ostream& output, MatchIter begin, MatchIter end);

    template<StopID(Datastructures::*MFUNC)()>
    void NoParStopTestCmd(Stopwatch& watch);

    template<std::vector<StopID>(Datastructures::*MFUNC)()>
    void NoParStopListTestCmd(Stopwatch& watch);

    friend class MainWindow;
};

template <typename Type>
Type MainProgram::random(Type start, Type end)
{
    auto range = end-start;
    assert(range != 0 && "random() with zero range!");

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine_);

    return static_cast<Type>(start+num);
}

template <typename To>
To MainProgram::convert_string_to(std::string from)
{
    std::istringstream istr(from);
    To result;
    istr >> std::noskipws >> result;
    if (istr.fail() || !istr.eof())
    {
        throw std::invalid_argument("Cannot convert string to required type");
    }
    return result;
}

#ifdef USE_PERF_EVENT
extern "C"
{
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/perf_event.h>
#include <asm/unistd.h>
#include <cstring>

static long
perf_event_open(struct perf_event_attr *hw_event, pid_t pid,
                int cpu, int group_fd, unsigned long flags)
{
    int ret;

    ret = syscall(__NR_perf_event_open, hw_event, pid, cpu,
                   group_fd, flags);
    return ret;
}
}
#endif

class MainProgram::Stopwatch
{
public:
    using Clock = std::chrono::high_resolution_clock;

    Stopwatch(bool use_counter = false) : use_counter_(use_counter)
    {
#ifdef USE_PERF_EVENT
        if (use_counter_)
        {
            memset(&pe_, 0, sizeof(pe_));
            pe_.type = PERF_TYPE_HARDWARE;
            pe_.size = sizeof(pe_);
            pe_.config = PERF_COUNT_HW_INSTRUCTIONS;
            pe_.disabled = 1;
            pe_.exclude_kernel = 1;
            pe_.exclude_hv = 1;

            fd_ = perf_event_open(&pe_, 0, -1, -1, 0);
            if (fd_ == -1) {
                std::error_code ec( ENOTSUP, std::system_category() );
                throw std::system_error( ec, "Couldn't open perf events!" );
            }
        }
#endif
        reset();
    }

    ~Stopwatch()
    {
#ifdef USE_PERF_EVENT
        if (use_counter_)
        {
            close(fd_);
        }
#endif
    }

    void start()
    {
        running_ = true;
        starttime_ = Clock::now();
#ifdef USE_PERF_EVENT
        if (use_counter_)
        {
            ioctl(fd_, PERF_EVENT_IOC_RESET, 0);
            read(fd_, &startcount_, sizeof(startcount_));
            ioctl(fd_, PERF_EVENT_IOC_ENABLE, 0);
        }
#endif
    }

    void stop()
    {
        running_ = false;
#ifdef USE_PERF_EVENT
        if (use_counter_)
        {
            ioctl(fd_, PERF_EVENT_IOC_DISABLE, 0);
            long long c; read(fd_, &c, sizeof(c));
            counter_ += (c - startcount_);
        }
#endif
        elapsed_ += (Clock::now() - starttime_);
    }

    void reset()
    {
        running_ = false;
#ifdef USE_PERF_EVENT
        if (use_counter_)
        {
            ioctl(fd_, PERF_EVENT_IOC_DISABLE, 0);
            ioctl(fd_, PERF_EVENT_IOC_RESET, 0);
            counter_ = 0;
        }
#endif
        elapsed_ = elapsed_.zero();
    }

    double elapsed()
    {
        if (!running_)
        {
            return static_cast<std::chrono::duration<double>>(elapsed_).count();
        }
        else
        {
            auto total = elapsed_ + (Clock::now() - starttime_);
            return static_cast<std::chrono::duration<double>>(total).count();
        }
    }

#ifdef USE_PERF_EVENT
    long long count()
    {
        if (use_counter_)
        {
            if (!running_)
            {
                return counter_;
            }
            else
            {
                long long c;
                read(fd_, &c, sizeof(c));
                return counter_ + (c - startcount_);
            }
        }
        else
        {
            assert(!"perf_event not enabled during StopWatch creation!");
        }
    }
#endif

private:
    std::chrono::time_point<Clock> starttime_;
    Clock::duration elapsed_ = Clock::duration::zero();
    bool running_ = false;

    [[maybe_unused]] bool use_counter_;
#ifdef USE_PERF_EVENT
    struct perf_event_attr pe_;
    long long startcount_ = 0;
    long long counter_ = 0;
    int fd_ = 0;
#endif
};


template <typename From>
std::string MainProgram::convert_to_string(From from)
{
    std::ostringstream ostr;
    ostr << from;
    if (ostr.fail())
    {
        throw std::invalid_argument("Cannot convert type to string");
    }
    return ostr.str();
}

template<StopID(Datastructures::*MFUNC)()>
MainProgram::CmdResult MainProgram::NoParStopCmd(std::ostream& /*output*/, MatchIter /*begin*/, MatchIter /*end*/)
{
    auto result = (ds_.*MFUNC)();
    return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, {result}}};
}

template<std::vector<StopID>(Datastructures::*MFUNC)()>
MainProgram::CmdResult MainProgram::NoParStopListCmd(std::ostream& output, MatchIter /*begin*/, MatchIter /*end*/)
{
    auto result = (ds_.*MFUNC)();
    if (result.empty())
    {
        output << "No stops!" << std::endl;
    }
    return {ResultType::STOPIDLIST, MainProgram::CmdResultStopIDs{NO_REGION, result}};
}

template<StopID(Datastructures::*MFUNC)()>
void MainProgram::NoParStopTestCmd(Stopwatch& watch)
{
    watch.start();
    (ds_.*MFUNC)();
    watch.stop();
}

template<std::vector<StopID>(Datastructures::*MFUNC)()>
void MainProgram::NoParStopListTestCmd(Stopwatch& watch)
{
    watch.start();
    (ds_.*MFUNC)();
    watch.stop();
}

#endif // MAINPROGRAM_HH
