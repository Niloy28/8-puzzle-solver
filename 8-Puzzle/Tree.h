#ifndef TREE_H
#define TREE_H

#include <vector>

#include "PuzzleNode.h"

class Tree {
public:
	Tree() = default;
	void read_file(std::fstream&);
	PuzzleNode& return_root();
	std::string search_by_depth() const;
	std::string search_by_breadth() const;

protected:
	// member variables
	static const char reference_id = 'A';
	PuzzleNode m_root;
	unsigned m_no_of_nodes = 0;
	char m_source_id = '\0', m_destination_id = '\0';

	// utility functions
	static void extract_data(std::stringstream&, std::vector<PuzzleNode>&);
	static void link_nodes(PuzzleNode& parent, std::vector<PuzzleNode>&);
};

#endif
