#ifndef PUZZLE_H
#define PUZZLE_H

#include <array>

#include "PuzzleNode.h"

class Puzzle
{
public:
	Puzzle() = default;
	void read_initial_state(const std::string& file_name);
	PuzzleNode solve_puzzle();
	void write_output(const std::string& file_name);

private:
	const std::array<PuzzleNode, 2> m_goal_states = {PuzzleNode(" 12345678"), PuzzleNode("1238 4765")};
	PuzzleNode m_initial_state;
	PuzzleNode m_reachable_goal;

	// utility function
	void select_target_goal();
	std::vector<PuzzleNode> generate_successors(const PuzzleNode& puzzle_node) const;
};

#endif // !PUZZLE_H

