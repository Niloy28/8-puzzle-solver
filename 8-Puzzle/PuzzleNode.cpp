#include "PuzzleNode.h"
#include <sstream>

PuzzleNode::PuzzleNode(const std::string& grid_layout)
{
	this->grid_layout = grid_layout;
}

bool PuzzleNode::operator == (const PuzzleNode& puzzle_node) const
{
	return this->grid_layout == puzzle_node.grid_layout;
}

bool PuzzleNode::operator != (const PuzzleNode& puzzle_node) const
{
	return this->grid_layout != grid_layout;
}

bool PuzzleNode::operator > (const PuzzleNode& puzzle_node) const
{
	return (this->distance_from_goal + this->distance_from_source) > (puzzle_node.distance_from_goal + puzzle_node.distance_from_source);
}

void PuzzleNode::append(const std::string& cs)
{
	std::stringstream ss;
	ss.str(cs);

	char ch;
	while(ss) {
		ss >> ch;
		grid_layout.push_back(ch);
	}
}

unsigned PuzzleNode::calculate_heuristic(const std::string& goal_state)
{
	return 0;
}

