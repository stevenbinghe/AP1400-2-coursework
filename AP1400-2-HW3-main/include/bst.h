#ifndef BST_H
#define BST_H
#include<iostream>
#include<functional>
#include<queue>

class BST
{
public:
	class Node;
	BST(std::initializer_list<int> il);
	BST(const BST& bst);
	BST(BST&& bst);
	~BST();
	Node*& get_root();
	void bfs(std::function<void(Node*& node)> func);
	size_t length() const;
	bool add_node(int value);
	Node** find_node(int value);
	Node** find_parrent(int value);
	Node** find_successor(int value);
	bool delete_node(int value);
	BST& operator++();
	BST operator++(int);
	friend std::ostream& operator<<(std::ostream& stream, const BST& bst);
	BST& operator=(const BST& bst);
	BST& operator=(BST&& bst);
	void swap(BST& bst);

private:
	Node* root;
};

class BST::Node
{
public:
	Node(int value, Node* left, Node* right);
	Node();
	Node(const Node& node);

	int value;
	Node* left;
	Node* right;
};
std::ostream& operator << (std::ostream& stream, const BST::Node& node);
bool operator > (const BST::Node& node, int num);
bool operator >= (const BST::Node& node, int num);
bool operator < (const BST::Node& node, int num);
bool operator <= (const BST::Node& node, int num);
bool operator == (const BST::Node& node, int num);
bool operator >(int num, const BST::Node& node);
bool operator >=(int num, const BST::Node& node);
bool operator <(int num, const BST::Node& node);
bool operator <=(int num, const BST::Node& node);
bool operator ==(int num, const BST::Node& node);
std::ostream& operator<<(std::ostream& stream, const BST& bst);
#endif //BST_H