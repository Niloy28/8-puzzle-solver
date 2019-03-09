#include "Puzzle.h"
#include <fstream>
#include <sstream>

void Puzzle::read_initial_state(const std::string& file_name)
{
	std::fstream fs;
	fs.open(file_name, std::ios::in);

	std::string temp;
	std::string grid_layout;

	fs >> std::noskipws;
	while(std::getline(fs, temp)) {
		m_initial_state.grid_layout += temp;
	}
	this->select_target_goal();
}

void Puzzle::write_output(const std::string& file_name)
{
	std::fstream fs;

	fs.open(file_name, std::ios::out);
	
}

void Puzzle::select_target_goal()
{
	unsigned tile_count = 0;

	for(size_t i = 0; i != m_initial_state.grid_layout.size(); ++i) {
		if(m_initial_state.grid_layout[i] == ' ') continue;

		for(size_t j = i + 1; j != m_initial_state.grid_layout.size(); ++j) {
			if(m_initial_state.grid_layout[i] - '0' < m_initial_state.grid_layout[j] - '0')
				++tile_count;
		}
	}

	if(tile_count % 2) m_reachable_goal = m_goal_states[1];
	else m_reachable_goal = m_goal_states[0];
}
