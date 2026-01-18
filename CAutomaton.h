#pragma once
#include "SDL.h"
#include <vector>
#include <string>

enum class CellState : char
{
	redstone1,
	redstone2,
	redstone3,
	redstone4,
	redstone5,
	redstone6,
	redstone7,
	redstone8,
	redstone9,
	redstone10,
	redstone11,
	redstone12,
	redstone13,
	redstone14,
	redstone15,
	redstoneOff,
	leverOn,
	leverOff,
	lampOn,
	lampOff,
	torchOn,
	torchOff,
	torchLeftOn,
	torchLeftOff,
	torchUpOn,
	torchUpOff,
	torchRightOn,
	torchRightOff,
	torchDownOn,
	torchDownOff,
	block,
	weaklyPoweredBlock,
	stronglyPoweredBlock,
	repeaterLeftOn,
	repeaterLeftOff,
	repeaterUpOn,
	repeaterUpOff,
	repeaterRightOn,
	repeaterRightOff,
	repeaterDownOn,
	repeaterDownOff,
	none
};

struct Neighborhood {
public:
	CellState left{ CellState::none },
		up{ CellState::none },
		center{ CellState::none },
		right{ CellState::none },
		down{ CellState::none },
		upLeft{ CellState::none },
		upRight{ CellState::none },
		downRight{ CellState::none },
		downLeft{ CellState::none },
		outerLeft{ CellState::none },
		outerUp{ CellState::none },
		outerRight{ CellState::none },
		outerDown{ CellState::none };
};

struct CellAndPosition
{
	int x{ 0 }, y{ 0 };
	CellState cellState{ CellState::none };
};

class Schematic
{
public:
	Schematic() = default;
	Schematic(const std::string& filepath);
	CellAndPosition operator [](int index) const;
	size_t AmountOfCells() const;

	void AddCellAndPosition(CellAndPosition cellAndPosition);
	void AddCellAndPosition(int x, int y, CellState cellState);

	void SaveToFile(const std::string& filename);
private:
	std::vector<CellAndPosition> m_CellAndPositions{};
};

class CAutomaton
{
public:
	CAutomaton(const CAutomaton&) = delete;
	CAutomaton(CAutomaton&&) = delete;
	CAutomaton& operator=(const CAutomaton&) = delete;
	CAutomaton& operator=(CAutomaton&& other) noexcept;

	CAutomaton() = default;
	CAutomaton(SDL_Renderer* renderer);

	~CAutomaton();
	void InitTextures();
	void SetupRedstone();
	void Update();

	void PlaceSchematic(int x, int y,Schematic schematic);
	void SetCell(int x, int y, CellState state);

	void Render();

	void SwitchLever(int cellId);
	void ToggleRenderGridLines();
	void SetEditorMode(bool isEditorMode);
	void SetPaintCellState(CellState cellState);
	void SetCellState(int cellId, CellState state);

	void SaveGridToFile();
	void SaveGridIntoSchematic(Schematic& schematic);


	void MouseDown(SDL_Event event);
	void MouseUp(SDL_Event event);
	void MouseMotion(SDL_Event event);
	void MouseWheel(SDL_Event event);
private:
	void RenderLines();
	void RenderCells();

	void UpdateCellAtIndex(int i);

	static const int CELLSIZE = 32;
	static const int GRIDWIDTH = 600;
	static const int GRIDHEIGHT = 600;
	static const int GRIDSIZE = GRIDWIDTH * GRIDHEIGHT;
	CellState* m_Grid1 = new CellState[GRIDSIZE]{};
	CellState* m_Grid2 = new CellState[GRIDSIZE]{};
	CellState* m_CurrentGrid = m_Grid1;
	CellState* m_BufferGrid = m_Grid2;

	std::vector<int> m_Indices{};

	SDL_Renderer* m_Renderer{};
	float m_RenderOffsetX{0};
	float m_RenderOffsetY{0};
	float m_RenderScale{ 1 };

	std::vector<SDL_Texture*> m_Textures{};

	CellState m_PaintCellState = CellState::none;
	bool m_IsEditorMode{ false };
	bool m_IsPainting{ false };
	bool m_IsPanning{ false };
	bool m_IsRenderingGridLines{ false };
};

bool IsIncomingSignal(CellState center, CellState adjacent1, CellState adjacent2, CellState adjacent3);
bool HasAdjacentSource(const Neighborhood& neighborhood);
bool ActiveRepeaterPointing(const Neighborhood& neighborhood);
bool IsSource(CellState cell);
CellState UpdateCell(const Neighborhood& neighborhood);
CellState HighestAdjacentSignal(const Neighborhood& neighborhood);

