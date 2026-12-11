# Data Structures and Algorithms – Bus Route Project

A C++ project developed as part of the **COMP.CS.300 – Data Structures and Algorithms** course at Tampere University.

The project focuses on managing public transportation data and implementing efficient data structures and algorithms for working with bus stops, geographical regions, bus routes, and journeys.

## Project Overview

The application manages a public transportation network where bus stops are connected through bus routes. It also supports geographical regions, where stops and other regions can belong to larger areas.

The main goal is to implement the required operations efficiently using C++ and the Standard Template Library (STL), while considering algorithm complexity and performance as the amount of data grows.

## Main Features

- **Bus Stops:** Add, remove, search, update, and organize bus stops using their IDs, names, and coordinates.
- **Geographical Regions:** Manage regions and subregions using hierarchical relationships.
- **Region Operations:** Find the regions containing a stop, calculate region boundaries, and find common regions between stops.
- **Bus Routes:** Create, remove, and search routes consisting of ordered sequences of bus stops.
- **Journey Search:** Find journeys between stops using different criteria.

## Journey Algorithms

The project includes different journey-search operations:

- Any available journey between two stops.
- Journey with the fewest number of stops.
- Journey containing a cycle.
- Journey with the shortest total distance.

## Data Structures and Algorithms

The implementation uses C++ Standard Library data structures and algorithms, including:

- `unordered_map` for efficient key-based lookups.
- `unordered_set` for storing unique identifiers.
- Trees and hierarchical relationships for geographical regions.
- Graph-based representations for public transportation routes.
- STL algorithms for sorting and searching.
- Recursive algorithms for traversing region hierarchies.

Special attention is given to choosing suitable data structures, reducing unnecessary operations, and evaluating time complexity using Big-O notation.

## Project Files and Code Changes

The main files where students are allowed to write and modify their own project code are:

- **`datastructures.hh`** – Contains the `Datastructures` class declaration. Students can add their own private member variables and helper functions, but must keep the provided public interface unchanged.
- **`datastructures.cc`** – Contains the implementation of the class operations and algorithms.

The course-provided files must not be modified. These include:

- `course_code/mainprogram.hh`
- `course_code/mainprogram.cc`
- `course_code/mainwindow.hh`
- `course_code/mainwindow.cc`
- `course_code/mainwindow.ui`
- The provided test files.

### Code Availability

This GitHub repository contains my implementation of the project. Some supporting code is provided separately by Tampere University as part of the course and is not included in this repository.

Therefore, the repository does not contain the complete original course project. The missing course-provided files are needed to build and run the complete application.

## Technologies

- **Language:** C++20
- **Libraries:** C++ Standard Library (STL)
- **Build System:** QMake
- **Development Environment:** Qt Creator / GCC

## Building the Project

The project can be compiled using Qt Creator or from the command line.

Using QMake:

```bash
qmake tiraka_project.pro
make
```

Using GCC:

```bash
g++ -pedantic -Wall -std=c++20 -I. course_code/*.cc datastructures.cc -o bus-route-planner
```

## Course

**COMP.CS.300 – Data Structures and Algorithms**

Tampere University  
Autumn 2026
