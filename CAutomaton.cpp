#include "CAutomaton.h"
#include "utility"
#include "TextureManager.h"
#include <cassert>
#include "imgui.h"
#include "fstream"


CAutomaton::~CAutomaton()
{
	delete[] m_Grid1;
	delete[] m_Grid2;
}

void CAutomaton::InitTextures()
{
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone1.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone2.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone3.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone4.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone5.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone6.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone7.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone8.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone9.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone10.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone11.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone12.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone13.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone14.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstone15.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/redstoneOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/leverOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/leverOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/lampOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/lampOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchLeftOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchLeftOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchUpOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchUpOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchRightOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchRightOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchDownOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/torchDownOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/block.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/weaklyPoweredBlock.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/stronglyPoweredBlock.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterLeftOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterLeftOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterUpOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterUpOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterRightOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterRightOff.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterDownOn.png", m_Renderer));
	m_Textures.push_back(TextureManager::LoadTexture("assets/images/repeaterDownOff.png", m_Renderer));
}

CAutomaton& CAutomaton::operator=(CAutomaton&& other) noexcept
{
	std::swap(m_Grid1, other.m_Grid1);
	std::swap(m_Grid2, other.m_Grid2);
	std::swap(m_Renderer, other.m_Renderer);
	std::swap(m_CurrentGrid, other.m_CurrentGrid);
	std::swap(m_BufferGrid, other.m_BufferGrid);
	std::swap(m_Textures, other.m_Textures);
	std::swap(m_RenderOffsetX, other.m_RenderOffsetX);
	std::swap(m_RenderOffsetY, other.m_RenderOffsetY);
	std::swap(m_Indices, other.m_Indices);

	return *this;
}

CAutomaton::CAutomaton(SDL_Renderer* renderer):
m_Renderer{renderer},m_RenderOffsetX{ SCREENWIDTH / 2 - CELLSIZE * GRIDWIDTH / 2 },m_RenderOffsetY{ SCREENHEIGHT / 2 - CELLSIZE * GRIDHEIGHT / 2 }
{
	InitTextures();
	SetupRedstone();
}

void CAutomaton::SetupRedstone()
{
	for (int i{}; i < GRIDSIZE; ++i)
	{
		m_BufferGrid[i] = m_CurrentGrid[i] = CellState::none;
	}

	Schematic SaveFile("assets/Schematics/SaveFile.txt");
	
	PlaceSchematic(0,0, SaveFile);
}


void CAutomaton::Update()
{
	for (int index : m_Indices)
	{
		UpdateCellAtIndex(index);
	}

	std::swap(m_BufferGrid, m_CurrentGrid);
}


void CAutomaton::PlaceSchematic(int x, int y, Schematic schematic)
{
	for (int index{}; index < schematic.AmountOfCells(); ++index)
	{
		CellAndPosition cellAndPosition = schematic[index];
		SetCell(x + cellAndPosition.x, y +cellAndPosition.y, cellAndPosition.cellState);
	}
}

void CAutomaton::SetCell(int x, int y, CellState state)
{
	SetCellState(x + y * GRIDWIDTH, state);
}

void CAutomaton::Render()
{
	if (m_IsRenderingGridLines)
	{
		RenderLines();
	}
	RenderCells();
}

void CAutomaton::MouseDown(SDL_Event event)
{
	if (event.button.button == SDL_BUTTON_RIGHT)
	{
		m_IsPanning = true;
	}

	if (m_IsEditorMode and event.button.button == SDL_BUTTON_LEFT)
	{
		m_IsPainting = true;
	}
}

void CAutomaton::MouseUp(SDL_Event event)
{
	if(event.button.button == SDL_BUTTON_LEFT)
	{
		int x = static_cast<int>(event.button.x / m_RenderScale - m_RenderOffsetX) / 32;
		int y = static_cast<int>(event.button.y / m_RenderScale - m_RenderOffsetY) / 32;
		int cellId = ( x + y * GRIDWIDTH);

		if (m_IsEditorMode)
		{
			m_IsPainting = false;
			SetCell(x, y,m_PaintCellState);
		}
		else
		{
			SwitchLever(cellId);
		}
	}

	if (event.button.button == SDL_BUTTON_RIGHT)
	{
		m_IsPanning = false;
	}

}

