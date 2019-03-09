#ifndef PUZZLE_NODE_H 
#define PUZZLE_NODE_H

#include <string>
#include <vector>
#include <array>

struct PuzzleNode
{
	std::string grid_layout;
	unsigned distance_from_source = 0;
	unsigned distance_from_goal = 0;
	bool is_visited = false;

	PuzzleNode() = default;
	explicit PuzzleNode(const std::string& grid_layout);
	bool operator == (const PuzzleNode& puzzle_node) const;
	bool operator != (const PuzzleNode& puzzle_node) const;
	bool operator > (const PuzzleNode& puzzle_node) const;
	void append(const std::string& cs);

private:
	enum direction { north, south, east, west };
	const std::vector<std::vector<direction>> m_possible_directions = { {east, south},        {east, south, west},        {south, west},
																		{north, east, south}, {north, east, south, west}, {north, south, west},
																		{north, east},        {north, east, west},        {north, west} };
	unsigned calculate_heuristic(const std::string&);
};

#endif