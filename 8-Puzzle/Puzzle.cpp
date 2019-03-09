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
	unsigned avg = 0;

}