void CAutomaton::MouseMotion(SDL_Event event)
{
	if (m_IsPainting)
	{
		int x = static_cast<int>(event.button.x / m_RenderScale - m_RenderOffsetX) / 32;
		int y = static_cast<int>(event.button.y / m_RenderScale - m_RenderOffsetY) / 32;
		SetCell(x, y, m_PaintCellState);
	}

	if (!m_IsPanning) return;
	m_RenderOffsetX += event.motion.xrel / m_RenderScale;
	m_RenderOffsetY += event.motion.yrel / m_RenderScale;
}

void CAutomaton::MouseWheel(SDL_Event event)
{
	float oldScale = m_RenderScale;
	while (event.wheel.y < 0 and m_RenderScale > 0.2)
	{
		m_RenderScale -= 0.125f;
		event.wheel.y += 1;
	}

	while (event.wheel.y > 0 and m_RenderScale < 3)
	{
		m_RenderScale += 0.125f;
		event.wheel.y -= 1;
	}


	auto diffWidth = SCREENWIDTH / m_RenderScale - SCREENWIDTH / oldScale;//if > 0 -> zooming out
	auto diffHeight = SCREENHEIGHT / m_RenderScale - SCREENHEIGHT / oldScale;

	m_RenderOffsetX += diffWidth * (static_cast<float>(event.wheel.mouseX)/SCREENWIDTH);
	m_RenderOffsetY += diffHeight * (static_cast<float>(event.wheel.mouseY)/SCREENHEIGHT);

	std::cout << "Render scale:" << m_RenderScale << "\n";

	SDL_RenderSetScale(m_Renderer, m_RenderScale, m_RenderScale);
}

void CAutomaton::SwitchLever(int cellId)
{
	switch (m_CurrentGrid[cellId])
	{
	case CellState::leverOn:
		m_CurrentGrid[cellId] = CellState::leverOff;
		break;
	case CellState::leverOff:
		m_CurrentGrid[cellId] = CellState::leverOn;
		break;
	default:
		std::cout << "Cell does not contain lever\n";
	}
}

void CAutomaton::ToggleRenderGridLines()
{
	m_IsRenderingGridLines = !m_IsRenderingGridLines;
}

void CAutomaton::SetEditorMode(bool isEditorMode)
{
	m_IsEditorMode = isEditorMode;
	m_IsPainting = false;
}

void CAutomaton::SetPaintCellState(CellState cellState)
{
	m_PaintCellState = cellState;
	m_IsPainting = false;
}

void CAutomaton::SetCellState(int cellId, CellState state)
{
	CellState oldState = m_CurrentGrid[cellId];
	m_CurrentGrid[cellId] = state;
	if (oldState == CellState::none and state != CellState::none)
	{
		m_Indices.push_back(cellId);
	}
	if (state == CellState::none and oldState != CellState::none)
	{
		m_Indices.erase(std::remove(m_Indices.begin(), m_Indices.end(), cellId), m_Indices.end());
	}
	m_BufferGrid[cellId] = m_CurrentGrid[cellId] = state;
}

void CAutomaton::SaveGridToFile()
{
	Schematic entireGrid{};
	SaveGridIntoSchematic(entireGrid);
	entireGrid.SaveToFile("SaveFile.txt");
}

void CAutomaton::SaveGridIntoSchematic(Schematic& schematic)
{
	for (int i{}; i < GRIDSIZE; ++i)
	{
		if (m_CurrentGrid[i] == CellState::none) continue;
		schematic.AddCellAndPosition(CellAndPosition{ i % GRIDWIDTH,i / GRIDWIDTH,m_CurrentGrid[i] });
	}
}

void CAutomaton::RenderLines()
{
	SDL_SetRenderDrawColor(m_Renderer, 220, 220, 220, 20);

	for (int x{ static_cast<int>(m_RenderOffsetX ) }; x <= CELLSIZE*GRIDWIDTH+m_RenderOffsetX; x += CELLSIZE)
	{
		SDL_RenderDrawLine(m_Renderer, x, static_cast<int>(m_RenderOffsetY), x, GRIDHEIGHT*CELLSIZE+static_cast<int>(m_RenderOffsetY));//vertical lines
	}

	for (int y{ static_cast<int>(m_RenderOffsetY) }; y <= CELLSIZE *GRIDHEIGHT + m_RenderOffsetY ; y += CELLSIZE)
	{
		SDL_RenderDrawLine(m_Renderer, static_cast<int>(m_RenderOffsetX), y, GRIDWIDTH * CELLSIZE+static_cast<int>(m_RenderOffsetX), y);//horizontal lines
	}
}

