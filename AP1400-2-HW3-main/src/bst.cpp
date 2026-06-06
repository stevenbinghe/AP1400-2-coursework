#include "bst.h"


BST::Node*& BST::get_root() 
{
	return root;
}

void BST::bfs(std::function<void(Node*& node)> func)
{
	if (root == nullptr)
		return;
	std::queue<Node*> q;
	q.push(root);
	while (not q.empty())
	{
		Node* cur = q.front();
		q.pop();
		func(cur);

		if (cur->left)
			q.push(cur->left);
		if (cur->right)
			q.push(cur->right);
	}
}

static size_t lengthhelper(BST::Node* root)
{
	if (root == nullptr)
		return 0;
	return 1 + lengthhelper(root->left) + lengthhelper(root->right);
}

size_t BST::length() const
{
	return lengthhelper(root);
}

static bool addhelper(BST::Node* node, int val)
{
	if (node->value == val)
		return false;
	if (node->value > val)
	{
		if (node->left == nullptr)
		{
			node->left = new BST::Node(val, nullptr, nullptr);
			return true;
		}
		return addhelper(node->left, val);
	}
	else
	{
		if (node->right == nullptr)
		{
			node->right = new BST::Node(val, nullptr, nullptr);
			return true;
		}
		return addhelper(node->right, val);
	}
}

bool BST::add_node(int value)
{
	return addhelper(root, value);
}

static BST::Node** findhelper(BST::Node** node, int value)
{
	if (*node == nullptr)
		return nullptr;
	if ((*node)->value == value)
		return node;
	else if ((*node)->value > value)
		return findhelper(&((*node)->left), value);
	else
		return findhelper(&((*node)->right), value);
}
BST::Node** BST::find_node(int value)
{
	return findhelper(&root, value);
}
static BST::Node** findparhelper(BST::Node** node, int value)
{
	if (*node == nullptr)
		return nullptr;
	if ((*node)->value == value)
		return nullptr;
	else if ((*node)->value > value)
	{
		if ((*node)->left && (*node)->left->value == value)
			return node;
		return findparhelper(&((*node)->left), value);
	}
	else
	{
		if ((*node)->right && (*node)->right->value == value)
			return node;
		return findparhelper(&((*node)->right), value);
	}
}
BST::Node** BST::find_parrent(int value)
{
	return findparhelper(&root, value);
}

BST::Node** BST::find_successor(int value)
{
	Node** n = find_node(value);
	if (n == nullptr || *n == nullptr)
		return nullptr;
	Node* r = *n;
	if (r->right)
	{
		Node** le = &(r->right);
		while ((*le)->left != nullptr)
		{
			le = &((*le)->left);
		}
		return le;
	}
	else
	{
		Node* succ = nullptr;
		Node* curr = root;
		while (curr)
		{
			if (curr->value > value)
			{
				succ = curr;//��ѡ�ڵ�
				curr = curr->left;
			}
			else if (curr->value < value)
			{
				curr = curr->right;
			}
			else break;
		}
		if (succ == nullptr)
			return nullptr;
		return find_node(succ->value);
	}
}

bool BST::delete_node(int value)
{
	Node** pos = find_node(value);
	if (pos == nullptr || *pos == nullptr)
		return false;
	if ((*pos)->left && (*pos)->right)
	{
		Node** succ = find_successor(value);
		int succval = (*succ)->value;
		delete_node(succval);
		(*pos)->value = succval;
	}
	else if ((*pos)->left)//left����right��
	{
		Node** par = find_parrent((*pos)->value);
		Node* old = (*pos);
		if (par == nullptr || (*par) == nullptr)
		{
			(*pos) = (*pos)->left;
		}
		else if ((*par)->value > (*pos)->value)
		{
			(*par)->left = (*pos)->left;
		}
		else
		{
			(*par)->right = (*pos)->left;
		}
		delete old;
	}
	else
	{
		Node* old = (*pos);
		Node** par = find_parrent((*pos)->value);
		if (par == nullptr || (*par) == nullptr)
		{
			(*pos) = (*pos)->right;
		}
		else if ((*par)->value > (*pos)->value)
		{
			(*par)->left = (*pos)->right;
		}
		else
		{
			(*par)->right = (*pos)->right;
		}
		delete old;
	}
	return true;
}

