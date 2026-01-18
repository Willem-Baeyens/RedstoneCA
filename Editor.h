#pragma once
#include "CAutomaton.h"
class Editor
{
public:
	Editor() = default;
	Editor(CAutomaton* automaton);
	void Render();
	void SetHotbarSelected(CellState cellState);

private:
	void HotbarElement(CellState cellState);
	CellState m_HotbarSelected{ CellState::none };
	CAutomaton* m_Automaton;
};

