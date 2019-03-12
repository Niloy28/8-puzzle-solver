#include <iostream>

#include "Puzzle.h"

int main()
{
    Puzzle puzzle;

	puzzle.read_initial_state("test.txt");
	puzzle.solve_puzzle();

	return 0;
}
