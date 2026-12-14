#pragma once

#include <string>
#include <list>
#include <vector>

struct Vec2
{
	int x;
	int y;
};

struct Node
{
	enum NodeState
	{
		OPEN,
		CLOSE,
		UNCHECK,
		CHECKED,
		START,
		END,
	};

	Node(int x, int y);
	~Node();

	float GetDistance(Node* from);
	float GetNeighbourDistance(Node* Neighbour);

	Vec2 position;
	NodeState state;
	Node* parent;

	// AStar Var
	float g, h, f;

	char value;
};


class AStarAlgo
{
public:

	struct AStarResult
	{
		float pathLenght = 0.0f;
		int pathStep = 0;
		int calculSteps = 0;
		std::list<Node*> nodeSteps = {};
	};
	void CreateGridFrom(std::vector<std::vector<char>> grid);

	AStarResult FindCheaperPath(Vec2 from, Vec2 to);

private:
	std::vector<Node*> GetChildren(Node* parent);

	AStarResult RunBackPath(Node* endNode, int steps);
private:
	std::list<Node*> m_openNodes;
	std::list<Node*> m_closedNode;
	std::vector<std::vector<Node*>> m_nodeGrid;
};