void CAutomaton::RenderCells()
{
	SDL_Rect dstRect{ 0,0,32,32 };
	SDL_Rect srcRect{ };
	for (int i{ 0 }; i < GRIDSIZE; ++i)
	{
		CellState cellState = m_CurrentGrid[i];
		if (cellState == CellState::none) continue;
		dstRect.x = CELLSIZE * (i % GRIDWIDTH) + static_cast<int>(m_RenderOffsetX);
		dstRect.y = CELLSIZE * (i / GRIDWIDTH) + static_cast<int>(m_RenderOffsetY) ;


		srcRect = { 0,0,32,32 };
		dstRect.h = 32;
		dstRect.w = 32;

		SDL_RenderCopy(m_Renderer, m_Textures[static_cast<int>(cellState)],0, &dstRect);
	}
}

void CAutomaton::UpdateCellAtIndex(int i)
{
	Neighborhood neighborhood{};

	neighborhood.left = m_CurrentGrid[i - 1];
	neighborhood.up = m_CurrentGrid[i - GRIDWIDTH];
	neighborhood.center = m_CurrentGrid[i];
	neighborhood.right = m_CurrentGrid[i + 1];
	neighborhood.down = m_CurrentGrid[i + GRIDWIDTH];
	neighborhood.upLeft = m_CurrentGrid[i - 1 - GRIDWIDTH];
	neighborhood.upRight = m_CurrentGrid[i + 1 - GRIDWIDTH];
	neighborhood.downRight = m_CurrentGrid[i + GRIDWIDTH + 1];
	neighborhood.downLeft = m_CurrentGrid[i + GRIDWIDTH - 1];
	neighborhood.outerLeft = m_CurrentGrid[i - 2];
	neighborhood.outerUp = m_CurrentGrid[i - GRIDWIDTH * 2];
	neighborhood.outerRight = m_CurrentGrid[i + 2];
	neighborhood.outerDown = m_CurrentGrid[i + GRIDWIDTH * 2];

	m_BufferGrid[i] = UpdateCell(neighborhood);
}

bool IsIncomingSignal(CellState center, CellState adjacent1, CellState adjacent2, CellState adjacent3)
{
	if (center == CellState::redstone15)
	{
		return true;
	}

	int signalStrength = static_cast<int>(center);

	if (adjacent1 == static_cast<CellState>(signalStrength + 1)) return true;
	if (adjacent2 == static_cast<CellState>(signalStrength + 1)) return true;
	if (adjacent3 == static_cast<CellState>(signalStrength + 1)) return true;
	return false;
}

bool HasAdjacentSource(const Neighborhood& neighborhood)
{
	return IsSource(neighborhood.left) or IsSource(neighborhood.up) or IsSource(neighborhood.right) or IsSource(neighborhood.down) or ActiveRepeaterPointing(neighborhood);
}

bool ActiveRepeaterPointing(const Neighborhood& neighborhood)
{
	return neighborhood.left == CellState::repeaterRightOn or neighborhood.up == CellState::repeaterDownOn or neighborhood.right == CellState::repeaterLeftOn or neighborhood.down == CellState::repeaterUpOn;
}

bool IsSource(CellState cell)
{
	return cell == CellState::leverOn or cell == CellState::torchOn or cell == CellState::torchLeftOn or cell == CellState::torchUpOn or cell == CellState::torchRightOn or cell == CellState::torchDownOn or cell == CellState::stronglyPoweredBlock;
}