BST::BST(std::initializer_list<int> il)
{
	this->root = new Node();
	for (auto i : il)
	{
		add_node(i);
	}
}
static void copy_BST(const BST::Node* src, BST::Node*& dst)
{
	if (src)
	{
		dst = new BST::Node(src->value, 0, 0);
		copy_BST(src->left, dst->left);
		copy_BST(src->right, dst->right);
	}
}

BST::BST(const BST& bst)
{
	this->root = new Node(bst.root->value, nullptr, nullptr);
	if(bst.root)
	copy_BST(bst.root, this->root);
}

void BST::swap(BST& bst) noexcept
{
	std::swap(root, bst.root);
}

BST& BST::operator=(const BST& bst)
{
	BST newbst = BST(bst);
	swap(newbst);
	return *this;
}


BST::BST(BST&& bst) noexcept
	:root(bst.root)
{
	bst.root = nullptr;
}

BST& BST::operator=(BST&& bst) noexcept
{
	if (this != &bst)
	{
		swap(bst);
	}
	return *this;
}

BST::~BST()
{
	std::vector<Node*> nodes;
	bfs([&nodes](BST::Node*& node) {nodes.push_back(node); });
	for (auto& node : nodes)
		delete node;
}

BST::Node::Node(int value, Node* left, Node* right)
	:value(value), left(left), right(right)
{
}

BST::Node::Node()
	:Node(0, nullptr, nullptr)
{
}

BST::Node::Node(const Node& node)
	:value(node.value), left(node.left), right(node.right){ }

std::ostream& operator <<(std::ostream& stream, const BST::Node& node)
{
	stream << &node << "," << node.value << "," << node.left << "," << node.right << std::endl;
	return stream;
}
bool operator > (const BST::Node& node, int num)
{
	return node.value > num;
}
bool operator >= (const BST::Node& node, int num)
{
	return node.value >= num;
}
bool operator < (const BST::Node& node, int num)
{
	return node.value < num;
}
bool operator <= (const BST::Node& node, int num)
{
	return node.value <= num;
}
bool operator == (const BST::Node& node, int num)
{
	return node.value == num;
}
bool operator >(int num, const BST::Node& node)
{
	return num > node.value;
}
bool operator >=(int num, const BST::Node& node)
{
	return num >= node.value;
}
bool operator <(int num, const BST::Node& node)
{
	return num < node.value;
}
bool operator <=(int num, const BST::Node& node)
{
	return num <= node.value;
}
bool operator ==(int num, const BST::Node& node)
{
	return num == node.value;
}
std::ostream& operator<<(std::ostream& stream, const BST& bst)
{
	stream << " " << std::string(80, '*') << std::endl;

	if (bst.root == nullptr)
	{
		stream << " binary search tree size: 0" << std::endl;
		stream << " " << std::string(80, '*') << std::endl;
		return stream;
	}

	std::queue<BST::Node*> q;
	q.push(bst.root);
	size_t count = 0;

	while (!q.empty())
	{
		BST::Node* node = q.front();
		q.pop();
		count++;

		stream << " 0x" << node
			<< "       => value:" << node->value
			<< "        left:";
		if (node->left)
			stream << "0x" << node->left;
		else
			stream << "0";
		stream << "      right:";
		if (node->right)
			stream << "0x" << node->right;
		else
			stream << "0";
		stream << "       " << std::endl;

		if (node->left)  q.push(node->left);
		if (node->right) q.push(node->right);
	}

	stream << " binary search tree size: " << count << std::endl;
	stream << " " << std::string(80, '*') << std::endl;
	return stream;
}
BST& BST::operator++()
{
	bfs([](Node*& node) { ++node->value; });  // 每个节点 value+1
	return *this;
}

BST BST::operator++(int)
{
	BST old{ *this };   // ←需要拷贝构造！深拷贝整棵树
	++(*this);
	return old;
}