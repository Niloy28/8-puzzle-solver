#ifndef PUZZLE_H
#define PUZZLE_H

#include <vector>
#include <queue>
#include <array>
#include "PuzzleNode.h"

class Puzzle
{
public:
	Puzzle() = default;
	void read_initial_state(const std::string&);
	void write_output(const std::string&);

private:
	const std::array<std::string, 2> m_goal_states = {" 12345678", "1238 4765"};
	PuzzleNode m_initial_state;

	// utility function
	void select_target_goal();
};

#endif // !PUZZLE_H

