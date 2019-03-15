#ifndef PUZZLE_NODE_H 
#define PUZZLE_NODE_H

#include <string>
#include <vector>

enum direction { north, south, east, west };

struct PuzzleNode
{
	static std::vector<std::vector<direction>> possible_directions;

	std::string grid_layout;
	unsigned distance_from_source = 0;
	unsigned distance_from_goal = 0;
	PuzzleNode* parent_node = nullptr;

	PuzzleNode() = default;
	explicit PuzzleNode(const std::string& grid_layout);
	explicit PuzzleNode(const std::string& grid_layout, unsigned distance_from_source);
	explicit PuzzleNode(const std::string& grid_layout, unsigned distance_from_source, unsigned distance_from_goal);
	explicit PuzzleNode(const std::string& grid_layout, unsigned distance_from_source, unsigned distance_from_goal, PuzzleNode* parent);

	bool operator == (const PuzzleNode& puzzle_node) const;
	bool operator != (const PuzzleNode& puzzle_node) const;
	bool operator > (const PuzzleNode& puzzle_node) const;

	bool is_unique(std::vector<PuzzleNode>& visited_nodes) const;
	std::vector<PuzzleNode> generate_successors(const PuzzleNode& goal_node) const;

private:
	unsigned calculate_heuristic(const PuzzleNode& goal_node) const;
};

#endif