CellState UpdateCell(const Neighborhood& neighborhood)
{	
	switch (neighborhood.center)
	{
	case CellState::redstone1:
	case CellState::redstone2:
	case CellState::redstone3:
	case CellState::redstone4:
	case CellState::redstone5:
	case CellState::redstone6:
	case CellState::redstone7:
	case CellState::redstone8:
	case CellState::redstone9:
	case CellState::redstone10:
	case CellState::redstone11:
	case CellState::redstone12:
	case CellState::redstone13:
	case CellState::redstone14:
	{


		if (HasAdjacentSource(neighborhood))
		{
			return CellState::redstone15;
		}

		CellState incomingSignal = static_cast<CellState>(static_cast<int>(neighborhood.center) + 1);
		if (!(neighborhood.left == incomingSignal or neighborhood.up == incomingSignal or neighborhood.right == incomingSignal or neighborhood.down == incomingSignal))
		{
			return CellState::redstoneOff;
		}

		CellState highestAdjacentSignal = HighestAdjacentSignal(neighborhood);
		if (highestAdjacentSignal == CellState::redstoneOff)
		{
			return neighborhood.center;
		}
		if (highestAdjacentSignal == CellState::redstone1)
		{
			return CellState::redstoneOff;
		}
		else
		{
			return static_cast<CellState>(static_cast<int>(highestAdjacentSignal) - 1);
		}
		break;
	}
	case CellState::redstone15:
		if (!(HasAdjacentSource(neighborhood)))
		{
			CellState highestAdjacentSignal = HighestAdjacentSignal(neighborhood);
			if (highestAdjacentSignal == CellState::redstoneOff or highestAdjacentSignal == CellState::redstone1)
			{
				return CellState::redstoneOff;
			}
			else
			{
				return static_cast<CellState>(static_cast<int>(highestAdjacentSignal) - 1);
			}
		}
		break;

	case CellState::redstoneOff:
		if(HasAdjacentSource(neighborhood))
		{
			return CellState::redstone15;
		}


		if (neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15)
		{
			CellState highestAdjacentSignal = HighestAdjacentSignal(neighborhood);
			if (highestAdjacentSignal == CellState::redstone1 or highestAdjacentSignal == CellState::redstoneOff)
			{
				return CellState::redstoneOff;
			}
			else
			{
				return static_cast<CellState>(static_cast<int>(highestAdjacentSignal)-1);
			}
		}
		break;
	case CellState::lampOff:
		if (HasAdjacentSource(neighborhood))
		{
			return CellState::lampOn;
		}

		if (neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15)
		{
			return CellState::lampOn;
		}
		break;
	case CellState::lampOn:
		if (!(HasAdjacentSource(neighborhood))
			and !(neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15))
		{
			return CellState::lampOff;
		}
		break;
	case CellState::block:
		if (neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15)
		{
			return CellState::weaklyPoweredBlock;
		}
		if (ActiveRepeaterPointing(neighborhood))
		{
			return CellState::stronglyPoweredBlock;
		}
		break;
	case CellState::weaklyPoweredBlock:
		if (ActiveRepeaterPointing(neighborhood)) return CellState::stronglyPoweredBlock;
		if (!(neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15))
		{
			return CellState::block;
		}
		break;
	case CellState::stronglyPoweredBlock:
		if (!ActiveRepeaterPointing(neighborhood))
		{
			if (neighborhood.left <= CellState::redstone15 or neighborhood.up <= CellState::redstone15 or neighborhood.right <= CellState::redstone15 or neighborhood.down <= CellState::redstone15)
			{
				return CellState::weaklyPoweredBlock;
			}
			return CellState::block;
		}

		break;
	case CellState::torchOn:
		break;
	case CellState::torchOff:
		break;
	case CellState::torchLeftOn:
		if (neighborhood.right == CellState::weaklyPoweredBlock or neighborhood.right == CellState::stronglyPoweredBlock)
		{
			return CellState::torchLeftOff;
		}
		break;
	case CellState::torchLeftOff:
		if (neighborhood.right == CellState::block)
		{
			return CellState::torchLeftOn;
		}
		break;
	case CellState::torchUpOn:
		if (neighborhood.down == CellState::weaklyPoweredBlock or neighborhood.down == CellState::stronglyPoweredBlock)
		{
			return CellState::torchUpOff;
		}
		break;
	case CellState::torchUpOff:
		if (neighborhood.down == CellState::block)
		{
			return CellState::torchUpOn;
		}
		break;
	case CellState::torchRightOn:
		if (neighborhood.left == CellState::weaklyPoweredBlock or neighborhood.left == CellState::stronglyPoweredBlock)
		{
			return CellState::torchRightOff;
		}
		break;
	case CellState::torchRightOff:
		if (neighborhood.left == CellState::block)
		{
			return CellState::torchRightOn;
		}
		break;
	case CellState::torchDownOn:
		if (neighborhood.up == CellState::weaklyPoweredBlock or neighborhood.up == CellState::stronglyPoweredBlock)
		{
			return CellState::torchDownOff;
		}
		break;
	case CellState::torchDownOff:
		if (neighborhood.up == CellState::block)
		{
			return CellState::torchDownOn;
		}
		break;
	case CellState::repeaterDownOff:
		if (IsSource(neighborhood.up) or neighborhood.up <= CellState::redstone15 or neighborhood.up == CellState::repeaterDownOn)
		{
			return CellState::repeaterDownOn;
		}
		break;
	case CellState::repeaterDownOn:
		if (!(IsSource(neighborhood.up) or neighborhood.up <= CellState::redstone15 or neighborhood.up == CellState::repeaterDownOn))
		{
			return CellState::repeaterDownOff;
		}
		break;
	case CellState::repeaterLeftOff:
		if (IsSource(neighborhood.right) or neighborhood.right <= CellState::redstone15 or neighborhood.right == CellState::repeaterLeftOn)
		{
			return CellState::repeaterLeftOn;
		}
		break;
	case CellState::repeaterLeftOn:
		if (!(IsSource(neighborhood.right) or neighborhood.right <= CellState::redstone15 or neighborhood.right == CellState::repeaterLeftOn))
		{
			return CellState::repeaterLeftOff;
		}
		break;
	case CellState::repeaterUpOff:
		if (IsSource(neighborhood.down) or neighborhood.down <= CellState::redstone15 or neighborhood.down == CellState::repeaterUpOn)
		{
			return CellState::repeaterUpOn;
		}
		break;
	case CellState::repeaterUpOn:
		if (!(IsSource(neighborhood.down) or neighborhood.down <= CellState::redstone15 or neighborhood.down == CellState::repeaterUpOn))
		{
			return CellState::repeaterUpOff;
		}
		break;
	case CellState::repeaterRightOff:
		if (IsSource(neighborhood.left) or neighborhood.left <= CellState::redstone15 or neighborhood.left == CellState::repeaterRightOn)
		{
			return CellState::repeaterRightOn;
		}
		break;
	case CellState::repeaterRightOn:
		if (!(IsSource(neighborhood.left) or neighborhood.left <= CellState::redstone15 or neighborhood.left == CellState::repeaterRightOn))
		{
			return CellState::repeaterRightOff;
		}
		break;
	}

	
	return neighborhood.center;
}

