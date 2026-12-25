//
// Created by x3r1x on 11/6/26.
//

/*
17. Составить   программу  поиска  записи  с  включением  в
сильно ветвящемся  Б-дереве  порядка N.  Б-дерево  хранится  и
обрабатывается в оперативной памяти (11).

Автор: Рыжов Глеб Игоревич

Среда выполнения: CLion, g++

Источники:
1. Презентация Владимира Ивановича Галочкина - https://docs.google.com/presentation/d/1WiMcvppZJRUCe5DjHGop0opBWgklxx6g/edit?slide=id.p1#slide=id.p1
*/

#include <iostream>
#include <vector>

using namespace std;

constexpr int ADD_TO_TREE = 1;
constexpr int PRINT_TREE = 2;
constexpr int EXIT = 3;

struct Node
{
	vector<int> keys;
	vector<Node*> children;
	bool isLeaf;
};

static Node* CreateNode(const bool isLeaf)
{
	const auto node = new Node;
	node->isLeaf = isLeaf;

	return node;
}

static int BinaryFindPositionInNode(const Node* node, const int key)
{
	int left = 0;
	int right = node->keys.size();

	while (left < right)
	{
		int middle = left + (right - left) / 2;

		if (node->keys[middle] < key)
		{
			left = middle + 1;
		}
		else
		{
			right = middle;
		}
	}

	return left;
}

static void SplitNodeChild(Node* parent, const int index)
{
	Node* child = parent->children[index];
	const int middleIndex = child->keys.size() / 2;
	const int middleKey = child->keys[middleIndex];

	Node* rightNode = CreateNode(child->isLeaf);

	for (int i = middleIndex + 1; i < child->keys.size(); i++)
	{
		rightNode->keys.push_back(child->keys[i]);
	}

	child->keys.resize(middleIndex);

	if (!child->isLeaf)
	{
		for (int i = middleIndex + 1; i < child->children.size(); i++)
		{
			rightNode->children.push_back(child->children[i]);
		}

		child->children.resize(middleIndex + 1);
	}

	parent->keys.insert(parent->keys.begin() + index, middleKey);
	parent->children.insert(parent->children.begin() + index + 1, rightNode);
}

static bool SearchAndInsertNode(Node* node, const int key, const int N)
{
	int position = BinaryFindPositionInNode(node, key);

	if (position < node->keys.size() && node->keys[position] == key)
	{
		return false;
	}

	if (node->isLeaf)
	{
		node->keys.insert(node->keys.begin() + position, key);

		return true;
	}

	bool inserted = SearchAndInsertNode(node->children[position], key, N);

	if (inserted && node->children[position]->keys.size() >= N)
	{
		SplitNodeChild(node, position);
	}

	return inserted;
}

static void InsertToTree(Node*& root, const int key, const int N)
{
	if (root == nullptr)
	{
		root = CreateNode(true);
	}

	bool inserted = SearchAndInsertNode(root, key, N);

	if (!inserted)
	{
		cout << "Ключ уже есть!" << endl;
	}

	if (root->keys.size() >= N)
	{
		Node* newRoot = CreateNode(false);

		newRoot->children.push_back(root);

		SplitNodeChild(newRoot, 0);

		root = newRoot;
	}
}

void PrintTree(const Node* node, int depth)
{
	if (node == nullptr)
	{
		return;
	}

	for (int i = 0; i < depth; ++i)
	{
		cout << "	";
	}

	cout << "[ ";

	for (int key : node->keys)
	{
		cout << key << " ";
	}

	cout << "]" << endl;

	for (const Node* child : node->children)
	{
		PrintTree(child, depth + 1);
	}
}

static void DestroyTree(const Node* node)
{
	if (node == nullptr)
	{
		return;
	}

	for (auto i : node->children)
	{
		DestroyTree(i);
	}

	delete node;
}

void PrintInfo()
{
	cout << "1. Поиск со вставкой" << endl;
	cout << "2. Вывод дерева" << endl;
	cout << "3. Выход" << endl;
}

int main()
{
	int N;

	cout << "Введите порядок Б-дерева" << endl;
	cin >> N;

	if (N <= 2)
	{
		cout << "Неверный порядок!" << endl;
		return 1;
	}

	Node* root = nullptr;
	int answer = 0;

	while (answer != EXIT)
	{
		PrintInfo();

		cin >> answer;

		switch (answer)
		{
		case ADD_TO_TREE:
			cout << "Введите число" << endl;

			int key;
			cin >> key;

			InsertToTree(root, key, N);
			break;
		case PRINT_TREE:
			PrintTree(root, 0);
			break;
		default:;
		}
	}

	DestroyTree(root);
}
