#include "AStarAlgo.h"


#include <algorithm>
#include <iostream>
#include <limits>
#define inf std::numeric_limits<int>::max()


Node::Node(int x, int y) :
	position({ x,y }), g(0), h(0), f(0), parent(nullptr),
	state(UNCHECK)
{}

Node::~Node()
{
}


float Node::GetDistance(Node* from)
{
	Vec2 newPos = {};
	newPos.x = from->position.x - position.x;
	newPos.y = from->position.y - position.y;

	return std::abs(newPos.x) + std::abs(newPos.y);
}

float Node::GetNeighbourDistance(Node* Neighbour)
{
	if (Neighbour == nullptr)
		return inf;

	if (position.x == Neighbour->position.x || position.y == Neighbour->position.y)
		return 1.0f;
	return 1.4f;
}



std::vector<Node*> AStarAlgo::GetChildren(Node* parent)
{
	std::vector<Node*> children = {};
	int offsetX = -1;
	int offsetY = -1;

	for (int i = 0; i < 9; i++)
	{
		offsetX = (i % 3) - 1;
		offsetY = (i / 3) - 1;
		if ((offsetX == 0 && offsetY == 0) || (offsetX != 0 && offsetY != 0))
			continue;
		if ((parent->position.x + offsetX) < 0 || (parent->position.x + offsetX) > m_nodeGrid[0].size() - 1)
			continue;
		if ((parent->position.y + offsetY) < 0 || (parent->position.y + offsetY) > m_nodeGrid.size() - 1)
			continue;
		if (m_nodeGrid[parent->position.y + offsetY][parent->position.x + offsetX]->value == '#')
			continue;
		children.push_back(m_nodeGrid[parent->position.y + offsetY][parent->position.x + offsetX]);
	}
	return children;
}


AStarAlgo::AStarResult AStarAlgo::RunBackPath(Node* endNode, int steps)
{
	AStarResult res = {};
	res.pathLenght = endNode->g;
	res.calculSteps = steps;
	res.pathStep = 0;
	res.nodeSteps.push_front(endNode);
	Node* nextNode = endNode;
	while (nextNode->parent != nullptr)
	{
		nextNode = nextNode->parent;
		res.nodeSteps.push_front(nextNode);
		res.pathStep++;
	}
	return res;
}


void AStarAlgo::CreateGridFrom(std::vector<std::vector<char>> grid)
{
	m_nodeGrid = std::vector<std::vector<Node*>>(grid.size());
	for (int row = 0; row < grid.size();row++)
	{
		m_nodeGrid[row] = std::vector<Node*>(grid[row].size(), nullptr);
		for (int col = 0; col < grid[row].size(); col++)
		{
			m_nodeGrid[row][col] = new Node(row, col);
			m_nodeGrid[row][col]->value = grid[row][col];

		}
	}

}

AStarAlgo::AStarResult AStarAlgo::FindCheaperPath(Vec2 fromVec, Vec2 toVec)
{
	Node* from = m_nodeGrid[fromVec.x][fromVec.y];
	Node* to = m_nodeGrid[toVec.x][toVec.y];
	AStarResult result = {};

	std::list<Node*> openNodes = {};
	std::list<Node*> closedNode = {};

	from->g = 0;
	from->h = from->GetDistance(to);
	from->f = from->g + from->h;

	Node* currentNode = nullptr;
	openNodes.push_back(from);
	int steps = -1;

	while (!openNodes.empty())
	{
		currentNode = openNodes.front();
		for (Node* open : openNodes)
		{
			if (open->f < currentNode->f)
				currentNode = open;
		}
		openNodes.remove(currentNode);
		closedNode.push_back(currentNode);
		steps++;
		if (( currentNode->position.x == to->position.x) && (currentNode->position.y == to->position.y))
		{
			result = RunBackPath(currentNode, steps);
			break;
		}

		std::vector<Node*> children = GetChildren(currentNode);
		for (int i = 0; i < children.size(); i++)
		{
			if (children[i] == nullptr)
				continue;

			if (std::find(closedNode.begin(), closedNode.end(), children[i]) != closedNode.end())
				continue;

			if (children[i]->parent != nullptr && children[i]->g < (currentNode->g + currentNode->GetNeighbourDistance(children[i])))
				continue;

			children[i]->g = currentNode->g + currentNode->GetNeighbourDistance(children[i]);
			children[i]->h = children[i]->GetDistance(to);
			int roundUpF = (children[i]->g + children[i]->h) * 100.0f;
			children[i]->f = roundUpF / 100.0f;
			children[i]->parent = currentNode;

			int contLoop = false;
			for (Node* open : openNodes)
			{
				if (open == children[i])
				{
					contLoop = true;
					break;
				}
			}
			if (contLoop)
				continue;
			openNodes.push_back(children[i]);
		}
	}
	return result;
}
