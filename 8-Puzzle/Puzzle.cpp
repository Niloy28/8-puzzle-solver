#include <fstream>

#include <vector>
#include <queue>

#include <functional>
#include <algorithm>
#include <iterator>

#include "Puzzle.h"

std::array<PuzzleNode, 2> Puzzle::m_goal_states = { PuzzleNode(" 12345678"), PuzzleNode("1238 4765") };

void Puzzle::read_initial_state(const std::string& file_name)
{
	std::fstream fs;
	fs.open(file_name, std::ios::in);

	std::string temp;
	std::string grid_layout;

	fs >> std::noskipws;
	while (std::getline(fs, temp)) {
		m_initial_state.grid_layout += temp;
	}
	this->select_target_goal();
}

void Puzzle::solve_puzzle()
{
	std::priority_queue<PuzzleNode, std::vector<PuzzleNode>, std::greater<>> node_priority_queue;
	std::vector<PuzzleNode> visited_nodes;

	node_priority_queue.push(m_initial_state);
	while (!node_priority_queue.empty()) {
		PuzzleNode current_node = node_priority_queue.top();

		if (current_node == m_reachable_goal) {
			m_result_state = current_node;
			return;
		}

		node_priority_queue.pop();
		std::vector<PuzzleNode> successors = current_node.generate_successors(m_reachable_goal);

		for (auto& successor : successors) {
			if (successor.is_unique(visited_nodes)) {
				node_priority_queue.push(successor);
				visited_nodes.push_back(successor);
			}
		}
	}
}

void Puzzle::write_output(const std::string& file_name) const
{
	std::fstream fs;

	fs.open(file_name, std::ios::out);

	std::vector<PuzzleNode> path_nodes;
	PuzzleNode current_node = m_result_state;
	while (!current_node.parent_node.empty()) {
		path_nodes.push_back(current_node);
		current_node = current_node.parent_node[0];
	}
	path_nodes.push_back(m_initial_state);

	std::reverse(path_nodes.begin(), path_nodes.end());

	fs << "Number of steps required: " << path_nodes.size() << "\n";
	fs << "Steps: " << "\n\n";
	for (auto& node : path_nodes) {
		unsigned i = 0;
		while(i != node.grid_layout.size()) {
			std::string sub_string = node.grid_layout.substr(i,3);
			i += 3;

			fs << sub_string << std::endl;
		}
		fs << "\n";
		fs << " |\n"
		   << " ˅\n";
	}
}

void Puzzle::select_target_goal()
{
	unsigned tile_count = 0;

	for (size_t i = 0; i != m_initial_state.grid_layout.size(); ++i) {
		// skip calculation for empty space
		if (m_initial_state.grid_layout[i] == ' ') continue;

		// increment tile_count for each tile with a smaller weight than current tile
		for (size_t j = i + 1; j != m_initial_state.grid_layout.size(); ++j) {
			if (m_initial_state.grid_layout[i] - '0' < m_initial_state.grid_layout[j] - '0')
				++tile_count;
		}
	}

	/* if tile_count is odd, only possible goal is:
	 * 1 2 3
	 * 8   4
	 * 7 6 5
	 *
	 * if tile_count is even, only possible goal is:
	 *   1 2
	 * 3 4 5
	 * 6 7 8
	*/
	if (tile_count % 2) m_reachable_goal = m_goal_states[1];
	else m_reachable_goal = m_goal_states[0];
}
