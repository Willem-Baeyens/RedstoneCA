#include "Editor.h"
#include "imgui.h"
#include <iostream>

Editor::Editor(CAutomaton* automaton):
	m_Automaton{automaton}
{
}

void Editor::Render()
{
	const int hotbarWidth = 630;
	const int hotbarHeight = 74;

	auto windowSize = ImGui::GetMainViewport()->Size;

	ImGui::SetNextWindowPos(ImVec2(windowSize.x / 2 - hotbarWidth / 2, windowSize.y - hotbarHeight));
	ImGui::SetNextWindowSize(ImVec2(hotbarWidth, hotbarHeight));
	ImGui::Begin("Hotbar", 0, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
	
	HotbarElement(CellState::redstoneOff);
	HotbarElement(CellState::leverOff);
	HotbarElement(CellState::lampOff);
	HotbarElement(CellState::block);
	HotbarElement(CellState::torchLeftOn);
	HotbarElement(CellState::torchRightOn);
	HotbarElement(CellState::torchUpOn);
	HotbarElement(CellState::torchDownOn);
	HotbarElement(CellState::repeaterLeftOff);
	HotbarElement(CellState::repeaterUpOff);
	HotbarElement(CellState::repeaterRightOff);
	HotbarElement(CellState::repeaterDownOff);
	HotbarElement(CellState::torchOn);



	ImGui::End();
}



void Editor::HotbarElement(CellState cellState)
{
	bool isSelected = m_HotbarSelected == cellState;
	if (isSelected)
	{
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 5.f);
		ImGui::PushStyleColor(ImGuiCol_Border, (ImVec4)ImColor::HSV(0, 0.6f, 0.6f));
	}
	ImGui::PushID(static_cast<int>(cellState));
	if (ImGui::ImageButton("", static_cast<ImTextureID>(cellState) + 1, ImVec2{ 32,32 }))
	{
		SetHotbarSelected(cellState);
	}
	if (isSelected)
	{
		ImGui::PopStyleVar();
		ImGui::PopStyleColor();
	}
	ImGui::SameLine();
	ImGui::PopID();
}

void Editor::SetHotbarSelected(CellState cellState)
{
	if (m_HotbarSelected == cellState) m_HotbarSelected = CellState::none;//
	else m_HotbarSelected = cellState;
	m_Automaton->SetPaintCellState(m_HotbarSelected);
}