CellState HighestAdjacentSignal(const Neighborhood& neighborhood)
{
	std::vector<CellState> adjacentSignals{};
	if (neighborhood.left <= CellState::redstone15)
	{
		if (IsIncomingSignal(neighborhood.left, neighborhood.upLeft, neighborhood.outerLeft, neighborhood.downLeft)) adjacentSignals.push_back(neighborhood.left);
	}
	if (neighborhood.up <= CellState::redstone15)
	{
		if (IsIncomingSignal(neighborhood.up, neighborhood.upLeft, neighborhood.outerUp, neighborhood.upRight)) adjacentSignals.push_back(neighborhood.up);
	}
	if (neighborhood.right <= CellState::redstone15)
	{
		if (IsIncomingSignal(neighborhood.right, neighborhood.upRight, neighborhood.outerRight, neighborhood.downRight))adjacentSignals.push_back(neighborhood.right);
	}
	if (neighborhood.down <= CellState::redstone15)
	{
		if (IsIncomingSignal(neighborhood.down, neighborhood.downRight, neighborhood.outerDown, neighborhood.downLeft)) adjacentSignals.push_back(neighborhood.down);
	}

	if (adjacentSignals.empty())
	{
		return CellState::redstoneOff;
	}

	CellState maxSignal = *std::max_element(adjacentSignals.cbegin(), adjacentSignals.cend());
	return maxSignal;
}

Schematic::Schematic(const std::string& filepath)
{
	std::ifstream file(filepath);
	std::string line;
	while (std::getline(file, line))
	{
		//std::cout << line << "\n";
		auto xPos = line.find('.');
		int x = std::stoi(line.substr(0, xPos));
		auto yPos = line.find('.', xPos+1);
		int y = std::stoi(line.substr(xPos+1, yPos-xPos-1));
		CellState state = static_cast<CellState>(std::stoi(line.substr(yPos+1)));
		m_CellAndPositions.push_back(CellAndPosition{x,y,state});
	}
}

CellAndPosition Schematic::operator[](int index) const
{
	return m_CellAndPositions[index];
}

size_t Schematic::AmountOfCells() const
{
	return m_CellAndPositions.size();
}

void Schematic::AddCellAndPosition(CellAndPosition cellAndPosition)
{
	m_CellAndPositions.push_back(cellAndPosition);
}

void Schematic::AddCellAndPosition(int x, int y, CellState cellState)
{
	AddCellAndPosition(CellAndPosition{ x,y,cellState });
}

void Schematic::SaveToFile(const std::string& filename)
{
	std::ofstream file("assets/Schematics/" + filename);
	for (int i{}; i < m_CellAndPositions.size(); ++i)
	{
		
		file << m_CellAndPositions[i].x << "." << m_CellAndPositions[i].y << "." << static_cast<int>(m_CellAndPositions[i].cellState) << "\n";
	}
}

